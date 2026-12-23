#!/usr/bin/env python3
import contextlib
import glob
import io
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")

RANGES = [
    (0x08410000, 0x08422000),
    (0x08468000, 0x08486000),
    (0x08490000, 0x084ce000),
    (0x08800000, 0x08840000),
    (0x08878000, 0x088b0000),
    (0x088c8000, 0x088d0000),
    (0x08960000, 0x089a5000),
    (0x089c4000, 0x089f1000),
    (0x08f60000, 0x08f90000),
    (0x08fb0000, 0x08fe6000),
    (0x09130000, 0x091e0000),
    (0x09210000, 0x09240000),
]

HEAD_MAIN = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls */
/* asmtree-syms: _Znwj=0x0807e738 _Znaj=0x0807e760 _ZdaPv=0x0807e79c %s*/
"""

HEAD_SIB = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 _Znaj=0x0807e760 _ZdaPv=0x0807e79c %s*/
"""


def in_ranges(va):
    return any(lo <= va < hi for lo, hi in RANGES)


def parse_insns(path):
    t = open(path).read()
    if "@function" not in t:
        return None
    ins = []
    for m in re.finditer(r"\.short 0x[0-9a-f]+\t! ([0-9a-f]{8}) (.*)", t):
        pc = int(m.group(1), 16)
        raw = m.group(2).strip()
        h = None
        cm = re.search(r"! ([0-9a-f]+)$", raw)
        if cm:
            h = int(cm.group(1), 16)
            asm = raw[: cm.start()].strip()
        else:
            asm = raw
        ins.append((pc, asm, h))
    return ins, t


def clscheck_diff(path):
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check(path, None, True)
    t = buf.getvalue()
    if "error:" in t:
        print(t[:3000])
        sys.exit(1)
    return set(re.findall(r"differs: (FUN_[0-9a-f]{8})", t))


def detect_elem_size(ins):
    for i, (_, a, h) in enumerate(ins):
        m = re.match(r"add #-(\d+),r8", a)
        if m and int(m.group(1)) >= 4:
            return int(m.group(1))
        m = re.match(r"add #(\d+),r9", a)
        if m and int(m.group(1)) >= 4:
            return int(m.group(1))
    for i, (_, a, h) in enumerate(ins):
        if a == "shll2 r4" or a == "shll2 r1":
            return 4
        if a == "shll r4" or a == "shll r1":
            return 2
        if a.startswith("shld ") and i > 0:
            m = re.match(r"mov #(\d+),r", ins[i - 1][1])
            if m:
                return 1 << int(m.group(1))
        if a.startswith("mul.l ") and i > 0:
            if ins[i - 1][2] is not None:
                return ins[i - 1][2]
            m = re.match(r"mov #(\d+),r", ins[i - 1][1])
            if m:
                return int(m.group(1))
    return None


def try_list_eq(addr, ins):
    if len(ins) != 19:
        return None
    pools = [h for _, _, h in ins if h is not None]
    if len(pools) != 1:
        return None
    if ins[3][1] != "mov.l @r4,r6" or ins[4][1] != "mov.l @r5,r1":
        return None
    eqfn = pools[0]
    code = (
        f'int eq_{addr}(void *a, void *b, int n) __asm__("FUN_{eqfn:08x}");\n'
        f"struct L{addr} {{\n"
        f"    int m_count;\n"
        f"    int m_cap;\n"
        f"    void *m_data;\n"
        f'    int eq(const L{addr} &o) const __asm__("FUN_{addr}");\n'
        f"}};\n"
        f"int L{addr}::eq(const L{addr} &o) const\n"
        f"{{\n"
        f"    if (m_count != o.m_count)\n"
        f"        return 0;\n"
        f"    if (m_count == 0)\n"
        f"        return 1;\n"
        f"    return eq_{addr}(m_data, o.m_data, m_count);\n"
        f"}}\n"
    )
    return "nosib", code, ""


def try_list_dtor(addr, ins):
    if not (32 <= len(ins) <= 48):
        return None
    pools = [h for _, _, h in ins if h is not None]
    if 0x0807e79c not in pools:
        return None
    if not any("add #-64," in a for _, a, _ in ins):
        return None
    others = [h for h in pools if h != 0x0807e79c]
    if not others or len(set(others)) != 1:
        return None
    edtor = others[0]
    esz = detect_elem_size(ins)
    if not esz:
        return None
    en = f"E{addr}"
    ln = f"L{addr}"
    syms = f"_ZN{len(en)}{en}D1Ev=0x{edtor:08x} _ZN{len(ln)}{ln}D1Ev=0x{addr}"
    code = (
        f"struct {en} {{\n"
        f"    char m_0[{esz}];\n"
        f"    ~{en}();\n"
        f"}};\n"
        f"struct {ln} {{\n"
        f"    int m_count;\n"
        f"    int m_cap;\n"
        f"    {en} *m_data;\n"
        f"    {en} m_default;\n"
        f"    ~{ln}();\n"
        f"}};\n"
        f"{ln}::~{ln}()\n"
        f"{{\n"
        f"    if (m_data)\n"
        f"        delete[] m_data;\n"
        f"    m_data = 0;\n"
        f"}}\n"
    )
    return "nosib", code, syms


