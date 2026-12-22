/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
extern const char storagetypeUnknown[] __asm__("s_09932f28");
extern const char storagetypeFs[] __asm__("s_09932f18");
extern const char storagetypeAudiocd[] __asm__("s_09932f04");
extern const char storagetypeDvdaudio[] __asm__("s_09932eec");
extern const char storagetypeVcd[] __asm__("s_09932f50");
extern const char storagetypeSvcd[] __asm__("s_09932f3c");
extern const char storagetypeDvdvideo[] __asm__("s_09932f60");
extern const char storagetypeMediafs[] __asm__("s_09932f78");
extern const char storagetypeIpod[] __asm__("s_09932ed8");
extern const char storagetypeKodakcd[] __asm__("s_09932fb4");
extern const char storagetypePicturecd[] __asm__("s_09932f9c");
extern const char storagetypeA2Dp[] __asm__("s_09932fc8");
extern const char storagetypeFtp[] __asm__("s_09932f8c");
extern const char storagetypeHttp[] __asm__("s_09932ff4");
extern const char storagetypeNavigation[] __asm__("s_09932fdc");
extern const char storagetypeUpdate[] __asm__("s_09933008");
extern const char storagetypeMediafs2Wire[] __asm__("s_0993301c");
extern const char storagetypePfs[] __asm__("s_09932ec8");
extern const char storagetypeUpnp[] __asm__("s_09933088");
extern const char storagetypeCustom1[] __asm__("s_09933060");
extern const char storagetypeCustom2[] __asm__("s_09933074");
extern const char storagetypeCustom3[] __asm__("s_0993304c");
extern const char storagetypeCustom4[] __asm__("s_099330b0");
extern const char storagetypeCustom5[] __asm__("s_0993309c");
extern const char storagetypeCustom6[] __asm__("s_099330c4");
extern const char storagetypeCustom7[] __asm__("s_099330d8");
extern const char storagetypeCustom8[] __asm__("s_09933038");
extern const char storagetypeCustom9[] __asm__("s_09933128");
extern const char storagetypeCustom10[] __asm__("s_09933110");
extern const char storagetypeMediafs2WireUnknown[] __asm__("s_0993313c");
extern const char storagetypeMediafs2WireCdaudio[] __asm__("s_099330ec");
extern const char storagetypeMediafs2WireVcd[] __asm__("s_09933180");
extern const char storagetypeMediafs2WireDevb[] __asm__("s_09933160");
extern const char storagetypeMediafs2WireDvdaudio[] __asm__("s_099331a0");
extern const char storagetypeMediafs2WireDvdvideo[] __asm__("s_099331c4");
extern const char storagetypeUndefined[] __asm__("s_099331e8");

const char *storageTypeName(int type) __asm__("FUN_08f74a20");

const char *storageTypeName(int type)
{
    switch (type) {
    case 0:
        return storagetypeUnknown;
    case 1:
        return storagetypeAudiocd;
    case 2:
        return storagetypeFs;
    case 3:
        return storagetypeDvdaudio;
    case 4:
        return storagetypeVcd;
    case 5:
        return storagetypeSvcd;
    case 6:
        return storagetypeDvdvideo;
    case 7:
        return storagetypeMediafs;
    case 8:
        return storagetypeIpod;
    case 9:
        return storagetypeKodakcd;
    case 10:
        return storagetypePicturecd;
    case 12:
        return storagetypeA2Dp;
    case 15:
        return storagetypeFtp;
    case 16:
        return storagetypeHttp;
    case 17:
        return storagetypeNavigation;
    case 18:
        return storagetypeUpdate;
    case 19:
        return storagetypeMediafs2Wire;
    case 20:
        return storagetypePfs;
    case 21:
        return storagetypeUpnp;
    case 100:
        return storagetypeCustom1;
    case 101:
        return storagetypeCustom2;
    case 102:
        return storagetypeCustom3;
    case 103:
        return storagetypeCustom4;
    case 104:
        return storagetypeCustom5;
    case 105:
        return storagetypeCustom6;
    case 106:
        return storagetypeCustom7;
    case 107:
        return storagetypeCustom8;
    case 108:
        return storagetypeCustom9;
    case 110:
        return storagetypeCustom10;
    case 620:
        return storagetypeMediafs2WireUnknown;
    case 621:
        return storagetypeMediafs2WireCdaudio;
    case 622:
        return storagetypeMediafs2WireVcd;
    case 623:
        return storagetypeMediafs2WireDevb;
    case 624:
        return storagetypeMediafs2WireDvdaudio;
    case 625:
        return storagetypeMediafs2WireDvdvideo;
    default:
        return storagetypeUndefined;
    }
}
