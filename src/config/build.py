import os

out = "lsd.sh"
differs = "own versions, start scripts and Bluetooth settings"

BASIC_A2DP = " ".join((
    "-e 's/^BSS_A2DP.UseInternalSbcDecoder = NO$$/BSS_A2DP.UseInternalSbcDecoder = YES/'",
    "-e '/^BSS_A2DP.AdditionalDecoders = /d'",
    "-e 's/^BSS_A2DP.AudioSink1 .* STREAM$$/&, SRC_Config1/'",
    r"-e 's/^\(BSS_A2DP.SRC_Config1_frequencies *=\).*/\1 44100/'"))
LSD_ADDED = "src/config/lsd_endgame.sh"
LSD = (r"""-e '/-DSLOG=Ext\.Benchmark=3"$$/{r %s' -e 'd;}' -e '/-Dmedia\.config\.bt=notinstalled"$$/d'""" % LSD_ADDED)
BASIC_MEMORY = r" -e 's/-Xmo16384k \(.*\) -Xmx18432k/-Xmo6144k \1 -Xmx8192k/'"
VIDEO = "m4v", "mp4", "mpeg4", "mpg", "avi", "mpeg", "mov", "wmv", "xvid", "divx", "asf"
VIDEO_LINES = "".join(r'\n\t\t\t\t    <extension value="%s" ftype="video"/>' % name for name in VIDEO)
MEDIA = " ".join((
    r"""-e '/^ *<extension value="mp4"  *ftype="audio"\/>/d'""",
    r"""-e 's/^<!--\( *<extension value="m4b"  *ftype="audio"\/>\) -->/\1/'""",
    r"""-e '/^<!--.*ftype="video"\/> -->/d'""",
    "-e '/<!-- Video types -->/s|$$|%s|'" % VIDEO_LINES))
MONITOR = " ".join((
    r"-e 's/^MonitorService.LogFileSize = -1$$/MonitorService.LogFileSize = 600000\nMonitorService.LogFileCount = 5/'",
    "-e 's|^MonitorService.LogFileName = /hbsystem/multicore/temic/0$$|MonitorService.LogFileName = /tmp/psslog|'",
    "-e 's/^MonitorService.MonitoringEnable = 0$$/MonitorService.MonitoringEnable = 1/'"))


def files(fw):
    packed = {
        "ifs:mnt/ifs-root/usr/bin/PSSBSSProcess.sh": "PSSBSSProcess.sh",
        "efs:lsd/lsd.sh": "lsd.sh",
        "efs:mme/db/mme_data.sql": "mme_data.sql",
        "efs+:etc/pss.cfg": "pss.cfg",
        "efs+:etc/pss_mon.cfg": "pss_mon.cfg",
        "efs+:etc/endgame-qr.png": "endgame-qr.png",
        "ifs:mnt/ifs-root/etc/version/ifs-root-version.txt": "ifs-root-version.txt",
        "efs:etc/version/efs-system-version.txt": "efs-system-version.txt",
        "efs:etc/version/MainUnit-version.txt": "MainUnit-version.txt",
    }
    if fw != "bnav-eu":
        packed |= {
            "efs:etc/mme.conf": "mme.conf",
            "efs+:etc/pss_aac.cfg": "pss_aac.cfg",
            "efs+:etc/pss_aac_mon.cfg": "pss_aac_mon.cfg",
        }
    if fw in ("hnav-eu", "hnav-us"):
        packed |= {
            "efs+:bin/vdev-logvolmgr": "vdev-logvolmgr",
            "ifs:mnt/ifs-root/usr/bin/vdev-logvolmgr": "vdev-logvolmgr.sh",
        }
    if fw == "hnav-cn":
        packed |= {"ifs:mnt/ifs-root/aw/xip/Navigation": "Navigation"}
    return packed


def edited(b, output, source, edits, *lines, needs=()):
    checks = "".join(" && grep -qx -- '%s' $out" % line for line in lines)
    return b.run(output, "sed %s $in > $out%s" % (edits, checks), source, needs=needs)


