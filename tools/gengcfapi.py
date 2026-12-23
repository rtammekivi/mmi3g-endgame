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

HEAD_BTHS = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 %s*/
#include "CHBTrace.h"
#define S(x) ((const char *)(x))
"""

HEAD_PHONE = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringaSERKS_=0x080641d0 _ZN9CHBStringpLEPKc=0x08078aec %s*/
#include "CHBTrace.h"
#include "CHBString.h"
#define S(x) ((const char *)(x))
"""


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


def try_bths_vcall_fwd(addr, ins):
    jsrs = [i for i, (_, a, _) in enumerate(ins) if a.startswith("jsr ")]
    if len(jsrs) != 3:
        return None
    if any(a.startswith(("bt", "bf", "bra")) for _, a, _ in ins):
        return None
    pools = [(i, a, h) for i, (_, a, h) in enumerate(ins) if h is not None]
    tr = None
    has_ctor = False
    has_dtor = False
    voff = None
    for i, a, h in pools:
        if h == 0x08079758:
            has_ctor = True
        elif h == 0x0807970c:
            has_dtor = True
        elif a.startswith("mov.l ") and a.endswith(",r5") and i < jsrs[0] + 2:
            tr = h
        elif a.startswith("mov.w ") and jsrs[0] < i < jsrs[1] + 2:
            voff = h
    if not (has_ctor and has_dtor and tr):
        return None
    if voff is None:
        base_add = 0
        for i in range(jsrs[0] + 2, jsrs[1] + 1):
            a = ins[i][1]
            m = re.match(r"add #(\d+),r\d+", a)
            if m:
                base_add += int(m.group(1))
            m = re.match(r"mov\.l @\((\d+),r\d+\),r[01]", a)
            if m:
                voff = base_add + int(m.group(1))
    if voff is None:
        return None
    reg_args = 0
    for i in range(0, jsrs[0]):
        a = ins[i][1]
        if re.match(r"mov r5,r(8|9|10|11|12|13)", a):
            reg_args = max(reg_args, 1)
        elif re.match(r"mov r6,r(8|9|10|11|12|13)", a):
            reg_args = max(reg_args, 2)
        elif re.match(r"mov r7,r(8|9|10|11|12|13)", a):
            reg_args = max(reg_args, 3)
    stack_push = 0
    for i in range(jsrs[0] + 2, jsrs[1]):
        m = re.match(r"add #-(\d+),r15", ins[i][1])
        if m:
            stack_push = int(m.group(1)) // 4
    n_args = reg_args + stack_push
    is_int = any(re.match(r"mov r0,r(8|9|10|11|12|13)", ins[i][1]) for i in range(jsrs[1] + 1, jsrs[2] + 2))
    ret_t = "int" if is_int else "void"
    params = ["void *self"] + [f"int a{k}" for k in range(1, n_args + 1)]
    ptypes = ", ".join(["void *"] + ["int"] * n_args)
    pvals = ", ".join(["self"] + [f"a{k}" for k in range(1, n_args + 1)])
    code = (
        f'extern const CHBTraceInfo tr{addr} __asm__("d_{tr:08x}");\n'
        f'{ret_t} FUN_{addr}({", ".join(params)}) __asm__("FUN_{addr}");\n'
        f'{ret_t} FUN_{addr}({", ".join(params)})\n'
        f"{{\n"
        f"    CHBTrace trace(&tr{addr});\n"
        f'    {"return " if is_int else ""}(*({ret_t} (**)({ptypes}))(*(char **)self + {voff}))({pvals});\n'
        f"}}\n"
    )
    return code, ""


