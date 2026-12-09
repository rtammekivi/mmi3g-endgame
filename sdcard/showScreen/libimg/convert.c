#include <string.h>
#include "img.h"

__SRCVERSION("$IQ: convert.c,v 1.14 $");

void img_cvt_copy8(const uint8_t *src, uint8_t *dst, unsigned n)
{
    if (src != dst)
        memcpy(dst, src, n);
}

void img_cvt_copy16(const uint8_t *src, uint8_t *dst, unsigned n)
{
    if (src != dst)
        memcpy(dst, src, n * 2);
}

void img_cvt_copy24(const uint8_t *src, uint8_t *dst, unsigned n)
{
    if (src != dst)
        memcpy(dst, src, n * 3);
}

void img_cvt_copy32(const uint8_t *src, uint8_t *dst, unsigned n)
{
    if (src != dst)
        memcpy(dst, src, n * 4);
}

void img_cvt_swab16(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint16_t *s = (const uint16_t *)src;
    uint16_t *d = (uint16_t *)dst;

    if (((uintptr_t)s & 2) == ((uintptr_t)d & 2)) {
        if ((uintptr_t)s & 2) {
            unsigned v = *s;

            *d = (v >> 8) | (v << 8);
            s++;
            d++;
            n--;
        }
        while (n > 1) {
            uint32_t v = *(const uint32_t *)s;

            s += 2;
            *(uint32_t *)d = ((v & 0xff00ff00) >> 8) | ((v & 0x00ff00ff) << 8);
            d += 2;
            n -= 2;
        }
    }
    while (n--) {
        unsigned v = *s++;

        *d++ = (v >> 8) | (v << 8);
    }
}

void img_cvt_swab24(const uint8_t *src, uint8_t *dst, unsigned n)
{
    if (src == dst) {
        while (n--) {
            uint8_t t = dst[2];

            dst[2] = dst[0];
            dst[0] = t;
            dst += 3;
        }
    } else {
        while (n--) {
            dst[0] = src[2];
            dst[1] = src[1];
            dst[2] = src[0];
            src += 3;
            dst += 3;
        }
    }
}

void img_cvt_swab32(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint32_t *d = (uint32_t *)dst;

    while (n--) {
        uint32_t v = *s++;

        *d++ = (v >> 24) | ((v >> 8) & 0xff00) | ((v & 0xff00) << 8) | (v << 24);
    }
}

void img_cvt_msb32(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint32_t *d = (uint32_t *)dst;

    while (n--)
        *d++ = *s++ | 0xff000000;
}

void img_cvt_lsb32(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint32_t *d = (uint32_t *)dst;

    while (n--)
        *d++ = *s++ | 0xff;
}

struct getfunc_entry {
    img_format_t format;
    img_convert_f *(*getfunc)(img_format_t sformat, img_format_t dformat);
};

static const struct getfunc_entry img_convert_getfunc_table[] = {
    {0x1710, cvt_argb1555_getfunc},
    {0x1720, cvt_argb8888_getfunc},
    {0x01001720, cvt_abgr8888_getfunc},
    {IMG_FMT_G8, cvt_g8_getfunc},
    {IMG_FMT_PAL8, cvt_pal8_getfunc},
    {IMG_FMT_BGR888, cvt_bgr888_getfunc},
    {IMG_FMT_RGB888, cvt_rgb888_getfunc},
    {0x01001310, cvt_rgb565_getfunc},
    {IMG_FMT_A8, cvt_a8_getfunc},
    {0, NULL},
};

img_convert_f *img_convert_getfunc(img_format_t sformat, img_format_t dformat)
{
    const struct getfunc_entry *t;
    img_convert_f *f;

    for (t = img_convert_getfunc_table; t->format != 0; t++)
        if ((t->format & dformat) == dformat && (f = t->getfunc(sformat, dformat)) != NULL)
            return f;
    return NULL;
}

int img_convert_data(img_format_t sformat, const uint8_t *src, img_format_t dformat, uint8_t *dst, unsigned n)
{
    img_convert_f *f;

    if ((f = img_convert_getfunc(sformat, dformat)) == NULL)
        return 5;
    f(src, dst, n);
    return 0;
}
