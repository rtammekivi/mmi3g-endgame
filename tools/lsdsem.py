"""Expression-level comparison of two method bodies.

Each canonical basic block is turned back into statements over expression
trees.  Temporaries are folded into their single use when that keeps the
evaluation order, dead stores of side-effect-free values disappear, and a
checkcast goes away when the static type of its operand already proves it.
"""
import re
import struct
import zipfile

import lsd

PRIM = {"int": "I", "long": "J", "float": "F", "double": "D", "boolean": "Z", "byte": "B", "char": "C", "short": "S", "void": "V"}
NEWARRAY = {"int": "[I", "long": "[J", "float": "[F", "double": "[D", "boolean": "[Z", "byte": "[B", "char": "[C", "short": "[S"}
PURE = {"var", "const", "S", "exc", "op", "conv", "cmp", "instanceof", "classlit", "neg", "newobj"}
READS = PURE | {"get", "gets", "aload", "len"}
MOVABLE = PURE | {"newarray"}

_HIER = {}


def hierarchy():
    if _HIER:
        return _HIER
    for jar in (lsd.ORIG, lsd.jdk_rt()):
        with zipfile.ZipFile(jar) as z:
            for name in z.namelist():
                if not name.endswith(".class") or name[:-6] in _HIER:
                    continue
                d = z.read(name)
                n_cp, = struct.unpack_from(">H", d, 8)
                p, i, utf8, cls = 10, 1, {}, {}
                while i < n_cp:
                    tag = d[p]
                    if tag == 1:
                        ln, = struct.unpack_from(">H", d, p + 1)
                        utf8[i] = d[p + 3:p + 3 + ln].decode("utf-8", "replace")
                        p += 3 + ln
                    elif tag == 7:
                        cls[i], = struct.unpack_from(">H", d, p + 1)
                        p += 3
                    elif tag in (3, 4, 9, 10, 11, 12, 18):
                        p += 5
                    elif tag in (5, 6):
                        p += 9
                        i += 1
                    elif tag in (8, 16):
                        p += 3
                    elif tag == 15:
                        p += 4
                    else:
                        raise ValueError(tag)
                    i += 1
                this, sup, nif = struct.unpack_from(">HHH", d, p + 2)
                ifs = [utf8[cls[x]] for x in struct.unpack_from(">%dH" % nif, d, p + 8)]
                _HIER[name[:-6]] = ([utf8[cls[sup]]] if sup else []) + ifs
    return _HIER


def isa(sub, sup):
    if sub is None or sup is None:
        return False
    if sub == sup or sub == "null" or sup == "Ljava/lang/Object;":
        return True
    if sub.startswith("["):
        if sup in ("Ljava/lang/Cloneable;", "Ljava/io/Serializable;"):
            return True
        if sup.startswith("[") and sub[1] in "L[" and sup[1] in "L[":
            return isa(sub[1:], sup[1:])
        return False
    if not (sub.startswith("L") and sup.startswith("L")):
        return False
    target, h = sup[1:-1], hierarchy()
    seen, todo = set(), [sub[1:-1]]
    while todo:
        c = todo.pop()
        if c == target:
            return True
        if c not in seen:
            seen.add(c)
            todo.extend(h.get(c, []))
    return False


def java_desc(t):
    dims = t.count("[]")
    t = t.replace("[]", "")
    return "[" * dims + (PRIM[t] if t in PRIM else "L%s;" % t.replace(".", "/"))


def parse_desc(desc):
    out, i = [], 0
    while i < len(desc):
        j = i
        while desc[j] == "[":
            j += 1
        if desc[j] == "L":
            j = desc.index(";", j)
        out.append(desc[i:j + 1])
        i = j + 1
    return out


def method_ref(arg):
    ref = arg.split(" ", 1)[1]
    name, desc = ref.split(":", 1)
    owner, _, mname = name.rpartition(".")
    args, ret = desc[1:].split(")", 1)
    return owner, mname.strip('"'), parse_desc(args), ret


def field_ref(arg):
    ref = arg.split(" ", 1)[1]
    name, desc = ref.split(":", 1)
    return name, desc


def cat2(t):
    return t in ("J", "D")


def pure(e):
    if e[0] not in PURE:
        return False
    return all(pure(c) for c in e[2:] if isinstance(c, tuple))


def kinds_ok(e, allowed):
    if not isinstance(e, tuple):
        return True
    if e[0] not in allowed:
        return False
    return all(kinds_ok(c, allowed) if isinstance(c, tuple) else all(kinds_ok(x, allowed) for x in c) if isinstance(c, list) else True
               for c in e[1:])


def mentions(e, v):
    if e == ("var", v):
        return True
    return any(isinstance(c, tuple) and mentions(c, v) or isinstance(c, list) and any(mentions(x, v) for x in c)
               for c in e[1:])


def postorder(e):
    for c in e[1:]:
        if isinstance(c, tuple):
            yield from postorder(c)
        elif isinstance(c, list):
            for x in c:
                yield from postorder(x)
    yield e


def subst_node(e, old, new):
    if e == old:
        return new
    if not isinstance(e, tuple):
        return e
    return tuple(subst_node(c, old, new) if isinstance(c, tuple) else [subst_node(x, old, new) for x in c] if isinstance(c, list) else c for c in e)


def subst(e, v, r):
    if e == ("var", v):
        return r
    if not isinstance(e, tuple):
        return e
    return tuple(subst(c, v, r) if isinstance(c, tuple) else [subst(x, v, r) for x in c] if isinstance(c, list) else c for c in e)


