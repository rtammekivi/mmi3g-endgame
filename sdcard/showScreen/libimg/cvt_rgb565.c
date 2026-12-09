#include "img.h"

static void img_cvt_g8_rgb565he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    uint16_t *d = (uint16_t *)dst + n - 1;
    uint8_t v;

    src += n - 1;
    while (n--) {
        v = *src-- & 0xfc;
        *d-- = (v & 0xf8) << 8 | v << 3 | v >> 3;
    }
}

static void img_cvt_g8_rgb565oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_g8_rgb565he(src, dst, n);
    img_cvt_swab16(dst, dst, n);
}

static void img_cvt_argb1555he_rgb565he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint16_t *s = (const uint16_t *)src;
    uint16_t *d = (uint16_t *)dst;
    uint32_t v;

    if (((uintptr_t)s & 2) == ((uintptr_t)d & 2)) {
        if ((uintptr_t)s & 2) {
            v = *s++;
            *d++ = (v & 0x7fe0) << 1 | (v & 0x0200) >> 4 | (v & 0x1f);
            n--;
        }
        while (n > 1) {
            v = *(const uint32_t *)s;
            s += 2;
            *(uint32_t *)d = (v & 0x7fe07fe0) << 1 | (v & 0x02000200) >> 4 | (v & 0x001f001f);
            d += 2;
            n -= 2;
        }
    }
    while (n--) {
        v = *s++;
        *d++ = (v & 0x7fe0) << 1 | (v & 0x0200) >> 4 | (v & 0x1f);
    }
}

static void img_cvt_argb1555oe_rgb565he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_swab16(src, dst, n);
    img_cvt_argb1555he_rgb565he(dst, dst, n);
}

static void img_cvt_argb1555he_rgb565oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_argb1555he_rgb565he(src, dst, n);
    img_cvt_swab16(dst, dst, n);
}

static void img_cvt_argb1555oe_rgb565oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_swab16(src, dst, n);
    img_cvt_argb1555he_rgb565he(dst, dst, n);
    img_cvt_swab16(dst, dst, n);
}

static void img_cvt_bgr888_rgb565he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    uint16_t *d = (uint16_t *)dst;

    if ((uintptr_t)d & 2) {
        *d++ = (src[0] & 0xf8) >> 3 | (src[1] & 0xfc) << 3 | (src[2] & 0xf8) << 8;
        n--;
    }
    while (n > 1) {
        *(uint32_t *)d = (src[0] & 0xf8) >> 3 | (src[1] & 0xfc) << 3 | (src[2] & 0xf8) << 8 | (src[3] & 0xf8) << 13 | (src[4] & 0xfc) << 19 | (src[5] & 0xf8) << 24;
        src += 6;
        n -= 2;
        d += 2;
    }
    if (n)
        *d = (src[0] & 0xf8) >> 3 | (src[1] & 0xfc) << 3 | (src[2] & 0xf8) << 8;
}

static void img_cvt_bgr888_rgb565oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_bgr888_rgb565he(src, dst, n);
    img_cvt_swab16(dst, dst, n);
}

static void img_cvt_rgb888_rgb565he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    uint16_t *d = (uint16_t *)dst;

    if ((uintptr_t)d & 2) {
        *d++ = (src[2] & 0xf8) >> 3 | (src[1] & 0xfc) << 3 | (src[0] & 0xf8) << 8;
        n--;
    }
    while (n > 1) {
        *(uint32_t *)d = (src[2] & 0xf8) >> 3 | (src[1] & 0xfc) << 3 | (src[0] & 0xf8) << 8 | (src[5] & 0xf8) << 13 | (src[4] & 0xfc) << 19 | (src[3] & 0xf8) << 24;
        src += 6;
        n -= 2;
        d += 2;
    }
    if (n)
        *d = (src[2] & 0xf8) >> 3 | (src[1] & 0xfc) << 3 | (src[0] & 0xf8) << 8;
}

static void img_cvt_rgb888_rgb565oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_rgb888_rgb565he(src, dst, n);
    img_cvt_swab16(dst, dst, n);
}

