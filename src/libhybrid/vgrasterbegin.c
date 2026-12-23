#include <string.h>

typedef struct VGIRect {
    int x, y, w, h;
} VGIRect;

typedef struct VGIBox {
    int minX, minY, maxX, maxY;
} VGIBox;

typedef struct VGIRasterJob {
    void *user;
    void *callback;
    unsigned alpha;
    unsigned mode;
    int unk10;
    int unk14;
    int unk18;
    void *paint;
    VGIBox box;
    VGIRect clip;
    char pad40[96 - 64];
    int rows[1];
} VGIRasterJob;

typedef struct VGIRaster {
    int unk00;
    void *(*realloc)(void *, unsigned);
    int unk08;
    int unk0c;
    VGIRasterJob *slots[64];
    char pad110[0x128 - 0x110];
    int unk128;
    int width;
    int height;
    int count;
    int unk138;
    int busy;
    VGIRect clip;
} VGIRaster;

extern int vgiFenceWait(VGIRaster *r);
extern void vgiWordFill(int *p, int v, unsigned n);

static __inline__ void vgiBoxSet(VGIBox *b, int lo, int hi)
{
    b->minX = lo;
    b->minY = lo;
    b->maxX = hi;
    b->maxY = hi;
}

int vgiRasterBegin(VGIRaster *r, unsigned mode, unsigned alpha, void *callback, void *user, void *paint)
{
    VGIRasterJob *j;

    if (r == 0 || alpha > 0xff || mode > 2 || callback == 0)
        return 2;
    if (r->busy != 0)
        return 3;
    if (r->count == 64)
        vgiFenceWait(r);
    j = r->slots[r->count];
    if (j == 0) {
        j = r->realloc(0, r->height * 4 + 100);
        if (j == 0) {
            vgiFenceWait(r);
            j = r->slots[0];
            if (j == 0)
                return 1;
        } else {
            memset(j, 0, 100);
            vgiWordFill(j->rows, -1, r->height);
            r->slots[r->count] = j;
        }
    }
    r->busy = 1;
    r->count++;
    j->mode = mode;
    j->alpha = alpha;
    j->callback = callback;
    j->user = user;
    j->unk10 = r->unk128;
    j->clip = r->clip;
    j->paint = paint;
    j->unk14 = 0;
    j->unk18 = 0;
    vgiBoxSet(&j->box, 0x3fffffff, -0x3fffffff);
    return 0;
}