ARITH = re.compile(r"^[ilfd](add|sub|mul|div|rem|shl|shr|ushr|and|or|xor)$")
CONV = re.compile(r"^[ilfd]2[ilfdbcs]$")
CMP = {"lcmp", "fcmpl", "fcmpg", "dcmpl", "dcmpg"}
COND1 = {"ifeq", "ifne", "iflt", "ifge", "ifgt", "ifle", "ifnull", "ifnonnull"}
COND2 = {"if_icmpeq", "if_icmpne", "if_icmplt", "if_icmpge", "if_icmpgt", "if_icmple", "if_acmpeq", "if_acmpne"}
CONSTS = {"aconst_null": "null", "iconst_m1": "I", "iconst_0": "I", "iconst_1": "I", "iconst_2": "I", "iconst_3": "I",
          "iconst_4": "I", "iconst_5": "I", "lconst_0": "J", "lconst_1": "J", "fconst_0": "F", "fconst_1": "F",
          "fconst_2": "F", "dconst_0": "D", "dconst_1": "D"}
ARRLOAD = {"iaload": "I", "laload": "J", "faload": "F", "daload": "D", "baload": "B", "caload": "C", "saload": "S"}
ARRSTORE = {"iastore", "lastore", "fastore", "dastore", "aastore", "bastore", "castore", "sastore"}


def const_value(op, arg):
    if op in CONSTS:
        v = {"aconst_null": "null", "iconst_m1": "-1"}.get(op, op.split("_")[-1])
        return ("const", v), CONSTS[op]
    if op in ("bipush", "sipush"):
        return ("const", arg), "I"
    kind, _, val = (arg or "").partition(" ")
    t = {"String": "Ljava/lang/String;", "int": "I", "float": "F", "long": "J", "double": "D", "class": "Ljava/lang/Class;"}.get(kind)
    val = val.rstrip("lfdLFD") if kind in ("int", "float", "long", "double") else val
    if kind == "int":
        return ("const", val), t
    return ("const", kind + ":" + val), t


class Block:
    def __init__(self, code, succ, handlers):
        self.code, self.succ, self.handlers = code, succ, handlers