def try_list_copyctor_triv(addr, ins):
    if not (30 <= len(ins) <= 42):
        return None
    pools = [h for _, _, h in ins if h is not None]
    if len(pools) != 2 or pools[0] != 0x0807e760:
        return None
    if ins[7][1] != "mov.l @r5,r1" or ins[8][1] != "mov.l r1,@r4":
        return None
    copyfn = pools[1]
    esz = detect_elem_size(ins)
    if esz not in (1, 2, 4):
        return None
    ty = {1: "char", 2: "short", 4: "int"}[esz]
    ln = f"L{addr}"
    syms = f"_ZN{len(ln)}{ln}C1ERKS_=0x{addr}"
    code = (
        f'void cp_{addr}({ty} *d, const {ty} *s, int n) __asm__("FUN_{copyfn:08x}");\n'
        f"struct {ln} {{\n"
        f"    int m_count;\n"
        f"    int m_cap;\n"
        f"    {ty} *m_data;\n"
        f"    {ty} m_default;\n"
        f"    {ln}(const {ln} &o);\n"
        f"}};\n"
        f"{ln}::{ln}(const {ln} &o)\n"
        f"    : m_count(o.m_count), m_cap(o.m_cap), m_data(o.m_cap ? new {ty}[o.m_cap] : 0), m_default(o.m_default)\n"
        f"{{\n"
        f"    if (m_count)\n"
        f"        cp_{addr}(m_data, o.m_data, m_count);\n"
        f"}}\n"
    )
    return "nosib", code, syms


def try_list_copyctor_nontriv(addr, ins):
    if not (55 <= len(ins) <= 76):
        return None
    pools = [h for _, _, h in ins if h is not None]
    if len(pools) < 4 or pools[0] != 0x0807e760:
        return None
    if ins[10][1] != "mov.l @r5,r1" or ins[11][1] != "mov.l r1,@r4":
        return None
    ector, ecopyctor, copyfn = pools[1], pools[2], pools[3]
    esz = detect_elem_size(ins)
    if not esz:
        return None
    has_cookie = any(a == "add #4,r4" for _, a, _ in ins[:26])
    en = f"E{addr}"
    ln = f"L{addr}"
    syms = f"_ZN{len(en)}{en}C1Ev=0x{ector:08x} _ZN{len(en)}{en}C1ERKS_=0x{ecopyctor:08x} _ZN{len(ln)}{ln}C1ERKS_=0x{addr}"
    dtor_decl = f"    ~{en}();\n" if has_cookie else ""
    code = (
        f"struct {en} {{\n"
        f"    char m_0[{esz}];\n"
        f"    {en}();\n"
        f"    {en}(const {en} &);\n"
        f"{dtor_decl}"
        f"}};\n"
        f'void cp_{addr}({en} *d, const {en} *s, int n) __asm__("FUN_{copyfn:08x}");\n'
        f"struct {ln} {{\n"
        f"    int m_count;\n"
        f"    int m_cap;\n"
        f"    {en} *m_data;\n"
        f"    {en} m_default;\n"
        f"    static inline {en} *alloc(int n) {{ return n ? new {en}[n] : 0; }}\n"
        f"    {ln}(const {ln} &o);\n"
        f"}};\n"
        f"{ln}::{ln}(const {ln} &o)\n"
        f"    : m_count(o.m_count), m_cap(o.m_cap), m_data(alloc(o.m_cap)), m_default(o.m_default)\n"
        f"{{\n"
        f"    if (m_count)\n"
        f"        cp_{addr}(m_data, o.m_data, m_count);\n"
        f"}}\n"
    )
    return "nosib", code, syms


