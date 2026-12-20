#!/usr/bin/env python3
"""j2c: whole-program translator from Java bytecode to C, run by the runtime in src/j2c/rt."""
import argparse
import glob
import functools
import bisect
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from j2c_class import (ACC_ABSTRACT, ACC_FINAL, ACC_INTERFACE, ACC_NATIVE, ACC_PRIVATE, ACC_PROTECTED,
                       ACC_PUBLIC, ACC_STATIC, ACC_SYNCHRONIZED, ClassFile, ClassPath, kind, parse_desc)

CTYPE = {"I": "jint", "J": "jlong", "F": "jfloat", "D": "jdouble", "A": "jobj", "R": "jint", "V": "void"}
FTYPE = {"Z": "jboolean", "B": "jbyte", "C": "jchar", "S": "jshort", "I": "jint", "J": "jlong", "F": "jfloat",
         "D": "jdouble", "L": "jobj", "[": "jobj"}
SUFFIX = {"I": "i", "J": "j", "F": "f", "D": "d", "A": "a", "R": "r"}
OPK = {"i": "I", "l": "J", "f": "F", "d": "D", "a": "A"}
CAT2 = ("J", "D")

ROOT_CLASSES = ["java/lang/Object", "java/lang/String", "java/lang/Class", "java/lang/Cloneable",
                "java/io/Serializable", "java/lang/System", "java/lang/Throwable", "java/lang/Error",
                "java/lang/Thread", "java/lang/ThreadGroup", "java/lang/StackTraceElement",
                "java/lang/Boolean", "java/lang/Byte", "java/lang/Character", "java/lang/Short", "java/lang/Integer",
                "java/lang/Long", "java/lang/Float", "java/lang/Double"]
REFLECT_CLASSES = ["java/lang/reflect/Method", "java/lang/reflect/Field", "java/lang/reflect/Constructor"]
SERIAL_HOOKS = [("readObject", "(Ljava/io/ObjectInputStream;)V"), ("writeObject", "(Ljava/io/ObjectOutputStream;)V"),
                ("readResolve", "()Ljava/lang/Object;"), ("writeReplace", "()Ljava/lang/Object;")]
ROOT_CTORS = [
    ("java/lang/NullPointerException", "()V"),
    ("java/lang/ArrayIndexOutOfBoundsException", "(Ljava/lang/String;)V"),
    ("java/lang/ArithmeticException", "(Ljava/lang/String;)V"),
    ("java/lang/ClassCastException", "()V"),
    ("java/lang/NegativeArraySizeException", "()V"),
    ("java/lang/ArrayStoreException", "()V"),
    ("java/lang/CloneNotSupportedException", "()V"),
    ("java/lang/OutOfMemoryError", "()V"),
    ("java/lang/AbstractMethodError", "(Ljava/lang/String;)V"),
    ("java/lang/UnsatisfiedLinkError", "(Ljava/lang/String;)V"),
    ("java/lang/ExceptionInInitializerError", "(Ljava/lang/Throwable;)V"),
    ("java/lang/NoClassDefFoundError", "(Ljava/lang/String;)V"),
    ("java/lang/ClassNotFoundException", "(Ljava/lang/String;)V"),
    ("java/lang/IllegalMonitorStateException", "()V"),
    ("java/lang/InterruptedException", "()V"),
    ("java/lang/InstantiationException", "(Ljava/lang/String;)V"),
    ("java/lang/NoSuchMethodError", "(Ljava/lang/String;)V"),
    ("java/lang/NoSuchFieldError", "(Ljava/lang/String;)V"),
    ("java/lang/IllegalArgumentException", "()V"),
    ("java/lang/IllegalThreadStateException", "()V"),
    ("java/io/IOException", "(Ljava/lang/String;)V"),
    ("java/lang/NumberFormatException", "(Ljava/lang/String;)V"),
    ("java/lang/NoSuchFieldException", "(Ljava/lang/String;)V"),
    ("java/util/zip/DataFormatException", "(Ljava/lang/String;)V"),
]
CHUNK = 2000000
FIELD_OPS = ("getstatic", "putstatic", "getfield", "putfield")
CLASS_OPS = ("new", "anewarray", "multianewarray", "checkcast", "instanceof")
ROOT_METHODS = [("java/lang/Throwable", "toString", "()Ljava/lang/String;")]
ROOT_CALLS = [
    ("java/lang/Thread", "run", "()V", "j2c_call_thread_run", True),
    ("java/lang/Thread", "uncaughtException", "(Ljava/lang/Throwable;)V", "j2c_call_thread_uncaught", False),
    ("java/lang/J9VMInternals", "threadCleanup", "(Ljava/lang/Thread;)V", "j2c_call_thread_cleanup", False),
    ("java/lang/Thread", "<init>", "(Ljava/lang/String;Ljava/lang/Object;IZ)V", "j2c_call_thread_init", False),
    ("java/lang/ThreadGroup", "<init>", "()V", "j2c_call_threadgroup_init", False),
    ("java/lang/ref/Reference", "enqueueImpl", "()Z", "j2c_call_ref_enqueue", False),
    ("java/lang/Object", "finalize", "()V", "j2c_call_finalize", True),
]


@functools.lru_cache(maxsize=None)
def mangle(s):
    out = []
    for ch in s:
        if ch.isalnum() and ch.isascii():
            out.append(ch)
        elif ch == "/":
            out.append("_")
        elif ch == "_":
            out.append("_1")
        elif ch == ";":
            out.append("_2")
        elif ch == "[":
            out.append("_3")
        elif ch == "(":
            pass
        elif ch == ")":
            out.append("_4")
        else:
            out.append("_0%04x" % ord(ch))
    return "".join(out)


def cid(name):
    return mangle(name)


def mname(m):
    return "M_%s__%s__%s" % (cid(m.owner.name), mangle(m.name), mangle(m.desc))


def sync_native(m):
    return m.flags & ACC_NATIVE and m.flags & ACC_SYNCHRONIZED


def package(name):
    return name.rsplit("/", 1)[0] if "/" in name else ""


def sig_c(m, with_this=None):
    args, ret = parse_desc(m.desc)
    ps = ["J2cThread *t"]
    if with_this if with_this is not None else not m.static:
        ps.append("jobj")
    ps += [CTYPE[kind(a)] for a in args]
    return CTYPE[kind(ret)], ps



OPS = {}
for _i, _n in enumerate(
        "nop aconst_null iconst_m1 iconst_0 iconst_1 iconst_2 iconst_3 iconst_4 iconst_5 lconst_0 lconst_1 fconst_0 "
        "fconst_1 fconst_2 dconst_0 dconst_1 bipush sipush ldc ldc_w ldc2_w iload lload fload dload aload iload_0 "
        "iload_1 iload_2 iload_3 lload_0 lload_1 lload_2 lload_3 fload_0 fload_1 fload_2 fload_3 dload_0 dload_1 "
        "dload_2 dload_3 aload_0 aload_1 aload_2 aload_3 iaload laload faload daload aaload baload caload saload "
        "istore lstore fstore dstore astore istore_0 istore_1 istore_2 istore_3 lstore_0 lstore_1 lstore_2 lstore_3 "
        "fstore_0 fstore_1 fstore_2 fstore_3 dstore_0 dstore_1 dstore_2 dstore_3 astore_0 astore_1 astore_2 "
        "astore_3 iastore lastore fastore dastore aastore bastore castore sastore pop pop2 dup dup_x1 dup_x2 dup2 "
        "dup2_x1 dup2_x2 swap iadd ladd fadd dadd isub lsub fsub dsub imul lmul fmul dmul idiv ldiv fdiv ddiv irem "
        "lrem frem drem ineg lneg fneg dneg ishl lshl ishr lshr iushr lushr iand land ior lor ixor lxor iinc i2l i2f "
        "i2d l2i l2f l2d f2i f2l f2d d2i d2l d2f i2b i2c i2s lcmp fcmpl fcmpg dcmpl dcmpg ifeq ifne iflt ifge ifgt "
        "ifle if_icmpeq if_icmpne if_icmplt if_icmpge if_icmpgt if_icmple if_acmpeq if_acmpne goto jsr ret "
        "tableswitch lookupswitch ireturn lreturn freturn dreturn areturn return getstatic putstatic getfield "
        "putfield invokevirtual invokespecial invokestatic invokeinterface invokedynamic new newarray anewarray "
        "arraylength athrow checkcast instanceof monitorenter monitorexit wide multianewarray ifnull ifnonnull "
        "goto_w jsr_w".split()):
    OPS[_i] = _n


class Ins:
    __slots__ = ("pc", "op", "a", "b", "targets", "next")

    def __init__(self, pc, op):
        self.pc, self.op, self.a, self.b, self.targets = pc, op, None, None, []


