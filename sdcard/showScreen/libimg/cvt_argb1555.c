#include "img.h"

static void img_cvt_g8_argb1555he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    uint16_t *d = (uint16_t *)dst + n - 1;
    unsigned v;

    src += n - 1;
    while (n--) {
        v = *src-- >> 3;
        *d-- = 0x8000 | v | v << 5 | v << 10;
    }
}

static void img_cvt_g8_argb1555oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_g8_argb1555he(src, dst, n);
    img_cvt_swab16(dst, dst, n);
}

static void img_cvt_rgb565he_argb1555he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint16_t *s = (const uint16_t *)src;
    uint16_t *d = (uint16_t *)dst;
    uint16_t v;
    uint32_t v2;

    if (((uintptr_t)s & 2) == ((uintptr_t)d & 2)) {
        if ((uintptr_t)s & 2) {
            v = *s++;
            *d++ = (v & 0xffc0) >> 1 | (v & 0x1f) | 0x8000;
            n--;
        }
        while (n > 1) {
            v2 = *(const uint32_t *)s;
            s += 2;
            *(uint32_t *)d = (v2 & 0xffc0ffc0) >> 1 | (v2 & 0x001f001f) | 0x80008000;
            d += 2;
            n -= 2;
        }
    }
    while (n--) {
        v = *s++;
        *d++ = (v & 0xffc0) >> 1 | (v & 0x1f) | 0x8000;
    }
}

static void img_cvt_rgb565oe_argb1555he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_swab16(src, dst, n);
    img_cvt_rgb565he_argb1555he(dst, dst, n);
}

static void img_cvt_rgb565he_argb1555oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_rgb565he_argb1555he(src, dst, n);
    img_cvt_swab16(dst, dst, n);
}

static void img_cvt_rgb565oe_argb1555oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_swab16(src, dst, n);
    img_cvt_rgb565he_argb1555he(dst, dst, n);
}

static void img_cvt_xrgb1555he_argb1555he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint16_t *s = (const uint16_t *)src;
    uint16_t *d = (uint16_t *)dst;
    uint16_t v;
    uint32_t v2;

    if (((uintptr_t)s & 2) == ((uintptr_t)d & 2)) {
        if ((uintptr_t)s & 2) {
            v = *s++;
            *d++ = v | 0x8000;
            n--;
        }
        while (n > 1) {
            v2 = *(const uint32_t *)s;
            s += 2;
            *(uint32_t *)d = v2 | 0x80008000;
            d += 2;
            n -= 2;
        }
    }
    while (n--) {
        v = *s++;
        *d++ = v | 0x8000;
    }
}

static void img_cvt_xrgb1555oe_argb1555he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_swab16(src, dst, n);
    img_cvt_xrgb1555he_argb1555he(dst, dst, n);
}

static void img_cvt_xrgb1555he_argb1555oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_xrgb1555he_argb1555he(src, dst, n);
    img_cvt_swab16(dst, dst, n);
}

static void img_cvt_xrgb1555oe_argb1555oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint16_t *s = (const uint16_t *)src;
    uint16_t *d = (uint16_t *)dst;
    uint16_t v;
    uint32_t v2;

    if (((uintptr_t)s & 2) == ((uintptr_t)d & 2)) {
        if ((uintptr_t)s & 2) {
            v = *s++;
            *d++ = v | 0x0080;
            n--;
        }
        while (n > 1) {
            v2 = *(const uint32_t *)s;
            s += 2;
            *(uint32_t *)d = v2 | 0x00800080;
            d += 2;
            n -= 2;
        }
    }
    while (n--) {
        v = *s++;
        *d++ = v | 0x0080;
    }
}

static void img_cvt_bgr888_argb1555he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    uint16_t *d = (uint16_t *)dst;

    if ((uintptr_t)d & 2) {
        *d++ = (src[0] & 0xf8) >> 3 | (src[1] & 0xf8) << 2 | (src[2] & 0xf8) << 7 | 0x8000;
        n--;
    }
    while (n > 1) {
        *(uint32_t *)d = (src[0] & 0xf8) >> 3 | (src[1] & 0xf8) << 2 | (src[2] & 0xf8) << 7 | (src[3] & 0xf8) << 13 | (src[4] & 0xf8) << 18 | (src[5] & 0xf8) << 23 | 0x80008000;
        src += 6;
        n -= 2;
        d += 2;
    }
    if (n)
        *d = (src[0] & 0xf8) >> 3 | (src[1] & 0xf8) << 2 | (src[2] & 0xf8) << 7 | 0x8000;
}

