#!/usr/bin/env python3
import argparse
import collections
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import zipfile
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FW = os.environ.get("LSD_FW", "hnav")
TREE = re.search(r"^FW_TREE=(\S+)$", open(os.path.join(ROOT, "layout", FW + ".fw")).read(), re.M).group(1)
OTHER_SCREENS = "basic" if FW == "hnav" else "evolution"
JXE = os.path.join(ROOT, "firmware/%sifs-root_41/mnt/ifs-root/lsd/lsd.jxe" % TREE)
JXE2JAR_REPO = "https://github.com/luka-dev/jxe2jar.git"
JXE2JAR_REV = "367e99bee3c90e72de0de1edc1be0529258fd7f2"
JXE2JAR = os.path.join(ROOT, ".cache/jxe2jar")
OUT = os.path.join(ROOT, "out/lsd" if FW == "hnav" else "out/lsd-" + FW)
ORIG = os.path.join(OUT, "orig.jar")
UNLINKED = os.path.join(OUT, "unlinked.jar")
GEN = os.path.join(OUT, "gen")
PROCYON = os.path.join(OUT, "procyon")
SRC = os.path.join(ROOT, "src/lsd")
HARMAN = os.path.join(ROOT, "src/lsd-harman")
STUBS = os.path.join(ROOT, "src/lsd-stubs")
LSDSH = os.path.join(ROOT, "firmware/%sefs-system_41/lsd/lsd.sh" % TREE)
CLASSLIB = os.path.join(OUT, "lib.jar")
BLOBS = os.path.join(OUT, "ref/blobs")
REF = os.path.join(OUT, "ref/lsd")
LIBRARY = ("java/", "javax/", "com/ibm/", "org/osgi/", "fi/hybrid/", "de/dreisoft/")
STUB = re.compile(r"Decompilation failed|An error occurred while decompiling|This method could not be decompiled")
SUN_JDK_1_4_2 = os.environ.get("SUN_JDK_1_4_2", "")
SUN_JDK_1_5_0 = os.environ.get("SUN_JDK_1_5_0", "")
JAVAC = ["java", "-cp", os.path.join(SUN_JDK_1_4_2, "lib/tools.jar"), "com.sun.tools.javac.Main", "-nowarn", "-g", "-source", "1.2", "-target", "1.1", "-encoding", "UTF-8", "-Xmaxerrs", "100000", "-sourcepath", os.path.join(OUT, "nosrc")]
TARGETS = {"com/harmanbecker/dsi/base/DSILog.java": "1.4", "de/audi/tghu/fwhmi/IRootWindowImplWin.java": "1.2"}
JAVAC_1_5 = ("de/audi/tghu/navi/app/map/CtxCrosshairMap.java", "de/audi/tghu/navi/app/map/CtxScrollOnRoute.java")
UNWRITTEN_ABSTRACT = {
    "de/audi/atip/hmi/model/AbstractModel": {b"getModelType", b"isEmpty"},
    "de/audi/tghu/hmi/view/AbstractSpellerCharacterSet2": {b"getLength", b"isPositionEnabled"},
    "de/audi/tghu/hmi/view/AbstractSpellerCharacterSetEurope": {b"disableAll"},
    "de/audi/tghu/media/app/AbstractMediaSource": {b"getActiveContentType", b"isInitialised"},
    "de/audi/tghu/sdsmanager/app/SDSAdapter": {b"isSDSInactive", b"removeVideoContext", b"sendSDSEvent"},
}
def src(f):
    return os.path.join(HARMAN if os.path.exists(os.path.join(HARMAN, f)) else SRC, f)


def rel(path):
    path = os.path.abspath(path)
    return os.path.relpath(path, HARMAN if path.startswith(HARMAN + "/") else SRC)


def harman(f):
    return os.path.exists(os.path.join(HARMAN, f))


def javac_late(files, cp, out):
    """Sources the firmware compiled otherwise. javac 5 for the Harman code (src/lsd-harman): a wide iinc
    for `n += 256`, the exit goto kept after a synchronized block, a second checkcast for `(T)(e)`. A later target:
    1.4 stores the outer instance before the superclass constructor runs, 1.2 and later name a method by the
    receiver's type; the image keeps no class file version, so only those show."""
    late = [f for f in files if (harman(f) or f in JAVAC_1_5) and f not in TARGETS]
    if late:
        javac = [a if a != JAVAC[2] else os.path.join(SUN_JDK_1_5_0, "lib/tools.jar") for a in JAVAC]
        run(javac + ["-bootclasspath", CLASSLIB + ":" + jdk_rt(), "-classpath", cp + ":" + out, "-d", out] + [src(f) for f in late])
    for target in sorted(set(TARGETS.values())):
        late = [f for f in files if TARGETS.get(f) == target]
        if late:
            javac = [a if a != "1.1" else target for a in JAVAC]
            run(javac + ["-bootclasspath", CLASSLIB + ":" + jdk_rt(), "-classpath", cp + ":" + out, "-d", out] + [src(f) for f in late])


def strip_attrs(d, p, pool, out):
    n = struct.unpack_from(">H", d, p)[0]; p += 2
    kept = []
    for _ in range(n):
        ni, ln = struct.unpack_from(">HI", d, p)
        body = d[p + 6:p + 6 + ln]; p += 6 + ln
        name = pool[ni][1]
        if name in (b"SourceFile", b"LineNumberTable", b"LocalVariableTable"):
            continue
        if name == b"Code":
            q = 8 + struct.unpack_from(">I", body, 4)[0]
            q += 2 + 8 * struct.unpack_from(">H", body, q)[0]
            sub = bytearray(body[:q])
            strip_attrs(body, q, pool, sub)
            body = bytes(sub)
        kept.append(struct.pack(">HI", ni, len(body)) + body)
    out += struct.pack(">H", len(kept)) + b"".join(kept)
    return p


def strip_debug(classes):
    """The debug attributes of -g dropped, as the romizer's -nog does."""
    from jxe_cporder import read_pool
    for top, _, files in os.walk(classes):
        for f in files:
            if not f.endswith(".class"):
                continue
            path = os.path.join(top, f)
            d = open(path, "rb").read()
            pool, p = read_pool(d, 8)
            q = p + 6
            q += 2 + 2 * struct.unpack_from(">H", d, q)[0]
            out = bytearray(d[:q])
            for _ in range(2):
                n = struct.unpack_from(">H", d, q)[0]; out += d[q:q + 2]; q += 2
                for _ in range(n):
                    out += d[q:q + 6]
                    q = strip_attrs(d, q + 6, pool, out)
            strip_attrs(d, q, pool, out)
            if bytes(out) != d:
                open(path, "wb").write(out)


def jsr_copies(classes):
    """jsr subroutines expanded as the romizer does it; the exception tables are the ones jar2jxe itself writes for
    the same classes"""
    from jxe_peephole import jsr_class, code_tables
    with_jsr = []
    for d, _, files in os.walk(classes):
        for f in files:
            if not f.endswith(".class"):
                continue
            path = os.path.join(d, f)
            data = open(path, "rb").read()
            found = []
            new = jsr_class(data, found=found)
            if found:
                with_jsr.append(path)
            elif new != data:
                open(path, "wb").write(new)
    if not with_jsr:
        return
    import jar2jxe
    fetch_jxe2jar()
    work = tempfile.mkdtemp()
    try:
        os.makedirs(os.path.join(work, "in"))
        os.makedirs(os.path.join(work, "out"))
        with zipfile.ZipFile(os.path.join(work, "in", "jsr.jar"), "w") as z:
            for path in with_jsr:
                z.write(path, os.path.relpath(path, classes))
        rc = jar2jxe.run(["-q", "-le", "-noverify", "-nog", "-o", "\\out\\jsr", "\\in\\jsr.jar"],
                         {"\\in": os.path.join(work, "in"), "\\out": os.path.join(work, "out")})
        if rc:
            sys.exit("jar2jxe failed (%d) on the jsr classes" % rc)
        expanded = os.path.join(work, "expanded.jar")
        run([sys.executable, os.path.join(JXE2JAR, "src/jxe2jar.py"), os.path.join(work, "out", "jsr.jxe"), expanded], stdout=subprocess.DEVNULL)
        with zipfile.ZipFile(expanded) as z:
            for path in with_jsr:
                data = open(path, "rb").read()
                open(path, "wb").write(jsr_class(data, tables=code_tables(z.read(os.path.relpath(path, classes)))))
    finally:
        shutil.rmtree(work, ignore_errors=True)


def run(cmd, **kw):
    return subprocess.run(cmd, check=True, **kw)


def fetch_jxe2jar():
    head = subprocess.run(["git", "-C", JXE2JAR, "rev-parse", "HEAD"], capture_output=True, text=True).stdout.strip()
    if head == JXE2JAR_REV:
        return
    shutil.rmtree(JXE2JAR, ignore_errors=True)
    run(["git", "init", "-q", JXE2JAR])
    run(["git", "-C", JXE2JAR, "fetch", "-q", "--depth", "1", JXE2JAR_REPO, JXE2JAR_REV])
    run(["git", "-C", JXE2JAR, "checkout", "-q", "FETCH_HEAD"])


def gen(args):
    os.makedirs(OUT, exist_ok=True)
    if args.jar:
        shutil.copy(args.jar, ORIG)
    else:
        fetch_jxe2jar()
        run([sys.executable, os.path.join(JXE2JAR, "src/jxe2jar.py"), JXE, ORIG])
    if args.no_decompile:
        return
    run([sys.executable, "-I", os.path.join(ROOT, "tools/unlink.py"), ORIG, UNLINKED])
    shutil.rmtree(GEN, ignore_errors=True)
    run(["cfr", UNLINKED, "--outputdir", GEN, "--silent", "true"])
    shutil.rmtree(PROCYON, ignore_errors=True)
    run(["procyon", "--disable-foreach", "-o", PROCYON, UNLINKED], stdout=subprocess.DEVNULL)
    print("decompiled %s into %s (CFR) and %s (Procyon)" % (UNLINKED, GEN, PROCYON))


def java_files(top):
    for d, _, files in os.walk(top):
        for f in files:
            if f.endswith(".java"):
                yield os.path.relpath(os.path.join(d, f), top)


def class_names(jar):
    with zipfile.ZipFile(jar) as z:
        return sorted(n[:-6] for n in z.namelist() if n.endswith(".class"))


