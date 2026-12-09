#include "img.h"

static void img_cvt_g8_rgb888(const uint8_t *src, uint8_t *dst, unsigned n)
{
    uint8_t v;

    dst += n * 3 - 1;
    src += n - 1;
    while (n--) {
        v = *src--;
        *dst = v;
        *--dst = v;
        *--dst = v;
        dst--;
    }
}

static void img_cvt_rgb565he_rgb888(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint16_t *s = (const uint16_t *)src + n - 1;
    uint16_t v;

    dst += n * 3 - 1;
    while (n--) {
        v = *s--;
        *dst = (v & 0x001f) << 3 | (v & 0x001c) >> 2;
        *--dst = (v & 0x07e0) >> 3 | (v & 0x0600) >> 9;
        *--dst = (v & 0xf800) >> 8 | (v & 0xe000) >> 13;
        dst--;
    }
}

static void img_cvt_rgb565oe_rgb888(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_swab16(src, dst, n);
    img_cvt_rgb565he_rgb888(dst, dst, n);
}

static void img_cvt_argb1555he_rgb888(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint16_t *s = (const uint16_t *)src + n - 1;
    uint16_t v;

    dst += n * 3 - 1;
    while (n--) {
        v = *s--;
        *dst = (v & 0x001f) << 3 | (v & 0x001c) >> 2;
        *--dst = (v & 0x03e0) >> 2 | (v & 0x0380) >> 7;
        *--dst = (v & 0x7c00) >> 7 | (v & 0x7000) >> 12;
        dst--;
    }
}

static void img_cvt_argb1555oe_rgb888(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_swab16(src, dst, n);
    img_cvt_argb1555he_rgb888(dst, dst, n);
}

static void img_cvt_argb8888he_rgb888(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint32_t v;

    while (n--) {
        v = *s++;
        *dst++ = (v & 0x00ff0000) >> 16;
        *dst++ = (v & 0x0000ff00) >> 8;
        *dst++ = v;
    }
}

static void img_cvt_argb8888oe_rgb888(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint32_t v;

    while (n--) {
        v = *s++;
        *dst++ = (v & 0x0000ff00) >> 8;
        *dst++ = (v & 0x00ff0000) >> 16;
        *dst++ = (v & 0xff000000) >> 24;
    }
}

static void img_cvt_abgr8888he_rgb888(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint32_t v;

    while (n--) {
        v = *s++;
        *dst++ = v;
        *dst++ = (v & 0x0000ff00) >> 8;
        *dst++ = (v & 0x00ff0000) >> 16;
    }
}

static void img_cvt_abgr8888oe_rgb888(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint32_t v;

    while (n--) {
        v = *s++;
        *dst++ = (v & 0xff000000) >> 24;
        *dst++ = (v & 0x00ff0000) >> 16;
        *dst++ = (v & 0x0000ff00) >> 8;
    }
}

img_convert_f *cvt_rgb888_getfunc(img_format_t sformat, img_format_t dformat)
{
    if (dformat == IMG_FMT_RGB888) {
        switch (sformat) {
        case IMG_FMT_G8:
            return img_cvt_g8_rgb888;
        case IMG_FMT_PKHE_RGB565:
            return img_cvt_rgb565he_rgb888;
        case IMG_FMT_PKOE_RGB565:
            return img_cvt_rgb565oe_rgb888;
        case IMG_FMT_PKHE_XRGB1555:
        case IMG_FMT_PKHE_ARGB1555:
            return img_cvt_argb1555he_rgb888;
        case IMG_FMT_PKOE_XRGB1555:
        case IMG_FMT_PKOE_ARGB1555:
            return img_cvt_argb1555oe_rgb888;
        case IMG_FMT_BGR888:
            return img_cvt_swab24;
        case IMG_FMT_RGB888:
            return img_cvt_copy24;
        case IMG_FMT_PKHE_XRGB8888:
        case IMG_FMT_PKHE_ARGB8888:
            return img_cvt_argb8888he_rgb888;
        case IMG_FMT_PKOE_XRGB8888:
        case IMG_FMT_PKOE_ARGB8888:
            return img_cvt_argb8888oe_rgb888;
        case IMG_FMT_PKHE_XBGR8888:
        case IMG_FMT_PKHE_ABGR8888:
            return img_cvt_abgr8888he_rgb888;
        case IMG_FMT_PKOE_XBGR8888:
        case IMG_FMT_PKOE_ABGR8888:
            return img_cvt_abgr8888oe_rgb888;
        }
    }
    return NULL;
}