static void img_cvt_bgr888_argb1555oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_bgr888_argb1555he(src, dst, n);
    img_cvt_swab16(dst, dst, n);
}

static void img_cvt_rgb888_argb1555he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    uint16_t *d = (uint16_t *)dst;

    if ((uintptr_t)d & 2) {
        *d++ = (src[2] & 0xf8) >> 3 | (src[1] & 0xf8) << 2 | (src[0] & 0xf8) << 7 | 0x8000;
        n--;
    }
    while (n > 1) {
        *(uint32_t *)d = (src[2] & 0xf8) >> 3 | (src[1] & 0xf8) << 2 | (src[0] & 0xf8) << 7 | (src[5] & 0xf8) << 13 | (src[4] & 0xf8) << 18 | (src[3] & 0xf8) << 23 | 0x80008000;
        src += 6;
        n -= 2;
        d += 2;
    }
    if (n)
        *d = (src[2] & 0xf8) >> 3 | (src[1] & 0xf8) << 2 | (src[0] & 0xf8) << 7 | 0x8000;
}

static void img_cvt_rgb888_argb1555oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_rgb888_argb1555he(src, dst, n);
    img_cvt_swab16(dst, dst, n);
}

static void img_cvt_argb8888he_argb1555he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint16_t *d = (uint16_t *)dst;
    uint32_t v1, v2;

    if ((uintptr_t)d & 2) {
        v1 = *s++;
        *d++ = (v1 & 0x00f80000) >> 9 | (v1 & 0x0000f800) >> 6 | (v1 & 0x000000f8) >> 3 | (v1 & 0x80000000) >> 16;
        n--;
    }
    while (n > 1) {
        v1 = *s++;
        v2 = *s++;
        *(uint32_t *)d = ((v1 & 0x00f80000) >> 9 | (v1 & 0x0000f800) >> 6 | (v1 & 0x000000f8) >> 3 | (v1 & 0x80000000) >> 16) | ((v2 & 0x00f80000) >> 9 | (v2 & 0x0000f800) >> 6 | (v2 & 0x000000f8) >> 3 | (v2 & 0x80000000) >> 16) << 16;
        n -= 2;
        d += 2;
    }
    if (n) {
        v1 = *s;
        *d = (v1 & 0x00f80000) >> 9 | (v1 & 0x0000f800) >> 6 | (v1 & 0x000000f8) >> 3 | (v1 & 0x80000000) >> 16;
    }
}

static void img_cvt_argb8888oe_argb1555he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint16_t *d = (uint16_t *)dst;
    uint32_t v1, v2;

    if ((uintptr_t)d & 2) {
        v1 = *s++;
        *d++ = (v1 & 0x0000f800) >> 1 | (v1 & 0x00f80000) >> 14 | (v1 & 0xf8000000) >> 27 | (v1 & 0x00000080) << 8;
        n--;
    }
    while (n > 1) {
        v1 = *s++;
        v2 = *s++;
        *(uint32_t *)d = ((v1 & 0x0000f800) >> 1 | (v1 & 0x00f80000) >> 14 | (v1 & 0xf8000000) >> 27 | (v1 & 0x00000080) << 8) | ((v2 & 0x0000f800) >> 1 | (v2 & 0x00f80000) >> 14 | (v2 & 0xf8000000) >> 27 | (v2 & 0x00000080) << 8) << 16;
        n -= 2;
        d += 2;
    }
    if (n) {
        v1 = *s;
        *d = (v1 & 0x0000f800) >> 1 | (v1 & 0x00f80000) >> 14 | (v1 & 0xf8000000) >> 27 | (v1 & 0x00000008) << 8;
    }
}

static void img_cvt_argb8888he_argb1555oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_argb8888he_argb1555he(src, dst, n);
    img_cvt_swab16(dst, dst, n);
}

static void img_cvt_argb8888oe_argb1555oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_argb8888oe_argb1555he(src, dst, n);
    img_cvt_swab16(dst, dst, n);
}

