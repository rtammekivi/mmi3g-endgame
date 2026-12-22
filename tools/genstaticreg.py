#!/usr/bin/env python3
"""Static initializer of a unit (trace infos, requests with parameters and results, parameter ranges, mutexes, events, objects
shared between units and counted) as C++:
genstaticreg.py <address> <function name> <trace name prefix> <out.cc> [<data address>=<type> <name> ...]
                [<function address>=<return type> <name>(<parameters>) ...] [include=<header> ...] [flag=<compiler flag> ...]
                [form=each|grouped] [struct=<name> { <type> <member>; ... } ...]
Calls, arguments, stores and the points where the guard conditions are recomputed are read from the firmware, so groups of more
than ten come out as the compiler made them. Prints the clscheck result; a call it does not know stops it, an instruction it
does not understand is printed. -e <address> ... only lists what it reads. Run in nix develop."""
import os
import re
import struct
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BIN = os.path.join(ROOT, "firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41/mnt/ifs-root/usr/apps/MMI3GApplication")
BODIES = os.path.join(ROOT, "layout/MMI3GApplication.hnav.bodies")
CFLAGS = "-gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb"
DATA = 0x093caf60
EMPTY_STRING = 0x09a31390
CALLS = {
    0x080795a8: "void traceInfoInit(const CHBTraceInfo *info, const char *name)",
    0x08079644: "void traceInfoFini(const CHBTraceInfo *info)",
    0x0807c028: "void requestInfoInit(CRequestInfo *info, RequestHandler handler, const char *name, const char *help)",
    0x0807c174: "void requestInfoFini(CRequestInfo *info)",
    0x0807b720: "void parameterInfoInit(CParameterInfo *info, CRequestInfo *request, const char *name, int type)",
    0x0807b794: "void parameterInfoFini(CParameterInfo *info)",
    0x0807b6ec: "void resultInfoInit(CResultInfo *info, CRequestInfo *request, const char *name, int type)",
    0x0807b710: "void resultInfoFini(CResultInfo *info)",
    0x08084d7e: "void evTimeCopy(CEvTime *time, const CEvTime *from)",
    0x08084da2: "void evTimeFini(CEvTime *time)",
    0x08084d2c: "void constructVersion(CEvTime *version, int major, int minor, int patch)",
    0x080847d8: "void constructMutex(CHBMutex *mutex, int recursive, int shared)",
    0x080847ec: "void destroyMutex(CHBMutex *mutex)",
    0x08081b74: "void constructSimpleMutex(CHBSimpleMutex *mutex)",
    0x08081b8c: "void destroySimpleMutex(CHBSimpleMutex *mutex)",
    0x08084e20: "void eventNameInit(CHBEventName *event, const char *name)",
    0x08084e30: "void eventNameFini(CHBEventName *event)",
    0x0807c900: "void eventCreatorInit(CHBEventCreator *creator, const char *name, CreateEvent create)",
    0x0807c94c: "void eventCreatorFini(CHBEventCreator *creator)",
    0x080bbd60: "void constructNullRect(CGNullRect *rect)",
    0x08e45f30: "void constructRing(CNavCoreRingSpeicher *ring, ReadRing read, ReadRing readNext)",
    0x08e45f64: "void constructAddressRing(CNavCoreRingSpeicher *ring, RingAddress address, RingAddress nextAddress)",
    0x081b3e64: "void destroyRing(CNavCoreRingSpeicher *ring)",
    0x0805f374: "void destroyList(CHBPointerList *list)",
    0x08078040: "void constructString(CHBString *string, const char *text)",
    0x08077774: "void destroyString(CHBString *string)",
    0x0809c004: "void constructFullRange(CHBParaNumberInfo *range, int type)",
    0x0809c160: "void constructByteRange(CHBParaNumberInfo *range, int min, int max)",
    0x0809c094: "void constructSignedByteRange(CHBParaNumberInfo *range, int min, int max)",
    0x0809c2f0: "void constructWordRange(CHBParaNumberInfo *range, int min, int max)",
    0x0809c224: "void constructSignedWordRange(CHBParaNumberInfo *range, int min, int max)",
    0x0809c450: "void constructLongRange(CHBParaNumberInfo *range, unsigned min, unsigned max)",
    0x0809c3a0: "void constructSignedLongRange(CHBParaNumberInfo *range, int min, int max)",
    0x0809c4cc: "void destroyRange(CHBParaNumberInfo *range)",
}
FUNCTION_TYPES = {"RequestHandler": "typedef void (*RequestHandler)();", "CreateEvent": "typedef void *(*CreateEvent)();",
                  "ReadRing": "typedef int (*ReadRing)();", "RingAddress": "typedef void *(*RingAddress)();"}