def simulate(blocks, header, owner, wtypes):
    """Statements per block; also fills wtypes (web name -> static type)."""
    m = re.search(r"\(([^)]*)\)", header)
    params = [java_desc(p.strip()) for p in m.group(1).split(",") if p.strip()] if m else []
    static = bool(re.search(r"\bstatic\b", header.split("(")[0]))
    ptypes, slot = {}, 0
    if not static:
        ptypes["p0"] = "L%s;" % owner
        slot = 1
    for t in params:
        ptypes["p%d" % slot] = t
        slot += 2 if cat2(t) else 1
    depth = {0: 0}
    stypes = wtypes.setdefault("__stack__", {})
    for k, b in enumerate(blocks):
        for _, h in b.handlers:
            if h is not None:
                depth[h] = -1
    out = []
    temps = [0]
    for k, b in enumerate(blocks):
        d = depth.get(k, 0)
        if d == -1:
            ty = next((t for t, h in [hh for bb in blocks for hh in bb.handlers] if h == k), "any")
            ety = "Ljava/lang/Throwable;" if ty == "any" else "L%s;" % ty.split()[-1]
            stack = [(("exc",), ety, False)]
        else:
            stack = [(("var", "s%d_%d" % (k, i)), stypes.get((k, i)), False) for i in range(d)]
        stmts = []

        def spill(pred):
            for i, (e, t, c) in enumerate(stack):
                if pred(e):
                    name = "t%d" % temps[0]
                    temps[0] += 1
                    stmts.append(("set", name, e))
                    stack[i] = (("var", name), t, c)

        def emit(st, writes=None):
            if not (st[0] == "set" and pure(st[2])):
                spill(lambda e: not kinds_ok(e, MOVABLE))
            if writes:
                spill(lambda e: mentions(e, writes))
            stmts.append(st)

        def push(e, t):
            stack.append((e, t, cat2(t) if t else False))

        def pop():
            return stack.pop()

        for ins in b.code:
            op, _, arg = ins.partition(" ")
            if op == "nop":
                continue
            if op in CONSTS or op in ("bipush", "sipush", "ldc", "ldc_w", "ldc2_w"):
                e, t = const_value(op, arg)
                push(e, t)
            elif op == "classlit":
                push(("classlit", arg), "Ljava/lang/Class;")
            elif re.match(r"^[ilfda]load$", op):
                push(("var", arg), ptypes.get(arg) or wtypes.get(arg) or {"i": "I", "l": "J", "f": "F", "d": "D"}.get(op[0]))
            elif re.match(r"^[ilfda]store$", op):
                e, t, _ = pop()
                if op[0] == "a" and t:
                    old = wtypes.get(arg, t)
                    wtypes[arg] = t if old == t else None
                elif op[0] != "a":
                    wtypes[arg] = {"i": "I", "l": "J", "f": "F", "d": "D"}[op[0]]
                emit(("set", arg, e), writes=arg)
                if pure(e) and not mentions(e, arg):
                    for i, (se, st_, sc) in enumerate(stack):
                        if se == e:
                            stack[i] = (("var", arg), st_, sc)
            elif op == "iinc":
                v, c, *src = [x.strip() for x in arg.split(",")]
                emit(("set", v, ("op", "add", ("var", (src or [v])[0]), ("const", c))), writes=v)
            elif op in ARRLOAD or op == "aaload":
                i, a = pop(), pop()
                t = ARRLOAD.get(op) or (a[1][1:] if a[1] and a[1].startswith("[") else None)
                push(("aload", a[0], i[0]), t)
            elif op in ARRSTORE:
                v, i, a = pop(), pop(), pop()
                emit(("astore", a[0], i[0], v[0]))
            elif op == "pop":
                e = pop()
                if not pure(e[0]):
                    emit(("expr", e[0]))
            elif op == "pop2":
                e = pop()
                if not e[2]:
                    e2 = pop()
                    if not pure(e2[0]):
                        emit(("expr", e2[0]))
                if not pure(e[0]):
                    emit(("expr", e[0]))
            elif op.startswith("dup") or op == "swap":
                n = 2 if op == "swap" or (op.startswith("dup2") and not stack[-1][2]) else 1
                if not all(pure(e) for e, _, _ in stack[-n:]):
                    spill(lambda e: not pure(e))
                if op == "dup":
                    stack.append(stack[-1])
                elif op == "swap":
                    stack[-1], stack[-2] = stack[-2], stack[-1]
                elif op == "dup_x1":
                    stack.insert(-2, stack[-1])
                elif op == "dup_x2":
                    stack.insert(-2 if stack[-2][2] else -3, stack[-1])
                elif op == "dup2":
                    stack.extend(stack[-1:] if stack[-1][2] else stack[-2:])
                elif op == "dup2_x1":
                    if stack[-1][2]:
                        stack.insert(-2, stack[-1])
                    else:
                        top = stack[-2:]
                        stack[-3:-3] = top
                elif op == "dup2_x2":
                    if stack[-1][2]:
                        stack.insert(-2 if stack[-2][2] else -3, stack[-1])
                    else:
                        top = stack[-2:]
                        stack[-4:-4] = top
            elif ARITH.match(op):
                bb, aa = pop(), pop()
                push(("op", op[1:], aa[0], bb[0]), aa[1])
            elif op in ("ineg", "lneg", "fneg", "dneg"):
                a = pop()
                push(("neg", "", a[0]), a[1])
            elif CONV.match(op):
                a = pop()
                push(("conv", op, a[0]), {"i": "I", "l": "J", "f": "F", "d": "D", "b": "I", "c": "I", "s": "I"}[op[-1]])
            elif op in CMP:
                bb, aa = pop(), pop()
                push(("cmp", op, aa[0], bb[0]), "I")
            elif op in COND1:
                a = pop()
                emit(("if", op, a[0]))
            elif op in COND2:
                bb, aa = pop(), pop()
                x, c = (aa, bb) if bb[0][0] == "const" else (bb, aa)
                if op in ("if_icmpeq", "if_icmpne") and x[1] == "Z" and c[0] in (("const", "0"), ("const", "1")):
                    zero = (op == "if_icmpeq") == (c[0] == ("const", "0"))
                    emit(("if", "ifeq" if zero else "ifne", x[0]))
                else:
                    emit(("if", op, aa[0], bb[0]))
            elif op in ("tableswitch", "lookupswitch"):
                a = pop()
                emit(("switch", arg, a[0]))
            elif op in ("ireturn", "lreturn", "freturn", "dreturn", "areturn"):
                a = pop()
                emit(("return", a[0]))
            elif op == "return":
                emit(("return",))
            elif op == "athrow":
                a = pop()
                emit(("throw", a[0]))
            elif op == "getstatic":
                f, t = field_ref(arg)
                push(("gets", f), t)
            elif op == "putstatic":
                f, t = field_ref(arg)
                v = pop()
                emit(("puts", f, v[0]))
            elif op == "getfield":
                f, t = field_ref(arg)
                o = pop()
                push(("get", f, o[0]), t)
            elif op == "putfield":
                f, t = field_ref(arg)
                v, o = pop(), pop()
                emit(("put", f, o[0], v[0]))
            elif op.startswith("invoke"):
                own, name, args, ret = method_ref(arg)
                vals = [pop()[0] for _ in args][::-1]
                recv = pop() if op != "invokestatic" else None
                key = "%s %s.%s(%s)%s" % (op, own, name, "".join(args), ret)
                if op in ("invokevirtual", "invokeinterface") and recv and recv[0][0] != "newobj":
                    key = "virtual %s(%s)%s" % (name, "".join(args), ret)
                    if jdk_safe(own, name, args):
                        key = "virtual jdk:%s %s(%s)%s" % (own, name, "".join(args), ret)
                if name == "<init>" and recv[0][0] == "newobj":
                    newe = ("new", recv[0][1], vals, "(%s)" % "".join(args))
                    found = False
                    for i, (e, t, c) in enumerate(stack):
                        if e == recv[0]:
                            stack[i] = (newe, t, c)
                            found = True
                    if not found:
                        emit(("expr", newe))
                    continue
                call = ("call", key, recv[0] if recv else ("static",), vals)
                if ret == "V":
                    emit(("expr", call))
                else:
                    push(call, ret)
            elif op == "new":
                push(("newobj", arg.split()[-1], k, len(stmts), len(stack)), "L%s;" % arg.split()[-1].strip('"'))
            elif op == "newarray":
                n = pop()
                push(("newarray", arg, n[0]), NEWARRAY.get(arg))
            elif op == "anewarray":
                n = pop()
                c = arg.split(" ", 1)[1].strip('"')
                push(("newarray", c, n[0]), "[" + (c if c.startswith("[") else "L%s;" % c))
            elif op == "multianewarray":
                c, _, dims = arg.split(" ", 1)[1].rpartition(" dims ")
                vals = [pop()[0] for _ in range(int(dims))][::-1]
                push(("newarray", c.strip().strip('"'), vals), c.strip().strip('"'))
            elif op == "arraylength":
                a = pop()
                push(("len", "", a[0]), "I")
            elif op == "checkcast":
                c = arg.split(" ", 1)[1].strip('"')
                t = c if c.startswith("[") else "L%s;" % c
                e = pop()
                if isa(e[1], t):
                    push(e[0], e[1])
                else:
                    push(("cast", t, e[0]), t)
            elif op == "instanceof":
                c = arg.split(" ", 1)[1].strip('"')
                e = pop()
                push(("instanceof", c, e[0]), "Z")
            elif op in ("monitorenter", "monitorexit"):
                e = pop()
                emit((op, e[0]))
            else:
                raise ValueError("unhandled %s" % ins)
        if stack:
            spill(lambda e: not pure(e))
            for s_ in dict.fromkeys(b.succ):
                if s_ is None:
                    continue
                depth.setdefault(s_, len(stack))
                for i, (e, t, c) in enumerate(stack):
                    stmts.append(("set", "s%d_%d" % (s_, i), e))
                    old = stypes.get((s_, i), t)
                    stypes[(s_, i)] = t if old == t else None
        out.append(stmts)
    return out