def decode(code):
    out, pc = [], 0
    while pc < len(code):
        op = OPS[code[pc]]
        ins = Ins(pc, op)
        p = pc + 1
        s2 = lambda q: struct.unpack_from(">h", code, q)[0]
        u2 = lambda q: struct.unpack_from(">H", code, q)[0]
        s4 = lambda q: struct.unpack_from(">i", code, q)[0]
        if op in ("bipush",):
            ins.a = struct.unpack_from(">b", code, p)[0]; p += 1
        elif op == "sipush":
            ins.a = s2(p); p += 2
        elif op == "ldc":
            ins.a = code[p]; p += 1
        elif op in ("ldc_w", "ldc2_w", "getstatic", "putstatic", "getfield", "putfield", "invokevirtual",
                    "invokespecial", "invokestatic", "new", "anewarray", "checkcast", "instanceof"):
            ins.a = u2(p); p += 2
        elif op in ("iload", "lload", "fload", "dload", "aload", "istore", "lstore", "fstore", "dstore", "astore",
                    "ret"):
            ins.a = code[p]; p += 1
        elif op == "iinc":
            ins.a, ins.b = code[p], struct.unpack_from(">b", code, p + 1)[0]; p += 2
        elif op.startswith("if") or op in ("goto", "jsr"):
            ins.targets = [pc + s2(p)]; p += 2
        elif op in ("goto_w", "jsr_w"):
            ins.targets = [pc + s4(p)]; p += 4
        elif op == "tableswitch":
            p = (p + 3) & ~3
            dflt, lo, hi = s4(p), s4(p + 4), s4(p + 8)
            p += 12
            cases = []
            for k in range(hi - lo + 1):
                cases.append((lo + k, pc + s4(p))); p += 4
            ins.a, ins.b = pc + dflt, cases
            ins.targets = [pc + dflt] + [c[1] for c in cases]
        elif op == "lookupswitch":
            p = (p + 3) & ~3
            dflt, n = s4(p), s4(p + 4)
            p += 8
            cases = []
            for _ in range(n):
                cases.append((s4(p), pc + s4(p + 4))); p += 8
            ins.a, ins.b = pc + dflt, cases
            ins.targets = [pc + dflt] + [c[1] for c in cases]
        elif op == "invokeinterface":
            ins.a = u2(p); p += 4
        elif op == "newarray":
            ins.a = code[p]; p += 1
        elif op == "multianewarray":
            ins.a, ins.b = u2(p), code[p + 2]; p += 3
        elif op == "wide":
            wop = OPS[code[p]]
            ins.op = wop
            ins.a = u2(p + 1)
            if wop == "iinc":
                ins.b = s2(p + 3); p += 5
            else:
                p += 3
        elif op == "invokedynamic":
            raise ValueError("invokedynamic")
        m = re.match(r"([ilfda])(load|store)_(\d)$", ins.op)
        if m:
            ins.op, ins.a = m.group(1) + m.group(2), int(m.group(3))
        ins.next = p
        out.append(ins)
        pc = p
    return out


NOFALL = {"goto", "goto_w", "ireturn", "lreturn", "freturn", "dreturn", "areturn", "return", "athrow", "ret",
          "tableswitch", "lookupswitch", "jsr", "jsr_w"}



class Program:
    def __init__(self, cp):
        self.cp = cp
        self.classes = {}
        self.vt = {}
        self.sub = {}
        self.res = {}

    def load(self, name):
        if name in self.classes:
            return self.classes[name]
        data = self.cp.read(name)
        if data is None:
            raise KeyError("class not found: " + name)
        c = ClassFile(data)
        self.classes[name] = c
        return c

    def supers(self, name):
        out = []
        while name:
            c = self.load(name)
            out.append(c)
            name = c.super
        return out

    def interfaces(self, name):
        seen = []

        def add(n):
            if n in seen:
                return
            seen.append(n)
            for s in self.load(n).interfaces:
                add(s)
        for c in self.supers(name):
            for i in c.interfaces:
                add(i)
        return seen

    def is_iface(self, name):
        return bool(self.load(name).flags & ACC_INTERFACE)

    def subtype(self, a, b):
        key = (a, b)
        if key not in self.sub:
            self.sub[key] = self.subtype1(a, b)
        return self.sub[key]

    def subtype1(self, a, b):
        if b == "java/lang/Object":
            return True
        if a.startswith("["):
            return b in ("java/lang/Cloneable", "java/io/Serializable") or (
                b.startswith("[") and self.subtype_elem(a[1:], b[1:]))
        if b.startswith("["):
            return False
        if self.is_iface(b):
            return a == b or b in self.interfaces(a)
        return any(c.name == b for c in self.supers(a))

    def subtype_elem(self, a, b):
        if a[0] in "L[" and b[0] in "L[":
            return self.subtype(a[1:-1] if a[0] == "L" else a, b[1:-1] if b[0] == "L" else b)
        return a == b

    def resolvable(self, name):
        if name.startswith("["):
            e = name.lstrip("[")
            return not e.startswith("L") or self.resolvable(e[1:-1])
        if name not in self.res:
            self.res[name] = True
            try:
                c = self.load(name)
                self.res[name] = all(self.resolvable(x) for x in ([c.super] if c.super else []) + c.interfaces)
            except KeyError:
                self.res[name] = False
        return self.res[name]

    def broken(self, cf, ins):
        op = ins.op
        if op in FIELD_OPS:
            cname, name, desc = cf.ref(ins.a)
        elif op.startswith("invoke"):
            cname, name, desc = cf.ref(ins.a)
        elif op in CLASS_OPS or (op in ("ldc", "ldc_w") and cf.cp[ins.a][0] == "class"):
            cname, name = cf.cname(ins.a), None
        else:
            return None
        if not self.resolvable(cname):
            return 0, cname
        if name is None:
            return None
        try:
            r = self.find_field(cname, name, desc) if op in FIELD_OPS else self.find_method(cname, name, desc)
        except KeyError:
            return (2 if op in FIELD_OPS else 1), name
        if not self.resolvable(r.owner.name):
            return 0, r.owner.name
        return None

    def find_method(self, cname, name, desc):
        if cname.startswith("["):
            cname = "java/lang/Object"
        for c in self.supers(cname):
            for m in c.methods:
                if m.name == name and m.desc == desc:
                    return m
        for i in self.interfaces(cname):
            for m in self.load(i).methods:
                if m.name == name and m.desc == desc:
                    return m
        raise KeyError("method %s.%s%s" % (cname, name, desc))

    def find_field(self, cname, name, desc):
        def look(n):
            c = self.load(n)
            for f in c.fields:
                if f.name == name and f.desc == desc:
                    return f
            for i in c.interfaces:
                r = look(i)
                if r:
                    return r
            return look(c.super) if c.super else None
        f = look(cname)
        if f is None:
            raise KeyError("field %s.%s" % (cname, name))
        return f

    def vtable(self, name):
        if name in self.vt:
            return self.vt[name]
        c = self.load(name)
        slots = list(self.vtable(c.super)) if c.super else []
        for m in c.methods:
            if m.static or m.flags & ACC_PRIVATE or m.name.startswith("<"):
                continue
            for i, s in enumerate(slots):
                if s.name == m.name and s.desc == m.desc and (
                        s.flags & (ACC_PUBLIC | ACC_PROTECTED) or package(s.owner.name) == package(name)):
                    slots[i] = m
                    break
            else:
                slots.append(m)
        self.vt[name] = slots
        return slots

    def vindex(self, decl):
        for i, s in enumerate(self.vtable(decl.owner.name)):
            if s is decl:
                return i
        raise KeyError("no vtable slot for %r" % decl)

    def impl(self, cname, decl):
        vt = self.vtable(cname)
        if not (decl.owner.flags & ACC_INTERFACE):
            return vt[self.vindex(decl)]
        for s in vt:
            if s.name == decl.name and s.desc == decl.desc and not s.flags & ACC_ABSTRACT:
                return s
        for s in vt:
            if s.name == decl.name and s.desc == decl.desc:
                return s
        return None

    def imethods(self, iname):
        return [m for m in self.load(iname).methods if not m.static and not m.name.startswith("<")]

    def concrete(self, m):
        return m is not None and not m.flags & (ACC_ABSTRACT | ACC_NATIVE) or (
            m is not None and m.flags & ACC_NATIVE)



