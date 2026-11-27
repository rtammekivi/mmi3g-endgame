#!/usr/bin/env python3
"""Proves each mutation lsdmut.py missed is a no-op: cast of a value already of that type, branch or switch
targets running the same code, a store overwritten before any read, or a handler covering only its own store."""
import sys, os, re
sys.path.insert(0, "tools")
import lsd

JAR = os.path.join(lsd.OUT, "lsd.jar")
LINES = open(sys.argv[1] if len(sys.argv) > 1 else os.path.join(lsd.OUT, "mutmissed.txt")).read().split("\n")
PARAMS = re.compile(r"\((.*)\)")


def parse(body):
    ins, exc = [], []
    for l in body:
        m = lsd.LINE.match(l)
        if m:
            ins.append((int(m.group(1)), m.group(2), m.group(3) or ""))
        elif l.startswith("exc "):
            exc.append(l)
    return ins, exc


def target(arg):
    return int(re.search(r"L(\d+)", arg).group(1))








def ends_join(ins, a, b):
    """both paths run identical instructions until they reach the same offset; inner branches are followed
    in lockstep, targets matching when equal or at the same distance from each block start"""
    pos = {x[0]: k for k, x in enumerate(ins)}
    d = b - a
    work, seen = [(a, b)], set()
    while work:
        pa, pb = work.pop()
        if pa == pb or (pa, pb) in seen:
            continue
        seen.add((pa, pb))
        oa, ob = ins[pos[pa]], ins[pos[pb]]
        if oa[1] in ("goto", "goto_w") and ob[1] in ("goto", "goto_w"):
            work.append((target(oa[2]), target(ob[2]))); continue
        if oa[1] in ("goto", "goto_w"):
            work.append((target(oa[2]), pb)); continue
        if ob[1] in ("goto", "goto_w"):
            work.append((pa, target(ob[2]))); continue
        if oa[1] != ob[1]:
            return False
        ta, tb = re.findall(r"\bL(\d+)", oa[2]), re.findall(r"\bL(\d+)", ob[2])
        if re.sub(r"\bL\d+", "L", oa[2]) != re.sub(r"\bL\d+", "L", ob[2]) or len(ta) != len(tb):
            return False
        if oa[1].endswith("return") or oa[1] == "athrow":
            continue
        for x, y in zip(ta, tb):
            work.append((int(x), int(y)))
        if not (oa[1] in ("goto", "goto_w") or "switch" in oa[1]):
            work.append((ins[pos[pa] + 1][0], ins[pos[pb] + 1][0]))
    return True




def var_of(op, arg):
    m = re.match(r"^[ilfda](load|store)_(\d)$", op)
    if m:
        return int(m.group(2))
    if re.match(r"^[ilfda](load|store)$", op) or op == "iinc":
        return int(arg.split(",")[0])
    return None


def dead_store(ins, exc, store):
    """the local written at store is written again on every path before any read"""
    v = var_of(*ins[store][1:])
    handlers = [(int(a), int(b), int(h)) for a, b, h in (re.match(r"exc L(\d+) L(\d+) L(\d+)", e).groups() for e in exc)]
    work, seen = [store + 1], set()
    while work:
        p = work.pop()
        if p in seen or p >= len(ins):
            continue
        seen.add(p)
        _, op, arg = ins[p]
        for a, b, h in handlers:
            if a <= p < b:
                work.append(h)
        if var_of(op, arg) == v:
            if re.match(r"^[ilfda]store", op):
                continue
            return False
        if op in ("goto", "goto_w"):
            work.append(target(arg)); continue
        if op.endswith("return") or op == "athrow":
            continue
        if op.startswith("if"):
            work += [target(arg), p + 1]; continue
        if "switch" in op:
            work += [int(t) for t in re.findall(r"L(\d+)", arg)]; continue
        work.append(p + 1)
    return True


