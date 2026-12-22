#!/usr/bin/env python3
"""Static initializer of a presentation controller unit (trace infos, request and parameter infos, CEvTime copies) as C++:
genstaticreg.py <address> <function name> <trace name prefix> <out.cc> [<data address>=<name> ...]
Calls, arguments and the points where the guard conditions are recomputed are read from the firmware, so groups of more than ten
come out as the compiler made them. Prints the clscheck result; a call it does not know stops it. Run in nix develop."""
import os
import re
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BIN = os.path.join(ROOT, "firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41/mnt/ifs-root/usr/apps/MMI3GApplication")
BODIES = os.path.join(ROOT, "layout/MMI3GApplication.hnav.bodies")
CFLAGS = "-gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb"
TRACE_INIT, TRACE_FINI = 0x080795a8, 0x08079644
REQUEST_INIT, REQUEST_FINI = 0x0807c028, 0x0807c174
PARAMETER_INIT, PARAMETER_FINI = 0x0807b720, 0x0807b794
TIME_COPY, TIME_FINI = 0x08084d7e, 0x08084da2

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
    data = read(address, 400)
    if b"\0" not in data:
        return None
    data = data[:data.index(b"\0")]
    if len(data) >= 2 and all(32 <= c < 127 for c in data):
        return data.decode()
    return None


def instructions(address):
    out, inside = [], False
    for line in open(BODIES):
        part = line.split()
        if part[0] == "F":
            inside = part[1] == address
        elif part[0] == "R" and inside:
            dump = subprocess.run([sys.executable, os.path.join(ROOT, "tools/disasm.py"), BIN, part[1], part[2]],
                                  capture_output=True, text=True, check=True).stdout
            for row in dump.splitlines():
                col = row.split("\t")
                if len(col) >= 3:
                    out.append(" ".join(col[2:]).split("!")[0].strip())
    return out


def events(address):
    code, out, reg, fresh = instructions(address), [], {}, {}

    def track(insn):
        m = re.match(r"mov\.l 0x([0-9a-f]+),(r\d+)", insn)
        if m:
            reg[m.group(2)] = fresh[m.group(2)] = struct.unpack("<I", read(int(m.group(1), 16), 4))[0]
            return
        m = re.match(r"mov\.w 0x([0-9a-f]+),(r\d+)", insn)
        if m:
            reg[m.group(2)] = fresh[m.group(2)] = struct.unpack("<h", read(int(m.group(1), 16), 2))[0]
            return
        m = re.match(r"mov #(-?\d+),(r\d+)", insn)
        if m:
            reg[m.group(2)] = fresh[m.group(2)] = int(m.group(1))

    i = 0
    while i < len(code):
        insn, following = code[i], code[i + 1:i + 3]
        if re.match(r"cmp/eq r\d+,r\d+", insn) and any(n.startswith("movt") for n in following):
            out.append(("first",))
        elif insn == "cmp/eq #1,r0":
            out.append(("starting",))
        elif re.match(r"tst (r\d+),\1", insn) and any(n.startswith("movt") for n in following) \
                and not following[0].startswith(("bt", "bf")):
            out.append(("stopping",))
        m = re.match(r"(jsr|jmp) @(r\d+)", insn)
        if m:
            if i + 1 < len(code):
                track(code[i + 1])
            args = []
            for r in ("r4", "r5", "r6", "r7"):
                if r not in fresh:
                    break
                args.append(fresh[r])
            out.append(("call", reg[m.group(2)], args))
            fresh = {}
            i += 2
            continue
        track(insn)
        i += 1
    return out


def camel(text):
    return "".join(w[0].upper() + w[1:] for w in re.split(r"[_\W]+", text) if w)


