import os
from glob import glob

from addresses import Addresses

out = "MMI3GApplication"
orig = "ifs-root_41/mnt/ifs-root/usr/apps/MMI3GApplication"
differs = ("A2DP fixes, own versions in the consistency check, the SVM list of an update accepted, "
           "navigation database FSC check skipped, layout/MMI3GApplication.pinned")

NAME = "MMI3GApplication"
LAYOUT = "layout/" + NAME
POOL = "mmi3gapplication"
SOURCE = ("GCC_2_95_3=$GCC_2_95_3 GCC_2_95_3_QNX_NTO=$GCC_2_95_3_QNX_NTO GCC_3_4_4=$GCC_3_4_4 "
          "GCC_3_4_4_SJLJ=$GCC_3_4_4_SJLJ GCC_3_4_4_SRC=$GCC_3_4_4_SRC QNX_INCLUDE=$QNX_INCLUDE BINUTILS_2_16_1=$BINUTILS_2_16_1 OBJCOPY=$objcopy "
          "$python -I tools/appsource.py %s --output $folder --objects $objects --depfile $folder/$objects.d $how -- $in $flags")

ZLIB = ("https://zlib.net/fossils/zlib-1.2.3.tar.gz", "https://downloads.sourceforge.net/project/libpng/zlib/1.2.3/zlib-1.2.3.tar.gz")
ZLIB_SHA = "1795c7d067a43174113fdf03447532f373e1c6c57c08d61d9e4e9be5e244b05e"
ZLIB_FILES = ["inflate", "inffast", "deflate", "crc32", "adler32", "zutil", "trees", "inftrees"]
ZLIB_HEADERS = ["crc32", "deflate", "inffast", "inffixed", "inflate", "inftrees", "trees", "zconf", "zlib", "zutil"]
JPEG = "https://www.ijg.org/files/jpegsrc.v6b.tar.gz"
JPEG_SHA = "75c3ec241e9996504fe02a9ed4d12f16b74ade713972f3db9e65ce95cd27e35d"
JPEG_GROUPS = [["jdapimin", "jdapistd", "jdinput", "jdmarker", "jdmaster", "jdmerge", "jdphuff", "jdpostct", "jdsample",
                "jerror", "jmemmgr"], ["jmemnobs", "jquant1", "jquant2"], ["jutils"],
               ["jcomapi", "jdcoefct", "jdcolor", "jddctmgr", "jdhuff", "jdmainct", "jidctflt", "jidctfst", "jidctint",
                "jidctred"]]
JPEG_HEADERS = ["jdct", "jdhuff", "jerror", "jinclude", "jmemsys", "jmorecfg", "jpegint", "jpeglib", "jversion"]
PNG = "https://download.sourceforge.net/libpng/libpng-1.2.5.tar.gz"
PNG_SHA = "e28e625d187dbfe51f49b6663ca412cb134da0afbdc332eb4f663855effc846c"
PNG_PATCHES = ("tools/fetch_src.sh .cache/src/libpng-1.2.5-all-patches.txt "
               "124f70df2da63b03718132ee25c07dd09b8d67277983226744213977197bb84d "
               "https://downloads.sourceforge.net/project/libpng/OldFiles/libpng-stable/1.2.5and-older-sec-patchs/"
               "libpng-1.2.5-all-patches.txt")
PNG_GROUPS = [["png", "pngerror", "pngget", "pngmem", "pngpread", "pngread", "pngrio", "pngrtran", "pngrutil", "pngset",
               "pngtrans"], ["pngwio", "pngwrite", "pngwtran", "pngwutil"]]
PNGZ_GROUPS = [["crc32"], ["inflate", "inftrees"], ["adler32", "inffast"], ["deflate"], ["trees"]]
EXTSTR = {"png": "1.2.5 d_09779134", "pngread": "1.2.3 d_0977e46c", "pngwutil": "1.2.3 d_0977e46c"}
PNG_DEFINES = (["SETJMP_NOT_SUPPORTED", "NO_STDIO", "NO_FLOATING_POINT_SUPPORTED", "NO_ASSEMBLER_CODE",
                "NO_WRITE_WEIGHTED_FILTER", "NO_WRITE_ANCILLARY_CHUNKS", "NO_WRITE_TRANSFORMS"] +
               ["NO_%s_%s" % (way, name) for name in ("USER_TRANSFORM", "hIST", "TEXT", "gAMA", "cHRM", "sRGB", "pHYs",
                "oFFs", "pCAL", "tIME", "sBIT", "SHIFT") for way in ("READ", "WRITE")] +
               ["NO_READ_" + name for name in ("GAMMA", "BACKGROUND", "DITHER", "RGB_TO_GRAY", "INVERT", "PACKSWAP",
                                               "SWAP", "STRIP_ALPHA", "OPT_PLTE")])
