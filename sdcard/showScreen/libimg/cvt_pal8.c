#include "img.h"

static void img_cvt_pal1_pal8(const uint8_t *src, uint8_t *dst, unsigned n)
{
    n--;
    dst += n;
    src += n >> 3;
    do {
        *dst-- = (*src & (0x80 >> (n & 7))) ? 1 : 0;
        if (!(n & 7))
            src--;
    } while (n--);
}

static void img_cvt_pal4_pal8(const uint8_t *src, uint8_t *dst, unsigned n)
{
    n--;
    dst += n;
    src += n >> 1;
    do {
        if (n & 1) {
            *dst = *src & 0x0f;
        } else {
            *dst = *src >> 4;
            src--;
        }
        dst--;
    } while (n--);
}

img_convert_f *cvt_pal8_getfunc(img_format_t sformat, img_format_t dformat)
{
    if (dformat == IMG_FMT_PAL8) {
        switch (sformat) {
        case IMG_FMT_PAL1:
            return img_cvt_pal1_pal8;
        case IMG_FMT_PAL4:
            return img_cvt_pal4_pal8;
        case IMG_FMT_PAL8:
            return img_cvt_copy8;
        }
    }
    return NULL;
}