def jdk_rt():
    return os.path.join(SUN_JDK_1_4_2, "jre/lib/rt.jar")


def compile_stubs():
    out = os.path.join(OUT, "stubs")
    shutil.rmtree(out, ignore_errors=True)
    os.makedirs(out)
    run(JAVAC[:-1] + [SRC + ":" + HARMAN, "-bootclasspath", CLASSLIB + ":" + jdk_rt(), "-d", out] + [os.path.join(STUBS, f) for f in java_files(STUBS)])
    return out


def library(name):
    return name.startswith(LIBRARY)


def classlib(path=CLASSLIB):
    """Third-party libraries as shipped in lsd.jxe, used as is: IBM's J9 class library, the OSGi API,
    3SOFT's OSGi framework and Hybrid Graphics' renderer binding (out/lsd/ref/blobs). Their sources in src/lib are
    reference only."""
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with zipfile.ZipFile(path, "w", zipfile.ZIP_DEFLATED) as zo:
        for name in entries():
            if name.endswith(".class") and library(name):
                zo.writestr(entry_info(name), blob(name))
    return path


def esc(b):
    return b.decode("latin-1").encode("unicode_escape").decode("ascii")


def unesc(s):
    return s.encode("ascii").decode("unicode_escape").encode("latin-1")


def ref_lines(kind):
    path = REF + "." + kind
    if not os.path.exists(path):
        sys.exit("%s missing: tools/lsd.py ref writes it from the firmware's lsd.jxe" % os.path.relpath(path, ROOT))
    with open(path, encoding="ascii") as f:
        return f.read().split("\n")[:-1]


def entries():
    """orig.jar's entries in its order: the image's resources, then its classes as jxe2jar writes them"""
    return ref_lines("entries")


def entry_info(name):
    return zipfile.ZipInfo(name, (1980, 1, 1, 0, 0, 0))


def blob(name):
    with open(os.path.join(BLOBS, name), "rb") as f:
        return f.read()


def ref_classes():
    """the image's classes in ROM order"""
    return ref_lines("classes")


def ref_nas():
    out = {}
    for l in ref_lines("nas"):
        name, *rest = l.split("\t")
        rest = [unesc(s).decode("utf-8") for s in rest]
        out[name] = list(zip(rest[0::2], rest[1::2]))
    return out


def ref_strings():
    area = [unesc(s) for s in ref_lines("strings")]
    rank = {s: i for i, s in enumerate(area)}
    used = {}
    for l in ref_lines("used"):
        name, _, idx = l.partition("\t")
        used[name] = {area[int(i)] for i in idx.split()}
    return rank, used


def ref_kinds():
    out = {}
    for l in ref_lines("kinds"):
        name, _, seq = l.partition("\t")
        out[name] = [tuple(int(x) for x in s.split(",")) for s in seq.split()]
    return out


def members_from_rom(d):
    srp = lambda p: p + struct.unpack_from("<i", d, p)[0]
    utf = lambda p: d[p + 2:p + 2 + struct.unpack_from("<H", d, p)[0]].decode("latin-1")
    lines = []
    for name, (o, _) in sorted(rom_classes(d).items()):
        n = struct.unpack_from("<I", d, o + 88)[0]
        if n:
            t = srp(o + 92)
            lines.append(" ".join([name] + [utf(srp(t + 4 * i)) for i in range(n)]))
    return lines


def ref(args):
    """What the build takes from the original image: orig.jar's library classes and resources into out/lsd/ref/blobs,
    its entry order and from lsd.jxe the orders jxe --vendor reproduces into out/lsd/ref/lsd.*."""
    import jxe_cporder
    import jxe_kindorder
    import jxe_utf8order
    if not os.path.exists(ORIG):
        gen(argparse.Namespace(jar=None, no_decompile=True))
    with zipfile.ZipFile(ORIG) as z:
        names = [i.filename for i in z.infolist()]
        shutil.rmtree(BLOBS, ignore_errors=True)
        for n in names:
            if n.endswith(".class") and not library(n):
                continue
            p = os.path.join(BLOBS, n)
            os.makedirs(os.path.dirname(p), exist_ok=True)
            with open(p, "wb") as f:
                f.write(z.read(n))
    with zipfile.ZipFile(JXE) as z:
        rom = z.read("rom.classes")
    classes = rom_classes(rom)

    def write(kind, lines):
        with open(REF + "." + kind, "w", encoding="ascii") as f:
            f.write("".join(l + "\n" for l in lines))
    write("entries", names)
    write("classes", [n for n, _ in sorted(classes.items(), key=lambda kv: kv[1][0])])
    write("members", members_from_rom(rom))
    write("nas", ["\t".join([n] + [esc(s.encode("utf-8")) for pair in v for s in pair])
                  for n, v in sorted(jxe_cporder.nas_order(JXE).items())])
    area, used = jxe_utf8order.area_used(rom)
    index = {s: i for i, s in enumerate(area)}
    write("strings", [esc(s) for s in area])
    write("used", ["%s\t%s" % (n, " ".join(str(i) for i in sorted(index[s] for s in v))) for n, v in sorted(used.items())])
    write("kinds", ["%s\t%s" % (n, " ".join("%d,%d" % k for k in v))
                    for n, v in sorted(jxe_kindorder.streams(rom, classes).items()) if v])
    print("out/lsd/ref/blobs: %d entries; out/lsd/ref/lsd.*: %d classes" % (sum(1 for n in names if not n.endswith(".class") or library(n)), len(classes)))


def build(args):
    lib = classlib()
    stubs = compile_stubs()
    if FW != "hnav":
        stubs += ":" + ORIG
    classes = os.path.join(OUT, "classes")
    sources = sorted(set(java_files(SRC)) | set(java_files(HARMAN)))
    sources = [f for f in sources if "/%s/" % OTHER_SCREENS not in f]
    stubbed = [f for f in sources if STUB.search(open(src(f), encoding="utf-8", errors="replace").read())]
    sources = [f for f in sources if f not in stubbed]
    failed = list(stubbed)
    for f in os.listdir(OUT):
        if f.startswith("javac-"):
            os.remove(os.path.join(OUT, f))
    while True:
        shutil.rmtree(classes, ignore_errors=True)
        os.makedirs(classes)
        lst = os.path.join(OUT, "sources.txt")
        with open(lst, "w") as f:
            f.write("".join(src(s) + "\n" for s in sources))
        p = subprocess.run(JAVAC + ["-bootclasspath", lib + ":" + jdk_rt(), "-classpath", stubs, "-d", classes, "@" + lst],
                           capture_output=True, text=True)
        log = p.stdout + p.stderr
        if p.returncode == 0:
            javac_late(sources, stubs, classes)
            strip_debug(classes)
            jsr_copies(classes)
            break
        bad = {rel(m) for m in re.findall(r"^(/\S+\.java):\d+: error:", log, re.M)}
        if not bad:
            sys.exit(log)
        with open(os.path.join(OUT, "javac-%d.log" % len(failed)), "w") as f:
            f.write(log)
        failed += sorted(bad)
        sources = [s for s in sources if s not in bad]
    with open(os.path.join(OUT, "failed.txt"), "w") as f:
        f.write("".join(s + "\n" for s in sorted(failed)))

    built = set()
    for d, _, files in os.walk(classes):
        for f in files:
            built.add(os.path.relpath(os.path.join(d, f), classes)[:-6])
    names = entries()
    orig = {n[:-6] for n in names if n.endswith(".class")}
    compiled = {s[:-5] for s in sources}
    rebuilt = os.path.join(OUT, "lsd.jar")
    kept = []
    with zipfile.ZipFile(rebuilt, "w", zipfile.ZIP_DEFLATED) as zo:
        for name in names:
            if not name.endswith(".class") or library(name):
                zo.writestr(entry_info(name), blob(name))
            elif name[:-6] in built:
                zo.write(os.path.join(classes, name), name)
            elif name[:-6].split("$")[0] not in compiled:
                if not os.path.exists(ORIG):
                    sys.exit("%s: no source compiled; keeping the original class needs %s (tools/lsd.py gen)" % (name, os.path.relpath(ORIG, ROOT)))
                with zipfile.ZipFile(ORIG) as zi:
                    zo.writestr(entry_info(name), zi.read(name))
                kept.append(name[:-6])
        for name in sorted(built - orig):
            zo.write(os.path.join(classes, name + ".class"), name + ".class")
    nlib = sum(1 for n in orig if library(n))
    print("src/lsd, src/lsd-harman: %d files compiled, %d failed or hold decompiler stubs (out/lsd/failed.txt)" % (len(sources), len(failed)))
    gone = sorted(n for n in orig - built if n.split("$")[0] in compiled)
    print("classes: %d library classes (original binaries), %d of %d HMI classes from source, %d kept from the original image; "
          "%d only in the rebuild, %d only in the original (anonymous class numbering)"
          % (nlib, len(built & orig), len(orig) - nlib, len(kept), len(built - orig), len(gone)))
    with open(os.path.join(OUT, "renamed.txt"), "w") as f:
        f.write("".join("+ %s\n" % n for n in sorted(built - orig)) + "".join("- %s\n" % n for n in gone))
    launcher()


def launcher():
    """lsd.sh from the firmware, starting the rebuilt jar instead of lsd.jxe with the image's own VM options."""
    with zipfile.ZipFile(os.path.join(OUT, "lsd.jar")) as z:
        mf = [l.split("\0") for l in z.read("META-INF/JXE.MF").decode().split("\n")]
    main = next(v for k, v, *_ in (l + [""] for l in mf) if k == "startupClass")
    opts = " ".join(v for k, v, *_ in (l + [""] for l in mf) if k == "vmOption")
    if not os.path.exists(LSDSH):
        print("launcher: skipped, %s not present" % os.path.relpath(LSDSH, ROOT))
        return
    sh = open(LSDSH).read()
    line = "j9 $VMOPTIONS -jxe:/lsd/lsd.jxe"
    if line not in sh:
        sys.exit("lsd.sh: launch line not found")
    sh = sh.replace(line, "j9 %s -Xbootclasspath:/lsd/lsd.jar $VMOPTIONS %s" % (opts, main))
    out = os.path.join(OUT, "lsd-jar.sh")
    with open(out, "w") as f:
        f.write(sh)
    os.chmod(out, 0o755)
    print("launcher: out/lsd/lsd-jar.sh (%s)" % main)


