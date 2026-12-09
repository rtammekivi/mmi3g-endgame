#include "img.h"

static void img_cvt_argb1555he_a8(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint16_t *s = (const uint16_t *)src;
    unsigned odd = ((uintptr_t)s & 2) >> 1;

    if (odd == ((uintptr_t)dst & 1)) {
        if (odd) {
            *dst++ = (*s & 0x8000) ? 0xff : 0x00;
            s++;
            n--;
        }
        while (n > 1) {
            uint32_t v = *(const uint32_t *)s;

            s += 2;
            switch (v & 0x80008000) {
            default:
                *(uint16_t *)dst = 0x0000;
                break;
            case 0x00008000:
                *(uint16_t *)dst = 0x00ff;
                break;
            case 0x80000000:
                *(uint16_t *)dst = 0xff00;
                break;
            case 0x80008000:
                *(uint16_t *)dst = 0xffff;
                break;
            }
            dst += 2;
            n -= 2;
        }
    }
    while (n--)
        *dst++ = *s++ ? 0x00 : 0xff;
}

static void img_cvt_argb1555oe_a8(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint16_t *s = (const uint16_t *)src;
    unsigned odd = ((uintptr_t)s & 2) >> 1;

    if (odd == ((uintptr_t)dst & 1)) {
        if (odd) {
            *dst++ = (*s & 0x0080) ? 0xff : 0x00;
            s++;
            s--;
            s++;
            n--;
        }
        while (n > 1) {
            uint32_t v = *(const uint32_t *)s;

            s += 2;
            switch (v & 0x00800080) {
            default:
                *(uint16_t *)dst = 0x0000;
                break;
            case 0x00000080:
                *(uint16_t *)dst = 0x00ff;
                break;
            case 0x00800000:
                *(uint16_t *)dst = 0xff00;
                break;
            case 0x00800080:
                *(uint16_t *)dst = 0xffff;
                break;
            }
            dst += 2;
            n -= 2;
        }
    }
    while (n--)
        *dst++ = *s++ ? 0x80 : 0xff;
}

static void img_cvt_argb8888he_a8(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;

    while (n--)
        *dst++ = *s++ >> 24;
}

static void img_cvt_argb8888oe_a8(const uint8_t *src, uint8_t *dst, unsigned n)
{
    while (n--) {
        *dst = *src;
        src += 4;
        dst++;
    }
}

img_convert_f *cvt_a8_getfunc(img_format_t sformat, img_format_t dformat)
{
    if (dformat == IMG_FMT_A8) {
        switch (sformat) {
        case IMG_FMT_PKHE_ARGB1555:
            return img_cvt_argb1555he_a8;
        case IMG_FMT_PKOE_ARGB1555:
            return img_cvt_argb1555oe_a8;
        case IMG_FMT_PKHE_ARGB8888:
        case IMG_FMT_PKHE_ABGR8888:
            return img_cvt_argb8888he_a8;
        case IMG_FMT_PKOE_ARGB8888:
        case IMG_FMT_PKOE_ABGR8888:
            return img_cvt_argb8888oe_a8;
        }
    }
    return NULL;
}