KNOWN_TYPES = {"CHBTraceInfo": "CHBTrace.h", "CHBString": "CHBString.h"}

fw = open(BIN, "rb").read()
phoff, = struct.unpack_from("<I", fw, 28)
phentsize, phnum = struct.unpack_from("<HH", fw, 42)
segments = []
for i in range(phnum):
    kind, offset, vaddr, paddr, filesz, memsz = struct.unpack_from("<IIIIII", fw, phoff + i * phentsize)
    if kind == 1:
        segments.append((vaddr, offset, filesz))


def read(address, size):
    for vaddr, offset, filesz in segments:
        if vaddr <= address < vaddr + filesz:
            return fw[offset + address - vaddr:offset + address - vaddr + size]
    return b""


def text_at(address):
    data = read(address, 1000)
    if b"\0" not in data:
        return None
    data = data[:data.index(b"\0")]
    if all(32 <= c < 127 or c in (9, 10) for c in data):
        return data.decode()
    return None


def instructions(address):
    ranges, inside = [], False
    for line in open(BODIES):
        part = line.split()
        if part[0] == "F":
            if inside:
                break
            inside = part[1] == address
        elif part[0] == "R" and inside:
            ranges.append((int(part[1], 16), int(part[2], 16)))
    if not ranges:
        sys.exit("no function " + address)
    start, end, out = min(r[0] for r in ranges), max(r[1] for r in ranges), []
    with tempfile.NamedTemporaryFile(suffix=".bin") as f:
        f.write(read(start, end - start))
        f.flush()
        dump = subprocess.run(["sh4-unknown-linux-gnu-objdump", "-D", "-b", "binary", "-m", "sh4", "-EL", "--adjust-vma=%#x" % start,
                               f.name], capture_output=True, text=True, check=True).stdout
    for row in dump.splitlines():
        col = row.split("\t")
        if len(col) >= 3 and re.match(r" *[0-9a-f]+:$", col[0]):
            at = int(col[0].strip(" :"), 16)
            if any(low <= at < high for low, high in ranges):
                out.append(" ".join(col[2:]).split("!")[0].strip())
    return out


SILENT = re.compile(r"mov\.l r\d+,@-r15|mov\.l @r15\+,r\d+|sts\.l pr,|lds\.l @r15|nop|rts|bt|bf|bra|movt|and r|cmp/eq|tst (r\d+),\1$|"
                    r"mov r15,r14|mov r14,r15|clrt|addc")


