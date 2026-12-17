"""Class file reader for j2c: constant pool, fields, methods, Code and exception tables."""
import os
import struct
import zipfile

ACC_PUBLIC, ACC_PRIVATE, ACC_PROTECTED, ACC_STATIC = 0x1, 0x2, 0x4, 0x8
ACC_FINAL, ACC_SYNCHRONIZED, ACC_NATIVE, ACC_INTERFACE, ACC_ABSTRACT = 0x10, 0x20, 0x100, 0x200, 0x400


class Reader:
    def __init__(self, data):
        self.d, self.p = data, 0

    def u1(self):
        self.p += 1
        return self.d[self.p - 1]

    def u2(self):
        self.p += 2
        return struct.unpack_from(">H", self.d, self.p - 2)[0]

    def u4(self):
        self.p += 4
        return struct.unpack_from(">I", self.d, self.p - 4)[0]

    def take(self, n):
        self.p += n
        return self.d[self.p - n:self.p]


def mutf8(b):
    out, i = [], 0
    while i < len(b):
        c = b[i]
        if c < 0x80:
            out.append(c)
            i += 1
        elif c & 0xe0 == 0xc0:
            out.append(((c & 0x1f) << 6) | (b[i + 1] & 0x3f))
            i += 2
        else:
            out.append(((c & 0x0f) << 12) | ((b[i + 1] & 0x3f) << 6) | (b[i + 2] & 0x3f))
            i += 3
    return out


class Member:
    def __init__(self, owner, flags, name, desc):
        self.owner, self.flags, self.name, self.desc = owner, flags, name, desc
        self.code = None
        self.max_stack = self.max_locals = 0
        self.handlers = []
        self.const = None

    @property
    def static(self):
        return bool(self.flags & ACC_STATIC)

    def __repr__(self):
        return "%s.%s%s" % (self.owner.name, self.name, self.desc)


class ClassFile:
    def __init__(self, data):
        r = Reader(data)
        if r.u4() != 0xCAFEBABE:
            raise ValueError("not a class file")
        r.u2(), r.u2()
        n = r.u2()
        cp = [None] * n
        i = 1
        while i < n:
            tag = r.u1()
            if tag == 1:
                ln = r.u2()
                cp[i] = ("utf8", mutf8(r.take(ln)))
            elif tag == 3:
                cp[i] = ("int", struct.unpack(">i", r.take(4))[0])
            elif tag == 4:
                cp[i] = ("float", r.u4())
            elif tag == 5:
                cp[i] = ("long", struct.unpack(">q", r.take(8))[0])
                i += 1
            elif tag == 6:
                cp[i] = ("double", struct.unpack(">Q", r.take(8))[0])
                i += 1
            elif tag == 7:
                cp[i] = ("class", r.u2())
            elif tag == 8:
                cp[i] = ("string", r.u2())
            elif tag in (9, 10, 11):
                cp[i] = ({9: "field", 10: "method", 11: "imethod"}[tag], r.u2(), r.u2())
            elif tag == 12:
                cp[i] = ("nat", r.u2(), r.u2())
            else:
                raise ValueError("constant pool tag %d" % tag)
            i += 1
        self.cp = cp
        self.flags = r.u2()
        self.name = self.cname(r.u2())
        s = r.u2()
        self.super = self.cname(s) if s else None
        self.interfaces = [self.cname(r.u2()) for _ in range(r.u2())]
        self.fields = [self.member(r, False) for _ in range(r.u2())]
        self.methods = [self.member(r, True) for _ in range(r.u2())]

    def utf(self, i):
        return "".join(map(chr, self.cp[i][1]))

    def cname(self, i):
        return self.utf(self.cp[i][1])

    def string_units(self, i):
        return self.utf_units(self.cp[i][1])

    def utf_units(self, u):
        units = []
        for c in self.cp[u][1]:
            if c > 0xffff:
                c -= 0x10000
                units += [0xd800 | (c >> 10), 0xdc00 | (c & 0x3ff)]
            else:
                units.append(c)
        return units

    def ref(self, i):
        e = self.cp[i]
        nat = self.cp[e[2]]
        return self.cname(e[1]), self.utf(nat[1]), self.utf(nat[2])

    def member(self, r, is_method):
        flags, name, desc = r.u2(), self.utf(r.u2()), self.utf(r.u2())
        m = Member(self, flags, name, desc)
        for _ in range(r.u2()):
            an, ln = self.utf(r.u2()), r.u4()
            body = r.take(ln)
            if an == "Code" and is_method:
                b = Reader(body)
                m.max_stack, m.max_locals = b.u2(), b.u2()
                m.code = b.take(b.u4())
                for _ in range(b.u2()):
                    start, end, handler, ctype = b.u2(), b.u2(), b.u2(), b.u2()
                    m.handlers.append((start, end, handler, self.cname(ctype) if ctype else None))
            elif an == "ConstantValue" and not is_method:
                m.const = self.cp[struct.unpack(">H", body)[0]]
        return m


class ClassPath:
    def __init__(self, entries):
        self.entries = []
        for e in entries:
            self.entries.append(zipfile.ZipFile(e) if e.endswith((".jar", ".zip")) else e)

    def read(self, name):
        fn = name + ".class"
        for e in self.entries:
            if isinstance(e, str):
                p = os.path.join(e, fn)
                if os.path.exists(p):
                    with open(p, "rb") as f:
                        return f.read()
            else:
                try:
                    return e.read(fn)
                except KeyError:
                    pass
        return None

    def names(self):
        out = []
        for e in self.entries:
            if isinstance(e, str):
                for d, _, fs in os.walk(e):
                    out += [os.path.relpath(os.path.join(d, f), e)[:-6] for f in fs if f.endswith(".class")]
            else:
                out += [n[:-6] for n in e.namelist() if n.endswith(".class")]
        return sorted(set(out))

    def resource(self, name):
        for e in self.entries:
            if isinstance(e, str):
                p = os.path.join(e, name)
                if os.path.isfile(p):
                    with open(p, "rb") as f:
                        return f.read()
            else:
                try:
                    return e.read(name)
                except KeyError:
                    pass
        return None


def parse_desc(desc):
    def one(s, i):
        j = i
        while s[j] == "[":
            j += 1
        if s[j] == "L":
            j = s.index(";", j)
        return s[i:j + 1], j + 1
    if desc[0] != "(":
        return one(desc, 0)[0]
    args, i = [], 1
    while desc[i] != ")":
        a, i = one(desc, i)
        args.append(a)
    return args, desc[i + 1:]


def kind(t):
    c = t[0]
    if c in "ZBCSI":
        return "I"
    if c in "[L":
        return "A"
    return c