static void img_cvt_argb8888he_rgb565he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint16_t *d = (uint16_t *)dst;
    uint32_t v1, v2;

    if ((uintptr_t)d & 2) {
        v1 = *s++;
        *d++ = (v1 & 0x00f80000) >> 8 | (v1 & 0x0000fc00) >> 5 | (v1 & 0x000000f8) >> 3;
        n--;
    }
    while (n > 1) {
        v1 = *s++;
        v2 = *s++;
        *(uint32_t *)d = (v1 & 0x00f80000) >> 8 | (v1 & 0x0000fc00) >> 5 | (v1 & 0x000000f8) >> 3 | (v2 & 0x00f80000) << 8 | (v2 & 0x0000fc00) << 11 | (v2 & 0x000000f8) << 13;
        n -= 2;
        d += 2;
    }
    if (n) {
        v1 = *s;
        *d = (v1 & 0x00f80000) >> 8 | (v1 & 0x0000fc00) >> 5 | (v1 & 0x000000f8) >> 3;
    }
}

static void img_cvt_argb8888oe_rgb565he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint16_t *d = (uint16_t *)dst;
    uint32_t v1, v2;

    if ((uintptr_t)d & 2) {
        v1 = *s++;
        *d++ = (v1 & 0x0000f800) | (v1 & 0x00fc0000) >> 13 | (v1 & 0xf8000000) >> 27;
        n--;
    }
    while (n > 1) {
        v1 = *s++;
        v2 = *s++;
        *(uint32_t *)d = (v1 & 0x0000f800) | (v1 & 0x00fc0000) >> 13 | (v1 & 0xf8000000) >> 27 | (v2 & 0x0000f800) << 16 | (v2 & 0x00fc0000) << 3 | (v2 & 0xf8000000) >> 11;
        n -= 2;
        d += 2;
    }
    if (n) {
        v1 = *s;
        *d = (v1 & 0x0000f800) | (v1 & 0x00fc0000) >> 13 | (v1 & 0xf8000000) >> 27;
    }
}

static void img_cvt_argb8888he_rgb565oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_argb8888he_rgb565he(src, dst, n);
    img_cvt_swab16(dst, dst, n);
}

static void img_cvt_argb8888oe_rgb565oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_argb8888oe_rgb565he(src, dst, n);
    img_cvt_swab16(dst, dst, n);
}

static void img_cvt_abgr8888he_rgb565he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint16_t *d = (uint16_t *)dst;
    uint32_t v1, v2;

    if ((uintptr_t)d & 2) {
        v1 = *s++;
        *d++ = (v1 & 0x000000f8) << 8 | (v1 & 0x0000fc00) >> 5 | (v1 & 0x00f80000) >> 19;
        n--;
    }
    while (n > 1) {
        v1 = *s++;
        v2 = *s++;
        *(uint32_t *)d = (v1 & 0x000000f8) << 8 | (v1 & 0x0000fc00) >> 5 | (v1 & 0x00f80000) >> 19 | (v2 & 0x000000f8) << 24 | (v2 & 0x0000fc00) << 11 | (v2 & 0x00f80000) >> 3;
        n -= 2;
        d += 2;
    }
    if (n) {
        v1 = *s;
        *d = (v1 & 0x000000f8) << 8 | (v1 & 0x0000fc00) >> 5 | (v1 & 0x00f80000) >> 19;
    }
}

static void img_cvt_abgr8888oe_rgb565he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint16_t *d = (uint16_t *)dst;
    uint32_t v1, v2;

    if ((uintptr_t)d & 2) {
        v1 = *s++;
        *d++ = (v1 & 0xf8000000) >> 16 | (v1 & 0x00fc0000) >> 13 | (v1 & 0x0000f800) >> 11;
        n--;
    }
    while (n > 1) {
        v1 = *s++;
        v2 = *s++;
        *(uint32_t *)d = (v1 & 0xf8000000) >> 16 | (v1 & 0x00fc0000) >> 13 | (v1 & 0x0000f800) >> 11 | (v2 & 0xf8000000) | (v2 & 0x00fc0000) << 3 | (v2 & 0x0000f800) << 5;
        n -= 2;
        d += 2;
    }
    if (n) {
        v1 = *s;
        *d = (v1 & 0xf8000000) >> 16 | (v1 & 0x00fc0000) >> 13 | (v1 & 0x0000f800) >> 11;
    }
}