SB = "java/lang/StringBuffer"
APPEND = re.compile(r"^(?:invokevirtual java/lang/StringBuffer\.|virtual )append\((.*)\)Ljava/lang/StringBuffer;$")
VALUEOF = re.compile(r"^invokestatic java/lang/String\.valueOf\((.*)\)Ljava/lang/String;$")
KIND = {"Ljava/lang/String;": "L", "Ljava/lang/Object;": "L", "I": "I", "B": "I", "S": "I", "C": "C", "Z": "Z", "J": "J", "F": "F", "D": "D", "[C": "[C"}


def norm(e):
    if isinstance(e, list):
        return [norm(x) for x in e]
    if not isinstance(e, tuple):
        return e
    e = tuple(norm(c) for c in e)
    if e[0] == "op" and e[1] in ("add", "mul", "and", "or", "xor") and e[2][0] == "const" and e[3][0] != "const":
        e = ("op", e[1], e[3], e[2])
    if e[0] == "op" and e[1] == "and" and ("const", "0") in e[2:4] and all(pure(x) for x in e[2:4]):
        return ("const", "0")
    if e[0] == "if" and len(e) == 4 and e[1] in ("if_icmpgt", "if_icmpge") and (kinds_ok(e[2], READS) and kinds_ok(e[3], READS) or "const" in (e[2][0], e[3][0])):
        return ("if", "if_icmplt" if e[1] == "if_icmpgt" else "if_icmple", e[3], e[2])
    if e[0] == "if" and len(e) == 4 and e[1] in ("if_icmpeq", "if_icmpne") and ("const", "0") in (e[2], e[3]):
        other = e[3] if e[2] == ("const", "0") else e[2]
        return ("if", "ifeq" if e[1] == "if_icmpeq" else "ifne", other)
    if e[0] == "op" and e[1] in ("add", "sub", "mul") and all(x[0] == "const" and re.match(r"^-?\d+$", x[1]) for x in e[2:4]):
        x, y = int(e[2][1]), int(e[3][1])
        v = x + y if e[1] == "add" else x - y if e[1] == "sub" else x * y
        if -2 ** 31 <= v < 2 ** 31:
            return ("const", str(v))
    if e[0] == "op" and e[1] == "sub" and e[3][0] == "const" and re.match(r"^-?\d+$", e[3][1]):
        return ("op", "add", e[2], ("const", str(-int(e[3][1]))))
    if e[0] == "new" and e[1] == SB and len(e[2]) == 1:
        x = e[2][0]
        if x[0] == "const" and x[1].startswith("String:") or x[0] == "cat_arg":
            return ("cat", ("new", SB, []), x[1] if x[0] == "cat_arg" else x, x[2] if x[0] == "cat_arg" else "L")
    if e[0] == "call":
        m = APPEND.match(e[1])
        if m and m.group(1) in KIND:
            x, k = e[3][0], KIND[m.group(1)]
            if x[0] == "cat_arg" and k == "L":
                x, k = x[1], x[2]
            return ("cat", e[2], x, k)
        m = VALUEOF.match(e[1])
        if m and m.group(1) in KIND:
            return ("cat_arg", e[3][0], KIND[m.group(1)])
    return e


def unarg(e):
    if isinstance(e, list):
        return [unarg(x) for x in e]
    if not isinstance(e, tuple):
        return e
    if e[0] == "cat_arg":
        return ("call", "invokestatic java/lang/String.valueOf", ("static",), [unarg(e[1]), e[2]])
    return tuple(unarg(c) for c in e)


JDK_FINAL = {"java/lang/String", "java/lang/Integer", "java/lang/Long", "java/lang/Short", "java/lang/Byte",
             "java/lang/Character", "java/lang/Boolean", "java/lang/Float", "java/lang/Double", "java/lang/Math"}


def jdk_safe(own, name, args):
    """A JDK method that cannot run application code or write anything the caller can see."""
    if own in JDK_FINAL:
        return name != "<init>" and all(a != "Ljava/lang/Object;" for a in args) or (own, name) == ("java/lang/String", "equals")
    return (own, name) in {("java/lang/System", "currentTimeMillis"), ("java/lang/Runtime", "getRuntime"),
                           ("java/lang/Runtime", "freeMemory"), ("java/lang/Runtime", "totalMemory")}