class Reach:
    def __init__(self, prog):
        self.p = prog
        self.methods = {}
        self.work = []
        self.inst = set()
        self.vcalls = {}
        self.inited = set()
        self.used = set()
        self.reflected = set()
        self.unresolved = set()
        self.linkerrs = set()
        self.names = None
        self.strings = set()

    def use(self, name):
        if name.startswith("["):
            e = name.lstrip("[")
            if e.startswith("L"):
                self.use(e[1:-1])
            return
        if name in self.used:
            return
        self.used.add(name)
        c = self.p.load(name)
        if c.super:
            self.use(c.super)
        for i in c.interfaces:
            self.use(i)

    def method(self, m):
        if m is None or id(m) in self.methods:
            return
        self.methods[id(m)] = m
        self.use(m.owner.name)
        self.work.append(m)

    def init(self, name):
        if name.startswith("[") or name in self.inited:
            return
        self.inited.add(name)
        self.use(name)
        c = self.p.load(name)
        if c.super and not c.flags & ACC_INTERFACE:
            self.init(c.super)
        for m in c.methods:
            if m.name == "<clinit>":
                self.method(m)

    def instantiate(self, name):
        if name.startswith("[") or name in self.inst:
            return
        self.inst.add(name)
        self.init(name)
        if self.p.subtype(name, "java/io/Serializable"):
            self.serializable(name)
        for decl in list(self.vcalls.values()):
            if self.p.subtype(name, decl.owner.name):
                self.method(self.p.impl(name, decl))

    def serializable(self, name):
        for cn in self.p.supers(name):
            c = cn if isinstance(cn, str) else cn.name
            k = self.p.load(c)
            if not self.p.subtype(c, "java/io/Serializable"):
                for m in k.methods:
                    if m.name == "<init>" and m.desc == "()V":
                        self.method(m)
                break
            for n, d in SERIAL_HOOKS:
                for m in k.methods:
                    if m.name == n and m.desc == d:
                        self.method(m)

    def vcall(self, decl):
        if id(decl) in self.vcalls:
            return
        self.vcalls[id(decl)] = decl
        self.use(decl.owner.name)
        for name in list(self.inst):
            if self.p.subtype(name, decl.owner.name):
                self.method(self.p.impl(name, decl))
        if decl.owner.name == "java/lang/Object":
            self.method(self.p.impl("java/lang/Object", decl))

    def reflect(self, name):
        if name in self.reflected:
            return
        self.reflected.add(name)
        if not self.p.resolvable(name):
            self.unresolved.add(name)
            return
        self.init(name)
        c = self.p.load(name)
        concrete = not c.flags & (ACC_INTERFACE | ACC_ABSTRACT)
        for m in c.methods:
            if m.name == "<clinit>" or m.flags & ACC_ABSTRACT:
                continue
            if m.name == "<init>":
                if concrete:
                    self.instantiate(name)
                    self.method(m)
            elif m.static or m.flags & ACC_PRIVATE:
                self.method(m)
            else:
                self.vcall(m)

    def string(self, s):
        if s in self.strings or not 3 < len(s) < 200 or " " in s:
            return
        self.strings.add(s)
        if self.names is None:
            self.names = self.p.cp.names()
            self.nameset = set(self.names)
        n = s.replace(".", "/")
        data = self.p.cp.resource(s + ".properties") if "/" in s else None
        if data:
            for line in data.decode("latin-1").splitlines():
                if "=" in line and not line.lstrip().startswith("#"):
                    self.string(line.split("=", 1)[1].strip())
        if n in self.nameset:
            self.reflect(n)
        elif n.endswith("/") and n.count("/") > 1:
            i = bisect.bisect_left(self.names, n)
            while i < len(self.names) and self.names[i].startswith(n):
                self.reflect(self.names[i])
                i += 1

    def run(self):
        while self.work:
            m = self.work.pop()
            if m.code is None:
                continue
            cf = m.owner
            for ins in decode(m.code):
                op = ins.op
                if self.p.broken(cf, ins):
                    self.linkerrs.add((cf.name, m.name, self.p.broken(cf, ins)[1]))
                    continue
                if op == "new":
                    self.instantiate(cf.cname(ins.a))
                elif op in ("getstatic", "putstatic"):
                    f = self.p.find_field(*cf.ref(ins.a))
                    self.init(f.owner.name)
                elif op in ("getfield", "putfield"):
                    self.use(self.p.find_field(*cf.ref(ins.a)).owner.name)
                elif op == "invokestatic":
                    t = self.p.find_method(*cf.ref(ins.a))
                    self.init(t.owner.name)
                    self.method(t)
                elif op == "invokespecial":
                    self.method(special_target(self.p, cf, *cf.ref(ins.a)))
                elif op in ("invokevirtual", "invokeinterface"):
                    t = self.p.find_method(*cf.ref(ins.a))
                    if t.flags & ACC_PRIVATE:
                        self.method(t)
                    else:
                        self.vcall(t)
                elif op in ("anewarray", "checkcast", "instanceof", "multianewarray"):
                    self.use(cf.cname(ins.a))
                elif op in ("ldc", "ldc_w") and cf.cp[ins.a][0] == "string":
                    self.instantiate("java/lang/String")
                    self.string(cf.utf(cf.cp[ins.a][1]))
                elif op in ("ldc", "ldc_w") and cf.cp[ins.a][0] == "class":
                    self.use(cf.cname(ins.a))
            for h in m.handlers:
                if h[3] and self.p.resolvable(h[3]):
                    self.use(h[3])


def special_target(p, cf, cname, name, desc):
    m = p.find_method(cname, name, desc)
    if name == "<init>" or m.flags & ACC_PRIVATE or cname == cf.name:
        return m
    if cf.super and p.subtype(cf.name, cname) and not p.is_iface(cname):
        return p.vtable(cf.super)[p.vindex(m)] if not m.static else m
    return m



def fbits(v):
    if v & 0x7f800000 == 0x7f800000:
        if v & 0x7fffff:
            return "__builtin_nanf(\"\")"
        return "(-__builtin_inff())" if v >> 31 else "__builtin_inff()"
    f = struct.unpack(">f", struct.pack(">I", v))[0]
    r = "%.9g" % f
    if v == 0x80000000:
        r = "-0.0"
    if "." not in r and "e" not in r:
        r += ".0"
    return r + "f"


def dbits(v):
    if v & 0x7ff0000000000000 == 0x7ff0000000000000:
        if v & 0xfffffffffffff:
            return "__builtin_nan(\"\")"
        return "(-__builtin_inf())" if v >> 63 else "__builtin_inf()"
    d = struct.unpack(">d", struct.pack(">Q", v))[0]
    r = repr(d)
    if v == 0x8000000000000000:
        r = "-0.0"
    return r