SECTIONS = " -fno-strict-aliasing -ffunction-sections -fdata-sections"
PLAIN = "-fno-regmove -fno-delayed-branch" + SECTIONS

LIBS1A = ["usr/lib/libpal_core.so", "usr/lib/libparsercreator.so", "usr/lib/libsac.so", "usr/lib/libpdiparser.so",
          "usr/lib/libthirdparty_qdb_icu_3_5.so"]
LIBS1B = ["usr/lib/libsqlite3.so.1", "usr/lib/libm.so.2", "usr/lib/libasound.so.2", None, "usr/lib/libgf.so.1",
          "lib/libusbdi.so.2", "lib/libFF-T2K.so.2", "lib/libFF-T2K-cache.so.2", "lib/libFF-T2K-fm.so.1"]
SWITCHES = {"hnav-us": ["OLD_ADDRESSBOOK_API"], "hnav-cn": ["OLD_HMI"]}
ICU = ["usr/lib/libthirdparty_icu_3_5.so"]
LIBS2 = ["usr/lib/libsocket.so.2", "lib/libecpp-ne.so.4", "../../proc/boot/libc.so.2"]


def pinned(b, at):
    names, exports = source_rule(b, at)
    versions = dict(line.strip().split("=", 1) for line in open(b.settings["FW_VERSION"]))
    defines = " ".join("--define=-D%s=%s" % (name, versions[key]) for name, key in (
        ("IFS_ROOT_VERSION", "ifs-root"), ("EFS_SYSTEM_VERSION", "efs-system")))
    objects = []
    for address, path, *rest in at.pinned(b.pinned_list()):
        sections = [word for word in rest if word.startswith(".") and "=" in word]
        name = b.unit_name(address, path)
        folder = "cs/" + name
        how = "--pinned --address %s %s" % (address, defines)
        obj = b.edge("mmi3g_source", ["%s/c_%s.o" % (folder, address), folder + ".list", folder + ".sums"],
                     [at.source(b.source(path))], [names, exports, b.settings["FW_VERSION"], *b.tools("appsource.py")],
                     folder=b.out, objects=folder, how=how, flags=" ".join(w for w in rest if w not in sections))[0]
        objects.append((name, obj, address, *sections))
    b.pinned(out, b.firmware(orig), objects, pinned=at.layout + ".pinned", link=at.layout + ".link")


def source_rule(b, at):
    names, exports = b.run(["names.txt", "exports.txt"], "$python -I tools/appplace.py names --output $outdir --link $in",
                           at.layout + ".link", rule="run_changed")
    where = "--names %s --exports %s --data %s" % (names, exports, at.text("0x093caf60"))
    if at.tree:
        where += " --tree %s --translated %s" % (at.tree, b.folder)
    where += "".join(" --define=-D" + name for name in SWITCHES.get(b.fw, []))
    b.ninja.rule("mmi3g_source", SOURCE % where, restat="1", depfile="$folder/$objects.d", deps="gcc",
                 description="source $in")
    return names, exports


def sources(b, at, cobjects):
    names, exports = source_rule(b, at)
    checked = b.run("namecheck", "$python -I tools/namecheck.py && touch $out", needs=[
        *(f for f in b.files(b.folder) if f.endswith((".c", ".cc", ".h"))), *sorted(glob(LAYOUT + ".*"))])
    needs = [names, exports, *b.tools("appsource.py")]
    lists, sums, whole = [], [], []
    for address, path, *rest in at.cobjects(cobjects):
        sections = [word for word in rest if word.startswith(".") and "=" in word]
        source = b.source(path)
        objects = "cs/" + (os.path.relpath(source, b.folder) if source.startswith(b.folder) else
                           "%s.%s" % (os.path.basename(source), address))
        given = " ".join("--section=" + s for s in sections)
        how = "--address %s %s" % (address, given) if address != "split" else given
        found = b.edge("mmi3g_source", [objects + ".list", objects + ".sums"], [at.source(source)], needs, [checked],
                       folder=b.out, objects=objects, how=how,
                       flags=" ".join(word for word in rest if word not in sections))
        lists.append(found[0])
        sums.append(found[1])
        if address != "split":
            whole.append(("final/c_%s.o" % address, found[1]))
    return lists, sums, whole


def patched(b, folder, files, fetch, *patches):
    command = "%s && rm -rf $outdir/%s && cp -r .cache/%s $outdir/%s" % (fetch, folder, folder, folder)
    command += "".join(" && patch -s -d $outdir/%s -p1 < %s" % (folder, p) for p in patches)
    own = [p for p in patches if not p.startswith(".cache/")]
    b.run(["%s/%s" % (folder, f) for f in files], command, needs=["tools/fetch_src.sh", *own])
    return "%s/%s" % (b.out, folder)


