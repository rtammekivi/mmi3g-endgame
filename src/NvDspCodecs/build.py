import os
import re
import sys

sys.path.insert(0, "tools")
import ticoff
import ticompile

TI = all(any(map(os.path.exists, os.environ.get(name, "").split())) for name in ("TI_CGT_C6000", "TI_CGT_C6000_4_32"))
out = "NvDspCodecs.elf"
outs = "stock/identical.ok improved/patches.ok" * TI
orig = "efs-system_41/etc/NvDspCodecs.elf"
fw = "hnav-eu hnav-us hnav-cn"
differs = ("the improved image: H.264 Baseline up to 800 wide and High, an 800-wide video port, picture times, pictures over PCI, "
           "research/NvDspCodecs.md")
STOCK = "stock/NvDspCodecs.elf"

LAYOUT = "layout/NvDspCodecs.sections"
UNITS = "layout/NvDspCodecs.units"
FUNCTIONS = "layout/NvDspCodecs.functions"
IMPROVED = "layout/NvDspCodecs.improved"
SYMBOLS = "layout/NvDspCodecs.symbols"
C64AVC = "com/c64avc/src"
C64AVC_SOURCES = """c64avc_tables.c c64avc_bitstream.c c64avc_dpb.c c64avc_qdma.c c64avc_cabac.c c64avc_intra.c c64avc_mc.c c64avc_itrans.c
c64avc_deblk.c c64avc_dec.c c64x/c64avc_cabac_mb.asm c64x/c64avc_cabac_mv.asm c64x/c64avc_cabac_p.asm c64x/c64avc_cabac_res.asm
c64x/c64avc_cabac_resw.asm c64x/c64avc_cabac_tail.asm c64x/c64avc_deblk_c64x.asm c64x/c64avc_dec_c64x.asm c64x/c64avc_intra_c64x.asm
c64x/c64avc_itrans_c64x.asm c64x/c64avc_jmp_c64x.asm c64x/c64avc_mc_c64x.asm c64x/c64avc_qdma_c64x.asm"""
C64AVC_USES = """nv_mem_calloc nv_mem_alloc nv_mem_free heap_video heap_internal var_8093e6f4 dman_release_channels memtab_free av_stream_get_pts
video_display_get_frame video_display_close pcipic_queue_picture codec_event_pool_free codec_base_free"""
CC = "$GCC_TIC6X/bin/tic6x-elf-gcc -march=c64x -mlittle-endian -ffreestanding"


def unit(b, source, flags):
    stem = source.rsplit("/", 1)[-1].rsplit(".", 1)[0]
    asm = b.run("cc/%s.s" % stem, "%s %s -S -o $out $in" % (CC, " ".join(flags)), source)
    return b.run("units/%s.s" % stem, "$python tools/dspunit.py $in $out " + stem, asm)


def included(source):
    found = []
    for name in re.findall(r'^#include "(.+\.c)"', open(source).read(), re.M):
        path = os.path.normpath(os.path.join(os.path.dirname(source), name))
        found += [path, *included(path)]
    return found


def functions(b, needs, section, compilers, lines, layout=FUNCTIONS, place="", define=""):
    listed, split, gaps = {}, set(), {}
    for address, size, source, name, *flags in lines:
        if name.startswith(".gap="):
            gaps[source] = gaps.get(source, "") + " %s=%s" % (name[len(".gap="):], size)
            continue
        listed.setdefault(source, (flags, []))[1].append((int(address, 16), ticoff.unit_name(source, name)))
        if name.startswith(".text:"):
            split.add(source)
    headers = [path for path in b.files(b.folder) if path.endswith(".h")]
    for source, (flags, names) in listed.items():
        stem = os.path.splitext(os.path.relpath(source, b.folder))[0]
        version, flags = ticompile.version(flags)
        if version not in compilers:
            package, link, _ = ticompile.COMPILERS[version]
            compilers[version] = b.run(link, "nix build --out-link $out .#" + package)
        cgt = compilers[version]
        obj = b.run("%sti/%s.obj" % (place, stem), "$python tools/ticompile.py %s $in $out%s -- %s%s %s -i%s -i%s -i%s/include" % (
            cgt, gaps.get(source, ""), ticompile.COMPILERS[version][2], define, " ".join(["-mo"] * (source in split) + flags), os.path.dirname(source), b.folder, cgt),
                    source, needs=[cgt, *headers, *included(source)])
        placed = [(section(address), name) for address, name in names if section(address)]
        made = b.run(["%sunits/%s.s" % (place, name) for _, name in placed],
                     "$python tools/dspcoff.py %s %s $in $outdir/%sunits" % (layout, source, place), obj, needs=layout.split("+"))
        for (part, _), path in zip(placed, made):
            needs[part].append(path)