class MethodGen:
    def __init__(self, g, m):
        self.g, self.m, self.p, self.cf = g, m, g.p, m.owner
        self.ins = decode(m.code)
        self.at = {i.pc: i for i in self.ins}
        self.vars = set()
        self.xblocks = {}
        self.npes = set()
        self.oobs = set()
        self.retpoints = []
        self.labels = set()
        self.loops = set()
        self.joins = set()
        self.this_vars = set()
        self.cur = 0
        self.rk = kind(parse_desc(m.desc)[1])

    def flow(self):
        states = {0: []}
        work = [0]
        handlers = self.m.handlers
        while work:
            pc = work.pop()
            ins = self.at[pc]
            st = list(states[pc])
            succ = []
            post = self.effect(ins, st)
            if ins.op in ("jsr", "jsr_w"):
                succ.append((ins.targets[0], st + ["R"]))
                self.joins.add(ins.targets[0])
                succ.append((ins.next, st))
                if ins.next not in self.retpoints:
                    self.retpoints.append(ins.next)
            else:
                for tgt in ins.targets:
                    succ.append((tgt, post))
                    self.joins.add(tgt)
                if ins.op not in NOFALL:
                    succ.append((ins.next, post))
            for (s, e, h, _) in handlers:
                if s <= pc < e:
                    succ.append((h, ["A"]))
                    self.joins.add(h)
            for tgt, s in succ:
                if tgt in states:
                    if states[tgt] != s:
                        raise ValueError("%r: stack mismatch at %d: %s vs %s" % (self.m, tgt, states[tgt], s))
                else:
                    states[tgt] = s
                    work.append(tgt)
        self.states = states

    def effect(self, ins, st):
        self.code = None
        self.st = list(st)
        self.emit_ins(ins, dry=True)
        return self.st

    def pop(self):
        k = self.st.pop()
        return "s%d_%s" % (len(self.st), SUFFIX[k]), k

    def push(self, k):
        n = "s%d_%s" % (len(self.st), SUFFIX[k])
        self.st.append(k)
        self.vars.add((n, k))
        return n

    def local(self, n, k):
        v = "l%d_%s" % (n, SUFFIX[k])
        self.vars.add((v, k))
        return v

    def out(self, s):
        if self.code is not None:
            self.code.append("  " + s)
            m = re.match(r"(s\d+_a) = (\w+);$", s)
            for v in re.findall(r"\b(s\d+_a) = ", s):
                self.this_vars.discard(v)
            if m and (m.group(2) == "l0_a" or m.group(2) in self.this_vars):
                self.this_vars.add(m.group(1))

    def xlabel(self):
        pc = self.cur
        hs = tuple((h, ct) for (s, e, h, ct) in self.m.handlers
                   if s <= pc < e and (ct is None or self.p.resolvable(ct)))
        if not hs:
            return "XP"
        if hs not in self.xblocks:
            self.xblocks[hs] = "X%d" % len(self.xblocks)
        return self.xblocks[hs]

    def chk(self):
        self.out("J2C_CHK(%s);" % self.xlabel())

    def oob(self):
        xl = self.xlabel()
        self.oobs.add(xl)
        return "B" + xl

    def nullchk(self, v):
        if (v == "l0_a" or v in self.this_vars) and not self.m.static and not self.this_stored:
            return
        xl = self.xlabel()
        self.npes.add(xl)
        self.out("if (J2C_UNLIKELY(!%s)) goto N%s;" % (v, xl))

    def goto(self, pc):
        self.labels.add(pc)
        if pc <= self.cur:
            self.loops.add(pc)
        return "goto L%d;" % pc

    def ret_stmt(self, v):
        if self.m.flags & ACC_SYNCHRONIZED:
            if v:
                self.out("{ %s r = %s; j2c_monitor_exit(t, lock); return r; }" % (CTYPE[self.rk], v))
            else:
                self.out("j2c_monitor_exit(t, lock); return;")
        else:
            self.out("return %s;" % v if v else "return;")

    def emit_ins(self, ins, dry=False):
        op = ins.op
        g = self.g
        cf = self.cf
        o = self.out
        self.cur = ins.pc
        if op == "nop":
            return
        err = self.p.broken(cf, ins)
        if err:
            self.emit_broken(ins, err)
            return
        if op == "aconst_null":
            o("%s = 0;" % self.push("A")); return
        if op.startswith("iconst_"):
            o("%s = %s;" % (self.push("I"), op[7:].replace("m1", "-1"))); return
        if op.startswith("lconst_"):
            o("%s = %s;" % (self.push("J"), op[7:])); return
        if op.startswith("fconst_"):
            o("%s = %s.0f;" % (self.push("F"), op[7:])); return
        if op.startswith("dconst_"):
            o("%s = %s.0;" % (self.push("D"), op[7:])); return
        if op in ("bipush", "sipush"):
            o("%s = %d;" % (self.push("I"), ins.a)); return
        if op in ("ldc", "ldc_w", "ldc2_w"):
            e = cf.cp[ins.a]
            t = e[0]
            if t == "int":
                o("%s = %s;" % (self.push("I"), int_lit(e[1])))
            elif t == "float":
                o("%s = %s;" % (self.push("F"), fbits(e[1])))
            elif t == "long":
                o("%s = %s;" % (self.push("J"), long_lit(e[1])))
            elif t == "double":
                o("%s = %s;" % (self.push("D"), dbits(e[1])))
            elif t == "string":
                n = None if dry else g.literal(cf.string_units(ins.a))
                o("%s = J2C_LIT(%s);" % (self.push("A"), n))
            elif t == "class":
                r = self.push("A")
                o("%s = j2c_class_object(t, %s);" % (r, g.classref(cf.cname(ins.a)) if not dry else ""))
                self.chk()
            return
        m = re.match(r"([ilfda])load$", op)
        if m:
            k = OPK[m.group(1)]
            o("%s = %s;" % (self.push(k), self.local(ins.a, k))); return
        m = re.match(r"([ilfda])store$", op)
        if m:
            v, k = self.pop()
            if ins.a == 0 and k == "A":
                self.this_stored = True
            o("%s = %s;" % (self.local(ins.a, k), v)); return
        m = re.match(r"([ilfdabcs])aload$", op)
        if m:
            i, _ = self.pop()
            a, _ = self.pop()
            t = m.group(1)
            k = {"i": "I", "l": "J", "f": "F", "d": "D", "a": "A", "b": "I", "c": "I", "s": "I"}[t]
            et = {"i": "jint", "l": "jlong", "f": "jfloat", "d": "jdouble", "a": "jobj", "b": "jbyte",
                  "c": "jchar", "s": "jshort"}[t]
            self.nullchk(a)
            o("J2C_BOUNDS(%s, %s, %s);" % (a, i, self.oob()))
            o("%s = J2C_AELEM(%s, %s, %s);" % (self.push(k), a, et, i)); return
        m = re.match(r"([ilfdabcs])astore$", op)
        if m:
            v, _ = self.pop()
            i, _ = self.pop()
            a, _ = self.pop()
            t = m.group(1)
            if t == "a":
                o("if (J2C_UNLIKELY(j2c_aastore(t, %s, %s, %s))) goto %s;" % (a, i, v, self.xlabel()))
            else:
                self.nullchk(a)
                o("J2C_BOUNDS(%s, %s, %s);" % (a, i, self.oob()))
                et = {"i": "jint", "l": "jlong", "f": "jfloat", "d": "jdouble", "b": "jbyte", "c": "jchar",
                      "s": "jshort"}[t]
                o("J2C_AELEM(%s, %s, %s) = (%s)%s;" % (a, et, i, et, v))
            return
        if op in ("pop", "pop2", "dup", "dup_x1", "dup_x2", "dup2", "dup2_x1", "dup2_x2", "swap"):
            self.stackop(op); return
        m = re.match(r"([ilfd])(add|sub|mul|div|rem|and|or|xor|shl|shr|ushr)$", op)
        if m:
            t, opn = OPK[m.group(1)], m.group(2)
            b, _ = self.pop()
            a, _ = self.pop()
            if opn in ("div", "rem") and t in "IJ":
                o("J2C_DIVCHK(%s, %s);" % (b, self.xlabel()))
            r = self.push(t)
            if t in "FD":
                cop = {"add": "+", "sub": "-", "mul": "*", "div": "/"}.get(opn)
                if cop:
                    o("%s = %s %s %s;" % (r, a, cop, b))
                else:
                    o("%s = j2c_%srem(%s, %s);" % (r, t.lower(), a, b))
            else:
                o("%s = J2C_%s%s(%s, %s);" % (r, m.group(1).upper(), opn.upper(), a, b))
            return
        m = re.match(r"([ilfd])neg$", op)
        if m:
            t = OPK[m.group(1)]
            a, _ = self.pop()
            r = self.push(t)
            o("%s = %s;" % (r, ("J2C_%sNEG(%s)" % (m.group(1).upper(), a)) if t in "IJ" else "-" + a)); return
        if op == "iinc":
            v = self.local(ins.a, "I")
            o("%s = J2C_IADD(%s, %d);" % (v, v, ins.b)); return
        m = re.match(r"([ilfd])2([ilfdbcs])$", op)
        if m:
            f, t = OPK[m.group(1)], OPK.get(m.group(2), m.group(2).upper())
            a, _ = self.pop()
            if t in "BCS":
                r = self.push("I")
                o("%s = (jint)(%s)%s;" % (r, {"B": "jbyte", "C": "jchar", "S": "jshort"}[t], a))
            else:
                r = self.push(t)
                if f in "FD" and t in "IJ":
                    o("%s = j2c_%s2%s(%s);" % (r, m.group(1), m.group(2), a))
                else:
                    o("%s = (%s)%s;" % (r, CTYPE[t], a))
            return
        if op in ("lcmp", "fcmpl", "fcmpg", "dcmpl", "dcmpg"):
            b, _ = self.pop()
            a, _ = self.pop()
            o("%s = j2c_%s(%s, %s);" % (self.push("I"), op, a, b)); return
        if op in ("ifeq", "ifne", "iflt", "ifge", "ifgt", "ifle"):
            a, _ = self.pop()
            c = {"eq": "==", "ne": "!=", "lt": "<", "ge": ">=", "gt": ">", "le": "<="}[op[2:]]
            o("if (%s %s 0) %s" % (a, c, self.goto(ins.targets[0]))); return
        if op.startswith("if_icmp") or op.startswith("if_acmp"):
            b, _ = self.pop()
            a, _ = self.pop()
            c = {"eq": "==", "ne": "!=", "lt": "<", "ge": ">=", "gt": ">", "le": "<="}[op[7:]]
            o("if (%s %s %s) %s" % (a, c, b, self.goto(ins.targets[0]))); return
        if op in ("ifnull", "ifnonnull"):
            a, _ = self.pop()
            o("if (%s %s 0) %s" % (a, "==" if op == "ifnull" else "!=", self.goto(ins.targets[0]))); return
        if op in ("goto", "goto_w"):
            o(self.goto(ins.targets[0])); return
        if op in ("jsr", "jsr_w"):
            r = self.push("R")
            idx = self.retpoints.index(ins.next) if ins.next in self.retpoints else 0
            o("%s = %d; %s" % (r, idx, self.goto(ins.targets[0])))
            self.st.pop()
            return
        if op == "ret":
            v = self.local(ins.a, "R")
            cases = " ".join("case %d: %s" % (i, self.goto(pc)) for i, pc in enumerate(self.retpoints))
            o("switch (%s) { %s default: j2c_fatal(\"bad ret\"); }" % (v, cases)); return
        if op in ("tableswitch", "lookupswitch"):
            a, _ = self.pop()
            cases = " ".join("case %s: %s" % (int_lit(k), self.goto(pc)) for k, pc in ins.b)
            o("switch (%s) { %s default: %s }" % (a, cases, self.goto(ins.a))); return
        if op.endswith("return"):
            if op == "return":
                self.ret_stmt(None)
            else:
                a, _ = self.pop()
                self.ret_stmt(a)
            return
        if op in ("getstatic", "putstatic"):
            f = self.p.find_field(*cf.ref(ins.a))
            k = kind(f.desc)
            if not dry:
                self.initchk(f.owner.name)
            gv = g.static_name(f)
            if op == "getstatic":
                o("%s = %s;" % (self.push(k), gv))
            else:
                v, _ = self.pop()
                o("%s = (%s)%s;" % (gv, FTYPE[f.desc[0]], v))
            return
        if op in ("getfield", "putfield"):
            f = self.p.find_field(*cf.ref(ins.a))
            k = kind(f.desc)
            fn = None if dry else g.field_name(f)
            if op == "getfield":
                a, _ = self.pop()
                self.nullchk(a)
                o("%s = ((S_%s*)%s)->%s;" % (self.push(k), cid(f.owner.name), a, fn))
            else:
                v, _ = self.pop()
                a, _ = self.pop()
                self.nullchk(a)
                o("((S_%s*)%s)->%s = (%s)%s;" % (cid(f.owner.name), a, fn, FTYPE[f.desc[0]], v))
            return
        if op.startswith("invoke"):
            self.invoke(ins, dry); return
        if op == "new":
            cn = cf.cname(ins.a)
            if not dry:
                self.initchk(cn)
            r = self.push("A")
            o("%s = j2c_new(t, &K_%s);" % (r, cid(cn)))
            self.chk(); return
        if op == "newarray":
            n, _ = self.pop()
            r = self.push("A")
            o("%s = j2c_newarray(t, &j2c_prim_%s, %s);" % (r, "????ZCFDBSIJ"[ins.a], n))
            self.chk(); return
        if op == "anewarray":
            n, _ = self.pop()
            r = self.push("A")
            o("%s = j2c_newarray(t, %s, %s);" % (r, g.classref(cf.cname(ins.a)) if not dry else "", n))
            self.chk(); return
        if op == "multianewarray":
            dims = [self.pop()[0] for _ in range(ins.b)][::-1]
            r = self.push("A")
            o("{ jint d[%d] = {%s}; %s = j2c_multianewarray(t, %s, %d, d); }" % (
                ins.b, ", ".join(dims), r, g.classref(cf.cname(ins.a)) if not dry else "", ins.b))
            self.chk(); return
        if op == "arraylength":
            a, _ = self.pop()
            self.nullchk(a)
            o("%s = J2C_ALEN(%s);" % (self.push("I"), a)); return
        if op == "athrow":
            a, _ = self.pop()
            self.nullchk(a)
            o("t->exc = %s; goto %s;" % (a, self.xlabel())); return
        if op == "checkcast":
            a, _ = self.pop()
            cr = g.classref(cf.cname(ins.a)) if not dry else ""
            o("if (J2C_UNLIKELY(j2c_checkcast(t, %s, %s))) goto %s;" % (a, cr, self.xlabel()))
            r = self.push("A")
            if r != a:
                o("%s = %s;" % (r, a))
            return
        if op == "instanceof":
            a, _ = self.pop()
            cr = g.classref(cf.cname(ins.a)) if not dry else ""
            o("%s = %s && j2c_instanceof(%s, %s);" % (self.push("I"), a, a, cr)); return
        if op in ("monitorenter", "monitorexit"):
            a, _ = self.pop()
            self.nullchk(a)
            o("j2c_%s(t, %s);" % (op[:7] + "_" + op[7:], a))
            self.chk(); return
        raise ValueError("unhandled opcode " + op)

    def emit_broken(self, ins, err):
        op = ins.op
        push = None
        if op in FIELD_OPS:
            desc = self.cf.ref(ins.a)[2]
            pops = {"getstatic": 0, "putstatic": 1, "getfield": 1, "putfield": 2}[op]
            if op.startswith("get"):
                push = kind(desc)
        elif op.startswith("invoke"):
            args, ret = parse_desc(self.cf.ref(ins.a)[2])
            pops = len(args) + (op != "invokestatic")
            push = kind(ret) if ret != "V" else None
        else:
            pops = {"new": 0, "anewarray": 1, "multianewarray": ins.b, "checkcast": 1, "instanceof": 1}.get(op, 0)
            push = "I" if op == "instanceof" else "A"
        for _ in range(pops):
            self.pop()
        self.out("j2c_throw_linkage(t, %d, \"%s\"); goto %s;" % (err[0], err[1], self.xlabel()))
        if push:
            self.out("%s = 0;" % self.push(push))

    def initchk(self, cname):
        if cname == self.cf.name:
            return
        if any(c.name == cname for c in self.p.supers(self.cf.name)):
            return
        if not self.g.needs_init(cname):
            return
        self.out("J2C_INIT(&K_%s, %s);" % (cid(cname), self.xlabel()))

    def stackop(self, op):
        st = self.st
        names = ["s%d_%s" % (i, SUFFIX[k]) for i, k in enumerate(st)]
        top = st[-1]

        def cat(i):
            return 2 if st[i] in CAT2 else 1
        n = len(st)
        if op == "pop":
            st.pop(); return
        if op == "pop2":
            st.pop()
            if top not in CAT2:
                st.pop()
            return
        if op == "swap":
            perm = [n - 1, n - 2]; base = n - 2
        elif op == "dup":
            perm = [n - 1, n - 1]; base = n - 1
        elif op == "dup_x1":
            perm = [n - 1, n - 2, n - 1]; base = n - 2
        elif op == "dup_x2":
            if cat(n - 2) == 2:
                perm = [n - 1, n - 2, n - 1]; base = n - 2
            else:
                perm = [n - 1, n - 3, n - 2, n - 1]; base = n - 3
        elif op == "dup2":
            if cat(n - 1) == 2:
                perm = [n - 1, n - 1]; base = n - 1
            else:
                perm = [n - 2, n - 1, n - 2, n - 1]; base = n - 2
        elif op == "dup2_x1":
            if cat(n - 1) == 2:
                perm = [n - 1, n - 2, n - 1]; base = n - 2
            else:
                perm = [n - 2, n - 1, n - 3, n - 2, n - 1]; base = n - 3
        elif op == "dup2_x2":
            if cat(n - 1) == 2 and cat(n - 2) == 2:
                perm = [n - 1, n - 2, n - 1]; base = n - 2
            elif cat(n - 1) == 2:
                perm = [n - 1, n - 3, n - 2, n - 1]; base = n - 3
            elif cat(n - 3) == 2:
                perm = [n - 2, n - 1, n - 3, n - 2, n - 1]; base = n - 3
            else:
                perm = [n - 2, n - 1, n - 4, n - 3, n - 2, n - 1]; base = n - 4
        kinds = [st[i] for i in perm]
        src = sorted(set(perm))
        tmp = " ".join("%s x%d = %s;" % (CTYPE[st[i]], i, names[i]) for i in src)
        del st[base:]
        assigns = []
        for i, k in zip(perm, kinds):
            assigns.append("%s = x%d;" % (self.push(k), i))
        self.out("{ %s %s }" % (tmp, " ".join(assigns)))

    def invoke(self, ins, dry):
        cf = self.cf
        op = ins.op
        cname, name, desc = cf.ref(ins.a)
        args, ret = parse_desc(desc)
        vals = [self.pop()[0] for _ in args][::-1]
        recv = None if op == "invokestatic" else self.pop()[0]
        rk = kind(ret)
        res = self.push(rk) + " = " if rk != "V" else ""
        if dry:
            return
        p = self.p
        g = self.g
        callargs = ", ".join(["t"] + ([recv] if recv else []) + vals)
        if op == "invokestatic":
            m = p.find_method(cname, name, desc)
            self.initchk(m.owner.name)
            self.out("%s%s(%s);" % (res, g.fn(m), callargs))
            self.chk(); return
        self.nullchk(recv)
        if op == "invokespecial":
            m = special_target(p, cf, cname, name, desc)
            self.out("%s%s(%s);" % (res, g.fn(m), callargs))
            self.chk(); return
        m = p.find_method(cname, name, desc)
        rt, ps = sig_c(m)
        fptr = "%s (*)(%s)" % (rt, ", ".join(ps))
        if m.flags & ACC_PRIVATE:
            self.out("%s%s(%s);" % (res, g.fn(m), callargs))
        elif p.is_iface(m.owner.name):
            idx = [x for x in p.imethods(m.owner.name)].index(m)
            g.reach.use(m.owner.name)
            self.out("%s((%s)j2c_itable(t, %s, &K_%s)[%d])(%s);" % (res, fptr, recv, cid(m.owner.name), idx,
                                                                   callargs))
        else:
            direct = g.devirt(m)
            if direct is not None and id(direct) not in g.reach.methods:
                self.out("j2c_missing_method();")
                if res:
                    self.out("%s0;" % res)
                return
            if direct is not None:
                self.out("%s%s(%s);" % (res, g.fn(direct), callargs))
            else:
                self.out("%s((%s)J2C_VT(%s)[%d])(%s);" % (res, fptr, recv, p.vindex(m), callargs))
        self.chk()

    def generate(self):
        m = self.m
        self.this_stored = False
        for ins in self.ins:
            if ins.op == "astore" and ins.a == 0:
                self.this_stored = True
        self.flow()
        args, ret = parse_desc(m.desc)
        self.rk = kind(ret)
        params = []
        slot = 0
        if not m.static:
            params.append("jobj l0_a")
            slot = 1
        pnames = set() if m.static else {"l0_a"}
        for a in args:
            k = kind(a)
            v = "l%d_%s" % (slot, SUFFIX[k])
            params.append("%s %s" % (CTYPE[k], v))
            pnames.add(v)
            slot += 2 if k in CAT2 else 1
        body = []
        self.code = body
        for ins in self.ins:
            if ins.pc not in self.states:
                continue
            self.st = list(self.states[ins.pc])
            if ins.pc in self.joins or ins.pc in self.retpoints:
                self.this_vars = set()
            body.append(("L", ins.pc))
            self.emit_ins(ins)
            if ins.op not in NOFALL and ins.next in self.states:
                pass
        tail = []
        for hs, lab in self.xblocks.items():
            tail.append("%s:" % lab)
            for (h, ct) in hs:
                self.labels.add(h)
                if ct is None:
                    tail.append("  s0_a = t->exc; t->exc = 0; goto L%d;" % h)
                else:
                    tail.append("  if (j2c_instanceof(t->exc, %s)) { s0_a = t->exc; t->exc = 0; goto L%d; }" % (
                        self.g.classref(ct), h))
            tail.append("  goto XP;")
        if any(h for h in self.m.handlers):
            self.vars.add(("s0_a", "A"))
        lines = []
        rt = CTYPE[self.rk]
        lines.append("%s %s(%s) {" % (rt, self.g.fn(m), ", ".join(["J2cThread *t"] + params)))
        for v, k in sorted(self.vars):
            if v not in pnames:
                lines.append("  %s %s = 0;" % (CTYPE[k], v))
        if m.flags & ACC_SYNCHRONIZED:
            lock = "l0_a" if not m.static else "j2c_class_object(t, &K_%s)" % cid(m.owner.name)
            lines.append("  jobj lock = %s;" % lock)
            lines.append("  j2c_monitor_enter(t, lock);")
        for item in body:
            if isinstance(item, tuple):
                if item[1] in self.labels:
                    lines.append("L%d:;" % item[1])
                if item[1] in self.loops:
                    lines.append("  J2C_POLL();")
            else:
                lines.append(item)
        lines += tail
        for xl in sorted(self.npes):
            lines.append("N%s: j2c_throw_npe(t); goto %s;" % (xl, xl))
        for xl in sorted(self.oobs):
            lines.append("B%s: j2c_throw_aioobe(t, t->oob); goto %s;" % (xl, xl))
        lines.append("XP:")
        if m.flags & ACC_SYNCHRONIZED:
            lines.append("  j2c_monitor_exit(t, lock);")
        lines.append("  return%s;" % ("" if self.rk == "V" else " 0"))
        lines.append("}")
        return "\n".join(lines)


