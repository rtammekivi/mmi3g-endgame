out = "cpd"
fw = "hnav-eu hnav-us hnav-cn"
files = {"efs+:bin/cpd": "cpd"}

LIBGCC = "_udivsi3_i4", "_sdivsi3_i4", "_movstr_i4", "_udivmoddi4", "_ashldi3", "divdi"
LIBRARIES = "libusbdi.so.2", "libsocket.so.2", "libasound.so.2", "libm.so.2", "libc.so.2"
CPL = ".cache/bmw-cic-mmi/cpl/src/"
LWIP = ".cache/lwip/src/"
MONOCYPHER = ".cache/monocypher/src/"
MBEDTLS = ".cache/mbedtls/library/"
INCLUDES = ("src/cpd", "src/aad", "src/dspwatch", CPL, CPL + "common", CPL + "airplay", CPL + "iap2", CPL + "wired", CPL + "net", CPL + "cic",
            CPL + "lwip_port", LWIP + "include", MONOCYPHER, MONOCYPHER + "optional", ".cache/mbedtls/include")
FLAGS = "-O2 -std=gnu99 -D_QNX_SOURCE -DMBEDTLS_USER_CONFIG_FILE='\"mbedtls_user_config.h\"' " + " ".join("-I" + path for path in INCLUDES)
CPP = "$GCC_3_4_4/gcc/xgcc -B$GCC_3_4_4/gcc/ -E -P -x assembler-with-cpp -m4 -ml -I%sairplay $in > $out" % CPL
CPD = "main", "avcc", "nmea", "route", "voice", "usb_prio", "usb_recover"
AAD = "feed", "feedrm", "iom", "avclock", "audio", "audiocfg", "focus", "resample", "player", "gps", "nav", "rgi", "starter"


def build(b):
    words = b.words("src/cpd/sources.txt")
    paths = {folder: [root + name for kind, name in words if kind == folder]
             for folder, root in (("cpl", CPL), ("lwip", LWIP), ("monocypher", MONOCYPHER))}
    fetched = [path for group in paths.values() for path in group]
    b.ninja.rule("cp_deps", "tools/cp_deps.sh", keep=True, restat="1", description="fetch cpl, lwIP and Monocypher")
    b.ninja.build("cp_deps", fetched, implicit=["tools/cp_deps.sh"])
    tls = [MBEDTLS + "%s.c" % name for name, in b.words("src/aad/mbedtls.txt") if name not in ("net_sockets", "timing")]
    b.headers += [tls[0], fetched[0], b.write("dspcode.inc", "")]
    for size in 120, 180:
        b.header("icon%d.inc" % size, "od -An -v -tx1 $in | sed 's/ /,0x/g;s/^,//;s/$$/,/' > $out", "src/cpd/icon%d.png" % size)

    start, end = b.crt("crt1", "crti", "crtbegin", shared=False, abs=False, nonote=())
    libgcc = b.archive("libgcc.a", *[b.sdk(name, "--isa=sh4") for name in LIBGCC], b.libgcc2("lshrdi3", "sh4"))

    def units(folder, sources, flags):
        return [b.cc(path, FLAGS + flags, "sh4", output=folder + "/" + path.rsplit("/", 1)[1].removesuffix(".c"))
                if path.endswith(".c") else
                b.assemble(b.run(folder + "/" + path.rsplit("/", 1)[1].removesuffix(".S") + ".s", CPP, path),
                           folder + "/" + path.rsplit("/", 1)[1].removesuffix(".S") + ".o", "--isa=sh4")
                for path in sources]

    ours = units("main", ["src/cpd/%s.c" % name for name in CPD], " -Wall -I" + b.out) + \
        units("aad", ["src/aad/%s.c" % name for name in AAD], " -Wall -DATTACH_FLAGS=_RESMGR_FLAG_BEFORE") + \
        units("aad", ["src/dspwatch/tsapi.c"], " -w -I" + b.out)
    archives = [b.archive("lib%s.a" % folder, *units(folder, sources, " -w -Dusbd_connect=cpd_usbd_connect"))
                for folder, sources in (*paths.items(), ("mbedtls", tls))]
    b.link("cpd", *start, *ours, *archives, *archives, libgcc, *[b.stub(name) for name in LIBRARIES], *end,
           options="-z now -z nocombreloc -s")
