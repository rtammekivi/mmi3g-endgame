#include "vgi.h"
#include "hg.h"

typedef struct VGIArray {
    int unk00[4];
    unsigned type;
    float scale;
    float bias;
    int unk1c[1];
    void *unk20;
    int unk24[2];
    void *data;
} VGIArray;

extern unsigned hgFloatCleanFinite(unsigned x);

void vgiPathObjectDestroy(VGIArray *a)
{
    if (a->unk20 != 0)
        vgiFreeTagged(VGI_QUEUE_TAG, a->unk20);
    if (a->data != 0)
        vgiFreeTagged(VGI_QUEUE_TAG, a->data);
    vgiFreeTagged(VGI_QUEUE_TAG, a);
}

float vgiArrayGet(VGIArray *a, int i)
{
    void *d = a->data;
    float v;
    HGFloat u;
    switch (a->type) {
    case 0:
        v = ((signed char *)d)[i];
        break;
    case 1:
        v = ((short *)d)[i];
        break;
    case 2:
        v = ((int *)d)[i];
        break;
    default:
        v = ((float *)d)[i];
        break;
    }
    float sc = a->scale;
    float bi = a->bias;

    u.f = sc * v + bi;
    u.i = hgFloatCleanFinite(u.i);
    return u.f;
}

typedef struct VGIPathRef {
    int unk00;
    VGIPath *path;
} VGIPathRef;

typedef struct VGIPathState {
    int unk00[14];
    int unk38;
    int unk3c;
    struct {
        int unk00[3];
        int unk0c;
        int unk10[4];
        int unk20;
        int unk24;
    } s;
} VGIPathState;

VGIPath *vgiPathObject(VGPath path)
{
    return ((VGIPathRef *)path)->path;
}

void vgiPathReset(VGIPathState *p)
{
    p->unk38 = 0;
    p->s.unk0c = 0;
    p->s.unk20 = 0;
    p->s.unk24 = 1;
}