def int_lit(v):
    return "(-2147483647-1)" if v == -2147483648 else str(v)


def long_lit(v):
    return "(-9223372036854775807LL-1)" if v == -9223372036854775808 else "%dLL" % v



class Gen:
    def __init__(self, prog, reach):
        self.p, self.reach = prog, reach
        self.devirts = {}
        self.instsub = None
        self.lits = {}
        self.arefs = {}
        self.fieldnames = {}

    def finalizes(self, n):
        m = self.p.impl(n, self.p.find_method("java/lang/Object", "finalize", "()V"))
        if m is None or m.owner.name == "java/lang/Object" or id(m) not in self.reach.methods or m.code is None:
            return False
        return [i.op for i in decode(m.code)] != ["return"]

    def fn(self, m):
        return ("MS" + mname(m)[1:]) if sync_native(m) else mname(m)

    def sync_wrapper(self, m):
        rt, ps = sig_c(m)
        named = ["J2cThread *t"] + ["%s a%d" % (x, i) for i, x in enumerate(ps[1:])]
        args = "".join(", a%d" % i for i in range(len(ps) - 1))
        lock = "j2c_class_object(t, &K_%s)" % cid(m.owner.name) if m.static else "a0"
        out = ["%s %s(%s) {" % (rt, self.fn(m), ", ".join(named)), "  jobj lock = %s;" % lock]
        if rt != "void":
            out.append("  %s r;" % rt)
        out.append("  if (!lock) return%s;" % ("" if rt == "void" else " 0"))
        out.append("  j2c_monitor_enter(t, lock);")
        out.append("  %s%s(t%s);" % ("" if rt == "void" else "r = ", mname(m), args))
        out.append("  j2c_monitor_exit(t, lock);")
        out.append("  return%s;" % ("" if rt == "void" else " r"))
        out.append("}")
        return "\n".join(out)

    def literal(self, units):
        key = tuple(units)
        if key not in self.lits:
            self.lits[key] = len(self.lits)
        return self.lits[key]

    def classref(self, name):
        if not name.startswith("["):
            return "&K_%s" % cid(name)
        if name not in self.arefs:
            self.arefs[name] = len(self.arefs)
        return "J2C_ACLASS(%d)" % self.arefs[name]

    def ctor0(self, n):
        if n not in self.reach.inst:
            return ""
        for m in self.p.load(n).methods:
            if m.name == "<init>" and m.desc == "()V" and id(m) in self.reach.methods:
                return ", .ctor0 = %s" % self.fn(m)
        return ""

    def meta_classes(self):
        r, p = self.reach, self.p
        base = set(n for n in r.reflected if n in r.used)
        base |= set(n for n in r.inst if p.subtype(n, "java/io/Serializable"))
        out = set()
        for n in base:
            for k in p.supers(n):
                out.add(k.name)
            out |= set(p.interfaces(n))
        return out & r.used

    def invoker(self, m, c):
        args, ret = parse_desc(m.desc)
        inst = not m.static
        key = (inst, tuple(a[0] if a[0] != "[" else "L" for a in args), ret[0] if ret != "V" else "V")
        if key in self.invokers:
            return self.invokers[key]
        name = "INV_%d" % len(self.invokers)
        self.invokers[key] = name
        ps = ["J2cThread *"] + (["jobj"] if inst else []) + [CTYPE[kind(a)] for a in args]
        rk = kind(ret)
        xs = ["t"] + (["r"] if inst else [])
        for i, ch in enumerate(key[1]):
            if ch == "L":
                xs.append("a[%d]" % i)
            else:
                box = BOXES[ch]
                f = self.p.find_field(box, "value", ch)
                xs.append("((S_%s *)a[%d])->%s" % (cid(box), i, self.field_name(f)))
        call = "((%s (*)(%s))fn)(%s)" % (CTYPE[rk], ", ".join(ps), ", ".join(xs))
        lhs = "" if rk == "V" else "v->%s = " % {"I": "i", "J": "j", "F": "f", "D": "d", "A": "l"}[rk]
        c.append("static void %s(J2cThread *t, void *fn, jobj r, jobj *a, J2cValue *v) { (void)r; (void)a; "
                 "(void)v; %s%s; }" % (name, lhs, call))
        return name

    def members(self, n, c, meta):
        p, r = self.p, self.reach
        cl = p.load(n)
        out = ""
        fs = []
        for f in cl.fields:
            if f.static:
                fs.append('{ "%s", "%s", %d, -1, 0, 0, &%s, 0 }' % (f.name, f.desc, f.flags, self.static_name(f)))
            else:
                fs.append('{ "%s", "%s", %d, -1, 0, 0, 0, offsetof(S_%s, %s) }' % (
                    f.name, f.desc, f.flags, cid(n), self.field_name(f)))
        if fs:
            c.append("static const J2cMember MF_%s[] = { %s };" % (cid(n), ", ".join(fs)))
            out += ", .fields = MF_%s, .nfields = %d" % (cid(n), len(fs))
        if n not in meta:
            return out
        iface = cl.flags & ACC_INTERFACE
        ms = []
        vt = [] if iface else p.vtable(n)
        ims = p.imethods(n) if iface else []
        for m in cl.methods:
            if m.name == "<clinit>":
                ms.append('{ "<clinit>", "()V", %d, -1, 0, 0, 0, 0 }' % m.flags)
                continue
            fn = self.fn(m) if id(m) in r.methods and not m.flags & ACC_ABSTRACT else "0"
            vi = -1
            if not m.static and not m.flags & ACC_PRIVATE and m.name != "<init>":
                if iface:
                    vi = next((i for i, x in enumerate(ims) if x is m), -1)
                else:
                    vi = next((i for i, x in enumerate(vt) if x is m), -1)
            inv = self.invoker(m, c)
            ms.append('{ "%s", "%s", %d, %d, (void *)%s, %s, 0, 0 }' % (m.name, m.desc, m.flags, vi, fn, inv))
        c.append("static const J2cMember MM_%s[] = { %s };" % (cid(n), ", ".join(ms) or "{ 0 }"))
        return out + ", .methods = MM_%s, .nmethods = %d" % (cid(n), len(ms))

    def jni_names(self, m):
        base = "Java_%s_%s" % (mangle(m.owner.name), mangle(m.name))
        args = m.desc[1:m.desc.index(")")]
        long = "%s__%s" % (base, mangle(args))
        overloaded = sum(1 for x in m.owner.methods if x.name == m.name and x.flags & ACC_NATIVE) > 1
        return (long, base) if overloaded else (base, long)

    def jni_types(self, m):
        args, ret = parse_desc(m.desc)
        return [JNITYPE.get(a[0], "jobj") for a in args], JNITYPE.get(ret[0], "jobj") if ret != "V" else "void"

    def jni_wrapper(self, m):
        rt, ps = sig_c(m)
        named = ["J2cThread *t"] + ["%s a%d" % (x, i) for i, x in enumerate(ps[1:])]
        jargs, jret = self.jni_types(m)
        first, second = self.jni_names(m)
        n0 = 0 if m.static else 1
        objs = ["a%d" % (i + n0) for i, x in enumerate(jargs) if x == "jobj"]
        fp = "JP_%s" % self.fn(m)
        ftype = "%s (*)(void *, jobj%s)" % (jret, "".join(", " + x for x in jargs))
        call = "((%s)%s)((void *)&t->jni, c%s)" % (ftype, fp, "".join(
            ", (%s)a%d" % (x, i + n0) for i, x in enumerate(jargs)))
        out = ["static void *%s;" % fp, "%s %s(%s) {" % (rt, mname(m), ", ".join(named))]
        out.append("  jobj c = %s;" % ("j2c_class_object(t, &K_%s)" % cid(m.owner.name) if m.static else "a0"))
        out.append("  volatile jobj keep[%d];" % (len(objs) + 1))
        out.append("  int jl;")
        if rt != "void":
            out.append("  %s r;" % rt)
        out.append("  if (!c) return%s;" % ("" if rt == "void" else " 0"))
        for i, o in enumerate(objs + ["c"]):
            out.append("  keep[%d] = %s;" % (i, o))
        out.append("  if (!%s) %s = j2c_jni_lookup(\"%s\", \"%s\");" % (fp, fp, first, second))
        out.append("  if (!%s) { j2c_throw_unsatisfied(t, \"%s\"); return%s; }" % (
            fp, first, "" if rt == "void" else " 0"))
        out.append("  jl = t->njlocal;")
        out.append("  j2c_enter_native(t);")
        out.append("  %s%s;" % ("" if rt == "void" else "r = (%s)" % rt, call))
        out.append("  j2c_leave_native(t);")
        out.append("  t->njlocal = jl;")
        out.append("  (void)keep[0];")
        out.append("  return%s;" % ("" if rt == "void" else " r"))
        out.append("}")
        return "\n".join(out)

    def jni_fake(self, m):
        jargs, jret = self.jni_types(m)
        first, _ = self.jni_names(m)
        body = "" if jret == "void" else (" return ++fake_handle;" if jret == "jint" else " return 0;")
        return "%s %s(void *env, jobj c%s) {%s }" % (jret, first, "".join(
            ", %s a%d" % (x, i) for i, x in enumerate(jargs)), body)

    def needs_init(self, name):
        for c in self.p.supers(name):
            if any(m.name == "<clinit>" for m in c.methods) or self.static_consts(c):
                return True
            if c.flags & ACC_INTERFACE:
                break
        return False

    def static_consts(self, c):
        return [f for f in c.fields if f.static and f.const and f.const[0] == "string"]

    def static_name(self, f):
        return "G_%s__%s" % (cid(f.owner.name), mangle(f.name))

    def field_name(self, f):
        key = (f.owner.name, f.name)
        if key not in self.fieldnames:
            clash = any(g.name == f.name for c in self.p.supers(f.owner.name)[1:] for g in c.fields if not g.static)
            self.fieldnames[key] = "f_%s%s" % (mangle(f.name), "_%d" % len(self.p.supers(f.owner.name))
                                               if clash else "")
        return self.fieldnames[key]

    def devirt(self, m):
        if id(m) not in self.devirts:
            self.devirts[id(m)] = self.devirt1(m)
        return self.devirts[id(m)]

    def devirt1(self, m):
        if m.flags & ACC_FINAL or m.owner.flags & ACC_FINAL:
            return m
        if self.instsub is None:
            self.instsub = {}
            for c in self.reach.inst:
                for s in set(x.name for x in self.p.supers(c)) | set(self.p.interfaces(c)):
                    self.instsub.setdefault(s, []).append(c)
        impls = set()
        target = None
        if m.owner.name == "java/lang/Object":
            target = self.p.impl("java/lang/Object", m)
            impls.add(id(target))
        for c in self.instsub.get(m.owner.name, ()):
            im = self.p.impl(c, m)
            impls.add(id(im))
            target = im
        if len(impls) == 1 and target is not None and not target.flags & ACC_ABSTRACT:
            return target
        return None

    def instance_fields(self, name):
        out = []
        for c in reversed(self.p.supers(name)):
            for f in c.fields:
                if not f.static:
                    out.append(f)
        return out

    def write(self, outdir, main_class):
        p, r = self.p, self.reach
        used = sorted(r.used)
        methods = sorted(r.methods.values(), key=lambda m: (m.owner.name, m.name, m.desc))
        bodies = []
        natives = []
        for m in methods:
            if m.flags & ACC_NATIVE:
                natives.append(m)
            elif m.code is not None:
                try:
                    bodies.append(MethodGen(self, m).generate())
                except Exception as e:
                    raise RuntimeError("%r: %s" % (m, e))
        h = ["/* generated by tools/j2c.py */", "#ifndef J2C_GEN_H", "#define J2C_GEN_H", '#include "j2c.h"', ""]
        for n in used:
            fs = self.instance_fields(n)
            h.append("typedef struct S_%s {" % cid(n))
            h.append("  J2cObject hdr;")
            if n == "java/lang/Class":
                h.append("  J2cClass *vmclass;")
            for f in fs:
                h.append("  %s %s;" % (FTYPE[f.desc[0]], self.field_name(f)))
            h.append("} S_%s;" % cid(n))
        for n in used:
            h.append("extern J2cClass K_%s;" % cid(n))
            h.append("#define J2C_HAS_%s 1" % cid(n))
        for m in methods:
            rt, ps = sig_c(m)
            h.append("%s %s(%s);" % (rt, self.fn(m), ", ".join(ps)))
            if sync_native(m):
                h.append("%s %s(%s);" % (rt, mname(m), ", ".join(ps)))
        for n, desc in ROOT_CTORS:
            h.append("jobj j2c_new_%s(J2cThread *t%s);" % (n.rsplit("/", 1)[1], ctor_params(desc)))
        h.append("extern jobj j2c_lits[];")
        h.append("extern J2cClass *j2c_aclasses[];")
        h.append("#endif")

        c = ['#include "gen.h"', "#include <stddef.h>", "#include <string.h>", ""]
        statics = []
        for n in used:
            for f in p.load(n).fields:
                if f.static:
                    init = "0"
                    if f.const and f.const[0] == "int":
                        init = int_lit(f.const[1])
                    elif f.const and f.const[0] == "long":
                        init = long_lit(f.const[1])
                    elif f.const and f.const[0] == "float":
                        init = fbits(f.const[1])
                    elif f.const and f.const[0] == "double":
                        init = dbits(f.const[1])
                    c.append("%s %s = %s;" % (FTYPE[f.desc[0]], self.static_name(f), init))
                    h.insert(-1, "extern %s %s;" % (FTYPE[f.desc[0]], self.static_name(f)))
                    if f.desc[0] in "L[":
                        statics.append(self.static_name(f))
        c.append("")
        fake = ['#include "j2c.h"', "static int fake_handle;"]
        for m in natives:
            if sync_native(m):
                c.append(self.sync_wrapper(m))
            if is_jni(m.owner.name):
                c.append(self.jni_wrapper(m))
                fake.append(self.jni_fake(m))
                continue
            rt, ps = sig_c(m)
            named = ["J2cThread *t"] + ["%s a%d" % (x, i) for i, x in enumerate(ps[1:])]
            c.append("__attribute__((weak)) %s %s(%s) { j2c_unimplemented(t, \"%s.%s%s\"); return%s; }" % (
                rt, mname(m), ", ".join(named), m.owner.name, m.name, m.desc, "" if rt == "void" else " 0"))
        for n, desc in ROOT_CTORS:
            m = p.find_method(n, "<init>", desc)
            args = ctor_args(desc)
            c.append("jobj j2c_new_%s(J2cThread *t%s) {" % (n.rsplit("/", 1)[1], ctor_params(desc)))
            c.append("  jobj o; jobj saved = t->exc; t->exc = 0;")
            if self.needs_init(n):
                c.append("  j2c_init_class(t, &K_%s); if (t->exc) return 0;" % cid(n))
            c.append("  o = j2c_new(t, &K_%s); if (!o) return 0;" % cid(n))
            c.append("  %s(t, o%s);" % (self.fn(m), args))
            c.append("  if (t->exc) return 0; t->exc = saved; return o;")
            c.append("}")
        for n in used:
            cl = p.load(n)
            cons = self.static_consts(cl)
            clinit = [m for m in cl.methods if m.name == "<clinit>" and id(m) in r.methods]
            if not cons and not clinit:
                continue
            c.append("static void I_%s(J2cThread *t) {" % cid(n))
            for f in cons:
                k = self.literal(f.owner.utf_units(f.const[1]))
                c.append("  %s = J2C_LIT(%d); if (t->exc) return;" % (self.static_name(f), k))
            for m in clinit:
                c.append("  %s(t);" % self.fn(m))
            c.append("}")
        meta = self.meta_classes()
        self.invokers = {}
        for n in used:
            cl = p.load(n)
            iface = bool(cl.flags & ACC_INTERFACE)
            vt = [] if iface else p.vtable(n)
            ents = []
            for s in vt:
                ents.append("(void*)%s" % self.fn(s) if id(s) in r.methods and not s.flags & ACC_ABSTRACT
                            else "(void*)j2c_missing_method")
            if ents:
                c.append("static void *V_%s[] = { %s };" % (cid(n), ", ".join(ents)))
            ifs = p.interfaces(n)
            itabs = []
            if not iface and n in r.inst:
                for i in ifs:
                    ims = p.imethods(i)
                    if not ims:
                        continue
                    es = []
                    for im in ims:
                        impl = p.impl(n, im)
                        es.append("(void*)%s" % self.fn(impl) if impl is not None and id(impl) in r.methods
                                  and not impl.flags & ACC_ABSTRACT else "(void*)j2c_missing_method")
                    c.append("static void *T_%s__%s[] = { %s };" % (cid(n), cid(i), ", ".join(es)))
                    itabs.append("{ &K_%s, T_%s__%s }" % (cid(i), cid(n), cid(i)))
            if ifs:
                c.append("static J2cClass *IF_%s[] = { %s };" % (cid(n), ", ".join("&K_" + cid(i) for i in ifs)))
            direct = [i for i in cl.interfaces if i in r.used]
            extra = self.members(n, c, meta)
            if direct:
                c.append("static const J2cClass *const DI_%s[] = { %s0 };" % (
                    cid(n), "".join("&K_%s, " % cid(i) for i in direct)))
                extra += ", .direct = DI_%s" % cid(n)
            if itabs:
                c.append("static J2cItab IT_%s[] = { %s };" % (cid(n), ", ".join(itabs)))
            has_init = bool(self.static_consts(cl) or [m for m in cl.methods if m.name == "<clinit>"
                                                       and id(m) in r.methods])
            flags = []
            if iface:
                flags.append("J2C_INTERFACE")
            if cl.flags & ACC_ABSTRACT:
                flags.append("J2C_ABSTRACT")
            elif not iface and self.finalizes(n):
                flags.append("J2C_FINALIZE")
            c.append("J2cClass K_%s = { \"%s\", %s, %s, %s, %d, %s, %s, %d, %s, %d, %s%s };" % (
                cid(n), n.replace("/", "."), "&K_" + cid(cl.super) if cl.super else "0",
                " | ".join(flags) or "0", "sizeof(S_%s)" % cid(n), cl.flags,
                "I_%s" % cid(n) if has_init else "0",
                "IF_%s" % cid(n) if ifs else "0", len(ifs),
                "IT_%s" % cid(n) if itabs else "0", len(itabs),
                "V_%s" % cid(n) if ents else "0", self.ctor0(n) + extra))
        c.append("J2cClass *j2c_all_classes[] = { %s0 };" % "".join("&K_%s, " % cid(n) for n in used))
        c.append("jobj *j2c_static_refs[] = { %s0 };" % "".join("&%s, " % s for s in statics))
        for units, k in sorted(self.lits.items(), key=lambda x: x[1]):
            if all(u < 256 for u in units):
                c.append("static const unsigned char LU_%d[] = \"%s\";" % (k, "".join(
                    chr(u) if 32 <= u < 127 and chr(u) not in "\\\"?" else "\\%03o" % u for u in units)))
            else:
                c.append("static const jchar LU_%d[] = { %s };" % (k, ", ".join(map(str, units)) or "0"))
        c.append("const J2cLitDesc j2c_lit_desc[] = { %s{0, 0} };" % "".join(
            "{ LU_%d, %d }, " % (k, -len(u) if all(x < 256 for x in u) else len(u))
            for u, k in sorted(self.lits.items(), key=lambda x: x[1])))
        c.append("jobj j2c_lits[%d];" % (len(self.lits) + 1))
        c.append("const int j2c_nlits = %d;" % len(self.lits))
        c.append("const char *const j2c_adesc[] = { %s0 };" % "".join(
            "\"%s\", " % a for a, _ in sorted(self.arefs.items(), key=lambda x: x[1])))
        c.append("J2cClass *j2c_aclasses[%d];" % (len(self.arefs) + 1))
        mm = p.find_method(main_class, "main", "([Ljava/lang/String;)V")
        c.append("void j2c_main(J2cThread *t, jobj args) {")
        c.append("  j2c_init_class(t, &K_%s); if (t->exc) return;" % cid(main_class))
        c.append("  %s(t, args);" % self.fn(mm))
        c.append("}")
        for cn, n, d, fname, virt in ROOT_CALLS:
            m = p.find_method(cn, n, d)
            rt, ps = sig_c(m)
            named = ["J2cThread *t"] + ["%s a%d" % (x, i) for i, x in enumerate(ps[1:])]
            args = ", ".join(["t"] + ["a%d" % i for i in range(len(ps) - 1)])
            if virt:
                target = "((%s (*)(%s))J2C_VT(a0)[%d])" % (rt, ", ".join(ps), p.vindex(m))
            else:
                target = self.fn(m)
            h.insert(-1, "%s %s(%s);" % (rt, fname, ", ".join(named)))
            c.append("%s %s(%s) { %s%s(%s); }" % (rt, fname, ", ".join(named), "" if rt == "void" else "return ",
                                                 target, args))
        c.append("jobj j2c_throwable_tostring(J2cThread *t, jobj e) { return ((jobj (*)(J2cThread*, jobj))"
                 "J2C_VT(e)[%d])(t, e); }" % p.vindex(p.find_method("java/lang/Throwable", "toString",
                                                                  "()Ljava/lang/String;")))
        os.makedirs(outdir, exist_ok=True)
        for old in glob.glob(os.path.join(outdir, "gen_*.c")):
            os.remove(old)
        chunks, size = [[]], 0
        for b in bodies:
            if size > CHUNK:
                chunks.append([])
                size = 0
            chunks[-1].append(b)
            size += len(b)
        for i, ch in enumerate(chunks):
            with open(os.path.join(outdir, "gen_%03d.c" % i), "w") as f:
                f.write('#include "gen.h"\n\n' + "\n".join(ch) + "\n")
        with open(os.path.join(outdir, "gen.h"), "w") as f:
            f.write("\n".join(h) + "\n")
        with open(os.path.join(outdir, "gen.c"), "w") as f:
            f.write("\n".join(c) + "\n")
        with open(os.path.join(outdir, "jni_fake.c"), "w") as f:
            f.write("\n".join(fake) + "\n")
        return natives