def try_bths_event_post(addr, ins):
    if not (45 <= len(ins) <= 68):
        return None
    pools = [(i, a, h) for i, (_, a, h) in enumerate(ins) if h is not None]
    hvals = [h for _, _, h in pools]
    if 0x08079758 not in hvals or 0x0807970c not in hvals or 0x0807e738 not in hvals or 0x08079c54 not in hvals:
        return None
    tr = None
    msg_ctor = None
    err_strs = []
    idx_new = None
    for i, a, h in pools:
        if h == 0x08079758:
            pass
        elif h == 0x0807e738:
            idx_new = i
        elif tr is None and a.endswith(",r5"):
            tr = h
        elif h == 0x08079c54:
            pass
        elif h == 0x0807970c:
            pass
        elif a.startswith("mov.l ") and a.endswith(",r5"):
            err_strs.append(h)
        elif idx_new is not None and i > idx_new and msg_ctor is None and a.startswith("mov.l ") and a.endswith(",r1"):
            msg_ctor = h
    if not (tr and msg_ctor and err_strs and idx_new):
        return None
    msg_sz = None
    for i in range(max(0, idx_new - 6), idx_new + 3):
        m = re.match(r"mov #(\d+),r4", ins[i][1])
        if m:
            msg_sz = int(m.group(1))
    if not msg_sz:
        return None
    vbase = 0
    vdisp = None
    for i in range(idx_new, len(ins)):
        a = ins[i][1]
        h = ins[i][2]
        m = re.match(r"add #(\d+),r9", a)
        if m:
            vbase += int(m.group(1))
        if a.startswith("mov.w ") and a.endswith(",r1") and h is not None:
            vbase = h
        m = re.match(r"mov\.l @\((\d+),r9\),r0", a)
        if m:
            vdisp = int(m.group(1))
            break
    if vdisp is None:
        return None
    voff = vbase + vdisp
    has_null_check = len(err_strs) == 2
    has_r6 = any(re.match(r"mov r6,r(8|9|10|11|12|13)", ins[i][1]) for i in range(10))
    has_r7 = any(re.match(r"mov r7,r(8|9|10|11|12|13)", ins[i][1]) for i in range(10))
    if has_r7:
        return None
    cn = f"M{addr}"
    sym_ctor = f"_ZN{len(cn)}{cn}C1Ei=0x{msg_ctor:08x}" if has_r6 else f"_ZN{len(cn)}{cn}C1Ev=0x{msg_ctor:08x}"
    cls_def = (
        f"struct {cn} {{\n"
        f"    char m_0[{msg_sz}];\n"
        f'    {cn}({"int" if has_r6 else ""});\n'
        f"}};\n"
    )
    if has_r6:
        new_expr = f"new {cn}(a)"
        params = "void *self, void *p, int a"
    else:
        new_expr = f"new {cn}()"
        params = "void *self, void *p"
    if has_null_check and has_r6:
        body = (
            f"    if (p) {{\n"
            f"        if (!a) {{\n"
            f"            trace.error(S(0x{err_strs[0]:x}));\n"
            f"        }} else {{\n"
            f"            if ((*(int (**)(void *, {cn} *))(*(char **)p + {voff}))(p, {new_expr}) != 1)\n"
            f"                trace.error(S(0x{err_strs[1]:x}));\n"
            f"        }}\n"
            f"    }}\n"
        )
    elif len(err_strs) == 1:
        body = (
            f"    if (p) {{\n"
            f"        if ((*(int (**)(void *, {cn} *))(*(char **)p + {voff}))(p, {new_expr}) != 1)\n"
            f"            trace.error(S(0x{err_strs[0]:x}));\n"
            f"    }}\n"
        )
    else:
        return None
    code = (
        f'extern const CHBTraceInfo tr{addr} __asm__("d_{tr:08x}");\n'
        f"{cls_def}"
        f'void FUN_{addr}({params}) __asm__("FUN_{addr}");\n'
        f"void FUN_{addr}({params})\n"
        f"{{\n"
        f"    CHBTrace trace(&tr{addr});\n"
        f"{body}"
        f"}}\n"
    )
    return code, sym_ctor


def try_bths_create_send(addr, ins):
    if not (58 <= len(ins) <= 72):
        return None
    pools = [(i, a, h) for i, (_, a, h) in enumerate(ins) if h is not None]
    hvals = [h for _, _, h in pools]
    if 0x08079758 not in hvals or 0x0807970c not in hvals or 0x08079c54 not in hvals:
        return None
    tr = None
    err_s = None
    vbase = None
    for i, a, h in pools:
        if a.startswith("mov.l ") and a.endswith(",r5"):
            if tr is None:
                tr = h
            elif err_s is None:
                err_s = h
        elif a.startswith("mov.w ") and a.endswith(",r10") and h is not None:
            vbase = h
    if not (tr and err_s and vbase):
        return None
    voffs = []
    for i, (_, a, _) in enumerate(ins):
        m = re.match(r"mov\.l @\((\d+),r1\),r0", a)
        if m:
            voffs.append(vbase + int(m.group(1)))
    if len(voffs) != 2:
        return None
    code = (
        f'extern const CHBTraceInfo tr{addr} __asm__("d_{tr:08x}");\n'
        f'int FUN_{addr}(void *self, int a, int b) __asm__("FUN_{addr}");\n'
        f"int FUN_{addr}(void *self, int a, int b)\n"
        f"{{\n"
        f"    CHBTrace trace(&tr{addr});\n"
        f"    void *msg = 0;\n"
        f"    if (!b) {{\n"
        f"        trace.error(S(0x{err_s:x}));\n"
        f"        return 0;\n"
        f"    }}\n"
        f"    msg = (*(void *(**)(void *, int))(*(char **)self + {voffs[0]}))(self, b);\n"
        f"    if (msg)\n"
        f"        return (*(int (**)(void *, int, void **))(*(char **)self + {voffs[1]}))(self, a, &msg);\n"
        f"    return 0;\n"
        f"}}\n"
    )
    return code, ""


