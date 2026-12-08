#!/usr/bin/env python3
"""Apply the family templates of tools/famtpl to frame-pointer functions: genfam4all.py <tpl.in> <out.cc> <live.txt> [extra cflags];
members are the listed addresses whose instruction and literal counts are close to the template's family functions;
only functions that match are kept (printed on the last line)."""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import genfamily as g


def run_check(path):
    import io
    import contextlib
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        g.clscheck.check(path, None, True)
    return buf.getvalue()


def main():
    tpl = open(sys.argv[1]).read()
    out = sys.argv[2]
    live = open(sys.argv[3]).read().split()
    flags = sys.argv[4] if len(sys.argv) > 4 else "-fno-omit-frame-pointer"
    fams = re.findall(r"^//@family (\w+)", tpl, re.M)
    extra = "".join(l[len("//@head "):] + " " for l in tpl.split("\n") if l.startswith("//@head ")) + flags + " "
    msyms = [l[len("//@msyms "):] for l in tpl.split("\n") if l.startswith("//@msyms ")]
    syms = "".join(l[len("//@syms "):] + " " for l in tpl.split("\n") if l.startswith("//@syms "))
    shared, rest, ins_ = [], [], False
    for l in tpl.split("\n"):
        if l.startswith("//@shared-begin"):
            ins_ = True
        elif l.startswith("//@shared-end"):
            ins_ = False
        elif l.startswith("//@"):
            pass
        elif ins_:
            shared.append(l)
        else:
            rest.append(l)
    body = "\n".join(rest)
    fam = []
    for f in fams:
        p = g.parse(g.D + "FUN_%s.S" % f)
        if p:
            fam.append((len(p[0]), len(p[1]), p[1][0][:2] if p[1] else ""))
    if not fam:
        print("nofam")
        return
    info = {}
    for a in live:
        p = g.parse(g.D + "FUN_%s.S" % a)
        if not p:
            continue
        n, m = len(p[0]), len(p[1])
        for fn, fm, k in fam:
            if 0 <= n - fn <= 8 and 0 <= m - fm <= 4 and (not k or (p[1] and p[1][0][:2] == k)):
                info[a] = p
                break
    chunks, msyms_by = {}, {}
    for a, (ins, pool) in info.items():
        env = {"A": a, "S": pool}
        for k, i in enumerate(ins):
            env["I%d" % k] = g.first_int(i)
            env["H%d" % k] = g.hexcomment(i)
        for k, x in enumerate(pool):
            env["P%d" % k] = x
        try:
            chunks[a] = re.sub(r"@@(.*?)@@", lambda m: str(eval(m.group(1), env)), body)
            msyms_by[a] = " ".join(re.sub(r"@@(.*?)@@", lambda m: str(eval(m.group(1), env)), x) for x in msyms)
        except Exception:
            chunks.pop(a, None)
    if not chunks:
        print("kept 0 of 0")
        return
    head = g.HEAD % (extra, syms) + "\n".join(shared) + "\n"
    good = dict(chunks)
    tmp = "out/to_try_%s.cc" % os.path.basename(out)
    for rnd in range(12):
        text = g.headfor(head, msyms_by, good) + "\n".join(good[a] for a in sorted(good))
        open(tmp, "w").write(text)
        res = run_check(tmp)
        errs = [int(x) for x in re.findall(re.escape(tmp) + r":(\d+): error", res)]
        if errs:
            pos = len(g.headfor(head, msyms_by, good).split("\n")) - 1
            ranges = {}
            for a in sorted(good):
                n = good[a].count("\n") + 1
                ranges[a] = (pos + 1, pos + n)
                pos += n
            drop = set()
            for e in errs:
                for a, (lo, hi) in ranges.items():
                    if lo <= e <= hi:
                        drop.add(a)
            if not drop:
                print("unlocated error", errs[:3])
                return
            for a in drop:
                del good[a]
            if not good:
                break
            continue
        bad = [a for a in good if "FUN_" + a in res]
        if not bad:
            break
        for a in bad:
            del good[a]
        if not good:
            break
    if not good:
        print("kept 0 of", len(chunks))
        return
    open(out, "w").write(g.headfor(head, msyms_by, good) + "\n".join(good[a] for a in sorted(good)))
    print("kept", len(good), "of", len(chunks))
    print(" ".join(sorted(good)))


if __name__ == "__main__":
    main()
