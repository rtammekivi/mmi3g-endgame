#include <string.h>
#include "vgi.h"

static __inline__ unsigned vgiQuantize(unsigned x, int bits)
{
    return ((x << bits) - x + 8192) >> 14;
}

unsigned vgiColorPack(const unsigned short *c, const VGIFormat *f)
{
    __asm__ ("" : : "r" (f));
    if (f->lBits) {
        unsigned short r, g, b, l;
        r = c[0];
        g = c[1];
        b = c[2];
        if (f->flags & 1) {
            r = vgiGammaToLinear(r);
            g = vgiGammaToLinear(g);
            b = vgiGammaToLinear(b);
        }
        l = ((unsigned)(r * 3483 + g * 11718 + b * 1183) << 2) >> 16;
        if (f->flags & 1)
            l = vgiLinearToGamma(l);
        return vgiQuantize(l, f->lBits);
    }
    return vgiQuantize(c[0], f->rBits) << f->rShift | vgiQuantize(c[1], f->gBits) << f->gShift
        | vgiQuantize(c[2], f->bBits) << f->bShift | vgiQuantize(c[3], f->aBits) << f->aShift;
}

void vgiStateSetSurfaces(VGIState *st, void *fence, VGISurface *draw, VGISurface *read, VGISurface *mask)
{
    st->bind.fence = fence;
    st->bind.draw = draw;
    st->bind.read = read;
    st->bind.mask = mask;
    if (draw != 0) {
        draw->image->refs++;
        draw->refs++;
    }
    if (read != 0) {
        read->image->refs++;
        read->refs++;
    }
    if (mask != 0) {
        mask->image->refs++;
        mask->refs++;
    }
}

void vgiStateRelease(VGIState *st)
{
    VGISurface *s;
    VGISurface *r;
    if ((s = st->bind.draw) != 0) {
        s->refs--;
        vgiImageRelease(s->image, 0);
        st->bind.draw = 0;
    }
    if ((r = st->bind.read) != 0) {
        VGISurface *t = r;

        __asm__ ("" : "+r" (t));
        if ((t->refs = r->refs - 1) == 0)
            st->bind.read->bound = 0;
        vgiImageRelease(t->image, 2);
        st->bind.read = 0;
    }
    if ((s = st->bind.mask) != 0) {
        s->refs--;
        vgiImageRelease(s->image, 0);
        st->bind.mask = 0;
    }
    if (st->paintImage != 0) {
        vgiImageRelease(vgiPaintImage(st->paintImage), 2);
        st->paintImage = 0;
    }
}

void vgiQueueDestroy(VGIQueue *q)
{
    while (vgiQueuePop(q, 1))
        ;
    if (q->tables[0] != 0)
        vgiTableDestroy(q->tables[0], 0);
    if (q->tables[1] != 0)
        vgiTableDestroy(q->tables[1], 1);
    if (q->tables[2] != 0)
        vgiTableDestroy(q->tables[2], 2);
    if (q->font != 0)
        vgiFontDestroy(q->font);
    vgiFreeTagged(VGI_QUEUE_TAG, q);
}

VGIQueue *vgiQueueCreate(void)
{
    VGIQueue *q = vgiAllocTagged(VGI_QUEUE_TAG, sizeof(VGIQueue));
    if (q == 0)
        return 0;
    memset(q, 0, sizeof(VGIQueue));
    if ((q->tables[0] = vgiTableCreate()) == 0) {
        vgiQueueDestroy(q);
        return 0;
    }
    if ((q->tables[1] = vgiTableCreate()) == 0) {
        vgiQueueDestroy(q);
        return 0;
    }
    if ((q->tables[2] = vgiTableCreate()) == 0) {
        vgiQueueDestroy(q);
        return 0;
    }
    if ((q->font = vgiFontCreate()) == 0) {
        vgiQueueDestroy(q);
        return 0;
    }
    memset(q->states, 0, sizeof q->states);
    q->unk0 = 0;
    q->head = 0;
    q->tail = 0;
    return q;
}

void vgiQueueClearRefs(VGIQueue *q)
{
    int i;
    for (i = 0; i < 64; i++) {
        VGIState *st = &q->states[i];
        VGIBinding *b = &st->bind;
        b->refs[0] = 0;
        b->refs[1] = 0;
        b->refs[2] = 0;
        b->refs[3] = 0;
        b->refs[4] = 0;
    }
}

int vgiQueuePop(VGIQueue *q, int wait)
{
    if (q->head == q->tail)
        return 0;
    if (wait)
        vgiFenceWait(q->states[q->head].bind.fence);
    vgiStateRelease(&q->states[q->head]);
    q->head = (q->head + 1) & 63;
    return 1;
}

void vgiQueuePush(VGIQueue *q, void *fence, VGISurface *draw, VGISurface *read, VGISurface *mask)
{
    if (((q->tail + 1) & 63) == q->head) {
        vgiFenceWait(fence);
        while (vgiQueuePop(q, 0))
            ;
    }
    vgiStateSetSurfaces(&q->states[q->tail], fence, draw, read, mask);
    q->tail = (q->tail + 1) & 63;
}

void vgiQueueReplace(VGIQueue *q, VGISurface *to, VGISurface *from)
{
    int i;
    for (i = 0; i < 64; i++) {
        if (q->states[i].bind.read == from) {
            to->image->refs++;
            vgiImageRelease(from->image, 2);
            q->states[i].bind.read = to;
        }
        if (q->states[i].paintImage == from) {
            to->image->refs++;
            vgiImageRelease(from->image, 2);
            q->states[i].paintImage = to;
        }
    }
    from->refs = 0;
    from->unk04 = 0;
}

int vgiQueueFind(VGIQueue *q, void *h, int kind)
{
    switch (kind) {
    case 0:
        return vgiTableFind(q->tables[0], h);
    case 1:
        return vgiTableFind(q->tables[1], h);
    default:
        return vgiTableFind(q->tables[2], h);
    }
}

int vgiQueueAdd(VGIQueue *q, void *h, int kind)
{
    switch (kind) {
    case 0:
        return vgiTableAdd(q->tables[0], h);
    case 1:
        return vgiTableAdd(q->tables[1], h);
    default:
        return vgiTableAdd(q->tables[2], h);
    }
}

static __inline__ void *vgiQueueTable(VGIQueue *q, int i)
{
    register int o __asm__("r1") = (int)&((VGIQueue *)0)->tables[i];
    register VGIQueue *r __asm__("r0") = q;

    return *(void **)((char *)r + o);
}

int vgiQueueRemove(VGIQueue *q, void *h, int kind)
{
    register int k __asm__("r6") = kind;

    switch (k) {
    case 0:
        return vgiTableRemove(vgiQueueTable(q, 0), h, k);
    case 1:
        return vgiTableRemove(vgiQueueTable(q, 1), h, k);
    default:
        return vgiTableRemove(vgiQueueTable(q, 2), h, k);
    }
}

void vgiQueueWaitSurface(VGIQueue *q, VGISurface *s)
{
    while (s->unk04 != 0)
        vgiQueuePop(q, 1);
}

void vgiQueueWaitObject(VGIQueue *q, VGISurface *s)
{
    while (s->unk04 != 0 || s->refs != 0)
        vgiQueuePop(q, 1);
}

void *vgiAlloc(int size)
{
    return vgiAllocTagged(VGI_QUEUE_TAG, size);
}

void vgiFree(void *p)
{
    vgiFreeTagged(VGI_QUEUE_TAG, p);
}
