#!/usr/bin/env python3
"""famtry.py <variants.txt>: the text before the first `//---` line is a shared head, each later block is one
variant (one function, same FUN symbol). Compiles head+variant, prints the first matching variant per symbol,
or the count of differing variants; with a second argument the head and the passing variants are written there.
Run in nix develop."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ""))
import clscheck

parts = open(sys.argv[1]).read().split("//---\n")
head, vars_ = parts[0], parts[1:]
done = {}
out = [head]
for i, v in enumerate(vars_):
    sym = re.search(r'__asm__\("(FUN_[0-9a-f]{8})"\)', v)
    sym = sym.group(1) if sym else "?"
    if sym in done:
        continue
    open("out/famtry.cc", "w").write(head + v)
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check("out/famtry.cc", None, True)
    t = buf.getvalue()
    if "differs" not in t and "error" not in t and "0 of" not in t:
        done[sym] = i
        print("OK", sym, "variant", i)
        out.append(v)
    elif "error" in t:
        print("ERR", sym, "variant", i, t.strip().split("\n")[0][:200])
print("passed", len(done), "of", len(set(re.findall(r'__asm__\("(FUN_[0-9a-f]{8})"\)', "".join(vars_)))))
if len(sys.argv) > 2:
    open(sys.argv[2], "w").write("".join(out))