def jdk_call(n):
    if n[0] != "call":
        return False
    m = re.match(r"^invokestatic (\S+)\.(\w+)\((.*)\)", n[1])
    if m:
        return jdk_safe(m.group(1), m.group(2), [a for a in re.findall(r"\[*(?:L[^;]+;|[BCDFIJSZ])", m.group(3))])
    return n[1].startswith("virtual jdk:")


def jdk_value(e):
    """Only reads, arithmetic and JDK-safe calls: evaluating it later past reads cannot change any result."""
    for n in postorder(e):
        if n[0] in ("var", "const", "op", "conv", "cmp", "neg", "get", "gets", "aload", "len", "S", "classlit", "static"):
            continue
        if jdk_call(n) or n[0] == "new" and n[1] in JDK_FINAL:
            continue
        if n[0] == "cat" and (n[3] != "L" or n[2][0] == "const"):
            continue
        return False
    return True


def passive(n, instance):
    """Evaluating n cannot throw, write anything a call could read, or run application code."""
    if n[0] in ("var", "const", "conv", "cmp", "neg", "gets", "classlit", "static"):
        return True
    if n[0] == "op":
        return not (n[1] in ("div", "rem") and not (n[3][0] == "const" and n[3][1] not in ("0", "long:0")))
    if n[0] == "get":
        return instance and n[2] == ("var", "p0")
    if n[0] == "new":
        return n[1] == SB and not n[2]
    if n[0] == "cat":
        return n[3] != "L" or n[2][0] == "const"
    return False


def safe(e):
    """Reads only locals and constants and cannot throw."""
    if not kinds_ok(e, {"var", "const", "op", "conv", "cmp", "neg"}):
        return False
    for n in postorder(e):
        if n[0] == "var" and not re.match(r"^(?:p|w[dpu]|t|s)\d", n[1]):
            return False
        if n[0] == "op" and n[1] in ("div", "rem") and not (n[3][0] == "const" and re.match(r"^-?\d+$", n[3][1]) and int(n[3][1]) != 0):
            if not (n[3][0] == "const" and not re.match(r"^-?\d+$", n[3][1])):
                return False
    return True


