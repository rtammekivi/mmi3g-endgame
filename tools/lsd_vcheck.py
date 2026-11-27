"""Single src/lsd and src/lsd-harman files compiled and taken through the jxe --vendor class rewrites, then compared with the original
classes instruction by instruction, member order included; "same" here is a class that romizes equal to the image.
Needs out/lsd/lsd.jar from build.
usage: lsd_vcheck.py [-d] [-m] src/lsd[-harman]/....java ...   (-d unified diff, -m differing methods with scores)"""
import difflib
import os
import re
import shutil
import subprocess
import sys
import tempfile
import zipfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lsd
import jxe_peephole as jp

def raw(jar, names):
    p = subprocess.run(["javap", "-c", "-p", "-cp", jar] + [n.replace("/", ".") for n in names], capture_output=True, text=True)
    out, cur = {}, None
    for l in p.stdout.splitlines():
        if not l.startswith(" ") and l.endswith("{"):
            cur = []
            out[len(out)] = cur
        if cur is not None:
            l = re.sub(r"#\d+(,\s*\d+)?\s*", "", l)
            l = re.sub(r"\s+//\s+", " ", l)
            cur.append(l.rstrip())
    res = {}
    def renum(body):
        out, meth = [], []
        def flush():
            idx = {}
            k = 0
            for l in meth:
                m = re.match(r"^\s+(\d+): [a-z]", l)
                if m:
                    idx[int(m.group(1))] = k; k += 1
            T = lambda x: "L%s" % idx.get(int(x), "?" + x)
            for l in meth:
                m = re.match(r"^\s+(\d+): ([a-z]\S*)(.*)$", l)
                if m:
                    op, rest = m.group(2).replace("ldc_w", "ldc").replace("goto_w", "goto"), m.group(3)
                    if re.match(r"^(if|goto|jsr)", op):
                        rest = re.sub(r"(\d+)", lambda q: T(q.group(1)), rest, count=1)
                    out.append("%d: %s%s" % (idx[int(m.group(1))], op, rest))
                    continue
                m = re.match(r"^(\s+)(-?\d+|default): (\d+)$", l)
                if m:
                    out.append("%s%s: %s" % (m.group(1), m.group(2), T(m.group(3)))); continue
                m = re.match(r"^\s+(\d+)\s+(\d+)\s+(\d+)\s+(.*)$", l)
                if m:
                    out.append("exc %s %s %s %s" % (T(m.group(1)), T(m.group(2)), T(m.group(3)), m.group(4))); continue
                out.append(l)
            meth.clear()
        for l in body:
            if re.match(r"^  \S", l):
                flush(); out.append(l)
            else:
                meth.append(l)
        flush()
        return out
    for i, n in enumerate(names):
        body = out.get(i, ["<missing>"])
        body = renum(body)
        res[n] = [re.sub(r"\b(Field|Method|InterfaceMethod) ([^\s./:]+|\"<init>\"|\"<clinit>\"):", lambda m: "%s %s.%s:" % (m.group(1), n, m.group(2)), l) for l in body]
    return res


def main():
    files = [lsd.rel(f) for f in sys.argv[1:] if f.endswith(".java")]
    show = "-d" in sys.argv[1:]
    methods = "-m" in sys.argv[1:]
    tmp = tempfile.mkdtemp()
    try:
        check(files, show, methods, tmp)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def split_methods(lines):
    out, cur = {}, None
    for l in lines:
        if re.match(r"^  \S", l):
            cur = l.strip()
            out[cur] = []
        elif cur is not None:
            out[cur].append(l)
    return out


def method_scores(a, b, strip):
    ma, mb = split_methods(a), split_methods(b)
    res = []
    for m in list(ma) + [m for m in mb if m not in ma]:
        x, y = ma.get(m, ["<missing>"]), mb.get(m, ["<missing>"])
        if x != y:
            k = sum(1 for l in difflib.unified_diff(strip(x), strip(y), lineterm="", n=0) if l[:1] in "+-") - 2
            res.append((m, max(k, 1)))
    return sorted(res, key=lambda r: r[1])


