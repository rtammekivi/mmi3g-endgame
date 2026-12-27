#include "fpga.h"

#define FORMAT_RGBA8888 0x20000001
#define FORMAT_RGB888 0x18000002
#define FORMAT_RGBA4444 0x10000003
#define FORMAT_RGBA5551 0x10000005
#define FORMAT_RGB565 0x10000006
#define FORMAT_LA88 0x1000000a
#define FORMAT_L8 0x0800000b
#define FORMAT_A8 0x0800000c
#define FORMAT_TEX_RGB888 0x18000016

#define PACK_565(r, g, b) (((r) & 0xf8) << 8 | ((g) & 0xfc) << 3 | (b) >> 3)

int fpga_3d_imagecopy(unsigned srcFormat, unsigned dstFormat, int width, int height, int bpp, int srcStride, int dstStride,
                      const char *src, char *dst)
{
    int i;
    unsigned short pixel16;
    unsigned pixel32;
    unsigned char r, g, b, a;
    const unsigned char *src8;
    const unsigned short *src16;
    const unsigned *src32;
    unsigned char *dst8;
    unsigned short *dst16;
    unsigned *dst32;

    if (!src || !dst)
        return -1;
    if (srcFormat == dstFormat) {
        width = width * bpp / 8;
        while (height--) {
            memcpy(dst, src, width);
            dst += dstStride;
            src += srcStride;
        }
        return 0;
    }
    while (height--) {
        switch (srcFormat) {
        case FORMAT_RGBA5551:
            switch (dstFormat) {
            case FORMAT_TEX_ARGB1555:
                src16 = (const unsigned short *)src;
                dst16 = (unsigned short *)dst;
                for (i = 0; i < width; i++) {
                    pixel16 = *src16++;
                    *dst16++ = pixel16 >> 1 | pixel16 << 15;
                }
                break;
            }
            break;
        case FORMAT_RGB888:
            src8 = (const unsigned char *)src;

            switch (dstFormat) {
            case FORMAT_RGBA8888:
                dst8 = (unsigned char *)dst;
                for (i = 0; i < width; i++) {
                    *dst8++ = src8[0];
                    *dst8++ = src8[1];
                    *dst8++ = src8[2];
                    *dst8++ = 0xff;
                    src8 += 3;
                }
                break;
            case FORMAT_TEX_RGB888:
                dst8 = (unsigned char *)dst;
                for (i = 0; i < width; i++) {
                    *dst8++ = src8[2];
                    *dst8++ = src8[1];
                    *dst8++ = src8[0];
                    src8 += 3;
                }
                break;
            case FORMAT_RGB565:
                dst16 = (unsigned short *)dst;
                for (i = 0; i < width; i++) {
                    *dst16++ = PACK_565(src8[0], src8[1], src8[2]);
                    src8 += 3;
                }
                break;
            case FORMAT_L8:
                dst8 = (unsigned char *)dst;
                for (i = 0; i < width; i++) {
                    *dst8++ = src8[0] / 3U;
                    src8 += 3;
                }
                break;
            }
            break;
        case FORMAT_TEX_RGB888:
            src8 = (const unsigned char *)src;

            switch (dstFormat) {
            case FORMAT_RGBA8888:
                dst8 = (unsigned char *)dst;
                for (i = 0; i < width; i++) {
                    *dst8++ = src8[2];
                    *dst8++ = src8[1];
                    *dst8++ = src8[0];
                    *dst8++ = 0xff;
                    src8 += 3;
                }
                break;
            case FORMAT_RGB888:
                dst8 = (unsigned char *)dst;
                for (i = 0; i < width; i++) {
                    *dst8++ = src8[2];
                    *dst8++ = src8[1];
                    *dst8++ = src8[0];
                    src8 += 3;
                }
                break;
            case FORMAT_RGB565:
                dst16 = (unsigned short *)dst;
                for (i = 0; i < width; i++) {
                    *dst16++ = PACK_565(src8[2], src8[1], src8[0]);
                    src8 += 3;
                }
                break;
            case FORMAT_L8:
                dst8 = (unsigned char *)dst;
                for (i = 0; i < width; i++) {
                    *dst8++ = src8[2];
                    src8 += 3;
                }
                break;
            }
            break;
        case FORMAT_RGB565:
            src16 = (const unsigned short *)src;
            dst8 = (unsigned char *)dst;
            for (i = 0; i < width; i++) {
                pixel16 = *src16++;
                r = (pixel16 & 0xf800) >> 8 | (pixel16 & 0xe000) >> 13;
                g = (pixel16 & 0x7e0) >> 3 | (pixel16 & 0x600) >> 9;
                b = (pixel16 & 0x1f) << 3 | (pixel16 & 0x1c) >> 2;

                switch (dstFormat) {
                case FORMAT_L8:
                    *dst8++ = r;
                    break;
                case FORMAT_RGB888:
                    *dst8++ = r;
                    *dst8++ = g;
                    *dst8++ = b;
                    break;
                case FORMAT_RGBA8888:
                    *dst8++ = r;
                    *dst8++ = g;
                    *dst8++ = b;
                    *dst8++ = 0xff;
                    break;
                }
            }
            break;
        case FORMAT_TEX_ARGB1555:
            src16 = (const unsigned short *)src;
            dst16 = (unsigned short *)dst;
            dst8 = (unsigned char *)dst;

            switch (dstFormat) {
            case FORMAT_RGBA5551:
                for (i = 0; i < width; i++) {
                    pixel16 = *src16++;
                    *dst16++ = pixel16 << 1 | pixel16 >> 15;
                }
                break;
            case FORMAT_A8:
                for (i = 0; i < width; i++) {
                    *dst8++ = *src16++ & 0x8000 ? 0xff : 0;
                }
                break;
            default:
                for (i = 0; i < width; i++) {
                    pixel16 = *src16++;
                    r = (pixel16 & 0x7c00) >> 7 | (pixel16 & 0x7000) >> 12;
                    g = (pixel16 & 0x3e0) >> 2 | (pixel16 & 0x380) >> 7;
                    b = (pixel16 & 0x1f) << 3 | (pixel16 & 0x1c) >> 2;

                    switch (dstFormat) {
                    case FORMAT_L8:
                        *dst8++ = r;
                        break;
                    case FORMAT_LA88:
                        *dst8++ = r;
                        *dst8++ = pixel16 & 0x8000 ? 0xff : 0;
                        break;
                    case FORMAT_RGB565:
                        *dst16++ = PACK_565(r, g, b);
                        break;
                    case FORMAT_RGBA4444:
                        a = pixel16 & 0x8000 ? 0xff : 0;
                        *dst16++ = (r & 0xf0) << 8 | (g >> 4) << 8 | (b & 0xf0) | a >> 4;
                        break;
                    case FORMAT_RGB888:
                        *dst8++ = r;
                        *dst8++ = g;
                        *dst8++ = b;
                        break;
                    case FORMAT_RGBA8888:
                        *dst8++ = r;
                        *dst8++ = g;
                        *dst8++ = b;
                        *dst8++ = pixel16 & 0x8000 ? 0xff : 0;
                        break;
                    }
                }
                break;
            }
            break;
        case FORMAT_TEX_ARGB8888:
            src32 = (const unsigned *)src;

            switch (dstFormat) {
            case FORMAT_RGBA8888:
                dst32 = (unsigned *)dst;
                for (i = 0; i < width; i++) {
                    pixel32 = *src32;
                    src32++;
                    *dst32++ = (pixel32 & 0xff00ff00) | (pixel32 & 0xff0000) >> 16 | (pixel32 & 0xff) << 16;
                }
                break;
            case FORMAT_RGB888:
                dst8 = (unsigned char *)dst;
                for (i = 0; i < width; i++) {
                    pixel32 = *src32;
                    src32++;
                    *dst8++ = pixel32 >> 16;
                    *dst8++ = pixel32 >> 8;
                    *dst8++ = pixel32;
                }
                break;
            case FORMAT_RGB565:
                dst16 = (unsigned short *)dst;
                for (i = 0; i < width; i++) {
                    pixel32 = *src32;
                    src32++;
                    *dst16++ = PACK_565(pixel32 >> 16, pixel32 >> 8, pixel32 & 0xff);
                }
                break;
            case FORMAT_TEX_ARGB1555:
                dst16 = (unsigned short *)dst;
                for (i = 0; i < width; i++) {
                    pixel32 = *src32;
                    src32++;
                    *dst16++ = (pixel32 >> 24 & 0x80) << 8 | (pixel32 & 0xf8) << 7 | (pixel32 >> 8 & 0xf8) << 2 |
                               (pixel32 >> 16 & 0xff) >> 3;
                }
                break;
            case FORMAT_RGBA4444:
                dst16 = (unsigned short *)dst;
                for (i = 0; i < width; i++) {
                    pixel32 = *src32;
                    src32++;
                    *dst16++ = (pixel32 & 0xf0) << 8 | (pixel32 >> 8 & 0xf0) << 4 | (pixel32 >> 16 & 0xf0) | pixel32 >> 24 >> 4;
                }
                break;
            case FORMAT_LA88:
                dst8 = (unsigned char *)dst;
                for (i = 0; i < width; i++) {
                    pixel32 = *src32;
                    src32++;
                    *dst8++ = pixel32 >> 16;
                    *dst8++ = pixel32 >> 24;
                    src32++;
                }
                break;
            case FORMAT_L8:
                dst8 = (unsigned char *)dst;
                for (i = 0; i < width; i++) {
                    pixel32 = *src32;
                    src32++;
                    *dst8++ = pixel32 >> 16;
                }
                break;
            case FORMAT_A8:
                dst8 = (unsigned char *)dst;
                for (i = 0; i < width; i++) {
                    *dst8++ = *src32++ >> 24;
                }
                break;
            }
            break;
        default:
            return -1;
        }
        src += srcStride;
        dst += dstStride;
    }
    return 0;
}