static void img_cvt_xrgb8888he_argb1555he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint16_t *d = (uint16_t *)dst;
    uint32_t v1, v2;

    if ((uintptr_t)d & 2) {
        v1 = *s++;
        *d++ = (v1 & 0x00f80000) >> 9 | (v1 & 0x0000f800) >> 6 | (v1 & 0x000000f8) >> 3 | 0x8000;
        n--;
    }
    while (n > 1) {
        v1 = *s++;
        v2 = *s++;
        *(uint32_t *)d = ((v1 & 0x00f80000) >> 9 | (v1 & 0x0000f800) >> 6 | (v1 & 0x000000f8) >> 3 | 0x8000) | ((v2 & 0x00f80000) >> 9 | (v2 & 0x0000f800) >> 6 | (v2 & 0x000000f8) >> 3 | 0x8000) << 16;
        n -= 2;
        d += 2;
    }
    if (n) {
        v1 = *s;
        *d = (v1 & 0x00f80000) >> 9 | (v1 & 0x0000f800) >> 6 | (v1 & 0x000000f8) >> 3 | 0x8000;
    }
}

static void img_cvt_xrgb8888oe_argb1555he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint16_t *d = (uint16_t *)dst;
    uint32_t v1, v2;

    if ((uintptr_t)d & 2) {
        v1 = *s++;
        *d++ = (v1 & 0x0000f800) >> 1 | (v1 & 0x00f80000) >> 14 | (v1 & 0xf8000000) >> 27 | 0x8000;
        n--;
    }
    while (n > 1) {
        v1 = *s++;
        v2 = *s++;
        *(uint32_t *)d = ((v1 & 0x0000f800) >> 1 | (v1 & 0x00f80000) >> 14 | (v1 & 0xf8000000) >> 27 | 0x8000) | ((v2 & 0x0000f800) >> 1 | (v2 & 0x00f80000) >> 14 | (v2 & 0xf8000000) >> 27 | 0x8000) << 16;
        n -= 2;
        d += 2;
    }
    if (n) {
        v1 = *s;
        *d = (v1 & 0x0000f800) >> 1 | (v1 & 0x00f80000) >> 14 | (v1 & 0xf8000000) >> 27 | 0x8000;
    }
}

static void img_cvt_xrgb8888he_argb1555oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_xrgb8888he_argb1555he(src, dst, n);
    img_cvt_swab16(dst, dst, n);
}

static void img_cvt_xrgb8888oe_argb1555oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_xrgb8888oe_argb1555he(src, dst, n);
    img_cvt_swab16(dst, dst, n);
}

static void img_cvt_abgr8888he_argb1555he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint16_t *d = (uint16_t *)dst;
    uint32_t v1, v2;

    if ((uintptr_t)d & 2) {
        v1 = *s++;
        *d++ = (v1 & 0x000000f8) << 7 | (v1 & 0x0000f800) >> 6 | (v1 & 0x00f80000) >> 19 | (v1 & 0x80000000) >> 16;
        n--;
    }
    while (n > 1) {
        v1 = *s++;
        v2 = *s++;
        *(uint32_t *)d = ((v1 & 0x000000f8) << 7 | (v1 & 0x0000f800) >> 6 | (v1 & 0x00f80000) >> 19 | (v1 & 0x80000000) >> 16) | ((v2 & 0x000000f8) << 7 | (v2 & 0x0000f800) >> 6 | (v2 & 0x00f80000) >> 19 | (v2 & 0x80000000) >> 16) << 16;
        n -= 2;
        d += 2;
    }
    if (n) {
        v1 = *s;
        *d = (v1 & 0x000000f8) << 7 | (v1 & 0x0000f800) >> 6 | (v1 & 0x00f80000) >> 19 | (v1 & 0x80000000) >> 16;
    }
}

static void img_cvt_abgr8888oe_argb1555he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    const uint32_t *s = (const uint32_t *)src;
    uint16_t *d = (uint16_t *)dst;
    uint32_t v1, v2;

    if ((uintptr_t)d & 2) {
        v1 = *s++;
        *d++ = (v1 & 0xf8000000) >> 17 | (v1 & 0x00f80000) >> 14 | (v1 & 0x0000f800) >> 11 | (v1 & 0x00000080) << 8;
        n--;
    }
    while (n > 1) {
        v1 = *s++;
        v2 = *s++;
        *(uint32_t *)d = ((v1 & 0xf8000000) >> 17 | (v1 & 0x00f80000) >> 14 | (v1 & 0x0000f800) >> 11 | (v1 & 0x00000080) << 8) | ((v2 & 0xf8000000) >> 17 | (v2 & 0x00f80000) >> 14 | (v2 & 0x0000f800) >> 11 | (v2 & 0x00000080) << 8) << 16;
        n -= 2;
        d += 2;
    }
    if (n) {
        v1 = *s;
        *d = (v1 & 0xf8000000) >> 17 | (v1 & 0x00f80000) >> 14 | (v1 & 0x0000f800) >> 11 | (v1 & 0x00000008) << 8;
    }
}

