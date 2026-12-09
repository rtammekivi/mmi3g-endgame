#include "img.h"

__SRCVERSION("$IQ: expand.c,v 1.6 $");

static void img_expand_1_8(const uint8_t *src, uint8_t *dst, unsigned n, const uint8_t *palette)
{
    const uint8_t *pal = palette;
    uint8_t c0 = pal[0], c1 = pal[1];

    n--;
    src += n >> 3;
    dst += n;
    do {
        *dst-- = (*src & (0x80 >> (n & 7))) ? c1 : c0;
        if ((n & 7) == 0)
            src--;
    } while (n-- != 0);
}

static void img_expand_1_16(const uint8_t *src, uint8_t *dst, unsigned n, const uint8_t *palette)
{
    const uint16_t *pal = (const uint16_t *)palette;
    uint16_t c0 = pal[0], c1 = pal[1];
    uint16_t *d = (uint16_t *)dst;

    n--;
    src += n >> 3;
    d += n;
    do {
        *d-- = (*src & (0x80 >> (n & 7))) ? c1 : c0;
        if ((n & 7) == 0)
            src--;
    } while (n-- != 0);
}

static void img_expand_1_24(const uint8_t *src, uint8_t *dst, unsigned n, const uint8_t *palette)
{
    const uint8_t *p;

    n--;
    src += n >> 3;
    dst += n * 3;
    do {
        p = palette;
        if (*src & (0x80 >> (n & 7)))
            p += 3;
        dst[0] = p[0];
        dst[1] = p[1];
        dst[2] = p[2];
        dst -= 3;
        if ((n & 7) == 0)
            src--;
    } while (n-- != 0);
}

static void img_expand_1_32(const uint8_t *src, uint8_t *dst, unsigned n, const uint8_t *palette)
{
    const uint32_t *pal = (const uint32_t *)palette;
    uint32_t c0 = pal[0], c1 = pal[1];
    uint32_t *d = (uint32_t *)dst;

    n--;
    src += n >> 3;
    d += n;
    do {
        *d-- = (*src & (0x80 >> (n & 7))) ? c1 : c0;
        if ((n & 7) == 0)
            src--;
    } while (n-- != 0);
}

static void img_expand_4_8(const uint8_t *src, uint8_t *dst, unsigned n, const uint8_t *palette)
{
    const uint8_t *pal = palette;

    n--;
    src += n >> 1;
    dst += n;
    do {
        *dst-- = *((n & 1) ? &pal[*src & 15] : &pal[*src-- >> 4]);
    } while (n-- != 0);
}

static void img_expand_4_16(const uint8_t *src, uint8_t *dst, unsigned n, const uint8_t *palette)
{
    const uint16_t *pal = (const uint16_t *)palette;
    uint16_t *d = (uint16_t *)dst;

    n--;
    src += n >> 1;
    d += n;
    do {
        *d-- = *((n & 1) ? &pal[*src & 15] : &pal[*src-- >> 4]);
    } while (n-- != 0);
}

static void img_expand_4_24(const uint8_t *src, uint8_t *dst, unsigned n, const uint8_t *palette)
{
    const uint8_t *p;

    n--;
    src += n >> 1;
    dst += n * 3;
    do {
        if (n & 1)
            p = palette + (*src & 15) * 3;
        else
            p = palette + (*src-- >> 4) * 3;
        dst[0] = p[0];
        dst[1] = p[1];
        dst[2] = p[2];
        dst -= 3;
    } while (n-- != 0);
}

static void img_expand_4_32(const uint8_t *src, uint8_t *dst, unsigned n, const uint8_t *palette)
{
    const uint32_t *pal = (const uint32_t *)palette;
    uint32_t *d = (uint32_t *)dst;

    n--;
    src += n >> 1;
    d += n;
    do {
        *d-- = *((n & 1) ? &pal[*src & 15] : &pal[*src-- >> 4]);
    } while (n-- != 0);
}

static void img_expand_8_8(const uint8_t *src, uint8_t *dst, unsigned n, const uint8_t *palette)
{
    const uint8_t *pal = palette;

    while (n--)
        *dst++ = pal[*src++];
}

static void img_expand_8_16(const uint8_t *src, uint8_t *dst, unsigned n, const uint8_t *palette)
{
    const uint16_t *pal = (const uint16_t *)palette;
    uint16_t *d;

    src += n - 1;
    d = (uint16_t *)dst + n - 1;
    while (n--)
        *d-- = pal[*src--];
}

static void img_expand_8_24(const uint8_t *src, uint8_t *dst, unsigned n, const uint8_t *palette)
{
    const uint8_t *p;

    src += n - 1;
    dst += (n - 1) * 3;
    while (n--) {
        p = palette + *src-- * 3;
        dst[0] = p[0];
        dst[1] = p[1];
        dst[2] = p[2];
        dst -= 3;
    }
}

static void img_expand_8_32(const uint8_t *src, uint8_t *dst, unsigned n, const uint8_t *palette)
{
    const uint32_t *pal = (const uint32_t *)palette;
    uint32_t *d;

    src += n - 1;
    d = (uint32_t *)dst + n - 1;
    while (n--)
        *d-- = pal[*src--];
}

img_expand_f *img_expand_getfunc(img_format_t sformat, img_format_t dformat)
{
    switch (IMG_FMT_BPP(sformat)) {
    case 1:
        switch (IMG_FMT_BPP(dformat)) {
        case 8:
            return img_expand_1_8;
        case 16:
            return img_expand_1_16;
        case 24:
            return img_expand_1_24;
        case 32:
            return img_expand_1_32;
        }
        break;
    case 4:
        switch (IMG_FMT_BPP(dformat)) {
        case 8:
            return img_expand_4_8;
        case 16:
            return img_expand_4_16;
        case 24:
            return img_expand_4_24;
        case 32:
            return img_expand_4_32;
        }
        break;
    case 8:
        switch (IMG_FMT_BPP(dformat)) {
        case 8:
            return img_expand_8_8;
        case 16:
            return img_expand_8_16;
        case 24:
            return img_expand_8_24;
        case 32:
            return img_expand_8_32;
        }
        break;
    }
    return NULL;
}