def jxe(args):
    """out/lsd/lsd.jar romized into out/lsd/lsd.jxe by IBM's jar2jxe 2.3 (tools/jar2jxe.py), with the original image's
    startup class and VM options; constant pools rebuilt first, posIndependent set as in the original."""
    import hashlib
    import jar2jxe
    fetch_jxe2jar()
    rebuilt = args.jar or os.path.join(OUT, "lsd.jar")
    name = "lsd" if not args.jar else os.path.splitext(os.path.basename(args.jar))[0]
    work = os.path.join(OUT, "jxe")
    shutil.rmtree(work, ignore_errors=True)
    os.makedirs(os.path.join(work, "in"))
    os.makedirs(os.path.join(work, "out"))
    javassist = os.path.join(JXE2JAR, "tools/foreach1_4/javassist-3.29.2-GA.jar")
    run(["javac", "-nowarn", "-cp", javassist, "-d", work, os.path.join(ROOT, "tools/JxeCompact.java")])
    ordered = os.path.join(work, "ordered.jar")
    if args.vendor:
        abstract = os.path.join(work, "abstract.jar")
        drop_miranda(rebuilt, abstract)
        lits = os.path.join(work, "literals.jar")
        class_literals_init_cause(abstract, lits)
        original_order(lits, ordered)
    else:
        original_order(rebuilt, ordered)
    jar = os.path.join(work, "in", "lsd.jar")
    run(["java", "-cp", javassist + os.pathsep + work, "JxeCompact", ordered, jar, member_order()])
    if args.vendor:
        run([sys.executable, os.path.join(ROOT, "tools/jxe_cporder.py"), jar, classlib(), jar + ".cp", REF + ".nas"], env=dict(os.environ, LSD_NAT_FIRST="1"))
        run([sys.executable, os.path.join(ROOT, "tools/jxe_peephole.py"), jar + ".cp", jar + ".peep"])
        run([sys.executable, os.path.join(ROOT, "tools/jxe_utf8order.py"), jar + ".peep", jar, REF + ".strings"])
        os.remove(jar + ".cp")
        os.remove(jar + ".peep")
    with zipfile.ZipFile(rebuilt) as z:
        mf = [l.split("\0") for l in z.read("META-INF/JXE.MF").decode().split("\n") if l]
    opts = ["-q", "-le", "-verify" if args.vendor else "-noverify", "-nog"]
    for k, v, *_ in (l + [""] for l in mf):
        if k == "startupClass":
            opts += ["-startupClass", v]
        elif k == "vmOption":
            opts += ["-vmOption", v]
    h = hashlib.sha1(open(jar, "rb").read()).hexdigest().upper()
    info = {l[0]: l[1] for l in mf if len(l) > 1}
    opts += ["-uuid", info.get("uuid") or "%s-%s-%s-%s-%s" % (h[:8], h[8:12], h[12:16], h[16:20], h[20:32])]
    build = info.get("buildDate") if args.vendor else None
    mounts = {"\\in": os.path.join(work, "in"), "\\out": os.path.join(work, "out")}
    rc = jar2jxe.run(opts + ["-o", "\\out\\lsd", "\\in\\lsd.jar"], mounts, build=build)
    if rc:
        sys.exit("jar2jxe failed (%d)" % rc)
    if args.vendor:
        import jxe_kindorder
        with zipfile.ZipFile(os.path.join(work, "out", "lsd.jxe")) as b:
            rb = b.read("rom.classes")
        want, have = ref_kinds(), jxe_kindorder.streams(rb, rom_classes(rb))
        order = {n: (s, want[n]) for n, s in have.items() if s and want.get(n) and s != want[n] and sorted(s) == sorted(want[n])}
        rc, done, bad = jxe_kindorder.run(opts + ["-o", "\\out\\lsd", "\\in\\lsd.jar"], mounts, order, build=build)
        if rc or bad:
            sys.exit("jar2jxe failed (%d), kind order not applied in %d classes" % (rc, len(bad)))
        print("kind-run order of the original in %d of %d classes" % (len(done), len(order)))
    out = os.path.join(OUT, name + ".jxe")
    shutil.copy(os.path.join(work, "out", "lsd.jxe"), out)
    set_pos_independent(out)
    print("jxe: %s (%d bytes)" % (os.path.relpath(out, ROOT), os.path.getsize(out)))
    if os.path.exists(JXE):
        jxe_layout(JXE, out)


def rom_classes(data):
    srp = lambda o: o + struct.unpack_from("<i", data, o)[0]
    toc = srp(0x14)
    out = {}
    for i in range(struct.unpack_from("<I", data, 12)[0]):
        n = srp(toc + 8 * i)
        c = srp(toc + 8 * i + 4)
        out[data[n + 2:n + 2 + struct.unpack_from("<H", data, n)[0]].decode("latin-1")] = (c, struct.unpack_from("<I", data, c)[0])
    return out


def jxe_layout(orig, new):
    with zipfile.ZipFile(orig) as a, zipfile.ZipFile(new) as b:
        ea, eb = [(i.filename, i.compress_type) for i in a.infolist()], [(i.filename, i.compress_type) for i in b.infolist()]
        ra, rb = a.read("rom.classes"), b.read("rom.classes")
        ma, mb = [l.split("\0")[:2] for l in a.read("META-INF/JXE.MF").decode().split("\n") if l], \
                 [l.split("\0")[:2] for l in b.read("META-INF/JXE.MF").decode().split("\n") if l]
        offs = (a.getinfo("rom.classes").header_offset, b.getinfo("rom.classes").header_offset)
    print("zip entries: %d / %d, %s; rom.classes stored at offset %d / %d" % (
        len(ea), len(eb), "same names, order and storage" if ea == eb else "differ", *offs))
    diff = sorted({k for k, v in set(map(tuple, ma)) ^ set(map(tuple, mb))})
    print("JXE.MF differs in: %s" % (", ".join(diff) or "nothing"))
    ha, hb = struct.unpack_from("<4I4i", ra), struct.unpack_from("<4I4i", rb)
    names = ("idTag", "flags", "romSize", "classCount", "jxePointer", "toc", "firstClass", "aotPointer")
    print("ROM header differs in: %s" % (", ".join("%s %d/%d" % (n, x, y) for n, x, y in zip(names, ha, hb) if x != y) or "nothing"))
    ca, cb = rom_classes(ra), rom_classes(rb)
    both = set(ca) & set(cb)
    same = sum(1 for k in both if ca[k][1] == cb[k][1])
    print("classes: %d / %d, %d in both, %d of those the same ROM size; class bytes %d / %d" % (
        len(ca), len(cb), len(both), same, sum(v[1] for v in ca.values()), sum(v[1] for v in cb.values())))


def member_order():
    """Member classes per class in the original image's order (ROM class words 22/23), which the romizer takes from
    the InnerClasses order (out/lsd/ref/lsd.members)."""
    ref_lines("members")
    return REF + ".members"


def class_literals_init_cause(src, dst):
    """class$ throwing new NoClassDefFoundError().initCause(e) in the Harman code (src/lsd-harman): it was compiled against
    a class library that has initCause, at a target where javac 1.4.2 and 5 would also name inherited calls otherwise."""
    from jxe_cporder import read_pool
    with zipfile.ZipFile(src) as zi, zipfile.ZipFile(dst, "w", zipfile.ZIP_DEFLATED) as zo:
        for info in zi.infolist():
            d = zi.read(info.filename)
            if info.filename.endswith(".class") and harman(re.sub(r"(\$.*)?\.class$", ".java", info.filename)):
                d = init_cause(d, read_pool)
            zo.writestr(info, d)


def drop_miranda(src, dst):
    """Without the abstract declarations javac 8 adds for -target 1.1 to an abstract class that leaves interface
    methods unimplemented (marked Synthetic); the firmware's compiler wrote none, but bound calls on the class to
    them, so the sources declare those (UNWRITTEN_ABSTRACT) and they are dropped here too."""
    from jxe_cporder import read_pool
    with zipfile.ZipFile(src) as zi, zipfile.ZipFile(dst, "w", zipfile.ZIP_DEFLATED) as zo:
        for info in zi.infolist():
            d = zi.read(info.filename)
            if info.filename.endswith(".class"):
                d = miranda(d, read_pool, UNWRITTEN_ABSTRACT.get(info.filename[:-6], ()))
            zo.writestr(info, d)


def miranda(d, read_pool, names=()):
    pool, p = read_pool(d, 8)
    q = p + 6
    q += 2 + 2 * struct.unpack_from(">H", d, q)[0]
    for kind in range(2):
        at = q
        n = struct.unpack_from(">H", d, q)[0]; q += 2
        keep, dropped = [], 0
        for _ in range(n):
            start = q
            acc, mn = struct.unpack_from(">HH", d, q)
            na = struct.unpack_from(">H", d, q + 6)[0]; q += 8
            syn = False
            for _ in range(na):
                ni, ln = struct.unpack_from(">HI", d, q)
                syn |= pool[ni][1] == b"Synthetic"
                q += 6 + ln
            if kind == 1 and acc & 0x400 and (syn or pool[mn][1] in names):
                dropped += 1
            else:
                keep.append(d[start:q])
    if not dropped:
        return d
    return d[:at] + struct.pack(">H", len(keep)) + b"".join(keep) + d[q:]