def fold(blocks_stmts, keep, guarded=(), instance=False):
    """Fold single-use temporaries into their use; drop dead pure stores."""
    def writes(st, v):
        return st[0] == "set" and st[1] == v

    changed = True
    while changed:
        changed = False
        defs, uses = {}, {}
        for bi, stmts in enumerate(blocks_stmts):
            for si, st in enumerate(stmts):
                if st[0] == "set":
                    defs.setdefault(st[1], []).append((bi, si))
                for node in postorder(st):
                    if node[0] == "var":
                        uses.setdefault(node[1], []).append((bi, si))
        for bi, stmts in enumerate(blocks_stmts):
            fresh = {}
            for si, st in enumerate(stmts):
                if st[0] == "set" and st[2][0] == "newarray":
                    fresh[st[1]] = set()
                    continue
                if st[0] == "astore" and st[1][0] == "var" and st[1][1] in fresh and st[2][0] == "const" \
                        and st[3] in (("const", "0"), ("const", "null")) and st[2][1] not in fresh[st[1][1]]:
                    del stmts[si]
                    changed = True
                    break
                if st[0] == "astore" and st[1][0] == "var" and st[1][1] in fresh and st[2][0] == "const" and not mentions(st[3], st[1][1]):
                    fresh[st[1][1]].add(st[2][1])
                    continue
                for v in [v for v in fresh if mentions(st, v)]:
                    del fresh[v]
            if changed:
                break
        if changed:
            continue
        for bi, stmts in enumerate(blocks_stmts):
            known = {}
            for si, st in enumerate(stmts):
                if st[0] == "set" and st[2][0] == "var" and st[2][1] in known and st[2][1] != st[1]:
                    stmts[si] = ("set", st[1], known[st[2][1]])
                    changed = True
                    break
                written = st[1] if st[0] == "set" else None
                if written:
                    known = {k: e for k, e in known.items() if k != written and not mentions(e, written)}
                elif st[0] not in ("astore", "put", "puts", "expr", "monitorenter", "monitorexit"):
                    known = {}
                if st[0] == "set" and st[2][0] == "var" and st[2][1].startswith("p") and not mentions(st[2], st[1]):
                    known[st[1]] = st[2]
            if changed:
                break
        if changed:
            continue
        for bi, stmts in enumerate(blocks_stmts):
            if bi in guarded:
                continue
            for si, st in enumerate(stmts):
                if st[0] != "set" or st[2][0] != "var" or st[1].startswith("p") or st[2][1].startswith("p"):
                    continue
                x, y = st[1], st[2][1]
                ys = defs.get(y, [])
                if x == y or len(ys) != 1 or ys[0][0] != bi or ys[0][1] >= si:
                    continue
                d = ys[0][1]
                if any(u[0] != bi or not d < u[1] <= si for u in uses.get(y, [])):
                    continue
                if any(mentions(stmts[j], x) or stmts[j][0] == "set" and stmts[j][1] == x for j in range(d, si)):
                    continue
                for j in range(d, si):
                    stmts[j] = subst(stmts[j], y, ("var", x))
                    if stmts[j][0] == "set" and stmts[j][1] == y:
                        stmts[j] = ("set", x) + stmts[j][2:]
                del stmts[si]
                changed = True
                break
            if changed:
                break
        if changed:
            continue
        for v, ds in defs.items():
            if v in keep or v.startswith("p"):
                continue
            us = uses.get(v, [])
            if not us:
                for bi, si in reversed(ds):
                    st = blocks_stmts[bi][si]
                    if pure(st[2]):
                        del blocks_stmts[bi][si]
                    else:
                        blocks_stmts[bi][si] = ("expr", st[2])
                changed = True
                break
            if all(blocks_stmts[bi][si][2][0] == "var" for bi, si in ds) and len({blocks_stmts[bi][si][2] for bi, si in ds}) == 1:
                src = blocks_stmts[ds[0][0]][ds[0][1]][2]
                if src[1] != v and not defs.get(src[1]) and not src[1].startswith(("s", "exc")):
                    for bi, si in sorted(ds, reverse=True):
                        del blocks_stmts[bi][si]
                    blocks_stmts[:] = [[subst(st, v, src) for st in ss] for ss in blocks_stmts]
                    changed = True
                    break
            if len(ds) == 1:
                bi, si = ds[0]
                value = blocks_stmts[bi][si][2]
                if not v.startswith("p") and (value[0] == "const" or value[0] == "var" and len(defs.get(value[1], [])) == 1
                                              or instance and value[0] == "get" and "cap@" in value[1] and value[2] == ("var", "p0")) and value != ("var", v) \
                        and not (value[0] == "var" and value[1].startswith("s")):
                    del blocks_stmts[bi][si]
                    blocks_stmts[:] = [[subst(st, v, value) for st in ss] for ss in blocks_stmts]
                    changed = True
                    break
                if kinds_ok(value, READS) and all(ub == bi and ui == si + 1 for ub, ui in us) and len(us) > 1:
                    use = blocks_stmts[bi][si + 1]
                    seen, ok = 0, True
                    for node in postorder(use):
                        if node == ("var", v):
                            seen += 1
                            if seen == len(us):
                                break
                        elif not kinds_ok(node, READS) and node[0] not in ("astore", "put", "puts"):
                            ok = False
                            break
                    if ok:
                        blocks_stmts[bi][si + 1] = subst(use, v, value)
                        del blocks_stmts[bi][si]
                        changed = True
                        break
                if value[0] == "var" and value[1] != v and all(ub == bi and ui > si for ub, ui in us):
                    y, last = value[1], max(ui for _, ui in us)
                    if not any(writes(blocks_stmts[bi][j], y) for j in range(si + 1, last)):
                        for j in sorted({ui for _, ui in us}):
                            blocks_stmts[bi][j] = subst(blocks_stmts[bi][j], v, value)
                        del blocks_stmts[bi][si]
                        changed = True
                        break
                if len(us) == 2 and si + 2 < len(blocks_stmts[bi]) and sorted(us) == [(bi, si + 1), (bi, si + 2)]:
                    nxt = blocks_stmts[bi][si + 1]
                    if nxt[0] == "astore" and nxt[3] == ("var", v) and pure(nxt[1]) and pure(nxt[2]):
                        load = ("aload", nxt[1], nxt[2])
                    elif nxt[0] == "put" and nxt[3] == ("var", v) and pure(nxt[2]):
                        load = ("get", nxt[1], nxt[2])
                    elif nxt[0] == "puts" and nxt[2] == ("var", v):
                        load = ("gets", nxt[1])
                    else:
                        load = None
                    if load is not None:
                        blocks_stmts[bi][si + 1] = nxt[:-1] + (value,)
                        blocks_stmts[bi][si + 2] = subst(blocks_stmts[bi][si + 2], v, load)
                        del blocks_stmts[bi][si]
                        changed = True
                        break
            if us and re.match(r"^s\d+_\d+$", v) and len({u[0] for u in us}) == 1 and min(u[1] for u in us) == 0:
                ub, ui = us[0][0], 0
                cp = blocks_stmts[ub][ui]
                last = max(u[1] for u in us)
                if cp[0] == "set" and cp[2] == ("var", v) and not any(
                        writes(blocks_stmts[ub][j], cp[1]) for j in range(1, last)) and all(
                        all(blocks_stmts[bi][j][0] == "set" and re.match(r"^s\d+_\d+$", blocks_stmts[bi][j][1])
                            for j in range(si, len(blocks_stmts[bi]))) for bi, si in ds):
                    for bi, si in ds:
                        blocks_stmts[bi][si] = ("set", cp[1], blocks_stmts[bi][si][2])
                    for j in range(1, last + 1):
                        blocks_stmts[ub][j] = subst(blocks_stmts[ub][j], v, ("var", cp[1]))
                    del blocks_stmts[ub][ui]
                    changed = True
                    break
            if len(ds) != 1 or len(us) != 1:
                continue
            (bi, si), (ub, ui) = ds[0], us[0]
            value = blocks_stmts[bi][si][2]
            if ub == bi and ui > si and safe(value) and not any(
                    blocks_stmts[bi][j][0] == "set" and mentions(value, blocks_stmts[bi][j][1]) for j in range(si + 1, ui + 1)):
                blocks_stmts[ub][ui] = subst(blocks_stmts[ub][ui], v, value)
                del blocks_stmts[bi][si]
                changed = True
                break
            if ub != bi or ui <= si or not all(
                    blocks_stmts[bi][j][0] == "set" and blocks_stmts[bi][j][2][0] == "newarray"
                    and kinds_ok(blocks_stmts[bi][j][2], PURE | {"newarray"}) for j in range(si + 1, ui)):
                continue
            use = blocks_stmts[ub][ui]
            allowed = READS if kinds_ok(value, READS) else PURE
            ok = True
            for node in postorder(use):
                if node == ("var", v):
                    break
                if node[0] not in allowed and node != ("static",):
                    ok = False
                    break
            if not ok and jdk_value(value):
                ok = True
                for node in postorder(use):
                    if node == ("var", v):
                        break
                    if not passive(node, instance):
                        ok = False
                        break
            if not ok:
                continue
            value = blocks_stmts[bi][si][2]
            blocks_stmts[ub][ui] = subst(use, v, value)
            del blocks_stmts[bi][si]
            changed = True
            break
    return blocks_stmts