def events(address):
    code, out, reg, fresh = instructions(address), [], {}, {}

    def value(register, new):
        if new is None:
            reg.pop(register, None)
            fresh.pop(register, None)
        else:
            reg[register] = fresh[register] = new

    def track(insn):
        m = re.match(r"mov\.l 0x([0-9a-f]+),(r\d+)$", insn)
        if m:
            return value(m.group(2), struct.unpack("<I", read(int(m.group(1), 16), 4))[0])
        m = re.match(r"mov\.w 0x([0-9a-f]+),(r\d+)$", insn)
        if m:
            return value(m.group(2), struct.unpack("<h", read(int(m.group(1), 16), 2))[0])
        m = re.match(r"mov #(-?\d+),(r\d+)$", insn)
        if m:
            return value(m.group(2), int(m.group(1)))
        m = re.match(r"mov (r\d+),(r\d+)$", insn)
        if m and "r15" not in insn:
            return value(m.group(2), reg.get(m.group(1)))
        m = re.match(r"mov\.([lwb]) (r\d+),@(?:\((\d+),)?(r\d+)\)?$", insn)
        if m and isinstance(reg.get(m.group(4)), int) and m.group(2) in reg:
            return out.append(("store", m.group(1), reg[m.group(4)] + int(m.group(3) or 0), reg[m.group(2)]))
        m = re.match(r"mova 0x([0-9a-f]+),r0$", insn)
        if m:
            return value("r0", int(m.group(1), 16))
        m = re.match(r"fmov @r0\+,(fr\d+)$", insn)
        if m and isinstance(reg.get("r0"), int):
            reg[m.group(1)] = read(reg["r0"], 4)
            reg["r0"] += 4
            return
        m = re.match(r"add #(-?\d+),(r\d+)$", insn)
        if m and isinstance(reg.get(m.group(2)), int):
            reg[m.group(2)] += int(m.group(1))
            return
        m = re.match(r"fmov (fr\d+),@(-?)(r\d+)$", insn)
        if m and m.group(1) in reg and isinstance(reg.get(m.group(3)), int):
            if m.group(2):
                reg[m.group(3)] -= 4
                out.append(("store", "d", reg[m.group(3)], struct.unpack("<d", reg[m.group(1)] + reg["high"])[0]))
            else:
                reg["high"] = reg[m.group(1)]
            return
        if not SILENT.match(insn):
            out.append(("unknown", insn))

    i, loaded, compared = 0, False, None
    while i < len(code):
        insn, following = code[i], code[i + 1:i + 3]
        if insn == "clrt":
            i += 1
            while not re.match(r"mov\.l @r\d+,r2$", code[i]):
                track(code[i])
                i += 1
            counter = reg[code[i][7:-3]]
            up = reg["r7"] == 1
            if up:
                out.append(("count", counter))
                while code[i] != "cmp/eq r7,r2":
                    i += 1
                track(code[i + 2])
                i += 3
            else:
                stores, guards, last = 0, 0, False
                while stores < 2:
                    i += 1
                    if re.match(r"mov\.l r2,@r|mov\.l r3,@\(4,", code[i]):
                        stores += 1
                    elif code[i] == "tst r3,r3":
                        last = True
                    elif code[i].startswith(("bt", "bf")):
                        guards += 1
                    elif not SILENT.match(code[i]):
                        track(code[i])
                out.append(("uncount", counter, last))
                if last:
                    i = code.index("tst r2,r2", i) + 2
                elif guards:
                    out.append(("guard",))
                    i += 1
                else:
                    i += 1
            continue
        if re.match(r"cmp/eq r\d+,r\d+$", insn):
            compared = "first"
        elif insn == "cmp/eq #1,r0":
            compared = "starting"
        elif re.match(r"tst (r\d+),\1$", insn):
            compared = "stopping"
        elif insn.startswith(("bt", "bf")):
            if ".s" in insn:
                i += 1
                if re.match(r"tst (r\d+),\1$", code[i]):
                    compared = "stopping"
                elif re.match(r"cmp/eq r\d+,r\d+$", code[i]):
                    compared = "first"
                track(code[i])
            out.append(("guard",))
            i += 1
            continue
        elif insn.startswith("movt"):
            if compared == "first" and loaded:
                out.append(("limit",))
                loaded = False
            out.append((compared,))
        m = re.match(r"(jsr|jmp) @(r\d+)", insn)
        if m:
            callee = reg.get(m.group(2))
            if i + 1 < len(code):
                track(code[i + 1])
            args = []
            for r in ("r4", "r5", "r6", "r7"):
                if r not in fresh:
                    break
                args.append(fresh[r])
            out.append(("call", callee, args))
            for r in range(8):
                reg.pop("r%d" % r, None)
            fresh.clear()
            reg["r0"] = "result"
            i += 2
            continue
        track(insn)
        m = re.match(r"mov\.l 0x[0-9a-f]+,(r\d+)$", insn)
        if m and reg[m.group(1)] == 0xffff and "r4" not in insn and "r6" not in insn:
            loaded = True
        i += 1
    return out


def camel(text):
    return "".join(w[0].upper() + w[1:] for w in re.split(r"[_\W]+", text) if w)


def lower(name):
    name = re.sub(r"^(const )?(CHB|CG|C(?=[A-Z])|S(?=[A-Z]))", "", name)
    return name[0].lower() + name[1:]