def init_cause(d, read_pool):
    pool, p = read_pool(d, 8)
    n = len(pool)
    new = []

    def add(t, b):
        new.append(bytes([t]) + (struct.pack(">H", len(b)) + b if t == 1 else b))
        return n + len(new) - 1

    def utf(i):
        return pool[i][1]

    code_at = None
    q = p + 6
    q += 2 + 2 * struct.unpack_from(">H", d, q)[0]
    for kind in range(2):
        cnt = struct.unpack_from(">H", d, q)[0]; q += 2
        for _ in range(cnt):
            _, mn, md = struct.unpack_from(">HHH", d, q); q += 6
            na = struct.unpack_from(">H", d, q)[0]; q += 2
            for _ in range(na):
                ni, ln = struct.unpack_from(">HI", d, q)
                if kind == 1 and utf(mn) == b"class$" and utf(ni) == b"Code":
                    code_at = q + 14
                q += 6 + ln
    if code_at is None:
        return d
    c = d[code_at:code_at + 18]
    if len(c) != 18 or c[0] != 0x2a or c[1] != 0xb8 or c[6] != 0xbb or c[11] != 0xb6 or c[14] != 0xb7 or c[17] != 0xbf:
        return d
    ncdfe = struct.unpack_from(">H", c, 7)[0]
    init = add(10, struct.pack(">HH", ncdfe, add(12, struct.pack(">HH", add(1, b"<init>"), add(1, b"()V")))))
    cause = add(10, struct.pack(">HH", ncdfe, add(12, struct.pack(">HH", add(1, b"initCause"),
                                                                    add(1, b"(Ljava/lang/Throwable;)Ljava/lang/Throwable;")))))
    body = c[:9] + bytes([0x59, 0xb7]) + struct.pack(">H", init) + bytes([0x2b, 0xb6]) + struct.pack(">H", cause) + bytes([0xbf])
    out = bytearray(d[:8]) + struct.pack(">H", n + len(new)) + d[10:p] + b"".join(new) + d[p:]
    shift = len(out) - len(d)
    out[code_at + shift:code_at + shift + 18] = body
    struct.pack_into(">H", out, code_at + shift - 8, 2)
    return bytes(out)


def original_order(src, dst):
    """Classes in the original image's order; a class only in the rebuild takes the slot of an original class of the
    same top-level class that the rebuild lacks (anonymous class numbering)."""
    orig = [n + ".class" for n in ref_classes()]
    with zipfile.ZipFile(src) as zi:
        names = [i.filename for i in zi.infolist()]
        have = set(names)
        new = [n for n in names if n.endswith(".class") and n not in set(orig)]
        top = lambda n: n[:-6].split("$")[0]
        order = [n for n in names if not n.endswith(".class")]
        for n in orig:
            if n in have:
                order.append(n)
                continue
            m = next((x for x in new if top(x) == top(n)), None)
            if m:
                new.remove(m)
                order.append(m)
        order += new
        with zipfile.ZipFile(dst, "w", zipfile.ZIP_DEFLATED) as zo:
            for n in order:
                zo.writestr(zi.getinfo(n), zi.read(n))


def set_pos_independent(path):
    """jar2jxe 2.3 (20060316) always writes posIndependent 0; the image holds no absolute addresses (-locate changes
    no byte), so the manifest says 1 as in the original lsd.jxe. Patched in place: same length, CRCs updated."""
    import zlib
    with zipfile.ZipFile(path) as z:
        info = z.getinfo("META-INF/JXE.MF")
        old = z.read(info)
    new = old.replace(b"posIndependent\x000", b"posIndependent\x001")
    if new == old or info.compress_type != zipfile.ZIP_STORED:
        sys.exit("JXE.MF: posIndependent not found or entry compressed")
    crc = struct.pack("<I", zlib.crc32(new))
    with open(path, "r+b") as f:
        f.seek(info.header_offset)
        local = f.read(30)
        n, m = struct.unpack_from("<HH", local, 26)
        f.seek(info.header_offset + 30 + n + m)
        f.write(new)
        f.seek(info.header_offset + 14)
        f.write(crc)
        data = open(path, "rb").read()
    name = b"META-INF/JXE.MF"
    pos = data.find(b"PK\x01\x02")
    while pos >= 0:
        n = struct.unpack_from("<H", data, pos + 28)[0]
        if data[pos + 46:pos + 46 + n] == name:
            with open(path, "r+b") as f:
                f.seek(pos + 16)
                f.write(crc)
            break
        pos = data.find(b"PK\x01\x02", pos + 46)
    with zipfile.ZipFile(path) as z:
        if z.testzip() is not None:
            sys.exit("lsd.jxe: CRC check failed")


INSN = re.compile(r"^\s+(\d+): ([a-z]\w*)(.*)$")
BRANCH = re.compile(r"^(if\w*|goto(_w)?|jsr(_w)?)$")
CASE = re.compile(r"^(\s+)(-?\d+|default): (\d+)$")
EXC = re.compile(r"^\s+(\d+)\s+(\d+)\s+(\d+)\s+(.*)$")


OWNERLESS = re.compile(r"^(Method|Field|InterfaceMethod) ([^ ./:]+|\"<init>\"|\"<clinit>\"):")
VAR = re.compile(r"^([ailfd])(load|store)(?:_(\d+)| +(\d+))$")
CONST = re.compile(r"^(iconst_\w+|aconst_null|fconst_\d|bipush .*|sipush .*|ldc (?:String|int|float)(?: .*)?)$")
CONST2 = re.compile(r"^(lconst_\d|dconst_\d|ldc2_w .*)$")


def var(insn):
    m = VAR.match(insn)
    return m and (m.group(1), m.group(2), m.group(3) or m.group(4))


def peephole(ins, targets):
    """The JXE linker's rewrites: a repeated value becomes dup."""
    orig = list(ins)
    for i in range(1, len(ins)):
        if i in targets:
            continue
        a, b = orig[i - 1], orig[i]
        va, vb = var(a), var(b)
        if va and vb and va[0] == vb[0] and va[2] == vb[2] and vb[1] == "load":
            dup = "dup2" if va[0] in "ld" else "dup"
            run = ins[i - 1] == dup and not (b == "aload_0" and i + 1 < len(orig) and orig[i + 1].startswith("getfield"))
            if va[1] == "load" and (ins[i - 1] == a or run or var(ins[i - 1]) == (va[0], "store", va[2])):
                ins[i] = dup
            elif ins[i - 1] == a:
                ins[i - 1], ins[i] = dup, a
        elif a == b and (CONST.match(a) or CONST2.match(a)):
            ins[i] = "dup2" if CONST2.match(a) else "dup"
        elif a == b and a.startswith("getstatic ") and ins[i - 1] == a:
            ins[i] = "dup2" if a.endswith((":J", ":D")) else "dup"
        elif i >= 2 and i - 1 not in targets and orig[i - 2] == b and (CONST.match(b) or CONST2.match(b)) \
                and var(a) and var(a)[1] == "store" and ins[i - 1] == a:
            ins[i - 1], ins[i] = "dup2" if CONST2.match(b) else "dup", a
    return ins


def field_dups(code, rest):
    """The JXE linker's rewrite of a repeated aload0getfield: aload_0; getfield f repeated in a row -> once, then dup for each repeat."""
    tgt = set()
    for c in code:
        if BRANCH.match(c[1]):
            tgt.add(int(c[2].strip()))
        tgt.update(off for _, off in c[3])
    for line in rest:
        m = EXC.match(line)
        if m:
            tgt.update(int(m.group(g)) for g in (1, 2, 3))
    out, k = [], 0
    while k < len(code):
        q = code[k:k + 4]
        if (len(q) == 4 and [c[1] for c in q] == ["aload_0", "getfield", "aload_0", "getfield"] and q[1][2] == q[3][2]
                and q[2][0] not in tgt and q[3][0] not in tgt):
            d = "dup2" if re.search(r":[JD]$", q[1][2].strip()) else "dup"
            out += [q[0], q[1], [q[2][0], d, "", []]]
            k += 4
            while (k + 1 < len(code) and code[k][1] == "aload_0" and code[k + 1][1] == "getfield" and code[k + 1][2] == q[1][2]
                   and code[k][0] not in tgt and code[k + 1][0] not in tgt):
                out.append([code[k][0], d, "", []])
                k += 2
            continue
        out.append(code[k])
        k += 1
    return out


LABEL_BR = re.compile(r"^(if\w*|goto) L(\d+)$")
ALOAD_STORE = re.compile(r"^a(load|store)(?:_(\d+)| +(\d+))$")


def catchall_threads(ins, rest):
    """A goto right after a catch-all handler (synchronized, finally) is threaded and dropped: the firmware's compiler
    did not register the handler's temporaries as locals, so their scope end left the exit jumps pending."""
    def ends_catchall(t):
        v = t >= 2 and ins[t - 1] == "athrow" and ALOAD_STORE.match(ins[t - 2])
        if not v or v.group(1) != "load":
            return False
        for l in rest:
            m = re.match(r"^exc L\d+ L\d+ L(\d+) any$", l)
            h = int(m.group(1)) if m else len(ins)
            w = h < t and ALOAD_STORE.match(ins[h])
            if w and w.group(1) == "store" and (w.group(2) or w.group(3)) == (v.group(2) or v.group(3)):
                return True
        return False
    pinned = {int(t) for l in rest for t in re.findall(r"L(\d+)", l)}
    for i, x in enumerate(ins):
        m = LABEL_BR.match(x)
        if m and int(m.group(2)) <= i:
            pinned.add(int(m.group(2)))
        if x.startswith(("tableswitch", "lookupswitch")):
            pinned.update(int(t) for t in re.findall(r"L(\d+)", x))
    drop = {t: int(x.split(" L")[1]) for t, x in enumerate(ins) if x.startswith("goto ") and t not in pinned and ends_catchall(t)}
    if not drop:
        return ins, rest

    def final(t):
        seen = set()
        while t in drop and t not in seen:
            seen.add(t)
            t = drop[t]
        return t
    keep = [i for i in range(len(ins)) if i not in drop]
    pos = {i: k for k, i in enumerate(keep)}
    index, nxt = {}, len(keep)
    for i in range(len(ins), -1, -1):
        nxt = pos.get(i, nxt)
        index[i] = nxt

    def relabel(s):
        return re.sub(r"L(\d+)", lambda m: "L%d" % index[final(int(m.group(1)))], s)
    return [relabel(ins[i]) for i in keep], [relabel(l) if l.startswith("exc ") else l for l in rest]