INV = {"ifne": "ifeq", "if_icmpne": "if_icmpeq", "if_acmpne": "if_acmpeq", "ifnonnull": "ifnull",
       "ifge": "iflt", "ifle": "ifgt", "if_icmpge": "if_icmplt", "if_icmple": "if_icmpgt"}


def sink_consts(blocks, stmts):
    for k, b in enumerate(blocks):
        if b.handlers:
            continue
        ss = stmts[k]
        i = len(ss) - 1
        while i >= 0:
            st = ss[i]
            if st[0] == "set" and (st[2][0] == "const" or st[2][0] == "newarray" and kinds_ok(st[2], PURE | {"newarray"})):
                j = i
                while j + 1 < len(ss) and ss[j + 1][0] not in ("if", "switch", "return", "throw") and not mentions(ss[j + 1], st[1]) \
                        and not (ss[j + 1][0] == "set" and ss[j + 1][1] == st[1]):
                    ss[j], ss[j + 1] = ss[j + 1], ss[j]
                    j += 1
            i -= 1


def boolean_returns(blocks, stmts):
    def eff(k):
        seen = set()
        while k is not None and k < len(blocks) and not stmts[k] and len(blocks[k].succ) == 1 and k not in seen:
            seen.add(k)
            k = blocks[k].succ[0]
        return k

    for k, b in enumerate(blocks):
        if stmts[k] and stmts[k][-1][0] == "switch":
            st = stmts[k][-1]
            keys = st[1].split(",")
            if len(keys) == len(b.succ) and "default" in keys:
                d = eff(b.succ[keys.index("default")])
                pairs = [(x, t) for x, t in zip(keys, b.succ) if x == "default" or eff(t) != d]
                stmts[k][-1] = ("switch", ",".join(x for x, _ in pairs)) + st[2:]
                b.succ = [t for _, t in pairs]
    for k, b in enumerate(blocks):
        t = b.succ[0] if len(b.succ) == 1 else None
        if t is not None and t != k and len(stmts[t]) == 1 and stmts[t][0][0] == "return" and not blocks[t].succ \
                and blocks[t].handlers == b.handlers:
            stmts[k] = stmts[k] + stmts[t]
            b.succ = []
    for k, b in enumerate(blocks):
        if len(b.succ) == 2 and stmts[k] and stmts[k][-1][0] == "if" and stmts[k][-1][1] in INV:
            st = stmts[k][-1]
            stmts[k][-1] = ("if", INV[st[1]]) + st[2:]
            b.succ = b.succ[::-1]
    for k, b in enumerate(blocks):
        if len(b.succ) == 2 and stmts[k] and stmts[k][-1][:2] == ("if", "ifeq") and len(stmts[k][-1]) == 3:
            z, o = b.succ
            if z is not None and o is not None and stmts[z] == [("return", ("const", "0"))] and stmts[o] == [("return", ("const", "1"))]:
                stmts[k][-1] = ("return", stmts[k][-1][2])
                b.succ = []
    order, seen, todo = [], set(), [0]
    while todo:
        k = todo.pop()
        if k is None or k in seen or k >= len(blocks):
            continue
        seen.add(k)
        order.append(k)
        todo.extend(reversed(list(blocks[k].succ) + [h for _, h in blocks[k].handlers]))
    num = {k: i for i, k in enumerate(order)}
    return [(Block(blocks[k].code, [num.get(x) for x in blocks[k].succ], [(t, num.get(h)) for t, h in blocks[k].handlers]), stmts[k]) for k in order]


def render(e):
    if isinstance(e, tuple):
        return "(" + " ".join(render(x) for x in e) + ")"
    if isinstance(e, list):
        return "[" + ", ".join(render(x) for x in e) + "]"
    return str(e)


def sem_blocks(body, header, owner):
    st = lsd.cfg_canon(body, header, structured=True)
    if not isinstance(st, list) or not st or not isinstance(st[0], tuple):
        return None
    blocks = [Block(c, s, h) for c, s, h in st]
    wtypes = {}
    simulate(blocks, header, owner, wtypes)
    stmts = simulate(blocks, header, owner, wtypes)
    stmts = [[unarg(norm(st)) for st in ss] for ss in stmts]
    caps = {st[1]: st[3] for ss in stmts for st in ss
            if st[0] == "put" and "cap@" in st[1] and st[2] == ("var", "p0") and st[3][0] == "var" and st[3][1].startswith("p")}
    for fld, val in caps.items():
        stmts = [[subst_node(st, ("get", fld, ("var", "p0")), val) for st in ss] for ss in stmts]
    stmts = fold(stmts, set(), {k for k, b in enumerate(blocks) if b.handlers},
                 " static " not in " " + header and header.split("(")[0].split()[-1] != owner.replace("/", "."))
    stmts = [[norm(st) for st in ss] for ss in stmts]
    sink_consts(blocks, stmts)
    return boolean_returns(blocks, stmts)


