#include <string.h>
#include "vgi.h"

int vgiLevelAlloc(VGILevel *l, const VGIFormat *f, int w, int h)
{
    int stride = ((w << f->order) + 7) >> 3;
    int size = stride * h;
    l->data = vgiAllocTagged(VGI_QUEUE_TAG, size);
    if (l->data == 0)
        return 0;
    memset(l->data, 0, size);
    l->stride = stride;
    l->width = w;
    l->height = h;
    return 1;
}

void vgiImageFreeLevels(VGIImage *img)
{
    VGILevel *l = &img->levels[1];
    int n;
    for (n = img->numLevels - 1; n > 0; n--, l++) {
        if (l->data != 0)
            vgiFreeTagged(VGI_QUEUE_TAG, l->data);
        l->width = 0;
        l->height = 0;
        l->data = 0;
        l->stride = 0;
    }
    img->numLevels = 0;
    img->unk3c = 0;
}

void vgiImageDestroy(VGIImage *img)
{
    VGIImage *p = img->parent;
    if (p != 0) {
        if (img == p->firstChild)
            p->firstChild = img->next;
        else {
            VGIImage *q;
            for (q = p->firstChild; q != 0; q = q->next)
                if (q->next == img) {
                    q->next = img->next;
                    break;
                }
        }
        img->refs--;
        p->refs--;
        vgiImageRelease(p->unk08, 0);
    }
    vgiImageFreeLevels(img);
    if (img->ownsData != 0)
        vgiFreeTagged(VGI_QUEUE_TAG, img->data);
    vgiFreeTagged(VGI_QUEUE_TAG, img);
}

static __inline__ VGIImage *vgiImageAlloc(const VGIFormat *f, int w, int h)
{
    VGIImage *img = vgiAllocTagged(VGI_QUEUE_TAG, sizeof *img);
    if (img != 0) {
        memset(img, 0, sizeof *img);
        img->format = *f;
        img->width = w;
        img->height = h;
    }
    return img;
}

VGIImage *vgiImageCreate(const VGIFormat *f, int w, int h, int stride, char *data)
{
    VGIImage *img = vgiImageAlloc(f, w, h);
    if (img == 0)
        return 0;
    img->stride = stride;
    img->data = data;
    img->levels[0].data = data;
    img->levels[0].stride = img->stride;
    img->levels[0].width = img->width;
    img->levels[0].height = img->height;
    return img;
}

int vgiUnk2c964(void)
{
    return 9216;
}

void vgiPixelRead(char *base, const VGIFormat *f, int x, int y, int stride, int xoff, unsigned short *c)
{
    int order = f->order;
    x = (x << order) + xoff;
    base += stride * y + (x >> 3);
    unsigned v;
    x &= 7;
    switch (order) {
    default:
        v = 0;
        break;
    case 5:
        v = *(unsigned *)base;
        break;
    case 4:
        v = *(unsigned short *)base;
        break;
    case 3:
        v = *(unsigned char *)base;
        break;
    case 0:
    case 1:
    case 2:
        v = (unsigned)*(unsigned char *)base >> x;
        break;
    }
    vgiColorSet(c, v, f);
}

void vgiPixelWrite(char *base, const VGIFormat *f, int x, int y, int stride, int xoff, const unsigned short *c)
{
    int order = f->order;
    x = (x << order) + xoff;
    char *p = base + (stride * y + (x >> 3));
    unsigned v;
    x &= 7;
    v = vgiColorPack(c, f);
    switch (order) {
    case 5:
        *(unsigned *)p = v;
        break;
    case 4:
        *(unsigned short *)p = v;
        break;
    case 3:
        *(unsigned char *)p = v;
        break;
    case 2:
        *p = (*p & ~(15 << x)) | (v << x);
        break;
    case 1:
        *p = (*p & ~(3 << x)) | (v << x);
        break;
    case 0:
        *p = (*p & ~(1 << x)) | (v << x);
        break;
    }
}

void vgiPixelFill(char *base, int order, int x, int y, int n, int stride, int xoff, unsigned v)
{
    register unsigned *q32 __asm__("r1");
    register unsigned short *q16 __asm__("r1");
    x = (x << order) + xoff;
    base += stride * y + (x >> 3);
    x &= 7;
    switch (order) {
    case 5:
        q32 = (unsigned *)base;
        for (; n > 0; n--)
            *q32++ = v;
        break;
    case 4:
        q16 = (unsigned short *)base;
        for (; n > 0; n--)
            *q16++ = v;
        break;
    case 3:
        for (; n > 0; n--)
            *base++ = v;
        break;
    case 0:
    case 1:
    case 2: {
        int bpp = 1 << order;
        int mask = (1 << bpp) - 1;
        for (; n > 0; n--) {
            *base = (*base & ~(mask << x)) | (v << x);
            x += bpp;
            base += x >> 3;
            x &= 7;
        }
        break;
    }
    }
}
