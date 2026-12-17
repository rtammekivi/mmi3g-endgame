#!/usr/bin/env python3
"""j2c tests: each src/j2c/tests/<Name>.java runs on the host JDK and translated by j2c; stdout and exit code must match.
Run inside `nix develop`. One line per test; logs in out/j2c/<Name>/."""
import argparse
import concurrent.futures
import glob
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TESTS = os.path.join(ROOT, "src/j2c/tests")
RT = os.path.join(ROOT, "src/j2c/rt")
JNI_H = os.path.join(ROOT, "src/libsysutil/include")
OUT = os.path.join(ROOT, "out/j2c")
LIB = os.path.join(ROOT, "out/lsd/orig.jar")
JDK14 = os.environ.get("SUN_JDK_1_4_2", "")
JAVAC = ["java", "-cp", os.path.join(JDK14, "lib/tools.jar"), "com.sun.tools.javac.Main", "-nowarn", "-g",
         "-source", "1.2", "-target", "1.1", "-bootclasspath", LIB + ":" + os.path.join(JDK14, "jre/lib/rt.jar")]
CFLAGS = ["-O1", "-g", "-std=gnu99", "-fwrapv", "-fno-strict-aliasing", "-Wno-unused-label"]


def run(cmd, log, timeout=120, **kw):
    with open(log, "w") as f:
        p = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=timeout, **kw)
        f.write(p.stdout.decode("utf-8", "replace"))
    return p.returncode


def one(name):
    d = os.path.join(OUT, name)
    classes = os.path.join(d, "classes")
    os.makedirs(classes, exist_ok=True)
    if run(JAVAC + ["-d", classes, os.path.join(TESTS, name + ".java")], os.path.join(d, "javac.log")):
        return "ERROR %s: javac (see %s/javac.log)" % (name, d)
    try:
        ref = subprocess.run(["java", "-cp", classes, name], stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                             timeout=60)
    except subprocess.TimeoutExpired:
        return "ERROR %s: JDK run timed out" % name
    with open(os.path.join(d, "expected.txt"), "wb") as f:
        f.write(ref.stdout)
    if run([sys.executable, os.path.join(ROOT, "tools/j2c.py"), "--cp", classes + ":" + LIB, "--main", name,
            "--out", d], os.path.join(d, "j2c.log")):
        return "ERROR %s: translate (see %s/j2c.log)" % (name, d)
    exe = os.path.join(d, "a.out")
    if run(["gcc"] + CFLAGS + ["-I" + RT, "-I" + d, "-I" + JNI_H] + glob.glob(os.path.join(RT, "*.c")) +
           glob.glob(os.path.join(d, "gen*.c")) + [os.path.join(d, "jni_fake.c"), "-lm", "-lz", "-pthread", "-ldl",
                                                    "-rdynamic", "-o", exe], os.path.join(d, "cc.log"), timeout=600):
        return "ERROR %s: cc (see %s/cc.log)" % (name, d)
    try:
        got = subprocess.run([exe], stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=60)
    except subprocess.TimeoutExpired:
        return "ERROR %s: native run timed out" % name
    with open(os.path.join(d, "actual.txt"), "wb") as f:
        f.write(got.stdout)
    with open(os.path.join(d, "stderr.txt"), "wb") as f:
        f.write(got.stderr)
    if got.stdout != ref.stdout:
        a, b = ref.stdout.decode("utf-8", "replace").split("\n"), got.stdout.decode("utf-8", "replace").split("\n")
        for i in range(max(len(a), len(b))):
            x = a[i] if i < len(a) else "<eof>"
            y = b[i] if i < len(b) else "<eof>"
            if x != y:
                return "FAIL %s: line %d: expected %r got %r%s" % (name, i + 1, x[:80], y[:80],
                                                                  " (rc %d)" % got.returncode if got.returncode else "")
    if got.returncode != ref.returncode:
        return "FAIL %s: exit %d, JDK %d: %s" % (name, got.returncode, ref.returncode,
                                                 got.stderr.decode("utf-8", "replace").strip().split("\n")[-1][:100])
    return "PASS %s" % name


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("names", nargs="*")
    ap.add_argument("-j", type=int, default=os.cpu_count())
    a = ap.parse_args()
    names = a.names or sorted(os.path.basename(f)[:-5] for f in glob.glob(os.path.join(TESTS, "*.java")))
    fails = 0
    with concurrent.futures.ThreadPoolExecutor(a.j) as ex:
        for r in ex.map(one, names):
            print(r, flush=True)
            fails += not r.startswith("PASS")
    print("%d/%d passed" % (len(names) - fails, len(names)))
    sys.exit(1 if fails else 0)


if __name__ == "__main__":
    main()