def fresh_array(e):
    return e[0] == "newarray" and all(d[0] == "const" and re.match(r"^\d+$", d[1]) for d in (e[2] if isinstance(e[2], list) else [e[2]]))


def local_set(st):
    if st[0] == "set" and st[1][:1] != "p" and fresh_array(st[2]):
        return True
    return st[0] == "set" and st[1][:1] != "p" and kinds_ok(st[2], PURE - {"newobj"}) and not any(
        n[0] == "op" and n[1] in ("div", "rem") for n in postorder(st[2]))


def commute(s, t):
    if mentions(t, s[1]):
        return False
    return not (t[0] == "set" and (t[1] == s[1] or mentions(s[2], t[1])))


def bisimilar(x, y):
    """Both graphs walked together from the entry: equal statements under one consistent renaming of variables."""
    if x is None or y is None:
        return x == y
    fwd, back = {}, {}

    def var(a, b):
        if a.startswith("p") or b.startswith("p"):
            return a == b
        if fwd.setdefault(a, b) != b or back.setdefault(b, a) != a:
            return False
        return True

    def same(a, b):
        if isinstance(a, tuple) and isinstance(b, tuple):
            if len(a) != len(b) or a[:1] != b[:1]:
                return False
            if a[0] == "var":
                return var(a[1], b[1])
            if a[0] == "set":
                return var(a[1], b[1]) and same(a[2], b[2])
            if a[0] == "newobj":
                return a[1] == b[1]
            return all(same(p, q) for p, q in zip(a[1:], b[1:]))
        if isinstance(a, list) and isinstance(b, list):
            return len(a) == len(b) and all(same(p, q) for p, q in zip(a, b))
        return a == b

    def match(sx, sy, guarded):
        nonlocal fwd, back
        sy = list(sy)
        for k, p in enumerate(sx):
            for m in range(k, len(sy)):
                if m > k and not (local_set(sy[m]) and all(commute(sy[m], q) and (not guarded or local_set(q)) for q in sy[k:m])):
                    continue
                saved = dict(fwd), dict(back)
                if same(p, sy[m]):
                    sy.insert(k, sy.pop(m))
                    break
                fwd, back = saved
            else:
                return False
        return True

    def skip(z, k):
        seen_ = set()
        while k is not None and k < len(z) and not z[k][1] and len(z[k][0].succ) == 1 and k not in seen_:
            seen_.add(k)
            k = z[k][0].succ[0]
        return k

    seen, todo = set(), [(0, 0)]
    while todo:
        i, j = todo.pop()
        i, j = skip(x, i), skip(y, j)
        if (i, j) in seen:
            continue
        seen.add((i, j))
        if i is None or j is None or i >= len(x) or j >= len(y):
            if (i is None) != (j is None):
                return False
            continue
        (bx, sx), (by, sy) = x[i], y[j]
        if len(sx) != len(sy) or len(bx.succ) != len(by.succ) or len(bx.handlers) != len(by.handlers):
            return False
        if not match(sx, sy, bool(bx.handlers)):
            return False
        todo.extend(zip(bx.succ, by.succ))
        for (tx, hx), (ty, hy) in zip(bx.handlers, by.handlers):
            if tx != ty:
                return False
            todo.append((hx, hy))
    return True


def sem_equal(body_a, body_b, header, owner):
    return bisimilar(sem_blocks(body_a, header, owner), sem_blocks(body_b, header, owner))


def sem_canon(body, header, owner):
    st = lsd.cfg_canon(body, header, structured=True)
    if not isinstance(st, list) or not st or not isinstance(st[0], tuple):
        return body
    blocks = [Block(c, s, h) for c, s, h in st]
    wtypes = {}
    simulate(blocks, header, owner, wtypes)
    stmts = simulate(blocks, header, owner, wtypes)
    stmts = [[unarg(norm(st)) for st in ss] for ss in stmts]
    caps = {st[1]: st[3] for ss in stmts for st in ss
            if st[0] == "put" and "cap@" in st[1] and st[2] == ("var", "p0") and st[3][0] == "var" and st[3][1].startswith("p")}
    for fld, val in caps.items():
        stmts = [[subst_node(st, ("get", fld, ("var", "p0")), val) for st in ss] for ss in stmts]
    stmts = fold(stmts, set(), {k for k, b in enumerate(blocks) if b.handlers},
                 " static " not in " " + header and header.split("(")[0].split()[-1] != owner.replace("/", "."))
    stmts = [[norm(st) for st in ss] for ss in stmts]
    sink_consts(blocks, stmts)
    pairs = boolean_returns(blocks, stmts)
    out = []
    for k, (b, ss) in enumerate(pairs):
        out.append("B%d: %s -> %s %s" % (k, "; ".join(render(s) for s in ss), b.succ, b.handlers))
    text = "\n".join(out)
    names = {}
    for w in re.findall(r"\b(?:w[dpu]\d+|t\d+|s\d+_\d+)\b", text):
        names.setdefault(w, "v%d" % len(names))
    text = re.sub(r"\b(?:w[dpu]\d+|t\d+|s\d+_\d+)\b", lambda m: names[m.group(0)], text)
    text = re.sub(r"\(newobj (\S+) \d+ \d+ \d+\)", r"(newobj \1)", text)
    text = text.replace("lookupswitch", "switch").replace("tableswitch", "switch")
    return text.split("\n")