static void img_cvt_abgr8888he_rgb565oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_abgr8888he_rgb565he(src, dst, n);
    img_cvt_swab16(dst, dst, n);
}

static void img_cvt_abgr8888oe_rgb565oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_abgr8888oe_rgb565he(src, dst, n);
    img_cvt_swab16(dst, dst, n);
}

img_convert_f *cvt_rgb565_getfunc(img_format_t sformat, img_format_t dformat)
{
    if (dformat == IMG_FMT_PKHE_RGB565) {
        switch (sformat) {
        case IMG_FMT_G8:
            return img_cvt_g8_rgb565he;
        case IMG_FMT_PKHE_XRGB1555:
        case IMG_FMT_PKHE_ARGB1555:
            return img_cvt_argb1555he_rgb565he;
        case IMG_FMT_PKOE_XRGB1555:
        case IMG_FMT_PKOE_ARGB1555:
            return img_cvt_argb1555oe_rgb565he;
        case IMG_FMT_BGR888:
            return img_cvt_bgr888_rgb565he;
        case IMG_FMT_RGB888:
            return img_cvt_rgb888_rgb565he;
        case IMG_FMT_PKHE_XRGB8888:
        case IMG_FMT_PKHE_ARGB8888:
            return img_cvt_argb8888he_rgb565he;
        case IMG_FMT_PKOE_XRGB8888:
        case IMG_FMT_PKOE_ARGB8888:
            return img_cvt_argb8888oe_rgb565he;
        case IMG_FMT_PKHE_XBGR8888:
        case IMG_FMT_PKHE_ABGR8888:
            return img_cvt_abgr8888he_rgb565he;
        case IMG_FMT_PKOE_XBGR8888:
        case IMG_FMT_PKOE_ABGR8888:
            return img_cvt_abgr8888oe_rgb565he;
        case IMG_FMT_PKOE_RGB565:
            return img_cvt_swab16;
        case IMG_FMT_PKHE_RGB565:
            return img_cvt_copy16;
        }
    } else if (dformat == IMG_FMT_PKOE_RGB565) {
        switch (sformat) {
        case IMG_FMT_G8:
            return img_cvt_g8_rgb565oe;
        case IMG_FMT_PKHE_RGB565:
            return img_cvt_swab16;
        case IMG_FMT_PKOE_RGB565:
            return img_cvt_copy16;
        case IMG_FMT_PKHE_XRGB1555:
        case IMG_FMT_PKHE_ARGB1555:
            return img_cvt_argb1555he_rgb565oe;
        case IMG_FMT_PKOE_XRGB1555:
        case IMG_FMT_PKOE_ARGB1555:
            return img_cvt_argb1555oe_rgb565oe;
        case IMG_FMT_BGR888:
            return img_cvt_bgr888_rgb565oe;
        case IMG_FMT_RGB888:
            return img_cvt_rgb888_rgb565oe;
        case IMG_FMT_PKHE_XRGB8888:
        case IMG_FMT_PKHE_ARGB8888:
            return img_cvt_argb8888he_rgb565oe;
        case IMG_FMT_PKOE_XRGB8888:
        case IMG_FMT_PKOE_ARGB8888:
            return img_cvt_argb8888oe_rgb565oe;
        case IMG_FMT_PKHE_XBGR8888:
        case IMG_FMT_PKHE_ABGR8888:
            return img_cvt_abgr8888he_rgb565oe;
        case IMG_FMT_PKOE_XBGR8888:
        case IMG_FMT_PKOE_ABGR8888:
            return img_cvt_abgr8888oe_rgb565oe;
        }
    }
    return NULL;
}
