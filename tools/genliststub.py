"""Generate hb/dsiStubInst.cc from the asm tree (out/build-hnav/MMI3GApplication/asm/seg0): DSI stub senders with no payload or one word payload, keeping only functions that match. Run from the repo root inside nix develop: genliststub.py <out.cc>"""
import glob, re, os, sys, io, contextlib
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
GEN_ONLY = set(open(os.environ["GEN_ONLY"]).read().split()) if os.environ.get("GEN_ONLY") else None
GEN_SKIP = set(open(os.environ["GEN_SKIP"]).read().split()) if os.environ.get("GEN_SKIP") else set()
FLAGS = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"
EXCL = set(open("out/stub_done.txt").read().split()) if os.path.exists("out/stub_done.txt") else set()
feat = {}
for f in sorted(glob.glob(d + "FUN_*.S")):
    t = open(f).read()
    if "FUN_0806ee48" not in t or "FUN_08060c80" not in t or "FUN_0807e738" not in t:
        continue
    a = os.path.basename(f)[4:12]
    if (GEN_ONLY is not None and a not in GEN_ONLY) or a in GEN_SKIP:
        continue
    if a in EXCL:
        continue
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    pool = re.findall(r"\.(?:u)?a?long (\S+)", t)
    try:
        i = next(k for k, l in enumerate(ins) if re.match(r"mov\.l 0x[0-9a-f]+,r7 ! [0-9a-f]+$", l))
    except StopIteration:
        continue
    ident = re.match(r"mov\.l 0x[0-9a-f]+,r7 ! ([0-9a-f]+)$", ins[i]).group(1)
    ctor = None
    j = i + 1
    for k in range(i - 6, i + 1):
        pass
    # ctor address: FUN in pool following FUN_0807e738
    p = pool.index("FUN_0807e738")
    ctor = pool[p + 1]
    # size: instruction setting r4 before the new call
    size = None
    for k, l in enumerate(ins):
        if "! 807e738" in l:
            for q in range(k - 4, k + 3):
                m = re.match(r"mov #(\d+),r4$", ins[q]) or re.match(r"mov\.w 0x[0-9a-f]+,r4 ! ([0-9a-f]+)$", ins[q])
                if m and "r4$" in ins[q] + "r4$":
                    size = int(m.group(1), 16) if "mov.w" in ins[q] else int(m.group(1))
            break
    kind = None
    for l in ins:
        m = re.match(r"mov\.w 0x[0-9a-f]+,r6 ! ([0-9a-f]+)$", l)
        if m:
            kind = int(m.group(1), 16)
        m = re.match(r"mov #(\d+),r6$", l)
        if m and kind is None:
            kind = int(m.group(1))
    send = [x for x in pool if x in ("FUN_0806f404", "FUN_0806f2a0")]
    # store pattern
    seg_start = next(k for k, l in enumerate(ins) if "! 807e738" in l)
    sends = [k for k, l in enumerate(ins) if re.search(r"! 806f(404|2a0)$", l)]
    if not sends or size is None or kind is None:
        continue
    seg = ins[seg_start:sends[0]]
    feat[a] = dict(ident=ident, ctor=ctor, size=size, kind=kind, send=send[0], seg=seg, pool=pool)


def parse_multi(seg):
    msgreg = None
    for l in seg:
        m = re.match(r"mov r(\d+),r6$", l)
        if m:
            msgreg = m.group(1)
    if msgreg is None:
        return None
    params = {}
    base = {}
    ops = []
    for l in seg:
        m = re.match(r"mov\.l @r(1[23]),r(\d+)$", l)
        if m:
            params[m.group(2)] = int(m.group(1)) - 12
            continue
        m = re.match(r"mov r%s,r(\d+)$" % msgreg, l)
        if m:
            base[m.group(1)] = 0
            continue
        m = re.match(r"add #(\d+),r(\d+)$", l)
        if m and m.group(2) in base:
            base[m.group(2)] = int(m.group(1))
            continue
        m = re.match(r"mov\.l r(\d+),@\((\d+),r(\d+)\)$", l)
        if m:
            if m.group(1) not in params:
                return None
            b = m.group(3)
            if b == msgreg:
                ops.append((None, int(m.group(2)), params[m.group(1)]))
            elif b in base and base[b]:
                ops.append((base[b], int(m.group(2)), params[m.group(1)]))
            else:
                return None
            continue
        if re.search(r"@r14\+|r0 ! |mov\.b|mov\.w .*r0", l):
            return None
    if not ops:
        return None
    return ops