def fetch(folder, tarball, sha, *urls):
    return "tools/fetch_dir.sh .cache/%s .cache/src/%s %s %s" % (folder, tarball, sha, " ".join(urls))


def libraries(b, at):
    def patch(name):
        return at.source("%s/%s.patch" % (b.folder, name))

    names = " ".join("-D%s=FUN_%s" % tuple(at.text("%s FUN_%s" % tuple(w)).replace("FUN_", "").split())
                     for w in b.words(LAYOUT + ".jpegsyms"))
    zlib = patched(b, "zlib-1.2.3", [f + ".c" for f in ZLIB_FILES] + [f + ".h" for f in ZLIB_HEADERS],
                   fetch("zlib-1.2.3", "zlib-1.2.3.tar.gz", ZLIB_SHA, *ZLIB))
    jpeg = patched(b, "jpeg-6b", [f + ".c" for g in JPEG_GROUPS for f in g] + [f + ".h" for f in JPEG_HEADERS] +
                   ["jconfig.doc"], fetch("jpeg-6b", "jpegsrc.v6b.tar.gz", JPEG_SHA, JPEG), patch("jpeg-6b"))
    png = patched(b, "libpng-1.2.5", [f + ".c" for g in PNG_GROUPS for f in g] + ["png.h", "pngconf.h"],
                  fetch("libpng-1.2.5", "libpng-1.2.5.tar.gz", PNG_SHA, PNG) + " && " + PNG_PATCHES,
                  ".cache/src/libpng-1.2.5-all-patches.txt", patch("libpng-1.2.5"))
    b.header("jpeg/jconfig.h", "cp $in $out", jpeg + "/jconfig.doc")
    b.headers.append(zlib + "/zlib.h")

    merge = "cp $in $out && $python -I tools/mergestr.py $out"
    for f in ZLIB_FILES:
        b.cc("%s/%s.c" % (zlib, f), "-I%s -Os -fno-crossjumping -fno-rerun-cse-after-loop" % zlib + SECTIONS,
             "sh4", output="zlib/" + f)
    for f in sum(JPEG_GROUPS, []):
        b.cc("%s/%s.c" % (jpeg, f), "-I%s/jpeg -I%s -Os %s %s" % (b.out, jpeg, PLAIN, names), "sh4", output="jpeg/" + f, cpu="-m4a")
    raw = [b.cc("%s/%s.c" % (zlib, f), "-I%s -DNOBYFOUR -Os %s %s" % (zlib, PLAIN, names), "sh4", output="pngz/raw/" + f,
                cpu="-m4a", edit=merge) for f in sum(PNGZ_GROUPS, [])]
    renames = b.run("pngz/renames", "$nm -g --defined-only $in > $out.nm && awk 'NF==3 && !seen[$$3]++ "
                    "{printf \" --redefine-sym=%s=pngz_%s\", $$3, $$3}' $out.nm > $out", *raw)
    zcalloc = at.text(" --redefine-sym=zcalloc=FUN_08c3704c --redefine-sym=zcfree=FUN_08c370a8 --redefine-sym=z_errmsg=d_097a6010")
    for f, obj in zip(sum(PNGZ_GROUPS, []), raw):
        b.run("pngz/pngz_%s.o" % f, "$objcopy $$(cat %s)%s $in $out" % (renames, zcalloc), obj, needs=[renames])
    for f in sum(PNG_GROUPS, []):
        extstr = " && $python -I tools/extstr.py $out " + at.text(EXTSTR[f]) if f in EXTSTR else ""
        b.cc("%s/%s.c" % (png, f), "-I%s -I%s %s '-DNULL=((void*)0)' -Os -fexceptions %s %s" % (
            png, zlib, " ".join("-DPNG_" + d for d in PNG_DEFINES), PLAIN, names), "sh4", output="png/" + f, cpu="-m4a",
            gcc="sjlj", edit=merge + extstr, objcopy="$$(cat %s)" % renames, names=[renames])
    groups = [("zlib", "zlib/", ZLIB_FILES)]
    groups += [("jpeg%d" % i, "jpeg/", g) for i, g in enumerate(JPEG_GROUPS, 1)]
    groups += [("pngz%d" % i, "pngz/pngz_", g) for i, g in enumerate(PNGZ_GROUPS, 1)]
    groups += [("png%d" % i, "png/", g) for i, g in enumerate(PNG_GROUPS, 1)]
    return [(name, ["%s%s.o" % (at_, f) for f in files]) for name, at_, files in groups]