def switch_exits(ins, rest):
    """Breaks out of a switch whose end is a goto go to the switch end: the firmware's compiler threaded them to the
    goto's target and wrote a goto for the last case's break; javac 8 resolves them at the switch end."""
    drop, out = set(), list(ins)
    for s, x in enumerate(ins):
        if not x.startswith(("tableswitch", "lookupswitch")):
            continue
        tg = [int(t) for t in re.findall(r"L(\d+)", x)]
        d = int(re.search(r"default: L(\d+)", x).group(1))
        if d <= max(tg) and d in [t for t in tg if tg.count(t) == 1 and t == d] and not re.match(r"^goto L\d+$", ins[d] if d < len(ins) else ""):
            d = next((i for i in range(max(tg) + 1, len(ins)) if re.match(r"^goto L(\d+)$", ins[i])), -1)
        g = re.match(r"^goto L(\d+)$", ins[d]) if s < d < len(ins) else None
        if not g or int(g.group(1)) <= d:
            continue
        for i in range(s + 1, d):
            if out[i] == ins[d] and i not in drop:
                out[i] = "goto L%d" % d
        if out[d - 1] == "goto L%d" % d and not any(re.search(r"L%d\b" % (d - 1), l) for l in out + rest):
            drop.add(d - 1)
    if not drop:
        return out, rest
    keep = [i for i in range(len(out)) if i not in drop]
    pos = {i: k for k, i in enumerate(keep)}
    index, nxt = {}, len(keep)
    for i in range(len(out), -1, -1):
        nxt = pos.get(i, nxt)
        index[i] = nxt

    def relabel(t):
        return re.sub(r"L(\d+)", lambda m: "L%d" % index[int(m.group(1))], t)
    return [relabel(out[i]) for i in keep], [relabel(l) if l.startswith("exc ") else l for l in rest]


def dead_gotos(ins, rest):
    """A goto that nothing reaches is dropped: javac 8 writes one for a break or loop exit after code that cannot
    complete normally; the firmware's compiler did not."""
    pinned = {int(t) for l in rest + ins for t in re.findall(r"L(\d+)", l)}
    ends = re.compile(r"^(goto|[ailfd]?return|athrow|tableswitch|lookupswitch)\b")
    drop = {i for i in range(1, len(ins)) if ins[i].startswith("goto ") and i not in pinned and ends.match(ins[i - 1])}
    if not drop:
        return ins, rest
    keep = [i for i in range(len(ins)) if i not in drop]
    pos = {i: k for k, i in enumerate(keep)}
    index, nxt = {}, len(keep)
    for i in range(len(ins), -1, -1):
        nxt = pos.get(i, nxt)
        index[i] = nxt

    def relabel(t):
        return re.sub(r"L(\d+)", lambda m: "L%d" % index[int(m.group(1))], t)
    return [relabel(ins[i]) for i in keep], [relabel(l) if l.startswith("exc ") else l for l in rest]


def quiet_ranges(ins, rest):
    """An exception range over a single store is dropped: compilers differ in whether a handler covers its own
    exception store."""
    out = []
    for l in rest:
        m = re.match(r"^exc L(\d+) L(\d+) L\d+ .*$", l)
        if m and int(m.group(2)) == int(m.group(1)) + 1 and int(m.group(1)) < len(ins) and re.match(r"^[ailfd]store", ins[int(m.group(1))]):
            continue
        out.append(l)
    return out


def null_casts(ins, rest):
    """aconst_null; checkcast T -> aconst_null: the firmware's compiler wrote a checkcast for (Object)null. A checkcast
    repeated right after itself is dropped: javac 8 writes some casts from Object twice."""
    pinned = {int(t) for l in rest + ins for t in re.findall(r"L(\d+)", l)}
    drop = {i for i in range(1, len(ins)) if ins[i].startswith("checkcast ") and ins[i - 1] in ("aconst_null", ins[i])
            and i not in pinned}
    if not drop:
        return ins, rest
    keep = [i for i in range(len(ins)) if i not in drop]
    pos = {i: k for k, i in enumerate(keep)}
    index, nxt = {}, len(keep)
    for i in range(len(ins), -1, -1):
        nxt = pos.get(i, nxt)
        index[i] = nxt

    def relabel(s):
        return re.sub(r"L(\d+)", lambda m: "L%d" % index[int(m.group(1))], s)
    return [relabel(ins[i]) for i in keep], [relabel(l) if l.startswith("exc ") else l for l in rest]


def postdec_iinc(ins, rest):
    """iload n; dup; iconst_1; isub; istore n -> iload n; iinc n, -1: the firmware's compiler used iinc for a
    post-decrement whose value is used only when incrementing."""
    pinned = {int(t) for l in rest + ins for t in re.findall(r"L(\d+)", l)}
    drop, out = set(), list(ins)
    for i in range(len(ins) - 4):
        m = re.match(r"^iload(?:_| )(\d+)$", ins[i])
        if (m and ins[i + 1:i + 4] == ["dup", "iconst_1", "isub"] and re.match(r"^istore(?:_| )%s$" % m.group(1), ins[i + 4])
                and not pinned & set(range(i + 1, i + 5)) and not drop & set(range(i, i + 5))):
            out[i + 1] = "iinc %s, -1" % m.group(1)
            drop.update(range(i + 2, i + 5))
    if not drop:
        return ins, rest
    keep = [i for i in range(len(ins)) if i not in drop]
    pos = {i: k for k, i in enumerate(keep)}
    index, nxt = {}, len(keep)
    for i in range(len(ins), -1, -1):
        nxt = pos.get(i, nxt)
        index[i] = nxt

    def relabel(s):
        return re.sub(r"L(\d+)", lambda m: "L%d" % index[int(m.group(1))], s)
    return [relabel(out[i]) for i in keep], [relabel(l) if l.startswith("exc ") else l for l in rest]


def normalize_method(lines, owner):
    code = []
    rest = []
    for line in lines:
        m = INSN.match(line)
        if m:
            code.append([int(m.group(1)), m.group(2), m.group(3), []])
        elif CASE.match(line) and code:
            c = CASE.match(line)
            code[-1][3].append((c.group(2), int(c.group(3))))
        else:
            rest.append(line)
    for c in code:
        c[1] = {"ldc_w": "ldc", "goto_w": "goto", "jsr_w": "jsr"}.get(c[1], re.sub(r"^(iinc|[ilfda]load|[ilfda]store)_w$", r"\1", c[1]))
    code = field_dups(code, rest)
    dropped, nxt = set(), None
    for k in range(len(code) - 1, -1, -1):
        c = code[k]
        if c[1] == "goto" and nxt is not None and int(c[2].strip()) in nxt:
            dropped.add(k)
            nxt.add(c[0])
        else:
            nxt = {c[0]}
    keep = [c for k, c in enumerate(code) if k not in dropped]
    index = {}
    for c in code:
        index.setdefault(c[0], None)
    nxt = len(keep)
    for c in reversed(code):
        if c in keep:
            nxt = keep.index(c)
        index[c[0]] = nxt

    def at(off):
        return "L%d" % index[off] if off in index else "L%d" % len(keep)

    ins, targets = [], set()
    for op_off, op, arg, cases in keep:
        if BRANCH.match(op):
            t = index.get(int(arg.strip()), len(keep))
            targets.add(t)
            ins.append("%s L%d" % (op, t))
        elif arg.strip().startswith("{"):
            for _, off in cases:
                targets.add(index.get(off, len(keep)))
            ins.append(op + " {" + ", ".join("%s: %s" % (k, at(off)) for k, off in cases) + "}")
        elif "//" in arg:
            ins.append(op + " " + OWNERLESS.sub(lambda m: "%s %s.%s:" % (m.group(1), owner, m.group(2)),
                                                arg.split("//", 1)[1].strip())
                       + (" dims %s" % arg.split("//")[0].split(",")[1].strip() if op == "multianewarray" else ""))
        else:
            ins.append((op + " " + re.sub(r"#\d+", "#", arg).strip()).strip())
    out = []
    for line in rest:
        m = EXC.match(line)
        if m:
            for g in (1, 2, 3):
                targets.add(index.get(int(m.group(g)), len(keep)))
            out.append("exc %s %s %s %s" % (at(int(m.group(1))), at(int(m.group(2))), at(int(m.group(3))), m.group(4).strip()))
        elif line.strip() not in ("", "Code:", "Exception table:", "from    to  target type", "}"):
            out.append(line.strip())
    ins = peephole(ins, targets)
    ins, out = null_casts(ins, out)
    ins, out = postdec_iinc(ins, out)
    ins, out = catchall_threads(ins, out)
    ins, out = switch_exits(ins, out)
    ins, out = dead_gotos(ins, out)
    out = quiet_ranges(ins, out)
    return out[:1] + ["%d: %s" % (k, x) for k, x in enumerate(ins)] + out[1:]


def javap(jar, names):
    p = subprocess.run(["javap", "-c", "-p", "-bootclasspath", jar, "-cp", jar] + [n.replace("/", ".") for n in names],
                       capture_output=True, text=True, errors="replace")
    blocks, cur = {}, None
    for line in p.stdout.splitlines():
        if cur is None:
            if line.endswith("{") and not line.startswith(" "):
                cur = []
                body = line
            continue
        if line == "}":
            blocks[len(blocks)] = (body, cur)
            cur = None
        else:
            cur.append(line)
    if len(blocks) != len(names):
        return {n: javap(jar, [n])[n] for n in names} if len(names) > 1 else {names[0]: ["<javap failed>"]}
    return {n: normalize_class(*blocks[i], n) for i, n in enumerate(names)}


def normalize_class(header, lines, owner):
    blocks, method = [], []
    for line in lines + [""]:
        if line.startswith("  ") and not line.startswith("   ") and line.strip() and not line.strip().startswith(("Code:", "Exception table:")):
            blocks.append(normalize_method(method, owner))
            method = [line]
        elif line.strip() == "" and method:
            blocks.append(normalize_method(method, owner))
            method = []
        else:
            method.append(line)
    blocks.append(normalize_method(method, owner))
    blocks = [[re.sub(r"access\$\d+", "access$", l) for l in b] for b in blocks if b]
    blocks = [b[:1] + ["<class$>"] if " class$(java.lang.String)" in b[0] else b for b in blocks]
    return [re.sub(r"\s+", " ", header)] + [l for b in sorted(blocks) for l in b]


LINE = re.compile(r"^(\d+): (\S+)(?: (.*))?$")
EXCL = re.compile(r"^exc L(\d+) L(\d+) L(\d+) ")


def methods_of(lines):
    out, cur = {}, None
    for l in lines[1:]:
        if LINE.match(l) or EXCL.match(l) or l.startswith("<"):
            if cur is not None:
                out[cur].append(l)
        else:
            cur = l
            out.setdefault(cur, [])
    return out


def method_diffs(a, b):
    ma, mb = methods_of(a), methods_of(b)
    return [m for m in sorted(set(ma) | set(mb)) if ma.get(m) != mb.get(m)]


INVERT = {"ifne": "ifeq", "ifge": "iflt", "ifle": "ifgt", "if_icmpne": "if_icmpeq", "if_icmpge": "if_icmplt",
          "if_icmple": "if_icmpgt", "if_acmpne": "if_acmpeq", "ifnonnull": "ifnull"}
