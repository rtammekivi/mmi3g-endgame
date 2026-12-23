"""Generate the HB stubs' request handlers with one or two requests: `CHBStubClient client(msg.m_id, 0, msg.sender());
if (msg.m_kind == 0x100) { switch (msg.m_id) { case 0: request0(msg data fields...); break; ... } m_busy = 0; }`:
genstubrequest.py <out.cc> <address file or comma list>; keeps functions that match."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN13CHBStubClientC1EjiRK10CHBProcess=0x080604ec _ZN10CHBProcessC1ERKS_=0x08072692 */

struct CHBProcess {
    CHBProcess(const CHBProcess &p);
    char m_0[8];
};

struct CHBStubClient {
    CHBStubClient(unsigned id, int state, const CHBProcess &process);
    unsigned m_id;
    int m_state;
    CHBProcess m_process;
};

struct CStubField {
    int m_0;
};

struct CStubRequest {
    const CStubField &at(int off) const { return *(const CStubField *)((const char *)this + off); }
    char m_0[20];
    CHBProcess m_sender;
    char m_28[16];
    int m_kind;
    unsigned m_id;
    int m_52;
    CStubField m_data;
    CHBProcess sender() const { return m_sender; }
};

"""


def parse(a):
    t = open(D + "FUN_%s.S" % a).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    if len(ins) > 110 or "mov.w" not in t or "! 100" not in t:
        return None
    seq = list(ins)
    i = 0
    while i < len(seq) - 1:
        if re.match(r"(jsr @r|bt\.s|bf\.s|bra )", seq[i]) and seq[i + 1] != "nop":
            seq[i], seq[i + 1] = seq[i + 1], seq[i]
            i += 1
        i += 1
    try:
        k = next(i for i, l in enumerate(seq) if re.match(r"cmp/eq r1,r2$", l))
    except StopIteration:
        return None
    msg = this = None
    for l in seq[:12]:
        m = re.match(r"mov r5,r(\d+)$", l)
        if m:
            msg = m.group(1)
        m = re.match(r"mov r4,r(\d+)$", l)
        if m:
            this = m.group(1)
    if msg is None or this is None:
        return None
    body = seq[k + 1:]
    if not any(re.match(r"mov\.l r1,@\(36,r2\)$", l) for l in body):
        return None
    calls, cur, slotbase = [], {}, 0
    chkfn = chkid = chk = None
    ncase = 1 + sum(1 for l in body if re.match(r"cmp/eq #\d+,r0$", l))
    for l in body:
        m = re.match(r"mov r%s,r([567])$" % msg, l)
        if m:
            cur[m.group(1)] = 0
            continue
        m = re.match(r"add #(\d+),r([567])$", l)
        if m and m.group(2) in cur:
            cur[m.group(2)] += int(m.group(1))
            continue
        m = re.match(r"mov\.l @r%s,r1$" % this, l)
        if m:
            slotbase = 0
            cur = {r: v for r, v in cur.items()}
            continue
        m = re.match(r"add #(\d+),r1$", l)
        if m:
            slotbase += int(m.group(1))
            continue
        m = re.match(r"mov\.l @(?:\((\d+),)?r1\)?,r1$", l)
        if m:
            slot = (slotbase + int(m.group(1) or 0)) // 4
            continue
        m = re.match(r"mov\.l 0x[0-9a-f]+,r([06]) ! ([0-9a-f]+)$", l)
        if m:
            if m.group(1) == "0":
                chkfn = int(m.group(2), 16)
            else:
                chkid = int(m.group(2), 16)
            continue
        if l == "jsr @r0":
            if chkfn is None or chkid is None or chk is not None:
                return None
            chk, chkfn, chkid, cur = (chkfn, chkid), None, None, {}
            continue
        if l == "jsr @r1":
            args = [cur.get(r) for r in "567"]
            while args and args[-1] is None:
                args.pop()
            if any(x is None for x in args):
                return None
            calls.append((slot, args, chk))
            cur, slotbase, chk = {}, 0, None
            continue
        if re.match(r"(mov r%s,r[24]|add #64,r2|mov #0,r1|mov\.l r1,@\(36,r2\)|tst r[01],r[01]|bt|bf|bra|cmp/eq #\d+,r0|mov\.l @\(48,r%s\),r[01]|mov r14,r5|mov\.l @\(52,r%s\),r7|mov r14,r15|add #24,r14|lds|mov\.l @r15\+|rts|nop)" % (this, msg, msg), l):
            continue
        return None
    if len(calls) != ncase or ncase > 4:
        return None
    return calls


def emit(a, calls, order, src=None):
    nslots = max(c[0] for c in calls) + 1
    virt = ""
    for s in range(nslots):
        hit = [c for c in calls if c[0] == s]
        virt += "    virtual void v%d(%s);\n" % (s, ", ".join("const CStubField &" for _ in hit[0][1]) if hit else "")
    chks = sorted(set(c[2][0] for c in calls if c[2]))
    virt += "".join("    int check%08x(const CHBStubClient &client, unsigned id, int n) __asm__(\"FUN_%08x\");\n" % (f, f) for f in chks)

    def call(c):
        t = "v%d(%s);" % (c[0], ", ".join("msg.at(%d)" % o for o in c[1]))
        return t if not c[2] else "if (check%08x(client, 0x%08x, msg.m_52))\n    %s" % (c[2][0], c[2][1], t)

    s = "class S%s {\npublic:\n%s    void handle(const CStubRequest &msg) __asm__(\"FUN_%s\");\n    char m_4[96];\n    int m_busy;\n};\n\n" % (a, virt, a)
    s += "void S%s::handle(const CStubRequest &msg)\n{\n    CHBStubClient client(msg.m_id, 0, msg.sender());\n    if (msg.m_kind == 0x100) {\n" % a
    arms = [calls[i] for i in order]
    if len(arms) == 1:
        if arms[0][2]:
            s += "        if (msg.m_id == 0) {\n            %s\n        }\n" % call(arms[0]).replace("\n", "\n            ")
        else:
            s += "        if (msg.m_id == 0)\n            %s\n" % call(arms[0])
    else:
        s += "        switch (msg.m_id) {\n"
        for k in src or range(len(arms)):
            s += "        case %d:\n            %s\n            break;\n" % (k, call(arms[k]).replace("\n", "\n            "))
        s += "        }\n"
    s += "        m_busy = 0;\n    }\n}\n\n"
    return s


def badset(its):
    open(out, "w").write(HEAD + "".join(b for _, b in its))
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check(out, None, True)
    res = buf.getvalue()
    bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
    if "rror" in res and not bad:
        print(res[:1500])
        sys.exit(1)
    return bad


import itertools
items = {}
for a in addrs:
    try:
        r = parse(a)
    except OSError:
        continue
    if r:
        items[a] = r
good, left = {}, dict(items)
for k in range(600):
    its = []
    for a, calls in left.items():
        perms = list(itertools.permutations(range(len(calls))))
        combos = [(x, y) for x in perms for y in perms]
        if k < len(combos):
            its.append((a, emit(a, calls, combos[k][0], combos[k][1])))
    if not its:
        break
    bad = badset(its)
    for a, b in its:
        if a not in bad:
            good[a] = b
            left.pop(a)
badset(sorted(good.items()))
print("matched", len(good), "of", len(items), "parsed,", len(addrs), "addresses; differs", sorted(left)[:40])