BOXES = {"Z": "java/lang/Boolean", "B": "java/lang/Byte", "C": "java/lang/Character", "S": "java/lang/Short",
         "I": "java/lang/Integer", "J": "java/lang/Long", "F": "java/lang/Float", "D": "java/lang/Double"}
JNITYPE = {"Z": "uint8_t", "B": "int8_t", "C": "uint16_t", "S": "int16_t", "I": "jint", "J": "jlong",
           "F": "jfloat", "D": "jdouble"}


def is_jni(cname):
    return not cname.startswith(("java/", "javax/", "com/ibm/"))


def ctor_params(desc):
    args, _ = parse_desc(desc)
    return "".join(", %s a%d" % (CTYPE[kind(a)], i) for i, a in enumerate(args))


def ctor_args(desc):
    args, _ = parse_desc(desc)
    return "".join(", a%d" % i for i in range(len(args)))


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--cp", required=True, help="class path, ':'-separated jars and directories")
    ap.add_argument("--main", required=True, help="main class, internal name")
    ap.add_argument("--out", required=True)
    a = ap.parse_args()
    prog = Program(ClassPath(a.cp.split(":")))
    reach = Reach(prog)
    for n in ROOT_CLASSES:
        reach.use(n)
    reach.init("java/lang/String")
    reach.init("java/lang/System")
    reach.instantiate("java/lang/String")
    reach.instantiate("java/lang/Class")
    reach.instantiate("java/lang/Thread")
    for n in REFLECT_CLASSES:
        reach.instantiate(n)
    reach.instantiate("java/lang/ThreadGroup")
    for n, desc in ROOT_CTORS:
        reach.instantiate(n)
        reach.method(prog.find_method(n, "<init>", desc))
    for cn, n, d in ROOT_METHODS:
        reach.vcall(prog.find_method(cn, n, d))
    for cn, n, d, _, virt in ROOT_CALLS:
        reach.use(cn)
        m = prog.find_method(cn, n, d)
        if virt:
            reach.vcall(m)
        else:
            reach.method(m)
    reach.init(a.main)
    reach.method(prog.find_method(a.main, "main", "([Ljava/lang/String;)V"))
    reach.run()
    g = Gen(prog, reach)
    natives = g.write(a.out, a.main)
    with open(os.path.join(a.out, "natives.txt"), "w") as f:
        for m in natives:
            rt, ps = sig_c(m)
            f.write("%s %s(%s);  /* %s.%s%s */\n" % (rt, mname(m), ", ".join(ps), m.owner.name, m.name, m.desc))
    with open(os.path.join(a.out, "linkage.txt"), "w") as f:
        f.write("".join("%s.%s: %s\n" % e for e in sorted(reach.linkerrs)))
        f.write("".join("reflected, unresolvable: %s\n" % n for n in sorted(reach.unresolved)))
    print("j2c: %d classes, %d methods, %d natives, %d reflected, %d linkage errors" % (
        len(reach.used), len(reach.methods), len(natives), len(reach.reflected), len(reach.linkerrs)))


if __name__ == "__main__":
    main()