ENDS = ("return", "areturn", "ireturn", "lreturn", "freturn", "dreturn", "athrow", "ret")
VARREF = re.compile(r"^([ailfd])(load|store)(?:_(\d+)| +(\d+))$")


def parse_exc(body, ins):
    exc = []
    for l in body:
        m = EXCL.match(l)
        if m:
            f, t, h = map(int, m.groups())
            parts = l.split(None, 4)
            exc.append((f, t, h, parts[4] if len(parts) > 4 else ""))
    trimmed = []
    for f, t, h, ty in exc:
        while t - 1 > f and ins[t - 1][1] in ENDS[:-2]:
            t -= 1
        if f == h and all(re.match(r"^(astore(_\d)?|pop|nop|goto(_w)?)$", ins[i][1]) for i in range(f, min(t, len(ins)))):
            continue
        trimmed.append((f, t, h, ty))
    return trimmed


CLASSFIELD = re.compile(r"^Field \S+\.(?:class|array)\$[\w$]*:Ljava/lang/Class;$")


def classlits(ins, exc):
    """Class literals as one pseudo instruction: ecj's inline Class.forName cache and javac's class$ helper call."""
    ins = list(ins)
    n = len(ins)
    drop = set()
    for i in range(n):
        o, op, arg = ins[i]
        if op != "getstatic" or not CLASSFIELD.match(arg or ""):
            continue
        w = ins[i:i + 8]
        ops = [x[1] for x in w]
        if ops[:8] == ["getstatic", "dup", "ifnonnull", "pop", "ldc", "invokestatic", "dup", "putstatic"] \
                and "java/lang/Class.forName" in w[5][2] and w[7][2] == arg:
            ins[i] = (o, "classlit", w[4][2])
            for k in range(i + 1, i + 8):
                ins[k] = (ins[k][0], "nop", None)
            drop.add(i + 4)
        elif ops[:7] == ["getstatic", "ifnonnull", "ldc", "invokestatic", "dup", "putstatic", "goto"] \
                and ".class$:(Ljava/lang/String;)Ljava/lang/Class;" in w[3][2] and w[5][2] == arg \
                and i + 7 < n and ins[i + 7][1] == "getstatic" and ins[i + 7][2] == arg:
            ins[i] = (o, "classlit", w[2][2])
            for k in range(i + 1, i + 6):
                ins[k] = (ins[k][0], "nop", None)
            ins[i + 7] = (ins[i + 7][0], "nop", None)
    exc = [e for e in exc if not (e[3] == "Class java/lang/ClassNotFoundException" and e[0] in drop)]
    return ins, exc


def successors(ins):
    n = len(ins)
    succ = [[] for _ in range(n)]
    for i, (_, op, arg) in enumerate(ins):
        tg = [int(t) for t in re.findall(r"\bL(\d+)", arg or "")]
        if op in ("goto", "jsr"):
            succ[i] = tg
        elif op.startswith("if") or op in ("tableswitch", "lookupswitch"):
            succ[i] = tg + ([i + 1] if op.startswith("if") else [])
        elif op in ENDS:
            succ[i] = []
        else:
            succ[i] = [i + 1]
        succ[i] = [j for j in succ[i] if j < n]
    return succ


def param_slots(header):
    m = re.search(r"\(([^)]*)\)", header)
    if not m:
        return 0
    args = [a.strip() for a in m.group(1).split(",") if a.strip()]
    n = sum(2 if a in ("long", "double") else 1 for a in args)
    return n + (0 if re.search(r"\bstatic\b", header.split("(")[0]) else 1)


def rename_locals(ins, exc, nparams):
    """Every def-use web of a local gets its own name; parameters keep their slot."""
    n = len(ins)
    succ = successors(ins)
    for f, t, h, _ in exc:
        for i in range(f, min(t, n)):
            if h < n:
                succ[i].append(h)
    use, defs = {}, {}
    for i, (_, op, arg) in enumerate(ins):
        m = VARREF.match(op + (" " + arg if arg else ""))
        if m:
            (use if m.group(2) == "load" else defs)[i] = int(m.group(3) or m.group(4))
        elif op == "iinc":
            use[i] = defs[i] = int(arg.split(",")[0])
    reach_in = [None] * n
    reach_in[0] = {v: {("p", v)} for v in range(nparams)}
    work = [0]
    while work:
        i = work.pop()
        out = {v: set(d) for v, d in reach_in[i].items()}
        if i in defs:
            out[defs[i]] = {("d", i)}
        for j in succ[i]:
            if reach_in[j] is None:
                reach_in[j] = {v: set(d) for v, d in out.items()}
                work.append(j)
            else:
                changed = False
                for v, d in out.items():
                    cur = reach_in[j].setdefault(v, set())
                    if not d <= cur:
                        cur |= d
                        changed = True
                if changed:
                    work.append(j)
    parent = {}

    def find(x):
        while parent.setdefault(x, x) != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x

    for i, v in use.items():
        ds = sorted((reach_in[i] or {}).get(v, set()))
        for d in ds[1:]:
            parent[find(d)] = find(ds[0])
    web = {i: find(("d", i)) for i in defs}
    for i, v in use.items():
        ds = sorted((reach_in[i] or {}).get(v, set()))
        if i not in defs:
            web[i] = find(ds[0]) if ds else ("u", i)
        elif ds and find(ds[0]) != web[i]:
            web[("iinc", i)] = find(ds[0])
    return web


def cfg_canon(body, header="", structured=False):
    """A method's code as a control-flow graph in a layout-independent order, locals named by def-use web."""
    ins = [LINE.match(l).groups() for l in body if LINE.match(l)]
    n = len(ins)
    if not n:
        return body
    exc = parse_exc(body, ins)
    ins, exc = classlits(ins, exc)
    loaded = set()
    for _, op, arg in ins:
        m = VARREF.match(op + (" " + arg if arg else ""))
        if m and m.group(2) == "load":
            loaded.add(m.group(3) or m.group(4))
        if op in ("iinc", "ret"):
            loaded.add((arg or "").split(",")[0].strip())
    web = rename_locals(ins, exc, param_slots(header))
    used = set()
    for i, (_, op, arg) in enumerate(ins):
        m = VARREF.match(op + (" " + arg if arg else ""))
        if (m and m.group(2) == "load") or op in ("iinc", "ret"):
            used.add(web.get(i))
    renamed = []
    for i, (o, op, arg) in enumerate(ins):
        m = VARREF.match(op + (" " + arg if arg else ""))
        w = web.get(i)
        name = None if w is None else ("p%d" % w[1] if w[0] == "p" else "w%s%d" % (w[0], w[1]))
        if m and m.group(2) == "store" and m.group(1) == "a" and ((m.group(3) or m.group(4)) not in loaded or w not in used):
            renamed.append((o, "pop", None))
        elif m:
            renamed.append((o, m.group(1) + m.group(2), name))
        elif op == "iinc":
            src = web.get(("iinc", i))
            srcname = "" if src is None else ",%s" % ("p%d" % src[1] if src[0] == "p" else "w%s%d" % (src[0], src[1]))
            renamed.append((o, op, "%s,%s%s" % (name, arg.split(",", 1)[1], srcname)))
        else:
            renamed.append((o, op, arg))
    ins = renamed
    for i in range(n - 1):
        if ins[i][1] == "checkcast" and ins[i + 1][1] == "checkcast" and ins[i][2] == ins[i + 1][2]:
            ins[i + 1] = (ins[i + 1][0], "nop", None)
        if ins[i][1] == "aconst_null" and ins[i + 1][1] == "pop":
            ins[i], ins[i + 1] = (ins[i][0], "nop", None), (ins[i + 1][0], "nop", None)
    for i in range(n - 4):
        a, b, c, d, e = ins[i:i + 5]
        if a[1] == "astore" and b[1] == "aload" and c[1] == "monitorexit" and d[1] == "aload" and d[2] == a[2] and e[1] == "athrow":
            ins[i], ins[i + 3] = (a[0], "nop", None), (d[0], "nop", None)
    lead = {0}
    for i, (_, op, arg) in enumerate(ins):
        tg = [int(t) for t in re.findall(r"\bL(\d+)", arg or "") if op != "iinc"]
        lead.update(tg)
        if tg or op in ENDS or op in ("tableswitch", "lookupswitch"):
            lead.add(i + 1)
    for f, t, h, _ in exc:
        lead.update((f, t, h))
    lead = sorted(x for x in lead if x < n)
    blocks = {}
    for k, b in enumerate(lead):
        e = lead[k + 1] if k + 1 < len(lead) else n
        body_ins = ins[b:e]
        handlers = tuple(dict.fromkeys((ty, h) for f, t, h, ty in exc if f <= b < t))
        _, op, arg = body_ins[-1]
        code = [op + (" " + arg if arg else "") for _, op, arg in body_ins if op != "nop"]
        if op == "goto":
            succ, code = [int(re.search(r"L(\d+)", arg).group(1))], code[:-1]
        elif op in ("ifeq", "ifne") and len(code) > 1 and code[-2] in ("iconst_0", "iconst_1"):
            t = int(re.search(r"L(\d+)", arg).group(1))
            succ, code = [t if (op == "ifeq") == (code[-2] == "iconst_0") else e], code[:-2]
        elif op.startswith("if"):
            t = int(re.search(r"L(\d+)", arg).group(1))
            succ, cond = [t, e], op
            if op in INVERT:
                succ, cond = [e, t], INVERT[op]
            code = code[:-1] + [cond]
        elif op in ("tableswitch", "lookupswitch"):
            pairs = re.findall(r"(-?\d+|default): L(\d+)", arg)
            dflt = dict(pairs).get("default")
            pairs = [(k, t) for k, t in pairs if k == "default" or t != dflt]
            succ = [int(t) for _, t in pairs]
            code = code[:-1] + [op + " " + ",".join(k for k, _ in pairs)]
        elif op in ENDS:
            succ = []
        else:
            succ = [e]
        blocks[b] = (code, succ, handlers)

    def resolve(b):
        seen = set()
        while b in blocks and not blocks[b][0] and len(blocks[b][1]) == 1 and b not in seen:
            seen.add(b)
            b = blocks[b][1][0]
        return b

    for b, (code, succ, handlers) in list(blocks.items()):
        if code and code[-1].split()[0] in ("tableswitch", "lookupswitch"):
            op, keys = code[-1].split()[0], code[-1].split()[1].split(",")
            d = resolve(succ[keys.index("default")])
            kept = [(k, t) for k, t in zip(keys, succ) if k == "default" or resolve(t) != d]
            if len(kept) == 1:
                blocks[b] = (code[:-1] + ["pop"], [kept[0][1]], handlers)
            else:
                blocks[b] = (code[:-1] + [op + " " + ",".join(k for k, _ in kept)], [t for _, t in kept], handlers)
    for b, (code, succ, handlers) in list(blocks.items()):
        if code and len(succ) == 1 and resolve(succ[0]) in blocks:
            tc, ts, th = blocks[resolve(succ[0])]
            if not ts and tc and tc[-1].split()[0] in ENDS[:-2] and (len(tc) == 1 or len(tc) == 2 and re.match(r"^([ailfd]load|[ailfd]const|aconst_null|bipush|sipush|ldc)\b", tc[0])):
                blocks[b] = (code + tc, [], handlers)
    terminal = {}
    for b in sorted(blocks):
        c, sc, hs_ = blocks[b]
        if c and not sc and c[-1].split()[0] in ENDS[:-2] and not any(x.split()[0] in ("astore", "istore", "lstore", "fstore", "dstore", "iinc") for x in c):
            key = (tuple(c), tuple(dict.fromkeys(hs_)) if len(c) > 1 else ())
            if key in terminal:
                blocks[b] = ([], [terminal[key]], ())
            else:
                terminal[key] = b
    entry = resolve(0)
    while True:
        real = [b for b in blocks if resolve(b) == b]
        preds = {}
        for b in real:
            for x in blocks[b][1] + [h for _, h in blocks[b][2]]:
                preds[resolve(x)] = preds.get(resolve(x), 0) + 1
        hs = lambda b: tuple(dict.fromkeys((ty, resolve(h)) for ty, h in blocks[b][2]))
        for b in real:
            code, succ, handlers = blocks[b]
            if len(succ) != 1:
                continue
            t = resolve(succ[0])
            if t != b and t != entry and t in blocks and preds.get(t) == 1 and hs(t) == hs(b):
                tc, ts, th = blocks[t]
                blocks[b] = (code + tc, ts, handlers)
                blocks[t] = ([], [b], ())
                break
        else:
            break

    order, num, stack = [], {}, [entry]
    while stack:
        b = stack.pop()
        if b in num or b not in blocks:
            continue
        num[b] = len(order)
        order.append(b)
        code, succ, handlers = blocks[b]
        stack.extend(reversed([resolve(x) for x in succ] + [resolve(h) for _, h in handlers]))
    if structured:
        return [(blocks[b][0], [num.get(resolve(x)) for x in blocks[b][1]],
                 list(dict.fromkeys((ty, num.get(resolve(h))) for ty, h in blocks[b][2]))) for b in order]
    out = []
    for b in order:
        code, succ, handlers = blocks[b]
        out.append("B%d: %s -> %s %s" % (num[b], "; ".join(code), [num.get(resolve(x), "?") for x in succ],
                                        [(ty, num.get(resolve(h), "?")) for ty, h in handlers]))
    names = {}
    text = "\n".join(out)
    for w in re.findall(r"\bw[dpu]\d+\b", text):
        names.setdefault(w, "v%d" % len(names))
    return re.sub(r"\bw[dpu]\d+\b", lambda m: names[m.group(0)], text).split("\n")