def main():
    address, function, prefix, out = sys.argv[1:5]
    given = dict((int(a.split("=")[0], 16), a.split("=")[1]) for a in sys.argv[5:])
    decl, names, texts, body, pending, declared, request = [], {}, {}, [], [], set(), {}
    mode = ["starting"]

    def unique(name, taken):
        while name in taken:
            name += "_"
        return name

    def text(a, kind="text"):
        if a not in texts:
            s = text_at(a)
            texts[a] = unique(kind + camel(s[len(prefix):] if s.startswith(prefix) else s), texts.values())
            decl.append('extern const char %s[] __asm__("s_%08x");' % (texts[a], a))
        return texts[a]

    def data(a, kind, name):
        if a not in names:
            names[a] = unique(name, names.values())
            decl.append('extern %s %s __asm__("d_%08x");' % (kind, names[a], a))
        return names[a]

    def flush():
        if not pending:
            return
        for var, expr in pending:
            body.append("    %s%s = %s;" % ("" if var in declared else "int ", var, expr))
            declared.add(var)
        body.append("    %sg = first & %s;" % ("" if "g" in declared else "int ", mode[0]))
        declared.add("g")
        del pending[:]

    order, finished = [], set()
    for event in events(address):
        if event[0] == "first":
            pending.append(("first", "priority == k"))
        elif event[0] == "starting":
            pending.append(("starting", "initialize == 1"))
        elif event[0] == "stopping":
            mode[0] = "stopping"
            pending.append(("stopping", "initialize == 0"))
        else:
            flush()
            callee, a = event[1], event[2]
            if callee == TRACE_INIT:
                n = camel(text_at(a[1])[len(prefix):] if text_at(a[1]).startswith(prefix) else text_at(a[1]))
                call = "traceInfoInit(&%s, %s);" % (data(a[0], "const CHBTraceInfo", "trace" + n), text(a[1]))
                order.append(a[0])
            elif callee == TRACE_FINI:
                call = "traceInfoFini(&%s);" % names[a[0]]
                finished.add(a[0])
            elif callee == REQUEST_INIT:
                n = request[a[0]] = camel(text_at(a[3]))
                if a[1] not in names:
                    names[a[1]] = unique("handle" + n, names.values())
                    decl.append('void %s() __asm__("FUN_%08x");' % (names[a[1]], a[1]))
                call = "requestInfoInit(&%s, %s, %s, %s);" % (data(a[0], "CRequestInfo", "info" + n), names[a[1]],
                                                             text(a[2], "traceText"), text(a[3]))
            elif callee == REQUEST_FINI:
                call = "requestInfoFini(&%s);" % names[a[0]]
            elif callee == PARAMETER_INIT:
                n = request[a[1]] + camel(text_at(a[2]))
                call = "parameterInfoInit(&%s, &%s, %s, %d);" % (data(a[0], "CParameterInfo", "info" + n), names[a[1]],
                                                                 text(a[2]), a[3])
            elif callee == PARAMETER_FINI:
                call = "parameterInfoFini(&%s);" % names[a[0]]
            elif callee == TIME_COPY:
                call = "evTimeCopy(&%s, &%s);" % (data(a[0], "CEvTime", given[a[0]]), data(a[1], "const CEvTime", given[a[1]]))
            elif callee == TIME_FINI:
                call = "evTimeFini(&%s);" % names[a[0]]
            else:
                sys.exit("unknown call %08x(%s)" % (callee, ", ".join("%x" % v for v in a)))
            body += ["    if (int c = g)", "        " + call]
    for a in reversed(order):
        if a not in finished and mode[0] == "stopping":
            body += ["    if (int c = g)", "        traceInfoFini(&%s);" % names[a]]
    lines = ["/* cflags: %s */" % CFLAGS, '#include "CHBTrace.h"', "", "struct CEvTime;", "class CRequestInfo;", "class CParameterInfo;",
             "typedef void (*RequestHandler)();", "",
             'void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");',
             'void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");',
             'void requestInfoInit(CRequestInfo *info, RequestHandler handler, const char *trace, const char *name) __asm__("FUN_0807c028");',
             'void requestInfoFini(CRequestInfo *info) __asm__("FUN_0807c174");',
             'void parameterInfoInit(CParameterInfo *info, CRequestInfo *request, const char *name, int direction) __asm__("FUN_0807b720");',
             'void parameterInfoFini(CParameterInfo *info) __asm__("FUN_0807b794");',
             'void evTimeCopy(CEvTime *time, const CEvTime *from) __asm__("FUN_08084d7e");',
             'void evTimeFini(CEvTime *time) __asm__("FUN_08084da2");', ""]
    used = "\n".join(body)
    lines = [l for l in lines if not l.startswith("void ") or l.split("(")[0].split()[-1] + "(" in used]
    if "evTime" not in used:
        lines.remove("struct CEvTime;")
    if "requestInfo" not in used:
        lines = [l for l in lines if l not in ("class CRequestInfo;", "class CParameterInfo;", "typedef void (*RequestHandler)();")]
    lines = [l for i, l in enumerate(lines) if l or (i and lines[i - 1])]
    lines += decl + ["", 'void %s(int initialize, int priority) __asm__("FUN_%s");' % (function, address), "",
                     "void %s(int initialize, int priority)" % function, "{", "    int k = 0xffff;"] + body + ["}"]
    open(out, "w").write("\n".join(lines) + "\n")
    subprocess.run([sys.executable, os.path.join(ROOT, "tools/clscheck.py"), out])


main()