def try_bths_flag_trace(addr, ins):
    if not (24 <= len(ins) <= 32):
        return None
    pools = [(i, a, h) for i, (_, a, h) in enumerate(ins) if h is not None]
    hvals = [h for _, _, h in pools]
    if 0x08079758 not in hvals or 0x080796b0 not in hvals or 0x0807970c not in hvals:
        return None
    tr = None
    gs = []
    for i, a, h in pools:
        if a.startswith("mov.l ") and a.endswith(",r5") and tr is None:
            tr = h
        elif a.startswith("mov.l ") and a.endswith(",r2"):
            gs.append(h)
    if not (tr and len(gs) == 2):
        return None
    code = (
        f'extern const CHBTraceInfo tr{addr} __asm__("d_{tr:08x}");\n'
        f'extern unsigned char g1_{addr} __asm__("d_{gs[0]:08x}");\n'
        f'extern unsigned char g2_{addr} __asm__("d_{gs[1]:08x}");\n'
        f'void FUN_{addr}() __asm__("FUN_{addr}");\n'
        f"void FUN_{addr}()\n"
        f"{{\n"
        f"    CHBTrace trace(&tr{addr});\n"
        f"    if (trace.isEnabled(8)) {{\n"
        f"        g1_{addr} = 1;\n"
        f"        g2_{addr} = 1;\n"
        f"    }}\n"
        f"}}\n"
    )
    return code, ""


def try_bths_diag_fwd(addr, ins):
    if not (48 <= len(ins) <= 56):
        return None
    pools = [(i, a, h) for i, (_, a, h) in enumerate(ins) if h is not None]
    if len(pools) != 1 or pools[0][2] != 0x08fd87d4:
        return None
    code_num = None
    for i in range(15, 25):
        m = re.match(r"mov #(\d+),r1", ins[i][1])
        if m and int(m.group(1)) != 1:
            code_num = int(m.group(1))
            break
    if code_num is None:
        return None
    code = (
        f'int check08fd87d4(void *self, int a, int b, int c, int code, int s1, int one) __asm__("FUN_08fd87d4");\n'
        f'int FUN_{addr}(void **self, int a, int b, int c, int s0, int s1) __asm__("FUN_{addr}");\n'
        f"int FUN_{addr}(void **self, int a, int b, int c, int s0, int s1)\n"
        f"{{\n"
        f"    if (s1 && !check08fd87d4(self, a, b, c, {code_num}, s1, 1))\n"
        f"        return 0;\n"
        f"    if (*self)\n"
        f"        (*(void (**)(void *, int, int, int, short, int, int))(*(char **)*self + 8))(*self, {code_num}, a, b, (short)c, s0, -2);\n"
        f"    return 1;\n"
        f"}}\n"
    )
    return code, ""