def producer_type(ins, p, meth, owner):
    """static type of the reference pushed by the instruction at p, or None"""
    _, op, arg = ins[p]
    if op == "aconst_null":
        return "null"
    if op == "new":
        return arg.split()[-1]
    if op == "anewarray":
        return "[L%s;" % arg.split()[-1]
    if op in ("getstatic", "getfield"):
        return arg.split(":")[-1]
    if op == "invokespecial" and ".\"<init>\"" in arg:
        return "L%s;" % arg.split()[1].split(".")[0]
    if op.startswith("invoke"):
        return arg.split(")")[-1]
    if op in ("dup", "aastore"):
        return None
    return None




def param_types(meth, static):
    sig = PARAMS.search(meth).group(1)
    names = [s.strip() for s in sig.split(",") if s.strip()]
    slots, s = {}, 0 if static else 1
    for n in names:
        slots[s] = n
        s += 2 if n in ("long", "double") else 1
    return slots


def to_desc(java):
    dims = java.count("[]")
    base = java.replace("[]", "")
    prim = {"int": "I", "long": "J", "short": "S", "byte": "B", "char": "C", "boolean": "Z", "float": "F", "double": "D"}
    d = prim.get(base, "L%s;" % base.replace(".", "/"))
    return "[" * dims + d


def implements(desc, iface):
    if not desc.startswith("L"):
        return False
    import subprocess
    out = subprocess.run(["javap", "-bootclasspath", lsd.CLASSLIB, desc[1:-1].replace("/", ".")], capture_output=True, text=True).stdout
    m = re.search(r"implements ([^{]*)", re.sub(r"<[^<>]*>", "", out))
    return bool(m) and iface.replace("/", ".") in [x.strip() for x in m.group(1).split(",")]


def cast_ok(ins, j, meth, owner):
    want = ins[j][2].split()[-1].strip('"')
    want_d = want if want.startswith("[") else "L%s;" % want
    p = j - 1
    _, op, arg = ins[p]
    if op in ("astore", "astore_0", "astore_1", "astore_2", "astore_3") and ins[p - 1][1] == "dup":
        p -= 2
        _, op, arg = ins[p]
    if op == "aastore":
        depth, q = 0, p
        while q > 0:
            q -= 1
            if ins[q][1] == "anewarray":
                t = "[L%s;" % ins[q][2].split()[-1]
                return t == want_d, "array from %d: anewarray %s" % (ins[q][0], ins[q][2].split()[-1])
        return False, "no array allocation"
    v = var_of(op, arg)
    if op.startswith("aload") and v is not None:
        static = " static " in " " + meth
        params = param_types(meth, static)
        if v in params and (to_desc(params[v]) == want_d or implements(to_desc(params[v]), want)):
            return True, "parameter %d is %s" % (v, params[v])
        q = p - 1
        while q >= 0:
            _, o2, a2 = ins[q]
            if var_of(o2, a2) == v and o2.startswith("astore"):
                if ins[q - 1][1] == "dup":
                    t = producer_type(ins, q - 2, meth, owner)
                else:
                    t = producer_type(ins, q - 1, meth, owner)
                if t and (t == want_d or t == "null"):
                    return True, "local %d stored from %s (%s)" % (v, ins[q - 1 if ins[q - 1][1] != "dup" else q - 2][1], t)
                return False, "local %d stored from type %s" % (v, t)
            if o2 == "checkcast" and a2.split()[-1].strip('"') == want and q + 1 < len(ins) and var_of(*ins[q - 1][1:]) == v:
                if all(not (var_of(*ins[r][1:]) == v and ins[r][1].startswith("astore")) for r in range(q, p)) \
                        and all(not re.search(r"\bL(\d+)", ins[r][2]) or ins[r][1] == "invokevirtual" for r in range(q, p)):
                    return True, "local %d already cast to %s at %d, no store or branch between" % (v, want, ins[q][0])
            q -= 1
        return False, "local %d of unknown type" % v
    if op == "aaload":
        q = p - 1
        while q >= 0 and not ins[q][1].startswith("aload"):
            q -= 1
        v2 = var_of(*ins[q][1:])
        for r in range(q):
            if var_of(*ins[r][1:]) == v2 and ins[r][1].startswith("astore") and ins[r - 1][1] == "anewarray":
                el = ins[r - 1][2].split()[-1]
                return ("L%s;" % el) == want_d, "element of local %d created as anewarray %s" % (v2, el)
        return False, "array of unknown element type"
    t = producer_type(ins, p, meth, owner)
    if t is None:
        return False, "operand from %s" % op
    if t == "null":
        return True, "aconst_null"
    if t == want_d:
        return True, "%s pushes %s" % (op, t)
    if want == "java/lang/Comparable" and t == "Ljava/lang/String;":
        return True, "String implements Comparable"
    return False, "%s pushes %s, cast to %s" % (op, t, want_d)


