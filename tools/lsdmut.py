#!/usr/bin/env python3
"""Mutation test of the lsd.py comparator: break equivalent rebuilt methods, count what it still calls equal."""
import sys, os, re, random, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lsd
from concurrent.futures import ProcessPoolExecutor


def mutate(body, kind):
    idx = [i for i, l in enumerate(body) if lsd.LINE.match(l)]
    L = lambda i: lsd.LINE.match(body[i])
    cands = []
    for i in idx:
        o, op, arg = L(i).groups()
        if kind == "const" and op in ("bipush", "sipush"):
            cands.append((i, "%s: %s %d" % (o, op, int(arg) + 1)))
        elif kind == "const" and re.match(r"iconst_[0-4]$", op):
            cands.append((i, "%s: iconst_%d" % (o, int(op[-1]) + 1)))
        elif kind == "ldc" and op == "ldc" and arg.startswith("String "):
            cands.append((i, body[i] + "Z"))
        elif kind == "call" and op.startswith("invoke") and "<init>" not in arg:
            cands.append((i, re.sub(r"\.(\w+):\(", r".\1X:(", body[i], 1)))
        elif kind == "field" and op in ("getfield", "putfield", "getstatic", "putstatic"):
            cands.append((i, re.sub(r"\.([\w$]+):", r".\1X:", body[i], 1)))
        elif kind == "cast" and op == "checkcast" and not any(
                j in idx and L(j).group(2) == "checkcast" and L(j).group(3) == arg for j in (i - 1, i + 1)):
            cands.append((i, "%s: nop" % o))
        elif kind == "branch" and op in ("ifeq", "ifne", "iflt", "ifge", "ifnull", "ifnonnull", "if_icmpeq", "if_icmpne", "if_acmpeq", "if_acmpne"):
            inv = {"ifeq": "ifne", "ifne": "ifeq", "iflt": "ifge", "ifge": "iflt", "ifnull": "ifnonnull", "ifnonnull": "ifnull",
                   "if_icmpeq": "if_icmpne", "if_icmpne": "if_icmpeq", "if_acmpeq": "if_acmpne", "if_acmpne": "if_acmpeq"}[op]
            cands.append((i, "%s: %s %s" % (o, inv, arg)))
        elif kind == "switch" and op in ("tableswitch", "lookupswitch"):
            t = re.findall(r"L\d+", arg)
            if len(set(t)) > 1:
                a, b = sorted(set(t))[:2]
                cands.append((i, body[i].replace(a, "@").replace(b, a).replace("@", b)))
        elif kind == "arith" and op in ("iadd", "isub", "imul", "iand", "ior"):
            cands.append((i, "%s: %s" % (o, {"iadd": "isub", "isub": "iadd", "imul": "iadd", "iand": "ior", "ior": "iand"}[op])))
    if kind == "handler":
        ex = [i for i, l in enumerate(body) if l.startswith("exc ")]
        if ex:
            i = random.choice(ex)
            return body[:i] + body[i + 1:]
        return None
    cands = [(i, new) for i, new in cands if new != body[i]]
    if not cands:
        return None
    i, new = random.choice(cands)
    return body[:i] + [new] + body[i + 1:]


KINDS = ["const", "ldc", "call", "field", "cast", "branch", "switch", "arith", "handler"]


def job(item):
    st, n, m = item
    out = []
    try:
        jar = os.path.join(lsd.OUT, "lsd.jar")
        names = [x for x in lsd.class_names(jar) if x.split("$")[0] == n.split("$")[0]]
        outers = {n.split("$")[0]}
        an = [x for x in lsd.class_names(lsd.ORIG) if x.split("$")[0] in outers]
        a = lsd.dump(lsd.ORIG, an)
        b = lsd.dump(jar, names)
        pairs = lsd.anon_pairs(a, b)
        b = {pairs.get(k, k): lsd.rename_classes(v, pairs) for k, v in b.items()}
        ma = lsd.methods_of(lsd.canon_captures(a[n])).get(m)
        mb = lsd.methods_of(lsd.canon_captures(b[n])).get(m)
        if ma is None or mb is None:
            return [("skip", n, m, "", "")]
        base = lsd.method_status(ma, mb, m, n)
        if base == "diff":
            return [("basediff", n, m, "", "")]
        for k in KINDS:
            mm = mutate(mb, k)
            if mm is None:
                continue
            s = lsd.method_status(ma, mm, m, n)
            ctx = ""
            if s != "diff":
                ch = [i for i, (x, y) in enumerate(zip(mb, mm)) if x != y]
                ctx = " | ".join(mb[max(0, ch[0] - 2):ch[0] + 1]) + " => " + mm[ch[0]] if ch and len(mb) == len(mm) else "removed handler"
            out.append(("caught" if s == "diff" else "MISSED", n, m, k, ctx))
    except Exception as e:
        out.append(("error", n, m, repr(e)[:100], ""))
    return out


def main():
    random.seed(int(sys.argv[2]) if len(sys.argv) > 2 else 1)
    ok = [l.rstrip("\n").split(" ", 2) for l in open(os.path.join(lsd.OUT, "methods.txt")) if l.startswith(("equiv ", "layout "))]
    random.shuffle(ok)
    ok = ok[:int(sys.argv[1]) if len(sys.argv) > 1 else 1000]
    res = collections.Counter(); missed = []
    with ProcessPoolExecutor() as ex:
        for r in ex.map(job, ok, chunksize=4):
            for t in r:
                res[(t[0], t[3] if t[0] in ("caught", "MISSED") else "")] += 1
                if t[0] in ("MISSED", "error"):
                    missed.append(t)
    for k, v in sorted(res.items()): print(k, v)
    with open(os.path.join(lsd.OUT, "mutmissed.txt"), "w") as f:
        for t in missed: f.write("%s %s %s :: %s\n    %s\n" % (t[0], t[3], t[1], t[2], t[4]))


if __name__ == "__main__":
    main()