static void img_cvt_abgr8888he_argb1555oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_abgr8888he_argb1555he(src, dst, n);
    img_cvt_swab16(dst, dst, n);
}

static void img_cvt_abgr8888oe_argb1555oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_abgr8888oe_argb1555he(src, dst, n);
    img_cvt_swab16(dst, dst, n);
}

static void img_cvt_xbgr8888he_argb1555he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_abgr8888he_argb1555he(src, dst, n);
    img_cvt_xrgb1555he_argb1555he(dst, dst, n);
}

static void img_cvt_xbgr8888oe_argb1555he(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_abgr8888oe_argb1555he(src, dst, n);
    img_cvt_xrgb1555he_argb1555he(dst, dst, n);
}

static void img_cvt_xbgr8888he_argb1555oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_abgr8888he_argb1555he(src, dst, n);
    img_cvt_xrgb1555he_argb1555he(dst, dst, n);
    img_cvt_swab16(dst, dst, n);
}

static void img_cvt_xbgr8888oe_argb1555oe(const uint8_t *src, uint8_t *dst, unsigned n)
{
    img_cvt_abgr8888oe_argb1555he(src, dst, n);
    img_cvt_xrgb1555he_argb1555he(dst, dst, n);
    img_cvt_swab16(dst, dst, n);
}

