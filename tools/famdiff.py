#!/usr/bin/env python3
"""famdiff.py <variants.txt> <n>: clsdiff of variant n of a famtry variants file."""
import subprocess
import sys

parts = open(sys.argv[1]).read().split("//---\n")
open("out/famdiff.cc", "w").write(parts[0] + parts[1 + int(sys.argv[2])])
here = __import__("os").path.dirname(__import__("os").path.abspath(__file__))
sys.exit(subprocess.call([sys.executable, here + "/clsdiff.py", "out/famdiff.cc"]))