def try_phone_cmd(addr, ins):
    pools = [(i, a, h) for i, (_, a, h) in enumerate(ins) if h is not None]
    hvals = [h for _, _, h in pools]
    if 0x08079758 not in hvals or 0x089eb664 not in hvals or 0x089eb9f4 not in hvals:
        return None
    if len(ins) > 110:
        return None
    tr = None
    suffix = None
    errs = []
    for i, a, h in pools:
        if h in (0x08079758, 0x0807970c, 0x08077774, 0x08078b38, 0x08078aec, 0x080641d0, 0x089eb664, 0x089eb9f4, 0x0804ad68, 0x08079c54, 0x09a31390):
            continue
        if tr is None and a.endswith(",r5"):
            tr = h
        elif suffix is None and a.endswith(",r5"):
            suffix = h
        elif a.endswith(",r5"):
            errs.append(h)
    if not (tr and suffix):
        return None
    has_free = 0x0804ad68 in hvals
    has_assign = 0x080641d0 in hvals
    if has_assign and has_free and len(errs) == 0:
        body = (
            f"    CHBString cmd;\n"
            f"    CHBTrace trace(&tr{addr});\n"
            f"    int ok = 1;\n"
            f"    if (!m_conn)\n"
            f"        return 0;\n"
            f"    cmd = (CHBString(*m_conn) += S(0x{suffix:x}));\n"
            f"    void *msg = createMsg(cmd.c_str());\n"
            f"    if (msg) {{\n"
            f"        ok &= sendMsg(msg, cb) != 0;\n"
            f"        if (freeMsg(msg) != 0)\n"
            f"            ok = 0;\n"
            f"    }} else {{\n"
            f"        ok = 0;\n"
            f"    }}\n"
            f"    return ok;\n"
        )
    elif has_assign and has_free and len(errs) == 2:
        body = (
            f"    CHBString cmd;\n"
            f"    CHBTrace trace(&tr{addr});\n"
            f"    int ok = 1;\n"
            f"    if (!m_conn)\n"
            f"        return 0;\n"
            f"    cmd = (CHBString(*m_conn) += S(0x{suffix:x}));\n"
            f"    void *msg = createMsg(cmd.c_str());\n"
            f"    if (msg) {{\n"
            f"        if (!sendMsg(msg, cb))\n"
            f"            ok = 0;\n"
            f"        if (freeMsg(msg) != 0) {{\n"
            f"            trace.error(S(0x{errs[0]:x}));\n"
            f"            ok = 0;\n"
            f"        }}\n"
            f"    }} else {{\n"
            f"        trace.error(S(0x{errs[1]:x}));\n"
            f"        ok = 0;\n"
            f"    }}\n"
            f"    return ok;\n"
        )
    elif has_assign and not has_free and len(errs) == 0:
        body = (
            f"    int ok = 1;\n"
            f"    CHBString cmd;\n"
            f"    CHBTrace trace(&tr{addr});\n"
            f"    if (!m_conn)\n"
            f"        return 0;\n"
            f"    cmd = (CHBString(*m_conn) += S(0x{suffix:x}));\n"
            f"    void *msg = createMsg(cmd.c_str());\n"
            f"    if (msg) {{\n"
            f"        if (!sendMsg(msg, cb))\n"
            f"            ok = 0;\n"
            f"    }} else {{\n"
            f"        ok = 0;\n"
            f"    }}\n"
            f"    return ok;\n"
        )
    elif not has_assign and has_free and len(errs) == 0:
        body = (
            f"    int ok = 0;\n"
            f"    CHBTrace trace(&tr{addr});\n"
            f"    if (!m_conn)\n"
            f"        return 0;\n"
            f"    CHBString cmd(CHBString(*m_conn) += S(0x{suffix:x}));\n"
            f"    void *msg = createMsg(cmd.c_str());\n"
            f"    if (msg) {{\n"
            f"        ok = sendMsg(msg, cb);\n"
            f"        freeMsg(msg);\n"
            f"    }}\n"
            f"    return ok;\n"
        )
    else:
        return None
    code = (
        f'extern const CHBTraceInfo tr{addr} __asm__("d_{tr:08x}");\n'
        f"class P{addr} {{\n"
        f"public:\n"
        f'    int run(void *cb) __asm__("FUN_{addr}");\n'
        f'    void *createMsg(const char *s) __asm__("FUN_089eb664");\n'
        f'    int sendMsg(void *msg, void *cb) __asm__("FUN_089eb9f4");\n'
        f"    char m_0[140];\n"
        f"    CHBString *m_conn;\n"
        f"}};\n"
        f"int P{addr}::run(void *cb)\n"
        f"{{\n"
        f"{body}"
        f"}}\n"
    )
    return code, ""