def parameters(signature):
    inner = signature[signature.index("(") + 1:signature.rindex(")")]
    return [re.match(r"(.*?)\w+$", p.strip()).group(1).strip() for p in inner.split(",") if p.strip() and p.strip() != "void"]


class Unit:
    def __init__(self, prefix, given, fields):
        self.prefix, self.names, self.taken, self.decl, self.used, self.types = prefix, {}, set(), [], [], set()
        self.calls, self.given, self.fields = dict(CALLS), {}, fields
        for address, text in given.items():
            if "(" in text:
                self.calls[address] = text
            else:
                self.given[address] = text.rsplit(" ", 1)

    def unique(self, name):
        n, k = name, 2
        while n in self.taken:
            n, k = "%s%d" % (name, k), k + 1
        self.taken.add(n)
        return n

    def text(self, address, name=None):
        if address not in self.names:
            s = text_at(address)
            self.names[address] = self.unique(name or "text" + (self.member(s) or "Empty"))
            self.decl.append('extern const char %s[] __asm__("%s_%08x");' % (self.names[address], "s", address))
        return self.names[address]

    def member(self, s):
        if self.prefix and s.startswith(self.prefix):
            return camel(s[len(self.prefix):])
        return camel("_".join(s.split("_")[-2:]) if s.count("_") > 3 else s)[:60]

    def data(self, address, kind, name):
        if address not in self.names:
            if address in self.given:
                kind, name = self.given[address]
            self.names[address] = self.unique(name)
            self.types.add(kind.replace("const ", ""))
            self.decl.append('extern %s%s __asm__("d_%08x");' % (kind if kind.endswith("*") else kind + " ", self.names[address], address))
        return self.names[address]

    def place(self, address, kind, name):
        for base, (k, n) in self.given.items():
            m = re.match(r"(\w+)\[(\d+)\]$", n)
            fields = self.fields.get(k)
            size = 4 * int(m.group(2)) if m else 4 * len(fields) if fields else 0
            if base <= address < base + size:
                label = m.group(1) if m else n
                if base not in self.names:
                    self.names[base] = self.unique(label)
                    self.decl.append('extern %s %s __asm__("d_%08x");' % (k, n, base))
                return "%s[%d]" % (label, (address - base) // 4) if m else "%s.%s" % (label, fields[(address - base) // 4])
        return self.data(address, kind, name)

    def function(self, address, name, kind):
        if address not in self.names:
            self.names[address] = self.unique(self.given[address][1] if address in self.given else name)
            self.decl.append('%s%s() __asm__("FUN_%08x");' % (re.match(r"typedef (.*?)\(", kind).group(1), self.names[address], address))
        return self.names[address]

    def call(self, callee, args):
        if callee not in self.calls:
            sys.exit("unknown call %08x(%s)" % (callee, ", ".join("%x" % v if isinstance(v, int) else v for v in args)))
        signature = self.calls[callee]
        if callee not in self.used:
            self.used.append(callee)
        name, wanted = re.match(r".*?(\w+)\(", signature).group(1), parameters(signature)
        if len(args) < len(wanted):
            sys.exit("%s has %d arguments, read %s" % (name, len(wanted), args))
        args, out = args[:len(wanted)], []
        texts = [text_at(a) for a, t in zip(args, wanted) if t == "const char *" and a != "result"]
        about = self.member(texts[0]) if texts else ""
        if callee == 0x0807c028:
            about = camel(texts[1] if " " not in texts[1] and texts[1] and len(texts[1]) < len(texts[0]) else texts[0])
            self.request = about
        elif callee in (0x0807b720, 0x0807b6ec):
            about = self.request + camel(texts[0])
        for k, (a, t) in enumerate(zip(args, wanted)):
            if a == "result":
                out.append(self.result)
            elif t == "const char *":
                role = {0x0807c028: ["", "", "name", "help"][k] + about}.get(callee)
                out.append(self.text(a, role))
            elif t in FUNCTION_TYPES:
                role = {"RequestHandler": "handle", "CreateEvent": "create"}.get(t, t[0].lower() + t[1:])
                out.append(self.function(a, role + about, FUNCTION_TYPES[t]))
                self.types.add(t)
            elif t.endswith("*"):
                kind = t[:-1].strip()
                if callee in (0x080795a8, 0x08079644):
                    label = "trace" + about
                elif name.startswith("construct") and name.endswith("Range"):
                    label = lower("C" + name[9:]) + str(1 + sum(n.startswith(lower("C" + name[9:])) for n in self.taken))
                else:
                    label = lower(kind) + about
                out.append("&" + self.data(a, kind, label))
            else:
                out.append(str(a - (1 << 32) if a >= 1 << 31 and t == "int" else a) + ("u" if a > 0x7fffffff and t == "unsigned" else ""))
        return "%s(%s)" % (name, ", ".join(out))


def write(form, address, function, prefix, out, words):
    guard = {"grouped": "    if (int c = g)", "each": "    if (int now = priority == 0xffff && initialize == %s)"}[form]
    return build(form, guard, address, function, prefix, out, words)


def main():
    if sys.argv[1] == "-e":
        for address in sys.argv[2:]:
            print(address)
            for event in events(address):
                print("   ", " ".join("(" + ", ".join("%x" % v if isinstance(v, int) else v for v in part) + ")" if isinstance(part, list)
                                     else "%x" % part if isinstance(part, int) else str(part) for part in event))
        return
    forms = [w[5:] for w in sys.argv[5:] if w.startswith("form=")] or ["each", "grouped"]
    sys.argv[5:] = [w for w in sys.argv[5:] if not w.startswith("form=")]
    for form in forms:
        write(form, *sys.argv[1:5], sys.argv[5:])
        sys.stdout.flush()
        if subprocess.run([sys.executable, os.path.join(ROOT, "tools/clscheck.py"), sys.argv[4]]).returncode == 0:
            return
    sys.exit(1)


def build(form, guard, address, function, prefix, out, words):
    given, includes, structs, flags = {}, [], [], CFLAGS
    for word in words:
        key, text = word.split("=", 1)
        if key == "include":
            includes.append(text)
        elif key == "struct":
            structs.append("struct " + text)
        elif key == "flag":
            flags += " " + text
        else:
            given[int(key, 16)] = text
    for header in includes:
        for kind, name, at in re.findall(r'^extern (.*?)(\w+)(?:\[\w*\])? __asm__\("d_(\w+)"\);', open(os.path.join(os.path.dirname(out), header)).read(), re.M):
            given[int(at, 16)] = kind.strip() + " " + name
    unit = Unit(prefix, given, {re.match(r'struct (\w+)', t).group(1): re.findall(r'(\w+);', t) for t in structs})
    shared = {}
    for header in includes:
        for kind, name, at in re.findall(r'^extern (.*?)(\w+)(?:\[\w*\])? __asm__\("d_(\w+)"\);', open(os.path.join(os.path.dirname(out), header)).read(), re.M):
            shared[int(at, 16)] = name
            unit.names[int(at, 16)] = name
            unit.taken.add(name)
    body, pending, declared, mode, block, inner, constructed, finished = [], [], set(), "starting", None, False, [], set()
    placement = False

    def assign(var, expression):
        body.append("    %s%s = %s;" % ("" if var in declared else "int ", var, expression))
        declared.add(var)

    def close():
        nonlocal block, inner
        if block:
            head = guard % (1 if mode == "starting" else 0) if form == "each" else guard
            if len(block) == 1:
                body.extend([head] + ["        " + s for s in block[0].split("\n")])
            else:
                body.append(head + " {")
                body.extend("        " + s for statement in block for s in statement.split("\n"))
                body.append("    }")
        block, inner = None, False

    def add(statement):
        if inner:
            head, tail = block[-1].rsplit("\n", 1)
            block[-1] = head + "\n    " + statement + "\n" + tail
        else:
            block.append(statement)

    todo = events(address)
    for n, event in enumerate(todo):
        if event[0] == "limit":
            close()
            if "first" in declared and form == "grouped":
                body.append("    k = 0xffff;")
        elif event[0] in ("first", "starting", "stopping"):
            close()
            if event[0] != "first":
                mode = event[0]
            pending.append((event[0], {"first": "priority == k", "starting": "initialize == 1", "stopping": "initialize == 0"}[event[0]]))
        elif event[0] == "guard":
            close()
            for var, expression in pending if form == "grouped" else []:
                assign(var, expression)
            if pending and form == "grouped":
                assign("g", "first & " + mode)
            pending, block = [], []
        elif event[0] == "unknown":
            print("not understood:", event[1])
        elif event[0] == "count":
            name = unit.data(event[1], "long long", "sharedCount")
            block.append("if (++%s == 1) {\n}" % name)
            inner = True
        elif event[0] == "uncount":
            name = unit.data(event[1], "long long", "sharedCount")
            block.append(("if (--%s == 0) {\n}" if event[2] else "--%s;") % name)
            inner = event[2]
        elif event[0] == "store":
            if event[3] == EMPTY_STRING:
                add("new (&%s) CHBString;" % unit.data(event[2], "CHBString", "defaultString"))
                placement = True
            elif event[3] == "result":
                last = body.pop() if not block else block.pop()
                (body if not block and last.startswith("    ") else block).append(
                    re.sub(r"^(\s*)", lambda m: m.group(1) + unit.place(event[2], "int", "result") + " = ", last))
            else:
                base = next((b for b in (event[2], event[2] - 4) if b in unit.names and b in shared), None)
                if base is None:
                    target = unit.place(event[2], {"l": "int", "w": "short", "b": "char", "d": "double"}[event[1]], "value")
                else:
                    target = unit.names[base] + (".m_first" if base == event[2] else ".m_second")
                value = event[3]
                if isinstance(value, int) and value >= DATA and any(low <= value < low + size for low, offset, size in segments):
                    value = "(int)" + unit.data(value, "const char", "vtable")
                    unit.decl[-1] = unit.decl[-1].replace(" __asm__", "[] __asm__")
                add("%s = %s;" % (target, value))
        else:
            if "result" in event[2]:
                unit.result = block.pop()[:-1]
            add(unit.call(event[1], event[2]) + ";")
            if event[1] == 0x080795a8:
                constructed.append(event[2][0])
            elif event[1] == 0x08079644:
                finished.add(event[2][0])
    close()
    classes = set()
    for callee in unit.used:
        for t in parameters(unit.calls[callee]):
            if t.endswith("*") and t not in ("const char *", "void *", "const void *"):
                classes.add(t[:-1].replace("const", "").strip())
            elif t in FUNCTION_TYPES:
                unit.types.add(t)
        m = re.match(r"(\w+) \*", unit.calls[callee])
        if m and m.group(1) not in ("const", "void", "char"):
            classes.add(m.group(1))
    lines = ["/* cflags: %s */" % flags]
    for kind in sorted(classes & set(KNOWN_TYPES)):
        lines.append('#include "%s"' % KNOWN_TYPES[kind])
    lines += ['#include "%s"' % h for h in includes]
    declared_types = "\n".join(open(os.path.join(os.path.dirname(out), h)).read() for h in includes)
    if placement and '#include "CHBString.h"' not in lines:
        lines.insert(1, '#include "CHBString.h"')
    if placement:
        lines += ["", "inline void *operator new(unsigned, void *place) throw()", "{", "    return place;", "}"]
    lines += [""] + ["%s %s;" % ("struct" if c == "CEvTime" else "class", c) for c in sorted(classes - set(KNOWN_TYPES) - set(unit.fields)) if not re.search(r"(class|struct) %s\b" % c, declared_types)]
    for t in structs:
        head, inner = t.split(" { ")
        lines += ["", head + " {"] + ["    " + f.strip() + ";" for f in inner.split(";") if f.strip(" }")] + ["};", ""]
    lines += [FUNCTION_TYPES[t] for t in sorted(unit.types & set(FUNCTION_TYPES))] + [""]
    lines += ['%s __asm__("FUN_%08x");' % (unit.calls[c], c) for c in unit.used]
    lines += [""] + unit.decl + ["", 'void %s(int initialize, int priority) __asm__("FUN_%s");' % (function, address), "",
                               "void %s(int initialize, int priority)" % function, "{"] + ["    int k = 0xffff;"] * (form == "grouped") + body + ["}"]
    lines = [l for i, l in enumerate(lines) if l or lines[i - 1]]
    open(out, "w").write("\n".join(lines) + "\n")


if __name__ == "__main__":
    main()