k = 0
bad = 0
for i in range(0, len(LINES) - 1, 2):
    m = re.match(r"MISSED (\w+) (\S+) :: (.*)$", LINES[i])
    if not m:
        continue
    k += 1
    kind, n, meth = m.groups()
    ctx = LINES[i + 1].strip()
    body = lsd.methods_of(lsd.dump(JAR, [n])[n])[meth]
    ins, exc = parse(body)
    ok, why = False, ""
    if kind == "handler":
        a = lsd.dump(lsd.ORIG, [x for x in lsd.class_names(lsd.ORIG) if x.split("$")[0] == n.split("$")[0]])
        b = lsd.dump(JAR, [x for x in lsd.class_names(JAR) if x.split("$")[0] == n.split("$")[0]])
        pairs = lsd.anon_pairs(a, b)
        b = {pairs.get(x, x): lsd.rename_classes(v, pairs) for x, v in b.items()}
        ma = lsd.methods_of(lsd.canon_captures(a[n]))[meth]
        mb = lsd.methods_of(lsd.canon_captures(b[n]))[meth]
        missed = [l for j, l in enumerate(mb) if l.startswith("exc ") and lsd.method_status(ma, mb[:j] + mb[j + 1:], meth, n) != "diff"]
        ok = all(re.match(r"exc L(\d+) L(\d+) L\1 any$", l) and int(re.match(r"exc L(\d+) L(\d+)", l).group(2)) - int(re.match(r"exc L(\d+)", l).group(1)) == 1
                 and ins[int(re.match(r"exc L(\d+)", l).group(1))][1].startswith("astore") for l in missed) and len(missed) >= 1
        why = "only removable entries: %s (one astore covering itself)" % missed
    else:
        old = ctx.split(" => ")[0].split(" | ")[-1].strip()
        j = [x for x in range(len(ins)) if "%d: %s%s" % (ins[x][0], ins[x][1], " " + ins[x][2] if ins[x][2] else "") == old][0]
        if kind == "branch":
            t, f = target(ins[j][2]), j + 1
            ok = ends_join(ins, t, f)
            why = "taken L%d and fall-through L%d run the same code to a common point" % (t, f)
        elif kind == "switch":
            new = ctx.split(" => ")[1]
            ta = dict(re.findall(r"(\w+): L(\d+)", old.split("switch", 1)[1]))
            tb = dict(re.findall(r"(\w+): L(\d+)", new.split("switch", 1)[1]))
            pairs = {(int(ta[x]), int(tb[x])) for x in ta if ta[x] != tb[x]}
            ok = all(ends_join(ins, a, b) for a, b in pairs)
            why = "swapped targets %s run the same code" % sorted(pairs)
        elif kind == "const":
            nxt = ins[j + 1]
            ok = nxt[1].startswith("istore") and dead_store(ins, exc, j + 1)
            why = "stored into local %s, overwritten on every path before a read" % var_of(*nxt[1:])
        elif kind == "cast":
            ok, why = cast_ok(ins, j, meth, n)
    bad += not ok
    print("%2d %-7s %-8s %s.%s -- %s" % (k, kind, "PROVEN" if ok else "UNPROVEN", n.split("/")[-1], meth.split("(")[0].split()[-1], why))
print("%d misses, %d proven no-ops, %d unproven" % (k, k - bad, bad))