def cfg_equal(a, b):
    ma, mb = methods_of(a), methods_of(b)
    if set(ma) != set(mb):
        return False
    return all(ma[m] == mb[m] or cfg_canon(ma[m], m) == cfg_canon(mb[m], m) for m in ma)


SYNTHETIC = re.compile(r"\b(?:class|array)\$[\w$]*;$|\bclass\$\(java\.lang\.String\)|\baccess\$\w*\(|\b(?:this|val)\$\w*;$| cap@\w+;$")
LEVELS = ("same", "layout", "equiv", "diff")


def method_status(ma, mb, m, owner):
    if ma == mb:
        return "same"
    if cfg_canon(ma, m) == cfg_canon(mb, m):
        return "layout"
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import lsdsem
    try:
        if lsdsem.sem_equal(ma, mb, m, owner):
            return "equiv"
    except Exception:
        pass
    return "diff"


def class_status(a, b, owner):
    """Worst method status, synthetic members (class literal caches, accessors, captured variables) aside."""
    if a == b:
        return "same", []
    ma = {m: v for m, v in methods_of(a).items() if not SYNTHETIC.search(m) and not (m == "static {};" and v == ["0: return"])}
    mb = {m: v for m, v in methods_of(b).items() if not SYNTHETIC.search(m) and not (m == "static {};" and v == ["0: return"])}
    for m in [m for m in mb if m not in ma and re.search(r"\babstract\b", m)]:
        del mb[m]
    out = [(m, "diff") for m in sorted(set(ma) ^ set(mb))]
    out += [(m, method_status(ma[m], mb[m], m, owner)) for m in sorted(set(ma) & set(mb))]
    if not out or all(st == "same" for _, st in out):
        fa, fb = methods_of(a), methods_of(b)
        for m in [m for m in fb if m not in fa and re.search(r"\babstract\b", m)]:
            del fb[m]
        ha, hb = a[0], b[0]
        if re.search(r"\$\d+ ", hb) and not library(owner):
            hb = hb.replace("final class ", "class ", 1)
        if ha == hb and fa == fb:
            return "same", []
    worst = max((LEVELS.index(st) for _, st in out), default=1)
    return LEVELS[max(worst, 1)], [x for x in out if x[1] != "same"]


_SUPERS = {}


def superclasses(jar=None):
    jar = jar or ORIG
    if jar in _SUPERS:
        return _SUPERS[jar]
    sup = {}
    with zipfile.ZipFile(jar) as z:
        for name in z.namelist():
            if not name.endswith(".class"):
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
                elif tag in (3, 4, 9, 10, 11, 12):
                    p += 5
                elif tag in (5, 6):
                    p += 9
                    i += 1
                elif tag in (8, 16):
                    p += 3
                elif tag == 15:
                    p += 4
                else:
                    p += 5
                i += 1
            this, super_ = struct.unpack_from(">HH", d, p + 2)
            if super_:
                sup[utf8[cls[this]]] = utf8[cls[super_]]
    _SUPERS[jar] = sup
    return sup


def checked(handler):
    """Whether a handler type ("Class a/b/C") catches only checked exceptions."""
    if not handler.startswith("Class "):
        return False
    c, sup = handler[6:], superclasses()
    if c in ("java/lang/Throwable", "java/lang/Exception"):
        return False
    while c in sup:
        if c in ("java/lang/RuntimeException", "java/lang/Error"):
            return False
        c = sup[c]
    return True


def context_profile(lines):
    """Per method: each call, field write, new and throw with its context
    (inside a monitor, inside a loop, covering exception handlers)."""
    out = {}
    for name, body in methods_of(lines).items():
        ins = [LINE.match(l).groups() for l in body if LINE.match(l)]
        n = len(ins)
        if not n:
            continue
        exc = parse_exc(body, ins)
        ins, exc = classlits(ins, exc)
        succ = successors(ins)
        hsucc = [list(s_) for s_ in succ]
        for f, t, h, _ in exc:
            for i in range(f, min(t, n)):
                if h < n:
                    hsucc[i].append(("h", h))
        depth = [None] * n
        work = [(0, 0)]
        while work:
            i, d = work.pop()
            if i >= n or (depth[i] is not None and depth[i] >= d):
                continue
            depth[i] = d
            op = ins[i][1]
            after = d + (op == "monitorenter") - (op == "monitorexit")
            for s_ in hsucc[i]:
                work.append((s_[1], d) if isinstance(s_, tuple) else (s_, after))
        index, low, onstack, stack, comp = {}, {}, set(), [], [None] * n
        counter = [0]
        for root in range(n):
            if root in index:
                continue
            it = [(root, iter(succ[root]))]
            index[root] = low[root] = counter[0]
            counter[0] += 1
            stack.append(root)
            onstack.add(root)
            while it:
                v, children = it[-1]
                for w in children:
                    if w not in index:
                        index[w] = low[w] = counter[0]
                        counter[0] += 1
                        stack.append(w)
                        onstack.add(w)
                        it.append((w, iter(succ[w])))
                        break
                    if w in onstack:
                        low[v] = min(low[v], index[w])
                else:
                    it.pop()
                    if it:
                        low[it[-1][0]] = min(low[it[-1][0]], low[v])
                    if low[v] == index[v]:
                        members = []
                        while True:
                            w = stack.pop()
                            onstack.discard(w)
                            members.append(w)
                            if w == v:
                                break
                        loop = len(members) > 1 or v in succ[v]
                        for w in members:
                            comp[w] = loop
        prof = set()
        for i, (_, op, arg) in enumerate(ins):
            if depth[i] is None:
                continue
            if re.search(r"java/lang/(String|StringBuffer)[.\s]|class java/lang/StringBuffer$", arg or ""):
                continue
            if op.startswith("invoke") or op in ("putfield", "putstatic", "new", "athrow"):
                handlers = tuple(sorted(set(ty for f, t, h, ty in exc if f <= i < t
                                            and (op.startswith("invoke") or not checked(ty)))))
                prof.add((op + " " + (arg or ""), ("locked" if depth[i] else "unlocked", "loop" if comp[i] else "straight", handlers)))
        out[name] = prof
    return out


def context_diffs(a, b):
    pa, pb = context_profile(a), context_profile(b)
    diffs = []
    for m in sorted(set(pa) & set(pb)):
        x, y = pa[m], pb[m]
        for k in sorted({k for k, _ in x} & {k for k, _ in y}):
            cx = sorted({c for kk, c in x if kk == k})
            cy = sorted({c for kk, c in y if kk == k})
            if cx != cy:
                diffs.append("%s: %s %s -> %s" % (m, k, cx, cy))
    return diffs


def dump(jar, names, jobs=16, batch=64):
    chunks = [names[i:i + batch] for i in range(0, len(names), batch)]
    res = {}
    with ThreadPoolExecutor(jobs) as ex:
        for d in ex.map(lambda c: javap(jar, c), chunks):
            res.update(d)
    return res


