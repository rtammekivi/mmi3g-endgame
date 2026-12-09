#include <stdlib.h>
#include "img.h"

__SRCVERSION("$IQ: alloc.c,v 1.3 $");

int img_alloc(img_t *img, unsigned *flags)
{
    uint8_t *mem = NULL;
    unsigned stride = 0, size = 0, palsize = 0;

    *flags = 0;
    if (!(img->flags & (IMG_DIRECT | IMG_INDIRECT))) {
        stride = IMG_FMT_BPP(img->format);
        stride *= img->w;
        stride = ((stride + 7) >> 3) + 3 & ~3;
        size = stride * img->h;
    }
    if ((img->format & IMG_FMT_PALETTE) && !(img->flags & IMG_PALETTE))
        palsize = img->npalette * 4;
    if (size != 0 || palsize != 0) {
        if ((mem = malloc(size + palsize)) == NULL)
            return 6;
    }
    if (size != 0) {
        *flags |= 1;
        img->flags |= IMG_DIRECT;
        img->access.direct.data = mem;
        img->access.direct.stride = stride;
    }
    if (palsize != 0) {
        *flags |= 2;
        img->flags |= IMG_PALETTE;
        img->palette = (img_color_t *)(mem + size);
    }
    return 0;
}