def try_list_stream_out(addr, ins):
    if not (40 <= len(ins) <= 52):
        return None
    pools = [h for _, _, h in ins if h is not None]
    if len(pools) != 2 or pools[0] != 0x0806232e:
        return None
    writefn = pools[1]
    esz = detect_elem_size(ins)
    if not esz:
        return None
    code = (
        f'void *wrInt_{addr}(void *s, const unsigned &v) __asm__("FUN_0806232e");\n'
        f'void *wrElem_{addr}(void *s, const void *e) __asm__("FUN_{writefn:08x}");\n'
        f"struct E{addr} {{ char m_0[{esz}]; }};\n"
        f"struct L{addr} {{\n"
        f"    int m_count;\n"
        f"    int m_cap;\n"
        f"    E{addr} *m_data;\n"
        f"    E{addr} m_default;\n"
        f'    void *write(void *s) const __asm__("FUN_{addr}");\n'
        f"}};\n"
        f"void *L{addr}::write(void *s) const\n"
        f"{{\n"
        f"    wrElem_{addr}(wrInt_{addr}(s, (unsigned)m_count), &m_default);\n"
        f"    for (int i = 0; i < m_count; i++)\n"
        f"        wrElem_{addr}(s, &m_data[i]);\n"
        f"    return s;\n"
        f"}}\n"
    )
    return "nosib", code, ""


def try_msg_factory(addr, ins):
    if not (28 <= len(ins) <= 38):
        return None
    pools = [h for _, _, h in ins if h is not None]
    if len(pools) != 4 or pools[0] != 0x0809313c or pools[1] != 0x0807e738 or pools[3] != 0x0806b194:
        return None
    ctor = pools[2]
    sz = None
    for _, a, h in ins:
        m = re.match(r"mov #(\d+),r4", a)
        if m:
            sz = int(m.group(1))
        elif a.startswith("mov.w ") and a.endswith(",r4") and h is not None:
            sz = h
    if not sz:
        return None
    mn = f"M{addr}"
    syms = f"_ZN{len(mn)}{mn}C1ERK9CHBAddr16i=0x{ctor:08x}"
    code = (
        f"struct {mn} {{\n"
        f"    char m_0[{sz}];\n"
        f"    {mn}(const CHBAddr16 &a, int b);\n"
        f"}};\n"
        f'{mn} *FUN_{addr}(void *self, int b) __asm__("FUN_{addr}");\n'
        f"{mn} *FUN_{addr}(void *self, int b)\n"
        f"{{\n"
        f"    return new {mn}(getAddr16(self), b);\n"
        f"}}\n"
    )
    return "sib", code, syms


def run_batch(out_path, head, extra, cands_dict):
    good = dict(cands_dict)
    tmp = "out/to_try_btl.cc"
    for _ in range(3):
        if not good:
            break
        syms = " ".join(s for _, s in good.values() if s)
        src = (head % (syms + " " if syms else "")) + extra + "\n".join(c for c, _ in (good[a] for a in sorted(good)))
        open(tmp, "w").write(src)
        bad = clscheck_diff(tmp)
        rem = [a for a in good if "FUN_" + a in bad]
        if not rem:
            break
        for a in rem:
            del good[a]
    syms = " ".join(s for _, s in good.values() if s)
    src = (head % (syms + " " if syms else "")) + extra + "\n".join(c for c, _ in (good[a] for a in sorted(good)))
    open(out_path, "w").write(src)
    print(f"{out_path}: matched {len(good)} of {len(cands_dict)}")
    if len(good) < len(cands_dict):
        print("  failed:", " ".join(sorted(set(cands_dict) - set(good)))[:200])


def main():
    nosib = {}
    sib = {}
    for f in sorted(glob.glob(D + "FUN_*.S")):
        a = os.path.basename(f)[4:12]
        va = int(a, 16)
        if not in_ranges(va):
            continue
        res = parse_insns(f)
        if not res:
            continue
        ins, _ = res
        for fn in (try_list_eq, try_list_dtor, try_list_copyctor_triv, try_list_copyctor_nontriv, try_list_stream_out, try_msg_factory):
            r = fn(a, ins)
            if r:
                kind, code, syms = r
                if kind == "nosib":
                    nosib[a] = (code, syms)
                else:
                    sib[a] = (code, syms)
                break

    run_batch("src/MMI3GApplication/bt/CBTListOpsGen.cc", HEAD_MAIN, "", nosib)
    addr_decl = (
        'struct CHBAddr16 { char m_0[16]; ~CHBAddr16(); };\n'
        'CHBAddr16 getAddr16(void *self) __asm__("FUN_0809313c");\n'
    )
    run_batch(
        "src/MMI3GApplication/bt/CBTMsgFactoryGen.cc",
        HEAD_SIB.replace("%s*/", "_ZN9CHBAddr16D1Ev=0x0806b194 %s*/"),
        addr_decl,
        sib,
    )


if __name__ == "__main__":
    main()
