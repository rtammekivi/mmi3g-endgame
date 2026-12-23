#include "vgi.h"

typedef struct VGIStatePaint {
    int unk00[13];
    int type;
    int unk38[11];
    int tiling;
    void *image;
} VGIStatePaint;

typedef struct VGIStateImage {
    int unk00[3];
    VGIFormat format;
} VGIStateImage;

typedef struct VGIStateTest {
    int unk000[4];
    int masked;
    int unk014[3];
    int imageMode;
    int unk024[2];
    int blendMode;
    int unk030[4];
    struct {
        int unk00[8];
        int scissor;
    } s;
    int unk064[146];
    unsigned short tileFill[4];
    int unk2b4[2];
    struct {
        int unk00[3];
        VGIStateImage *target;
        VGIStateImage *image;
        VGIStatePaint *paint;
    } t;
} VGIStateTest;

extern int vgiPaintIsOpaque(VGIStatePaint *p);

static __inline__ int vgiIsFull(unsigned short a)
{
    return a == 0x4000;
}

int vgiStateIsOpaque(VGIStateTest *st)
{
    int opaque;
    int open;

    if (st->masked != 0 || st->blendMode == 0x2000
        || (st->blendMode == 0x2003 && st->t.target->format.aBits == 0))
        return 1;
    if (st->blendMode != 0x2001)
        return 0;
    opaque = 0;
    if (st->t.paint != 0) {
        opaque = vgiPaintIsOpaque(st->t.paint);
        if (st->t.paint->type == 0x1b03 && st->t.paint->image != 0 && st->t.paint->tiling == 0x1d00) {
            if (vgiIsFull(st->tileFill[3]))
                opaque = 0;
        }
    }
    open = st->s.scissor == 0;
    if (st->t.image != 0) {
        int r;

        switch (st->imageMode) {
        case 0x1f00:
            r = 0;
            if (st->t.image->format.aBits == 0) {
                if (open)
                    r = 1;
            }
            return r;
        case 0x1f01:
            r = 0;
            if (opaque && st->t.image->format.aBits == 0) {
                if (open)
                    r = 1;
            }
            return r;
        default:
            return 0;
        }
    }
    if (opaque && open)
        open = 1;
    else
        open = 0;
    return open;
}