def emit_multi(a, ft):
    seg = ft["seg"]
    js = [i for i, l in enumerate(seg) if l.startswith("jsr")]
    if len(js) < 2:
        return None
    ops = parse_multi(seg[js[1] + 2:])
    if not ops or len({o[0] for o in ops if o[0] is not None}) > 1:
        return None
    np = max(o[2] for o in ops) + 1
    B = next((o[0] for o in ops if o[0] is not None), None)
    lines = []
    if B is not None:
        lines.append("        M%s::Sub &s = msg->sub(%d);" % (a, B))
    for b, n, pi in ops:
        if b is None:
            lines.append("        msg->word(%d) = %s;" % (n, "ab"[pi]))
        else:
            lines.append("        s.m_w[%d] = %s;" % (n // 4, "ab"[pi]))
    out = []
    out.append("struct CL%s { int m_0[2]; int m_address; };" % a)
    out.append('struct CLL%s { CL%s &at(int i) __asm__("FUN_08060c80"); int m_0; };' % (a, a))
    out.append("struct M%s {" % a)
    out.append("    M%s(const int &address, int kind, unsigned id);" % a)
    out.append("    void *operator new(unsigned size) throw();")
    out.append("    struct Sub { int m_w[%d]; };" % max(ft["size"] // 4, 1))
    out.append("    char m_raw[%d];" % ft["size"])
    out.append("    int &word(int off) { return *(int *)(m_raw + off); }")
    out.append("    Sub &sub(int off) { return *(Sub *)(m_raw + off); }")
    out.append("};")
    out.append("class C%s {" % a)
    out.append("public:")
    plist = ", ".join("const int &%s" % "ab"[i] for i in range(np))
    out.append('    void post(%s) __asm__("FUN_%s");' % (plist, a))
    out.append('    int findClient(unsigned id) __asm__("FUN_0806ee48");')
    out.append('    void send(int client, M%s *msg) __asm__("%s");' % (a, ft["send"]))
    out.append("    char m_0[16];\n    CLL%s m_clients;\n};" % a)
    idv = "0x" + ft["ident"]
    out.append("void C%s::post(%s)" % (a, plist))
    out.append("{")
    out.append("    int client = findClient(%s);" % idv)
    out.append("    if (client >= 0) {")
    out.append("        const int &address = m_clients.at(client).m_address;")
    out.append("        M%s *msg = new M%s(address, %d, %s);" % (a, a, ft["kind"], idv))
    out += lines
    out.append("        send(client, msg);")
    out.append("    }")
    out.append("}")
    ln = len(a) + 1
    syms = "_ZN%dM%snwEj=0x0807e738 _ZN%dM%sC1ERKiij=0x%s" % (ln, a, ln, a, ft["ctor"][4:])
    return "\n".join(out) + "\n", syms


def emit(a, ft, mode):
    if mode == "multi":
        return emit_multi(a, ft)
    seg = ft["seg"]
    txt = "\n".join(seg)
    v = None
    if mode == "none":
        if any(re.search(r"mov\.l r\d+,@\(", l) for l in seg) or any("@r12" in l for l in seg):
            return None
        store = ""
        param = "const int &"
        body_pre = ""
    else:
        m_add = re.search(r"add #(\d+),r(\d+)", txt.split("jsr", 1)[1] if False else "\n".join(seg[8:]))
        stores = [re.match(r"mov\.l r\d+,@\((\d+),r\d+\)$", l) for l in seg]
        stores = [s for s in stores if s]
        r0st = re.search(r"mov\.w 0x[0-9a-f]+,r0 ! ([0-9a-f]+)", txt)
        if len(stores) != 1 and not r0st:
            return None
        if mode == "sub":
            if not m_add or not stores:
                return None
            B = int(m_add.group(1))
            N = int(stores[0].group(1))
            if N % 4:
                return None
            store = "        M%s::Sub &s = msg->sub(%d);\n        s.m_w[%d] = v;\n" % (a, B, N // 4)
        elif mode == "word":
            if stores and not r0st:
                N = int(stores[0].group(1))
            elif r0st:
                N = int(r0st.group(1), 16)
            else:
                return None
            if m_add and stores:
                return None
            store = "        msg->word(%d) = v;\n" % N
        else:
            return None
        param = "const int &"
    out = []
    out.append("struct CL%s { int m_0[2]; int m_address; };" % a)
    out.append('struct CLL%s { CL%s &at(int i) __asm__("FUN_08060c80"); int m_0; };' % (a, a))
    out.append("struct M%s {" % a)
    out.append("    M%s(const int &address, int kind, unsigned id);" % a)
    out.append("    void *operator new(unsigned size) throw();")
    out.append("    struct Sub { int m_w[%d]; };" % max(ft["size"] // 4, 1))
    out.append("    char m_raw[%d];" % ft["size"])
    out.append("    int &word(int off) { return *(int *)(m_raw + off); }")
    out.append("    Sub &sub(int off) { return *(Sub *)(m_raw + off); }")
    out.append("};")
    out.append("class C%s {" % a)
    out.append("public:")
    if mode == "none":
        out.append('    void post() __asm__("FUN_%s");' % a)
    else:
        out.append('    void post(const int &v) __asm__("FUN_%s");' % a)
    out.append('    int findClient(unsigned id) __asm__("FUN_0806ee48");')
    out.append('    void send(int client, M%s *msg) __asm__("%s");' % (a, ft["send"]))
    out.append("    char m_0[16];\n    CLL%s m_clients;\n};" % a)
    sig = "void C%s::post()" % a if mode == "none" else "void C%s::post(const int &v)" % a
    idv = "0x" + ft["ident"]
    out.append(sig)
    out.append("{")
    out.append("    int client = findClient(%s);" % idv)
    out.append("    if (client >= 0) {")
    out.append("        const int &address = m_clients.at(client).m_address;")
    out.append("        M%s *msg = new M%s(address, %d, %s);" % (a, a, ft["kind"], idv))
    if mode != "none":
        out.append(store.rstrip("\n"))
    out.append("        send(client, msg);")
    out.append("    }")
    out.append("}")
    ln = len(a) + 1
    syms = "_ZN%dM%snwEj=0x0807e738 _ZN%dM%sC1ERKiij=0x%s" % (ln, a, ln, a, ft["ctor"][4:])
    return "\n".join(out) + "\n", syms


def build(items, path):
    syms = " ".join(s for _, _, s in items)
    body = FLAGS + "/* asmtree-syms: %s */\n\n" % syms + "\n".join(t for _, t, _ in items)
    open(path, "w").write(body)


remaining = dict(feat)
matched = {}
for mode in ("none", "sub", "word", "multi"):
    items = []
    for a, ft in remaining.items():
        r = emit(a, ft, mode)
        if r:
            items.append((a, r[0], r[1]))
    if not items:
        continue
    build(items, "out/st_try.cc")
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check("out/st_try.cc", None, True)
    out = buf.getvalue()
    bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
    if "rror" in out and not bad:
        print(mode, "ERR", out[:800])
        continue
    good = [x for x in items if x[0] not in bad]
    print(mode, len(items), len(good))
    for x in good:
        matched[x[0]] = x
        del remaining[x[0]]
print("matched", len(matched), "of", len(feat))
build([matched[a] for a in sorted(matched)], sys.argv[1])
