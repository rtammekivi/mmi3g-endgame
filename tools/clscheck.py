#!/usr/bin/env python3
"""Compile an MMI3GApplication class source as a split object would be (cflags and asmtree-syms comments) and compare
every function that gets an address with the firmware bytes. Library functions built from upstream source are called
by their name. Functions without an address are dropped, as the build does. Exits nonzero unless all match; -s FILE
writes the renamed assembly (for leafdrop.py)."""
import argparse
import os
import re
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import liftstraight as ls
import splitfuncs
from classdb import fw, off


def library():
    layout = os.path.join(os.path.dirname(os.path.abspath(__file__)), "../layout/MMI3GApplication.hnav.")
    byaddress = {line.split()[1] for line in open(layout + "jpegsyms") if line.strip()}
    named = {}
    for line in open(layout + "placement"):
        obj, sec, addr = line.split()
        if sec.startswith(".text.") and addr not in byaddress:
            named[("pngz_" if obj.startswith("pngz_") else "") + sec[6:]] = "FUN_" + addr
    return named


def check(src, keep=None, verbose=True):
    text = open(src).read()
    m = re.search(r"^/\* (?:asmtree-)?cflags: (.*) \*/$", text, re.M)
    flags = m.group(1).split() if m else []
    cc = {"-gcc=2.95": "GCC_2_95_3", "-gcc=3.3": "GCC_3_3_5"}.get(next((f for f in flags if f.startswith("-gcc=")), ""),
                                                                   "GCC_3_4_4")
    flags = [f for f in flags if not f.startswith("-gcc=")]
    m = re.search(r"/\* asmtree-syms: (.*?) \*/", text)
    syms = {}
    for kv in (m.group(1).split() if m else []):
        k, v = kv.split("=")
        a = int(v, 16)
        syms[k] = ("FUN_%08x" if a < 0x093caf60 else "d_%08x") % a
    g = os.environ[cc] + "/gcc"
    with tempfile.TemporaryDirectory() as tmp:
        res = subprocess.run([g + "/xgcc", "-B" + g + "/", "-m4", "-ml", "-fno-leading-underscore",
                              "-I" + os.path.dirname(src)] + flags + ["-ffunction-sections", "-S", "-o", tmp + "/c.s", src],
                             capture_output=True, text=True)
        if res.returncode:
            if verbose:
                print(res.stderr[:3000])
            return False
        s = open(tmp + "/c.s").read().replace(".gnu.linkonce.t.", ".text.")
        if any(k.startswith(".LC") for k in syms):
            s = splitfuncs.drop_bound_literals(s, syms)
        if syms:
            s = re.sub(r"(?<![\w$])(" + "|".join(map(re.escape, syms)) + r")\b", lambda r: syms[r.group(1)], s)
            s = re.sub(r"^\t\.(?:local|comm)\t(?:" + "|".join(sorted(set(syms.values()))) + r")\b.*\n", "", s, flags=re.M)
        s = s.replace(".section\t.FUN_", ".section\t.text.FUN_")
        if keep:
            open(keep, "w").write(s)
        lib = library()
        byaddr = {v: k for k, v in lib.items()}
        called = sorted({n for n in re.findall(r"\bFUN_[0-9a-f]{8}\b", s) if n in byaddr})
        if called:
            if verbose:
                print("%s: call library functions by name: %s" % (src, " ".join("%s=%s" % (n, byaddr[n]) for n in called)))
            return False
        s = re.sub(r"^(\t\.long\t)(\w+)$", lambda r: r.group(1) + lib.get(r.group(2), r.group(2)), s, flags=re.M)
        open(tmp + "/r.s", "w").write(s)
        subprocess.run(["sh4-unknown-linux-gnu-as", "-little", "--isa=sh4", "-o", tmp + "/r.o", tmp + "/r.s"], check=True)
        secs = ls.sections(tmp + "/r.o", "sh4-unknown-linux-gnu-objdump")
    good = bad = 0
    for n in re.findall(r"\.section\t\.text\.(FUN_[0-9a-f]{8}),", s):
        a = int(n[4:], 16)
        got = secs.get(n)
        want = fw[off(a):off(a) + len(got) + 2] if got else b""
        if got is not None and (ls.same(got, want) or got == want[:len(got)]):
            good += 1
        else:
            bad += 1
            if verbose:
                print("differs:", n)
    if verbose:
        print("%s: %d of %d match" % (src, good, good + bad))
    return bad == 0 and good > 0


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("-s")
    ap.add_argument("src")
    a = ap.parse_args()
    sys.exit(0 if check(a.src, a.s) else 1)


if __name__ == "__main__":
    main()