ANON = re.compile(r"\$\d")


def anon_pairs(a, b):
    """Pair anonymous classes of the original (a) and the rebuild (b) by shape; returns rebuild name -> original name."""
    def shape(lines):
        txt = [re.sub(r"[\w/.$]*\$\d[\w/.$]*", "#", l) for l in lines]
        members = {l for l in txt[1:] if not LINE.match(l) and not EXCL.match(l) and not SYNTHETIC.search(l)}
        return re.sub(r"^.*?class # ", "", txt[0]) if txt else "", members

    groups = {}
    for n in a:
        if ANON.search(n):
            groups.setdefault(n.split("$")[0], [[], []])[0].append(n)
    for n in b:
        if ANON.search(n):
            groups.setdefault(n.split("$")[0], [[], []])[1].append(n)
    out = {}
    for xs, ys in groups.values():
        sa = {x: shape(a[x]) for x in xs}
        sb = {y: shape(b[y]) for y in ys}
        def code(lines):
            return [re.sub(r"[\w/.$]*\$\d[\w/.$]*", "#", l) for l in lines if LINE.match(l)]

        import difflib
        cand = sorted(((len(sa[x][1] & sb[y][1]) - len(sa[x][1] ^ sb[y][1]),
                        round(difflib.SequenceMatcher(None, code(a[x]), code(b[y]), autojunk=False).ratio(), 3), x == y, x, y)
                       for x in xs for y in ys if sa[x][0] == sb[y][0]), reverse=True)
        used_x, used_y = set(), set()
        for _, _, _, x, y in cand:
            if x not in used_x and y not in used_y:
                used_x.add(x)
                used_y.add(y)
                out[y] = x
    return out


def rename_classes(lines, mapping):
    if not mapping:
        return lines
    keys = sorted(mapping, key=len, reverse=True)
    pat = re.compile("|".join(re.escape(k) + r"(?![\w$])" for k in keys + [k.replace("/", ".") for k in keys]))
    full = dict(mapping)
    full.update({k.replace("/", "."): v.replace("/", ".") for k, v in mapping.items()})
    return [pat.sub(lambda m: full[m.group(0)], l) for l in lines]


def canon_captures(lines):
    """Captured variables and outer references named after the constructor parameter that fills them."""
    names, prev = {}, None
    for l in lines:
        m = LINE.match(l)
        if not m:
            prev = None
            continue
        op, arg = m.group(2), m.group(3) or ""
        fm = re.match(r"^Field \S+\.((?:val|this)\$\w+):", arg)
        if op == "putfield" and fm and prev:
            names.setdefault(fm.group(1), "cap@" + prev)
        pm = VARREF.match(op + (" " + arg if arg else ""))
        prev = (pm.group(3) or pm.group(4)) if pm and pm.group(2) == "load" else None
    if not names:
        return lines
    pat = re.compile(r"\b(" + "|".join(re.escape(k) for k in names) + r")\b")
    return [pat.sub(lambda m: names[m.group(1)], l) for l in lines]


def _status(item):
    n, x, y = item
    x, y = canon_captures(x), canon_captures(y)
    st, methods = class_status(x, y, n)
    return n, st, methods, context_diffs(x, y) if st != "same" else []


def compare(args):
    import multiprocessing
    rebuilt = os.path.join(OUT, "lsd.jar")
    if args.jxe:
        fetch_jxe2jar()
        rebuilt = os.path.join(OUT, "lsd-jxe.jar")
        run([sys.executable, os.path.join(JXE2JAR, "src/jxe2jar.py"), os.path.join(OUT, "lsd.jxe"), rebuilt])
    with open(os.path.join(OUT, "failed.txt")) as f:
        failed = {l.strip()[:-5] for l in f if l.strip()}
    names = [n for n in class_names(ORIG) if n.split("$")[0] not in failed and not library(n)]
    if args.cls:
        names = [n for n in names if any(n == c.replace(".", "/") or n.startswith(c.replace(".", "/") + "$") for c in args.cls)]
    a = dump(ORIG, names)
    outers = {n.split("$")[0] for n in names}
    b = dump(rebuilt, [n for n in class_names(rebuilt) if n.split("$")[0] in outers])
    pairs = anon_pairs(a, b)
    b = {pairs.get(k, k): rename_classes(v, pairs) for k, v in b.items()}
    with open(os.path.join(OUT, "renamed.txt"), "w") as f:
        f.write("".join("%s -> %s\n" % (k, v) for k, v in sorted(pairs.items()) if k != v))
    missing = [n for n in names if n not in b]
    with multiprocessing.Pool() as pool:
        res = pool.map(_status, [(n, a[n], b[n]) for n in names if n in b], chunksize=8)
    res += [(n, "diff", [("<no rebuilt class>", "diff")], []) for n in missing]
    by = {lvl: [n for n, st, _, _ in res if st == lvl] for lvl in LEVELS}
    locks = {n: d for n, _, _, d in res if d}
    with open(os.path.join(OUT, "compare.txt"), "w") as f:
        f.write("".join("%s %s\n" % (st, n) for lvl in LEVELS for n, st, _, _ in res if st == lvl))
    with open(os.path.join(OUT, "methods.txt"), "w") as f:
        f.write("".join("%s %s %s\n" % (st, n, m) for n, _, ms, _ in res for m, st in ms))
    with open(os.path.join(OUT, "locks.txt"), "w") as f:
        f.write("".join("%s\n%s\n" % (n, "".join("  %s\n" % l for l in d)) for n, d in sorted(locks.items())))
    nm = collections.Counter(st for _, _, ms, _ in res for _, st in ms)
    print("compared %d classes from source: %d identical code, %d identical control flow (block layout differs), "
          "%d equivalent statements (temporaries, casts, compiler idioms), %d differ (out/lsd/compare.txt)"
          % (len(names), len(by["same"]), len(by["layout"]), len(by["equiv"]), len(by["diff"])))
    print("methods not identical: %d layout, %d equivalent, %d differ (out/lsd/methods.txt)" % (nm["layout"], nm["equiv"], nm["diff"]))
    print("%d classes run calls, field writes, new or throw in a different context (lock, loop, exception handlers) than the original (out/lsd/locks.txt)" % len(locks))
    if args.cls:
        import difflib
        for n in by["diff"]:
            sys.stdout.writelines(difflib.unified_diff([l + "\n" for l in a[n]], [l + "\n" for l in b[n]], "orig/" + n, "rebuilt/" + n, n=3))


def check(args):
    import difflib
    import tempfile
    files = [rel(f) if os.path.exists(f) else f for f in args.files]
    stubs = compile_stubs()
    with tempfile.TemporaryDirectory() as tmp:
        p = subprocess.run(JAVAC + ["-bootclasspath", ORIG + ":" + jdk_rt(), "-classpath", stubs, "-d", tmp] + [src(f) for f in files],
                           capture_output=True, text=True)
        if p.returncode:
            sys.exit((p.stdout + p.stderr).replace(SRC + "/", "").replace(HARMAN + "/", ""))
        javac_late(files, stubs, tmp)
        strip_debug(tmp)
        jar = os.path.join(tmp, "check.jar")
        built = []
        with zipfile.ZipFile(jar, "w") as z:
            for d, _, fs in os.walk(tmp):
                for f in fs:
                    if f.endswith(".class"):
                        name = os.path.relpath(os.path.join(d, f), tmp)
                        z.write(os.path.join(d, f), name)
                        built.append(name[:-6])
        outers = {n.split("$")[0] for n in built}
        names = sorted(n for n in class_names(ORIG) if n.split("$")[0] in outers)
        a, b = dump(ORIG, names), dump(jar, built)
        pairs = anon_pairs(a, b)
        b = {pairs.get(k, k): rename_classes(v, pairs) for k, v in b.items()}
        orig = set(names)
        for n in names:
            if n not in b:
                print("diff %s\nMETHOD diff <no rebuilt class>" % n)
                continue
            x, y = canon_captures(a[n]), canon_captures(b[n])
            d = list(difflib.unified_diff([l + "\n" for l in x], [l + "\n" for l in y], "orig/" + n, "rebuilt/" + n, n=args.context))
            st_, ms = class_status(x, y, n)
            print("%s %s" % (st_, n))
            if args.diff:
                sys.stdout.writelines(d)
            for m, st in ms:
                print("METHOD %s %s" % (st, m))
            for l in context_diffs(a[n], b[n]):
                print("CONTEXT " + l)
        for n in sorted(set(b) - orig):
            print("new  %s" % n)


def main():
    os.makedirs(os.path.join(OUT, "nosrc"), exist_ok=True)
    ap = argparse.ArgumentParser(description="lsd.jxe (Java HMI): decompile, rebuild, compare")
    sub = ap.add_subparsers(dest="cmd", required=True)
    g = sub.add_parser("gen")
    g.add_argument("--jar", help="use this jxe2jar output of lsd.jxe instead of converting")
    g.add_argument("--no-decompile", action="store_true", help="only write out/lsd/orig.jar")
    g.set_defaults(fn=gen)
    sub.add_parser("ref", help="the original image's library classes, resources and orders into out/lsd/ref").set_defaults(fn=ref)
    sub.add_parser("build").set_defaults(fn=build)
    x = sub.add_parser("jxe", help="romize out/lsd/lsd.jar into out/lsd/lsd.jxe")
    x.add_argument("--jar", help="romize this jar instead, into out/lsd/<name>.jxe (orig.jar: round trip of the original)")
    x.add_argument("--vendor", action="store_true", help="romize like the firmware's jar2jxe build: original pool order, "
                   "store/load peephole, verification")
    x.set_defaults(fn=jxe)
    c = sub.add_parser("compare")
    c.add_argument("cls", nargs="*", help="classes to diff (dotted or slashed, inner classes included)")
    c.add_argument("--jxe", action="store_true", help="compare out/lsd/lsd.jxe (from jxe) unpacked by jxe2jar, as the original is")
    c.set_defaults(fn=compare)
    k = sub.add_parser("check", help="compile single src/lsd or src/lsd-harman files and diff their classes against the original")
    k.add_argument("-C", "--context", type=int, default=3)
    k.add_argument("-d", "--diff", action="store_true", help="print the javap diff")
    k.add_argument("files", nargs="+")
    k.set_defaults(fn=check)
    args = ap.parse_args()
    args.fn(args)


if __name__ == "__main__":
    main()