def build(b):
    def copy(*names):
        for name in names:
            b.run(name, "cp $in $out", b.source(name))

    copy("PSSBSSProcess.sh")
    own = b.source("%s/lsd.sh" % b.fw)
    edited(b, "lsd.sh", own if os.path.exists(own) else b.source("lsd.sh"), LSD + BASIC_MEMORY * (b.fw == "bnav-eu"),
           r'.*-DSLOG=\$$SLOG"', '.*-Dmedia.config.bt=installed"', *[".*-Xmo6144k .* -Xmx8192k.*"] * (b.fw == "bnav-eu"),
           needs=[LSD_ADDED])
    if b.fw != "bnav-eu":
        copy("mme_data.sql", "pss.cfg", "endgame-qr.png")
        if b.fw != "hnav-cn":
            copy("vdev-logvolmgr.sh")
            b.run("vdev-logvolmgr", "cp $in $out && chmod 0755 $out",
                  b.firmware("ifs-root_41/mnt/ifs-root/usr/bin/vdev-logvolmgr"))
        else:
            b.run("Navigation",
                  "$python -c 'import sys; d = bytearray(open(sys.argv[1], \"rb\").read()); "
                  "assert d[0xd8c20:0xd8c24] == bytes.fromhex(\"862f5825\"); "
                  "d[0xd8c20:0xd8c24] = bytes.fromhex(\"0b0000e0\"); "
                  "open(sys.argv[2], \"wb\").write(d)' $in $out && chmod 0755 $out",
                  b.firmware("ifs-root_41/mnt/ifs-root/aw/xip/Navigation"))
        edited(b, "pss_aac.cfg", b.source("pss.cfg"),
               "'s/^BSS_A2DP.AdditionalDecoders = 0, 0x[0-9A-F]*$$/&, 2, 0x80018C83E800/'",
               "BSS_A2DP.AdditionalDecoders = 0, 0x[0-9A-F]*, 2, 0x80018C83E800")
        edited(b, "mme.conf", b.firmware("efs-system_41/etc/mme.conf"), MEDIA, ' *<extension value="m4b" *ftype="audio"/>.*',
               *(r'\s*<extension value="%s" ftype="video"/>' % name for name in VIDEO))
        settings = "pss", "pss_aac"
    else:
        slot = r"INSERT INTO slots.*VALUES('\''/dev/wms/player1'\''"
        edited(b, "mme_data.sql", b.firmware("efs-system_41/mme/db/mme_data.sql"), r"'s|^--\(%s\)|\1|'" % slot,
               slot + r", 1, '\'''\'', 9 );.*")
        edited(b, "pss.cfg", b.source("pss.cfg"), BASIC_A2DP, "BSS_A2DP.UseInternalSbcDecoder = YES",
               "BSS_A2DP.AudioSink1 .* STREAM, SRC_Config1", "BSS_A2DP.SRC_Config1_frequencies *= 44100")
        b.run("endgame-qr.png", "cp $in $out", b.source("endgame-qr-basic.png"))
        settings = "pss",
    for name in settings:
        edited(b, name + "_mon.cfg", "%s/%s.cfg" % (b.out, name), MONITOR, "MonitorService.LogFileSize = 600000",
               "MonitorService.LogFileCount = 5", "MonitorService.LogFileName = /tmp/psslog",
               "MonitorService.MonitoringEnable = 1")

    versions = dict(line.strip().split("=", 1) for line in open(b.settings["FW_VERSION"]))
    ifs, efs = versions["ifs-root"], versions["efs-system"]
    for path, lines in (
        ("ifs-root_41/mnt/ifs-root/etc/version/ifs-root-version.txt", {"version": ifs}),
        ("efs-system_41/etc/version/efs-system-version.txt", {"version": efs}),
        ("efs-system_41/etc/version/MainUnit-version.txt", {"ifs-root-version": ifs, "efs-system-version": efs}),
    ):
        edits = " ".join("-e 's/^%s = [0-9]*$$/%s = %s/'" % (key, key, value) for key, value in lines.items())
        edited(b, path.rpartition("/")[2], b.firmware(path), edits, *("%s = %s" % line for line in lines.items()))
