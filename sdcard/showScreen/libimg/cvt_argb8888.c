#include "img.h"

static void img_cvt_g8_argb8888he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    uint32_t *d = (uint32_t *)dst + n - 1;
    unsigned v;

    src += n - 1;
    while (n--) {
        v = *src--;
        *d-- = v | (v << 8) | (v << 16) | 0xff000000;
    }
}

static void img_cvt_g8_argb8888oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    uint32_t *d = (uint32_t *)dst + n - 1;
    unsigned v;

    src += n - 1;
    while (n--) {
        v = *src--;
        *d-- = (v << 24) | (v << 16) | (v << 8) | 0xff;
    }
}

static void img_cvt_rgb565he_argb8888he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    uint32_t *d = (uint32_t *)dst + n - 1;
    const uint16_t *s = (const uint16_t *)src + n - 1;
    uint16_t v;

    while (n--) {
        v = *s--;
        *d-- = (v & 0xf800) << 8 | (v & 0xe000) << 3 | (v & 0x07e0) << 5 | (v & 0x0600) >> 1 | (uint8_t)(v << 3) | (v & 0x001c) >> 2 | 0xff000000;
    }
}

static void img_cvt_rgb565oe_argb8888he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_swab16(src, dst, n);
    img_cvt_rgb565he_argb8888he(dst, dst, n);
}

static void img_cvt_rgb565he_argb8888oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_rgb565he_argb8888he(src, dst, n);
    img_cvt_swab32(dst, dst, n);
}

static void img_cvt_rgb565oe_argb8888oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_swab16(src, dst, n);
    img_cvt_rgb565he_argb8888he(dst, dst, n);
    img_cvt_swab32(dst, dst, n);
}

static void img_cvt_argb1555he_argb8888he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    uint32_t *d = (uint32_t *)dst + n - 1;
    const uint16_t *s = (const uint16_t *)src + n - 1;
    uint16_t v;

    while (n--) {
        v = *s--;
        *d-- = (v & 0x7c00) << 9 | (v & 0x7000) << 4 | (v & 0x03e0) << 6 | (v & 0x0380) << 1 | (uint8_t)(v << 3) | (v & 0x001c) >> 2 | ((v & 0x8000) ? 0xff000000 : 0);
    }
}

static void img_cvt_argb1555oe_argb8888he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_swab16(src, dst, n);
    img_cvt_argb1555he_argb8888he(dst, dst, n);
}

static void img_cvt_argb1555he_argb8888oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_argb1555he_argb8888he(src, dst, n);
    img_cvt_swab32(dst, dst, n);
}

static void img_cvt_argb1555oe_argb8888oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_swab16(src, dst, n);
    img_cvt_argb1555he_argb8888he(dst, dst, n);
    img_cvt_swab32(dst, dst, n);
}

static void img_cvt_xrgb1555he_argb8888he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    uint32_t *d = (uint32_t *)dst + n - 1;
    const uint16_t *s = (const uint16_t *)src + n - 1;
    uint16_t v;

    while (n--) {
        v = *s--;
        *d-- = (v & 0x7c00) << 9 | (v & 0x7000) << 4 | (v & 0x03e0) << 6 | (v & 0x0380) << 1 | (uint8_t)(v << 3) | (v & 0x001c) >> 2 | 0xff000000;
    }
}

static void img_cvt_xrgb1555oe_argb8888he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_swab16(src, dst, n);
    img_cvt_xrgb1555he_argb8888he(dst, dst, n);
}

static void img_cvt_xrgb1555he_argb8888oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_xrgb1555he_argb8888he(src, dst, n);
    img_cvt_swab32(dst, dst, n);
}

static void img_cvt_xrgb1555oe_argb8888oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_swab16(src, dst, n);
    img_cvt_xrgb1555he_argb8888he(dst, dst, n);
    img_cvt_swab32(dst, dst, n);
}

static void img_cvt_bgr888_argb8888he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    uint32_t *d = (uint32_t *)dst + n - 1;

    src += (n - 1) * 3;
    while (n--) {
        *d-- = (src[2] << 16) | (src[1] << 8) | src[0] | 0xff000000;
        src -= 3;
    }
}

static void img_cvt_bgr888_argb8888oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_bgr888_argb8888he(src, dst, n);
    img_cvt_swab32(dst, dst, n);
}

static void img_cvt_rgb888_argb8888he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    uint32_t *d = (uint32_t *)dst + n - 1;

    src += (n - 1) * 3;
    while (n--) {
        *d-- = (src[0] << 16) | (src[1] << 8) | src[2] | 0xff000000;
        src -= 3;
    }
}

static void img_cvt_rgb888_argb8888oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_rgb888_argb8888he(src, dst, n);
    img_cvt_swab32(dst, dst, n);
}

static void img_cvt_xrgb8888oe_argb8888he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_swab32(src, dst, n);
    img_cvt_msb32(dst, dst, n);
}

