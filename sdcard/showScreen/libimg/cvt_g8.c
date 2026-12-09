#include "img.h"

static void img_cvt_rgb565he_g8(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint16_t *s = (const uint16_t *)src;
    uint16_t v;

    while (n--) {
        v = *s++;
        *dst++ = (((v & 0xf800) >> 11) * 0x268 + ((v & 0x07e0) >> 5) * 0x25c + (v & 0x1f) * 0xe0) >> 8;
    }
}

static void img_cvt_rgb565oe_g8(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint16_t *s = (const uint16_t *)src;
    uint16_t v;

    while (n--) {
        v = *s++;
        *(uint16_t *)&v = ((v >> 8) & 0xff) | ((v & 0xff) << 8);
        *dst++ = (((v & 0xf800) >> 11) * 0x268 + ((v & 0x07e0) >> 5) * 0x25c + (v & 0x1f) * 0xe0) >> 8;
    }
}

static void img_cvt_argb1555he_g8(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint16_t *s = (const uint16_t *)src;
    uint16_t v;

    while (n--) {
        v = *s++;
        *dst++ = (((v & 0x7c00) >> 10) * 0x268 + ((v & 0x03e0) >> 5) * 0x4b8 + (v & 0x1f) * 0xe0) >> 8;
    }
}

static void img_cvt_argb1555oe_g8(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint16_t *s = (const uint16_t *)src;
    uint16_t v;

    while (n--) {
        v = *s++;
        *(uint16_t *)&v = ((v >> 8) & 0xff) | ((v & 0xff) << 8);
        *dst++ = (((v & 0x7c00) >> 10) * 0x268 + ((v & 0x03e0) >> 5) * 0x4b8 + (v & 0x1f) * 0xe0) >> 8;
    }
}

static void img_cvt_bgr888_g8(const uint8_t *src, uint8_t *dst, unsigned n)
{
    while (n--) {
        *dst++ = (src[0] * 28 + src[1] * 151 + src[2] * 77) >> 8;
        src += 3;
    }
}

static void img_cvt_rgb888_g8(const uint8_t *src, uint8_t *dst, unsigned n)
{
    while (n--) {
        *dst++ = (src[0] * 77 + src[1] * 151 + src[2] * 28) >> 8;
        src += 3;
    }
}

static void img_cvt_argb8888he_g8(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint32_t v;

    while (n--) {
        v = *s++;
        *dst++ = (((v & 0x00ff0000) >> 16) * 77 + ((v & 0x0000ff00) >> 8) * 151 + (v & 0x000000ff) * 28) >> 8;
    }
}

static void img_cvt_argb8888oe_g8(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint32_t v;

    while (n--) {
        v = *s++;
        *dst++ = (((v & 0x0000ff00) >> 8) * 77 + ((v & 0x00ff0000) >> 16) * 151 + ((v & 0xff000000) >> 24) * 28) >> 8;
    }
}

static void img_cvt_abgr8888he_g8(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint32_t v;

    while (n--) {
        v = *s++;
        *dst++ = (((v & 0x0000ff00) >> 8) * 151 + (v & 0x00ff0000) * 28) >> 8;
    }
}

static void img_cvt_abgr8888oe_g8(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint32_t v;

    while (n--) {
        v = *s++;
        *dst++ = (((v & 0xff000000) >> 8) * 77 + ((v & 0x00ff0000) >> 16) * 151) >> 8;
    }
}

img_convert_f *cvt_g8_getfunc(img_format_t sformat, img_format_t dformat)
{
    if (dformat == IMG_FMT_G8) {
        switch (sformat) {
        case IMG_FMT_G8:
            return img_cvt_copy8;
        case IMG_FMT_PKHE_RGB565:
            return img_cvt_rgb565he_g8;
        case IMG_FMT_PKOE_RGB565:
            return img_cvt_rgb565oe_g8;
        case IMG_FMT_PKHE_XRGB1555:
        case IMG_FMT_PKHE_ARGB1555:
            return img_cvt_argb1555he_g8;
        case IMG_FMT_PKOE_XRGB1555:
        case IMG_FMT_PKOE_ARGB1555:
            return img_cvt_argb1555oe_g8;
        case IMG_FMT_BGR888:
            return img_cvt_bgr888_g8;
        case IMG_FMT_RGB888:
            return img_cvt_rgb888_g8;
        case IMG_FMT_PKHE_XRGB8888:
        case IMG_FMT_PKHE_ARGB8888:
            return img_cvt_argb8888he_g8;
        case IMG_FMT_PKOE_XRGB8888:
        case IMG_FMT_PKOE_ARGB8888:
            return img_cvt_argb8888oe_g8;
        case IMG_FMT_PKHE_XBGR8888:
        case IMG_FMT_PKHE_ABGR8888:
            return img_cvt_abgr8888he_g8;
        case IMG_FMT_PKOE_XBGR8888:
        case IMG_FMT_PKOE_ABGR8888:
            return img_cvt_abgr8888oe_g8;
        }
    }
    return NULL;
}
