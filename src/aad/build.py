out = "aad"
outs = "iomplay vidctl tlsbench"
fw = "hnav-eu hnav-us hnav-cn"
files = {
    "efs+:bin/aad": "aad",
    "efs+:bin/vcapctl": "vcapctl",
    "efs+:bin/aaudio": "aaudio",
    "efs+:lsd/images/HMIMediaEvolution/28221.png": "28221.png",
    "efs+:lsd/images/HMIMediaEvolution/28222.png": "28222.png",
    "efs+:lsd/images/HMIMediaEvolution/28223.png": "28223.png",
}

LIBGCC = "_udivsi3_i4", "_sdivsi3_i4", "_movstr_i4", "_udivmoddi4", "_ashldi3", "divdi"
LIBRARIES = "libusbdi.so.2", "libsocket.so.2", "libasound.so.2", "libc.so.2"
FLAGS = "-O2 -std=gnu99 -Isrc/aad -I.cache/mbedtls/include -DMBEDTLS_CONFIG_FILE='\"tls_config.h\"' "
AAD = ("main", "usb", "aa", "pb", "gps", "ch5", "wheel", "rgi", "media", "iom", "feed", "feedrm", "avclock", "tsapi", "audio",
       "audiocfg", "focus", "resample", "player", "stall", "starter", "unitid", "hu_cert")


def build(b):
    tls = [".cache/mbedtls/library/%s.c" % name for name, in b.words("src/aad/mbedtls.txt")]
    cryptor = ".cache/aasdk/src/Messenger/Cryptor.cpp"
    b.ninja.rule("aa_deps", "tools/aa_deps.sh", keep=True, restat="1", description="fetch mbedtls and aasdk")
    b.ninja.build("aa_deps", [*tls, cryptor], implicit=["tools/aa_deps.sh"])
    b.headers += [tls[0], b.write("dspcode.inc", "")]

    start, end = b.crt("crt1", "crti", "crtbegin", shared=False, abs=False, nonote=())
    libgcc = b.archive("libgcc.a", *[b.sdk(name, "--isa=sh4") for name in LIBGCC])
    libraries = [b.stub(name) for name in LIBRARIES]
    mbedtls = b.archive("libmbedtls.a", *[b.cc(path, FLAGS + "-w", "sh4", output="mbedtls/" + b.stem(path, ".cache/mbedtls/library"))
                                          for path in tls])

    def unit(name):
        if name == "hu_cert":
            return b.cc(b.run("hu_cert.c", "$python -I tools/hu_cert.py $in $out", cryptor), FLAGS, "sh4")
        if name == "tsapi":
            return b.cc("src/dspwatch/tsapi.c", FLAGS + "-w -Isrc/dspwatch -I" + b.out, "sh4")
        return b.cc(name + ".c", FLAGS + "-Wall -Isrc/dspwatch", "sh4")

    units = {name: unit(name) for name in (*AAD, "aaudio", "mixroute", "iomplay", "vidctl", "vcapctl", "tlsbench")}

    def link(output, names, *archives):
        b.link(output, *start, *[units[name] for name in names], *archives, libgcc, *libraries, *end,
               options="-z now -z nocombreloc -s")

    link("aad", AAD, mbedtls)
    link("iomplay", ("iomplay", "iom"))
    link("vidctl", ("vidctl",))
    link("vcapctl", ("vcapctl",))
    link("tlsbench", ("tlsbench",), mbedtls)
    link("aaudio", ("aaudio", "mixroute", "iom"))
    b.run(["28221.png", "28222.png", "28223.png"], "$python -I src/aad/icons.py $outdir", needs=["src/aad/icons.py"])