static void img_cvt_xrgb8888he_argb8888oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_msb32(src, dst, n);
    img_cvt_swab32(dst, dst, n);
}

static void img_cvt_abgr8888he_argb8888he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint32_t *d = (uint32_t *)dst;
    uint32_t v;

    while (n--) {
        v = *s++;
        *d++ = (v & 0xff00ff00) | (v & 0x00ff0000) >> 16 | (v & 0x000000ff) << 16;
    }
}

static void img_cvt_abgr8888oe_argb8888he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint32_t *d = (uint32_t *)dst;
    uint32_t v;

    while (n--) {
        v = *s++;
        *d++ = (v << 24 | v >> 8);
    }
}

static void img_cvt_abgr8888he_argb8888oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint32_t *d = (uint32_t *)dst;
    uint32_t v;

    while (n--) {
        v = *s++;
        *d++ = (v << 8 | v >> 24);
    }
}

static void img_cvt_abgr8888oe_argb8888oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint32_t *d = (uint32_t *)dst;
    uint32_t v;

    while (n--) {
        v = *s++;
        *d++ = (v & 0x00ff00ff) | (v & 0xff000000) >> 16 | (v & 0x0000ff00) << 16;
    }
}

static void img_cvt_xbgr8888he_argb8888he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint32_t *d = (uint32_t *)dst;
    uint32_t v;

    while (n--) {
        v = *s++;
        *d++ = (v & 0xff00ff00) | (v & 0x00ff0000) >> 16 | (v & 0x000000ff) << 16 | 0xff000000;
    }
}

static void img_cvt_xbgr8888oe_argb8888he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint32_t *d = (uint32_t *)dst;
    uint32_t v;

    while (n--) {
        v = *s++;
        *d++ = (v << 24 | v >> 8) | 0xff000000;
    }
}

static void img_cvt_xbgr8888he_argb8888oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint32_t *d = (uint32_t *)dst;
    uint32_t v;

    while (n--) {
        v = *s++;
        *d++ = (v << 8 | v >> 24) | 0xff;
    }
}

static void img_cvt_xbgr8888oe_argb8888oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint32_t *d = (uint32_t *)dst;
    uint32_t v;

    while (n--) {
        v = *s++;
        *d++ = (v & 0x00ff00ff) | (v & 0xff000000) >> 16 | (v & 0x0000ff00) << 16 | 0xff;
    }
}