def firmware_libraries(b, original):
    root = "ifs-root_41/mnt/ifs-root/"
    nvidia = b.firmware(root + "usr/lib/libGLES_CM.so.6") in b.ninja.outputs
    gles = "usr/lib/libGLES_CM.so.6" if nvidia else "usr/lib/libGLES_CM.so.1"
    groups = {"@LIBS1A": ["usr/lib/libned.so.6", "usr/lib/libEGL.so.6"] * nvidia + LIBS1A,
              "@LIBS1B": [path or gles for path in LIBS1B], "@ICU": ICU, "@LIBS2": LIBS2}
    for path in sum(groups.values(), []):
        b.soshdr(os.path.basename(path), original, os.path.normpath(b.firmware(root + path)))
    return {name: [os.path.basename(path) for path in paths] for name, paths in groups.items()}


def build(b):
    at = Addresses(b, NAME, ["bodies", "cobjects", "link", "placement", "extern", "jpegsyms"])
    if b.pinned_list():
        pinned(b, at)
        return
    original = b.firmware(orig)
    b.ninja.line("\npool %s\n  depth = 1" % POOL)
    for rule, settings in (("mmi3g_heavy", {}), ("mmi3g_heavy_changed", {"restat": "1"})):
        b.ninja.rule(rule, "$command", pool=POOL, **settings)
    b.ninja.rule("mmi3g_place", "$command", pool=POOL, restat="1", rspfile="$list", rspfile_content="$in")
    b.ninja.rule("mmi3g_alias", "$python -I tools/appplace.py alias --output $folder --objcopy $objcopy "
                 "|| { rm -f $folder/final/*.o; exit 1; }", keep=True, description="mmi3g_alias $folder")

    lists, sums, whole = sources(b, at, LAYOUT + ".cobjects")
    real = libraries(b, at)
    shared = firmware_libraries(b, original)
    start, end = b.crt("crt1", "crti", "crtbegin", nonote=())

    here = lambda name: "%s/%s" % (b.out, name)
    step = "$python -I tools/appplace.py "
    objects = [here(o) for _, group in real for o in group]
    command = step + "place --output %s --link %s.link --placement %s.placement --extern %s.extern --jpegsyms %s.jpegsyms" % (
        b.out, *[at.layout] * 4)
    command += " --dropped %s.asm" % at.layout if at.translation else ""
    command += "".join(" --real '%s %s'" % (name, " ".join(group)) for name, group in real)
    command += "".join(" --library %s=%s" % (name, ",".join(paths)) for name, paths in shared.items())
    b.edge("mmi3g_place", ["link.txt", "symbols.txt", "need.txt", "renames.txt", "order.txt", "externs.txt"], lists, [
        *objects, *(at.layout + e for e in (".link", ".placement", ".extern", ".jpegsyms")),
        *([at.layout + ".asm"] if at.translation else []), *b.tools("appplace.py", "link_order.py")],
        command=command + " @" + here("lists"), list=here("lists"))
    b.edge("mmi3g_alias", [name for name, _ in whole], [], [
        here("renames.txt"), *(path for _, path in whole), *b.tools("appplace.py")], folder=b.out)
    layout = b.run("gen/layout.txt", step + "regions --output $outdir --original $in --bodies %s.bodies" % at.layout, original,
                   needs=[at.layout + ".bodies", *b.tools("asmtree.py")])
    roots = b.run("roots.txt", step + "units --output $outdir --original $in --assembler '$as'", original,
                  needs=[layout, *map(here, ("link.txt", "symbols.txt", "need.txt")), *b.tools("linkasm.py")], rule="mmi3g_heavy")
    whole_asm = b.run("asm.json.gz", step + "everything --original $in --bodies %s.bodies --link %s.link --everything $out" % (
        at.layout, at.layout), original, needs=[at.layout + ".bodies", at.layout + ".link",
                                                *b.tools("asmtree.py", "asmsrc.py")], rule="mmi3g_heavy")
    b.run("asm/parts.txt", step + "asm --output $outdir --everything $in", whole_asm,
          needs=[here("link.txt"), *b.tools("asmsrc.py")], rule="mmi3g_heavy_changed")

    names = [" ".join(os.path.relpath(path, b.out) for path in paths) for paths in (start, end)]
    inputs = b.run("inputs.ld", "{ echo 'EXTERN(' && cat $in && echo ')' && echo 'INPUT(%s' && cat %s && echo '%s)'; } > $out" % (
        names[0], here("order.txt"), names[1]), roots, here("externs.txt"), needs=[here("order.txt")])
    program = b.run("MMI3GApplication.elf", "(cd $outdir && %s -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc "
                    "--gc-sections -o MMI3GApplication.elf inputs.ld)" % b.linker(None), needs=[
                        inputs, *sums, *(here(name) for name, _ in whole), *objects, *start, *end,
                        *(here(name) for names in shared.values() for name in names)], rule="mmi3g_heavy")
    b.mkifs_strip(program, "MMI3GApplication", "--fill-bss")