def check(files, show, methods, tmp):
    p = subprocess.run(lsd.JAVAC + ["-bootclasspath", lsd.ORIG + ":" + lsd.jdk_rt(), "-classpath", os.path.join(lsd.OUT, "stubs") + ":" + os.path.join(lsd.OUT, "lsd.jar"), "-d", tmp] + [lsd.src(f) for f in files], capture_output=True, text=True)
    if p.returncode:
        sys.exit(p.stdout + p.stderr)
    lsd.javac_late(files, os.path.join(lsd.OUT, "stubs") + ":" + os.path.join(lsd.OUT, "lsd.jar"), tmp)
    lsd.strip_debug(tmp)
    lsd.jsr_copies(tmp)
    jar = os.path.join(tmp, "a.jar")
    built = []
    with zipfile.ZipFile(jar, "w") as z:
        for d, _, fs in os.walk(tmp):
            for f in fs:
                if f.endswith(".class"):
                    n = os.path.relpath(os.path.join(d, f), tmp)
                    z.write(os.path.join(d, f), n); built.append(n[:-6])
    j2, j3, j5 = [os.path.join(tmp, x) for x in ("b.jar", "c.jar", "e.jar")]
    lsd.drop_miranda(jar, j2)
    lsd.class_literals_init_cause(j2, j3)
    javassist = os.path.join(lsd.JXE2JAR, "tools/foreach1_4/javassist-3.29.2-GA.jar")
    jc = os.path.join(lsd.OUT, "jxe-compact")
    if not os.path.exists(os.path.join(jc, "JxeCompact.class")):
        os.makedirs(jc, exist_ok=True)
        subprocess.run(["javac", "-nowarn", "-cp", javassist, "-d", jc, os.path.join(lsd.ROOT, "tools/JxeCompact.java")], check=True, capture_output=True)
    compact = os.path.join(tmp, "compact.jar")
    subprocess.run(["java", "-cp", javassist + os.pathsep + jc, "JxeCompact", j3, compact, lsd.member_order()], check=True, capture_output=True)
    cp = subprocess.run([sys.executable, os.path.join(lsd.ROOT, "tools/jxe_cporder.py"), compact, lsd.ORIG, j5, lsd.JXE], env=dict(os.environ, LSD_NAT_FIRST="1"), capture_output=True, text=True)
    if cp.returncode:
        sys.exit("cporder failed:\n" + cp.stdout[-3000:] + cp.stderr[-3000:])
    ref = zipfile.ZipFile(lsd.ORIG)
    names = set(ref.namelist())
    final = os.path.join(tmp, "f.jar")
    with zipfile.ZipFile(j5) as zi, zipfile.ZipFile(final, "w") as zo:
        for info in zi.infolist():
            d = zi.read(info.filename)
            if info.filename.endswith(".class"):
                k = info.filename[:-6]
                d = jp.rewrite(d)
            zo.writestr(info, d)
        built = [n[:-6] for n in zi.namelist() if n.endswith(".class")]
    if os.environ.get("LSD_VCHECK_KEEP"):
        shutil.copy(final, os.environ["LSD_VCHECK_KEEP"])
    outers = {n.split("$")[0] for n in built}
    want = sorted(n[:-6] for n in names if n.endswith(".class") and n[:-6].split("$")[0] in outers)
    a, b = raw(lsd.ORIG, want), raw(final, [n for n in want if n in built])
    same = 0
    for n in want:
        if n not in b:
            print("MISSING", n); continue
        if a[n] == b[n]:
            same += 1; print("same", n); continue
        strip = lambda ls: [re.sub(r"\bL\d+", "L", re.sub(r"^\d+: ", "", l)) for l in ls]
        score = sum(1 for l in difflib.unified_diff(strip(a[n]), strip(b[n]), lineterm="", n=0) if l[:1] in "+-") - 2
        score = max(score, 1)
        d = list(difflib.unified_diff(a[n], b[n], "orig/" + n, "ours/" + n, lineterm="", n=3))
        print("DIFF", n, score)
        if methods:
            for m, k in method_scores(a[n], b[n], strip):
                print("  %4d %s" % (k, m))
        if show:
            only = os.environ.get("LSD_VCHECK_METHOD")
            if only:
                ma, mb = split_methods(a[n]), split_methods(b[n])
                for m in ma:
                    if only in m and ma[m] != mb.get(m):
                        print("\n".join(difflib.unified_diff(ma[m], mb.get(m, []), m, m, lineterm="", n=2)))
            else:
                print("\n".join(d))
    for n in sorted(set(built) - set(want)):
        print("EXTRA", n)


if __name__ == "__main__":
    main()
