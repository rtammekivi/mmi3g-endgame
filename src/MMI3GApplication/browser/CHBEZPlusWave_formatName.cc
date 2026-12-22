/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:  */
#define CHBSTRING_SIZED_CTOR
#include "CHBEZWorkerThread.h"
#include "CHBFontManager.h"

extern const char s_pkbe_yuv_uyvy[] __asm__("s_094f2894");
extern const char s_pack_rgb565[] __asm__("s_094f28ac");
extern const char s_bgr888[] __asm__("s_094f28c4");
extern const char s_byte[] __asm__("s_094f28d8");
extern const char s_pal8[] __asm__("s_094f28e8");
extern const char s_pkle_rgb565[] __asm__("s_094f28f8");
extern const char s_pkbe_rgb565[] __asm__("s_094f2910");
extern const char s_pkbe_argb1555[] __asm__("s_094f2928");
extern const char s_bgra8888[] __asm__("s_094f2940");
extern const char s_pkle_argb1555[] __asm__("s_094f2954");
extern const char s_planar_yuv_yvu9[] __asm__("s_094f296c");
extern const char s_pack_argb1555[] __asm__("s_094f2988");
extern const char s_pkle_yuv_uyvy[] __asm__("s_094f29a0");
extern const char s_planar_yuv_420[] __asm__("s_094f29b8");
extern const char s_pkle_yuv_yuy2[] __asm__("s_094f29d4");
extern const char s_pack_yuv_uyvy[] __asm__("s_094f29ec");
extern const char s_planar_yuv_yv12[] __asm__("s_094f2a04");
extern const char s_pkbe_yuv_yuy2[] __asm__("s_094f2a20");
extern const char s_pack_yuv_yuy2[] __asm__("s_094f2a38");
extern const char s_pack_yuv_yvyu[] __asm__("s_094f2a50");
extern const char s_pkle_yuv_yvyu[] __asm__("s_094f2a68");
extern const char s_pkbe_yuv_yvyu[] __asm__("s_094f2a80");
extern const char s_pkbe_yuv_v422[] __asm__("s_094f2a98");
extern const char s_pkle_yuv_v422[] __asm__("s_094f2ab0");
extern const char s_pack_yuv_v422[] __asm__("s_094f2ac8");
extern const char s_invalidFormat[] __asm__("s_094f2ae0");

const char *CHBEZPlusWave::formatName(int format)
{
    const char *name;
    switch (format) {
    case 0x1002210:
        name = s_pkbe_yuv_uyvy;
        break;
    case 0x1310:
        name = s_pack_rgb565;
        break;
    case 0x1018:
        name = s_bgr888;
        break;
    case 0x8:
        name = s_byte;
        break;
    case 0x808:
        name = s_pal8;
        break;
    case 0x1110:
        name = s_pkle_rgb565;
        break;
    case 0x1210:
        name = s_pkbe_rgb565;
        break;
    case 0x1610:
        name = s_pkbe_argb1555;
        break;
    case 0x1420:
        name = s_bgra8888;
        break;
    case 0x1510:
        name = s_pkle_argb1555;
        break;
    case 0x1002088:
        name = s_planar_yuv_yvu9;
        break;
    case 0x1710:
        name = s_pack_argb1555;
        break;
    case 0x1002110:
        name = s_pkle_yuv_uyvy;
        break;
    case 0x3002088:
        name = s_planar_yuv_420;
        break;
    case 0x2002110:
        name = s_pkle_yuv_yuy2;
        break;
    case 0x1002310:
        name = s_pack_yuv_uyvy;
        break;
    case 0x2002088:
        name = s_planar_yuv_yv12;
        break;
    case 0x2002210:
        name = s_pkbe_yuv_yuy2;
        break;
    case 0x2002310:
        name = s_pack_yuv_yuy2;
        break;
    case 0x3002310:
        name = s_pack_yuv_yvyu;
        break;
    case 0x3002110:
        name = s_pkle_yuv_yvyu;
        break;
    case 0x3002210:
        name = s_pkbe_yuv_yvyu;
        break;
    case 0x4002210:
        name = s_pkbe_yuv_v422;
        break;
    case 0x4002110:
        name = s_pkle_yuv_v422;
        break;
    case 0x4002310:
        name = s_pack_yuv_v422;
        break;
    default:
        name = s_invalidFormat;
        break;
    }
    return name;
}