img_convert_f *cvt_argb1555_getfunc(img_format_t sformat, img_format_t dformat)
{
    if (dformat == IMG_FMT_PKHE_ARGB1555) {
        switch (sformat) {
        case IMG_FMT_PKHE_ARGB8888:
            return img_cvt_argb8888he_argb1555he;
        case IMG_FMT_PKOE_ARGB8888:
            return img_cvt_argb8888oe_argb1555he;
        case IMG_FMT_PKHE_ABGR8888:
            return img_cvt_abgr8888he_argb1555he;
        case IMG_FMT_PKOE_ABGR8888:
            return img_cvt_abgr8888oe_argb1555he;
        case IMG_FMT_G8:
            return img_cvt_g8_argb1555he;
        case IMG_FMT_PKHE_RGB565:
            return img_cvt_rgb565he_argb1555he;
        case IMG_FMT_PKOE_RGB565:
            return img_cvt_rgb565oe_argb1555he;
        case IMG_FMT_PKHE_XRGB1555:
            return img_cvt_xrgb1555he_argb1555he;
        case IMG_FMT_PKOE_XRGB1555:
            return img_cvt_xrgb1555oe_argb1555he;
        case IMG_FMT_BGR888:
            return img_cvt_bgr888_argb1555he;
        case IMG_FMT_RGB888:
            return img_cvt_rgb888_argb1555he;
        case IMG_FMT_PKHE_XRGB8888:
            return img_cvt_xrgb8888he_argb1555he;
        case IMG_FMT_PKOE_XRGB8888:
            return img_cvt_xrgb8888oe_argb1555he;
        case IMG_FMT_PKHE_XBGR8888:
            return img_cvt_xbgr8888he_argb1555he;
        case IMG_FMT_PKOE_XBGR8888:
            return img_cvt_xbgr8888oe_argb1555he;
        case IMG_FMT_PKOE_ARGB1555:
            return img_cvt_swab16;
        case IMG_FMT_PKHE_ARGB1555:
            return img_cvt_copy16;
        }
    } else if (dformat == IMG_FMT_PKOE_ARGB1555) {
        switch (sformat) {
        case IMG_FMT_PKHE_ARGB8888:
            return img_cvt_argb8888he_argb1555oe;
        case IMG_FMT_PKOE_ARGB8888:
            return img_cvt_argb8888oe_argb1555oe;
        case IMG_FMT_PKHE_ABGR8888:
            return img_cvt_abgr8888he_argb1555oe;
        case IMG_FMT_PKOE_ABGR8888:
            return img_cvt_abgr8888oe_argb1555oe;
        case IMG_FMT_G8:
            return img_cvt_g8_argb1555oe;
        case IMG_FMT_PKHE_RGB565:
            return img_cvt_rgb565he_argb1555oe;
        case IMG_FMT_PKOE_RGB565:
            return img_cvt_rgb565oe_argb1555oe;
        case IMG_FMT_PKHE_XRGB1555:
            return img_cvt_xrgb1555he_argb1555oe;
        case IMG_FMT_PKOE_XRGB1555:
            return img_cvt_xrgb1555oe_argb1555oe;
        case IMG_FMT_PKHE_ARGB1555:
            return img_cvt_swab16;
        case IMG_FMT_PKOE_ARGB1555:
            return img_cvt_copy16;
        case IMG_FMT_BGR888:
            return img_cvt_bgr888_argb1555oe;
        case IMG_FMT_RGB888:
            return img_cvt_rgb888_argb1555oe;
        case IMG_FMT_PKHE_XRGB8888:
            return img_cvt_xrgb8888he_argb1555oe;
        case IMG_FMT_PKOE_XRGB8888:
            return img_cvt_xrgb8888oe_argb1555oe;
        case IMG_FMT_PKHE_XBGR8888:
            return img_cvt_xbgr8888he_argb1555oe;
        case IMG_FMT_PKOE_XBGR8888:
            return img_cvt_xbgr8888oe_argb1555oe;
        }
    } else if (dformat == IMG_FMT_PKHE_XRGB1555) {
        switch (sformat) {
        case IMG_FMT_G8:
            return img_cvt_g8_argb1555he;
        case IMG_FMT_PKHE_RGB565:
            return img_cvt_rgb565he_argb1555he;
        case IMG_FMT_PKOE_RGB565:
            return img_cvt_rgb565oe_argb1555he;
        case IMG_FMT_PKHE_ARGB1555:
            return img_cvt_xrgb1555he_argb1555he;
        case IMG_FMT_PKOE_ARGB1555:
            return img_cvt_xrgb1555oe_argb1555he;
        case IMG_FMT_BGR888:
            return img_cvt_bgr888_argb1555he;
        case IMG_FMT_RGB888:
            return img_cvt_rgb888_argb1555he;
        case IMG_FMT_PKHE_XRGB8888:
        case IMG_FMT_PKHE_ARGB8888:
            return img_cvt_xrgb8888he_argb1555he;
        case IMG_FMT_PKOE_XRGB8888:
        case IMG_FMT_PKOE_ARGB8888:
            return img_cvt_xrgb8888oe_argb1555he;
        case IMG_FMT_PKHE_XBGR8888:
        case IMG_FMT_PKHE_ABGR8888:
            return img_cvt_xbgr8888he_argb1555he;
        case IMG_FMT_PKOE_XBGR8888:
        case IMG_FMT_PKOE_ABGR8888:
            return img_cvt_xbgr8888oe_argb1555he;
        case IMG_FMT_PKOE_XRGB1555:
            return img_cvt_swab16;
        case IMG_FMT_PKHE_XRGB1555:
            return img_cvt_copy16;
        }
    } else if (dformat == IMG_FMT_PKOE_XRGB1555) {
        switch (sformat) {
        case IMG_FMT_G8:
            return img_cvt_g8_argb1555oe;
        case IMG_FMT_PKHE_RGB565:
            return img_cvt_rgb565he_argb1555oe;
        case IMG_FMT_PKOE_RGB565:
            return img_cvt_rgb565oe_argb1555oe;
        case IMG_FMT_PKHE_ARGB1555:
            return img_cvt_xrgb1555he_argb1555oe;
        case IMG_FMT_PKOE_ARGB1555:
            return img_cvt_xrgb1555oe_argb1555oe;
        case IMG_FMT_PKHE_XRGB1555:
            return img_cvt_swab16;
        case IMG_FMT_PKOE_XRGB1555:
            return img_cvt_copy16;
        case IMG_FMT_BGR888:
            return img_cvt_bgr888_argb1555oe;
        case IMG_FMT_RGB888:
            return img_cvt_rgb888_argb1555oe;
        case IMG_FMT_PKHE_XRGB8888:
        case IMG_FMT_PKHE_ARGB8888:
            return img_cvt_xrgb8888he_argb1555oe;
        case IMG_FMT_PKOE_XRGB8888:
        case IMG_FMT_PKOE_ARGB8888:
            return img_cvt_xrgb8888oe_argb1555oe;
        case IMG_FMT_PKHE_XBGR8888:
        case IMG_FMT_PKHE_ABGR8888:
            return img_cvt_xbgr8888he_argb1555oe;
        case IMG_FMT_PKOE_XBGR8888:
        case IMG_FMT_PKOE_ABGR8888:
            return img_cvt_xbgr8888oe_argb1555oe;
        }
    }
    return NULL;
}