img_convert_f *cvt_argb8888_getfunc(img_format_t sformat, img_format_t dformat)
{
    if (dformat == IMG_FMT_PKHE_ARGB8888) {
        switch (sformat) {
        case IMG_FMT_PKHE_ARGB1555:
            return img_cvt_argb1555he_argb8888he;
        case IMG_FMT_PKOE_ARGB1555:
            return img_cvt_argb1555oe_argb8888he;
        case IMG_FMT_PKHE_ABGR8888:
            return img_cvt_abgr8888he_argb8888he;
        case IMG_FMT_PKOE_ABGR8888:
            return img_cvt_abgr8888oe_argb8888he;
        case IMG_FMT_G8:
            return img_cvt_g8_argb8888he;
        case IMG_FMT_PKHE_RGB565:
            return img_cvt_rgb565he_argb8888he;
        case IMG_FMT_PKOE_RGB565:
            return img_cvt_rgb565oe_argb8888he;
        case IMG_FMT_PKHE_XRGB1555:
            return img_cvt_xrgb1555he_argb8888he;
        case IMG_FMT_PKOE_XRGB1555:
            return img_cvt_xrgb1555oe_argb8888he;
        case IMG_FMT_BGR888:
            return img_cvt_bgr888_argb8888he;
        case IMG_FMT_RGB888:
            return img_cvt_rgb888_argb8888he;
        case IMG_FMT_PKHE_XRGB8888:
            return img_cvt_msb32;
        case IMG_FMT_PKOE_XRGB8888:
            return img_cvt_xrgb8888oe_argb8888he;
        case IMG_FMT_PKHE_XBGR8888:
            return img_cvt_xbgr8888he_argb8888he;
        case IMG_FMT_PKOE_XBGR8888:
            return img_cvt_xbgr8888oe_argb8888he;
        case IMG_FMT_PKOE_ARGB8888:
            return img_cvt_swab32;
        case IMG_FMT_PKHE_ARGB8888:
            return img_cvt_copy32;
        }
    } else if (dformat == IMG_FMT_PKOE_ARGB8888) {
        switch (sformat) {
        case IMG_FMT_PKHE_ARGB1555:
            return img_cvt_argb1555he_argb8888oe;
        case IMG_FMT_PKOE_ARGB1555:
            return img_cvt_argb1555oe_argb8888oe;
        case IMG_FMT_PKHE_ABGR8888:
            return img_cvt_abgr8888he_argb8888oe;
        case IMG_FMT_PKOE_ABGR8888:
            return img_cvt_abgr8888oe_argb8888oe;
        case IMG_FMT_G8:
            return img_cvt_g8_argb8888oe;
        case IMG_FMT_PKHE_RGB565:
            return img_cvt_rgb565he_argb8888oe;
        case IMG_FMT_PKOE_RGB565:
            return img_cvt_rgb565oe_argb8888oe;
        case IMG_FMT_PKHE_XRGB1555:
            return img_cvt_xrgb1555he_argb8888oe;
        case IMG_FMT_PKOE_XRGB1555:
            return img_cvt_xrgb1555oe_argb8888oe;
        case IMG_FMT_BGR888:
            return img_cvt_bgr888_argb8888oe;
        case IMG_FMT_RGB888:
            return img_cvt_rgb888_argb8888oe;
        case IMG_FMT_PKHE_XRGB8888:
            return img_cvt_xrgb8888he_argb8888oe;
        case IMG_FMT_PKOE_XRGB8888:
            return img_cvt_lsb32;
        case IMG_FMT_PKHE_ARGB8888:
            return img_cvt_swab32;
        case IMG_FMT_PKOE_ARGB8888:
            return img_cvt_copy32;
        case IMG_FMT_PKHE_XBGR8888:
            return img_cvt_xbgr8888he_argb8888oe;
        case IMG_FMT_PKOE_XBGR8888:
            return img_cvt_xbgr8888oe_argb8888oe;
        }
    } else if (dformat == IMG_FMT_PKHE_XRGB8888) {
        switch (sformat) {
        case IMG_FMT_G8:
            return img_cvt_g8_argb8888he;
        case IMG_FMT_PKHE_RGB565:
            return img_cvt_rgb565he_argb8888he;
        case IMG_FMT_PKOE_RGB565:
            return img_cvt_rgb565oe_argb8888he;
        case IMG_FMT_PKHE_XRGB1555:
        case IMG_FMT_PKHE_ARGB1555:
            return img_cvt_xrgb1555he_argb8888he;
        case IMG_FMT_PKOE_XRGB1555:
        case IMG_FMT_PKOE_ARGB1555:
            return img_cvt_xrgb1555oe_argb8888he;
        case IMG_FMT_BGR888:
            return img_cvt_bgr888_argb8888he;
        case IMG_FMT_RGB888:
            return img_cvt_rgb888_argb8888he;
        case IMG_FMT_PKHE_ARGB8888:
            return img_cvt_msb32;
        case IMG_FMT_PKOE_ARGB8888:
            return img_cvt_xrgb8888oe_argb8888he;
        case IMG_FMT_PKHE_XBGR8888:
        case IMG_FMT_PKHE_ABGR8888:
            return img_cvt_xbgr8888he_argb8888he;
        case IMG_FMT_PKOE_XBGR8888:
        case IMG_FMT_PKOE_ABGR8888:
            return img_cvt_xbgr8888oe_argb8888he;
        case IMG_FMT_PKOE_XRGB8888:
            return img_cvt_swab32;
        case IMG_FMT_PKHE_XRGB8888:
            return img_cvt_copy32;
        }
    } else if (dformat == IMG_FMT_PKOE_XRGB8888) {
        switch (sformat) {
        case IMG_FMT_G8:
            return img_cvt_g8_argb8888oe;
        case IMG_FMT_PKHE_RGB565:
            return img_cvt_rgb565he_argb8888oe;
        case IMG_FMT_PKOE_RGB565:
            return img_cvt_rgb565oe_argb8888oe;
        case IMG_FMT_PKHE_XRGB1555:
        case IMG_FMT_PKHE_ARGB1555:
            return img_cvt_xrgb1555he_argb8888oe;
        case IMG_FMT_PKOE_XRGB1555:
        case IMG_FMT_PKOE_ARGB1555:
            return img_cvt_xrgb1555oe_argb8888oe;
        case IMG_FMT_BGR888:
            return img_cvt_bgr888_argb8888oe;
        case IMG_FMT_RGB888:
            return img_cvt_rgb888_argb8888oe;
        case IMG_FMT_PKHE_ARGB8888:
            return img_cvt_xrgb8888he_argb8888oe;
        case IMG_FMT_PKOE_ARGB8888:
            return img_cvt_lsb32;
        case IMG_FMT_PKHE_XRGB8888:
            return img_cvt_swab32;
        case IMG_FMT_PKOE_XRGB8888:
            return img_cvt_copy32;
        case IMG_FMT_PKHE_XBGR8888:
        case IMG_FMT_PKHE_ABGR8888:
            return img_cvt_xbgr8888he_argb8888oe;
        case IMG_FMT_PKOE_XBGR8888:
        case IMG_FMT_PKOE_ABGR8888:
            return img_cvt_xbgr8888oe_argb8888oe;
        }
    }
    return NULL;
}
