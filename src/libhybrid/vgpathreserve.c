#include "vgi.h"

typedef struct VGIPathData {
    int unk00[8];
    const unsigned char *segs;
    int numSegs;
} VGIPathData;

int vgiPathCacheReserve(VGIPathCache *c, const VGIPathData *d)
{
    int nseg = d->numSegs;
    int ncoord = 0;
    int i;

    for (i = 0; i < d->numSegs; i++) {
        switch (d->segs[i] & 30) {
        case 0:
        case 2:
        case 4:
        case 6:
        case 8:
            ncoord += 1;
            break;
        case 10:
        case 12:
        case 14:
        case 16:
            ncoord += 3;
            break;
        default:
            ncoord += 16;
            break;
        }
    }
    if (nseg > 0x800 || ncoord > 0x1800) {
        vgiPathCacheDestroy(c);
        return 0;
    }
    if (nseg > c->unk0c || ncoord > c->unk14) {
        if (nseg > c->unk0c) {
            if (c->a != 0)
                vgiFreeTagged(VGI_QUEUE_TAG, c->a);
            c->a = vgiAllocTagged(VGI_QUEUE_TAG, nseg * 4);
            if (c->b != 0)
                vgiFreeTagged(VGI_QUEUE_TAG, c->b);
            c->b = vgiAllocTagged(VGI_QUEUE_TAG, nseg * 4);
            if (c->a == 0 || c->b == 0) {
                vgiPathCacheDestroy(c);
                return 0;
            }
        }
        if (ncoord > c->unk14) {
            if (c->c != 0)
                vgiFreeTagged(VGI_QUEUE_TAG, c->c);
            c->c = vgiAllocTagged(VGI_QUEUE_TAG, ncoord * 8);
            if (c->c == 0) {
                vgiPathCacheDestroy(c);
                return 0;
            }
        }
        c->unk0c = nseg;
        c->unk14 = ncoord;
    }
    c->src = d;
    return 1;
}