def build(b):
    patches = b.source("patches.txt")
    if not TI:
        print("NvDspCodecs: TI's compilers are not in the Nix store, the image is made from patches.txt")
        b.run(out, "$python tools/dsp_patch.py $in %s $out" % patches, b.firmware(orig), needs=[patches])
        return
    parts = [(words[0], int(words[1], 16), int(words[2], 16)) for words in b.words(LAYOUT)]
    needs = {name: [] for name, _, _ in parts}

    def section(address):
        return next((n for n, start, size in parts if start <= address < start + size), None)

    for address, _, source, *flags in b.words(UNITS):
        needs[section(int(address, 16))].append(unit(b, source, flags or ["-O2"]))
    compilers = {}
    functions(b, needs, section, compilers, b.words(FUNCTIONS))
    stock = image(b, needs, FUNCTIONS, STOCK)
    b.run("stock/identical.ok", "cmp $in && touch $out", stock, b.firmware(orig))
    layout, changed = FUNCTIONS + "+" + IMPROVED, {words[2] for words in b.words(IMPROVED)}
    improved = {name: list(units) for name, units in needs.items()}
    functions(b, improved, section, compilers, [["%x" % address, "%x" % size, source, name, *flags] for address, size, source, name, flags
                                                in ticoff.lines(layout) if source in changed], layout, "improved/", " -DIMPROVED")
    built = image(b, improved, layout, out, "improved/", [pcipic, lambda b, program: c64avc(b, program, compilers["5.1.0"])])
    b.run("improved/patches.ok", "$python tools/dsp_patch.py --check %s $in %s $out" % (b.firmware(orig), patches), built,
          needs=[b.firmware(orig), patches])


def c64avc(b, program, cgt):
    folder, place = b.folder + "/c64avc", "improved/c64avc/"
    upstream = b.run("c64avc-src", "nix build --out-link $out .#c64avc-src")
    flags = "-mv6400 -o3 --mem_model:data=far -mi2000 -DNDEBUG -DIMPROVED '-D__attribute__(x)=' -i%s -i%s/%s -i%s/wrappers -i%s -i%s/include" % (
        folder, upstream, C64AVC, b.folder, cgt, cgt)
    sources = [folder + "/avchigh.c", folder + "/intrinsics.c"] + ["%s/%s/%s" % (upstream, C64AVC, name) for name in C64AVC_SOURCES.split()]
    headers = [path for path in b.files(b.folder) if path.endswith(".h")]
    objects = [b.run("%s%s.obj" % (place, os.path.splitext(os.path.basename(source))[0]), "$python tools/ticompile.py %s %s $out -- %s%s" % (cgt, source, flags, " -ml3" * source.startswith(folder)),
                     needs=[cgt, upstream, *headers] + [source] * source.startswith(folder)) for source in sources]
    names = b.run(place + "image.cmd", "$BINUTILS_TIC6X/bin/tic6x-elf-nm $in | awk '$$3 ~ /^(%s)$$/ { print \"_\" $$3 \" = 0x\" $$1 \";\" }' > $out" % "|".join(C64AVC_USES.split()), program)
    return b.run(place + "c64avc.out", "%s/bin/lnk6x -q -x -m $outdir/%sc64avc.map -o $out $in -l %s/lib/rts6400.lib" % (cgt, place, cgt), *objects, folder + "/avchigh.cmd", names)


def pcipic(b, program):
    folder, tool = b.folder + "/pcipic", "$BINUTILS_TIC6X/bin/tic6x-elf-"
    asm = b.run("improved/pcipic/pcipic.s", "%s -O2 -fno-builtin -mlong-calls -msdata=none -S -o $out $in" % CC, folder + "/pcipic.c",
                needs=[folder + "/pcipic.h", folder + "/dsp.h"])
    objects = [b.run("improved/pcipic/%s.o" % name, tool + "as -march=c64x -mlittle-endian -o $out $in", source)
               for name, source in (("entry", folder + "/entry.s"), ("pcipic", asm))]
    return b.run("improved/pcipic/pcipic.elf", tool + "ld -EL --no-warn-rwx-segments -T %s/pcipic.ld -R %s -o $out $in" % (folder, program),
                 *objects, needs=[folder + "/pcipic.ld", program])


def image(b, needs, layout, output, place="", added=()):
    *asm, script = b.run(["%sasm/%s.s" % (place, name) for name in needs] + [place + "asm/link.lds"],
                         "$python tools/dspasm.py $in %s %s %s %s $outdir/%sasm" % (LAYOUT, UNITS, layout, SYMBOLS, place), b.firmware(orig),
                         needs=[LAYOUT, UNITS, *layout.split("+"), SYMBOLS])
    objects = [b.run("%sobj/%s.o" % (place, name), "$BINUTILS_TIC6X/bin/tic6x-elf-as -march=c64x -mlittle-endian -mno-dsbt "
                     "%s-I $outdir/units -o $out $in" % ("-I $outdir/%sunits " % place if place else ""), source, needs=needs[name])
               for name, source in zip(needs, asm)]
    program = b.run(place + "NvDspCodecs.linked", "$BINUTILS_TIC6X/bin/tic6x-elf-ld -EL -e 0 --no-warn-rwx-segments -T %s "
                    "-o $out $in" % script, *objects, needs=[script])
    more = [add(b, program) for add in added]
    return b.run(output, "$python tools/dspelf.py %s %s $out %s" % (program, LAYOUT, " ".join(more)), program, *more, needs=[LAYOUT])