def try_phone_cb(addr, ins):
    if not (52 <= len(ins) <= 64):
        return None
    pools = [(i, a, h) for i, (_, a, h) in enumerate(ins) if h is not None]
    hvals = [h for _, _, h in pools]
    if 0x08079758 not in hvals or 0x0807970c not in hvals or 0x08079c54 not in hvals:
        return None
    tr = None
    err_s = None
    v1 = None
    for i, a, h in pools:
        if h in (0x08079758, 0x0807970c, 0x08079c54):
            continue
        if a.startswith("mov.l ") and a.endswith(",r5"):
            if tr is None:
                tr = h
            elif err_s is None:
                err_s = h
        elif a.startswith("mov.w ") and v1 is None:
            v1 = h
    if not (tr and err_s and v1):
        return None
    vbase = 0
    vdisp = None
    for i, (_, a, h) in enumerate(ins):
        if i < 28:
            continue
        m = re.match(r"add #(\d+),r1", a)
        if m:
            vbase += int(m.group(1))
        if a.startswith("mov.w ") and h is not None:
            vbase = h
        m = re.match(r"mov\.l @\((\d+),r1\),r0", a)
        if m:
            vdisp = int(m.group(1))
            break
    if vdisp is None:
        return None
    v2 = vbase + vdisp
    code = (
        f'extern const CHBTraceInfo tr{addr} __asm__("d_{tr:08x}");\n'
        f'void FUN_{addr}(void *self, void *p, int *err, int cb) __asm__("FUN_{addr}");\n'
        f"void FUN_{addr}(void *self, void *p, int *err, int cb)\n"
        f"{{\n"
        f"    int ok = 1;\n"
        f"    CHBTrace trace(&tr{addr});\n"
        f"    if (err && *err != 4)\n"
        f"        ok = (*(int (**)(void *, int *))(*(char **)self + {v1}))(self, err);\n"
        f"    if (p) {{\n"
        f"        if ((*(int (**)(void *, int, int))(*(char **)p + {v2}))(p, ok, cb) != 0)\n"
        f"            trace.error(S(0x{err_s:x}));\n"
        f"    }}\n"
        f"}}\n"
    )
    return code, ""


def run_batch(out_path, head, extra_decl, cands_dict):
    good = dict(cands_dict)
    tmp = "out/to_try_gcf.cc"
    for _ in range(3):
        if not good:
            break
        syms = " ".join(s for _, s in good.values() if s)
        src = (head % (syms + " " if syms else "")) + extra_decl + "\n".join(c for c, _ in (good[a] for a in sorted(good)))
        open(tmp, "w").write(src)
        bad = clscheck_diff(tmp)
        rem = [a for a in good if "FUN_" + a in bad]
        if not rem:
            break
        for a in rem:
            del good[a]
    syms = " ".join(s for _, s in good.values() if s)
    src = (head % (syms + " " if syms else "")) + extra_decl + "\n".join(c for c, _ in (good[a] for a in sorted(good)))
    open(out_path, "w").write(src)
    print(f"{out_path}: matched {len(good)} of {len(cands_dict)}")
    if len(good) < len(cands_dict):
        print("  failed:", " ".join(sorted(set(cands_dict) - set(good)))[:200])


def main():
    bths = {}
    phone = {}
    for f in sorted(glob.glob(D + "FUN_*.S")):
        a = os.path.basename(f)[4:12]
        va = int(a, 16)
        if 0x08fbd000 <= va < 0x08fde000:
            res = parse_insns(f)
            if not res:
                continue
            ins, _ = res
            for fn in (try_bths_vcall_fwd, try_bths_event_post, try_bths_create_send, try_bths_flag_trace, try_bths_diag_fwd):
                r = fn(a, ins)
                if r:
                    bths[a] = r
                    break
        elif 0x09234000 <= va < 0x0923c000:
            res = parse_insns(f)
            if not res:
                continue
            ins, _ = res
            for fn in (try_phone_cmd, try_phone_cb):
                r = fn(a, ins)
                if r:
                    phone[a] = r
                    break

    run_batch("src/MMI3GApplication/gcf/CtemicBthsApiGen.cc", HEAD_BTHS, "", bths)
    run_batch(
        "src/MMI3GApplication/gcf/CtemicPhoneApiGen.cc",
        HEAD_PHONE,
        'extern "C" int freeMsg(void *msg) __asm__("FUN_0804ad68");\n'
        'static inline CHBString addStr(const CHBString &a, const char *b) { CHBString r(a); r += b; return r; }\n',
        phone,
    )


if __name__ == "__main__":
    main()
