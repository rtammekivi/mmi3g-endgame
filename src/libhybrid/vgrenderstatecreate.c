#include <string.h>

#define VGI_QUEUE_TAG 0xdefa110cu

typedef struct VGIStrokeKey {
    int unk00;
    int kind;
    float *matrix;
    int unk0c[4];
    int *dashes;
    int dashCount;
    int unk24[2];
} VGIStrokeKey;

typedef struct VGIClipKey {
    int w[5];
} VGIClipKey;

typedef struct VGIRenderState {
    int refs;
    VGIStrokeKey key;
    VGIClipKey clip;
    void *chain;
    int size;
    float matrix[9];
    int dashes[1];
} VGIRenderState;

typedef struct VGIPathData {
    void *list;
    void *buf;
    void *array;
    char rows[4][0x100];
    char wide[0x200];
    int block[8];
} VGIPathData;

extern void *vgiAllocTagged(unsigned tag, int size) __asm__("FUN_00024d8c");
extern void vgiFreeTagged(unsigned tag, void *p) __asm__("FUN_00024db8");
extern void *vgiPathStroke(void *buf, void *list, VGIStrokeKey *key, VGIClipKey *clip, int *block) __asm__("FUN_00039790");
extern int vgiChainSize(void *chain);

VGIRenderState *vgiRenderStateCreate(VGIPathData *d, const VGIStrokeKey *key, const VGIClipKey *clip)
{
    int n = key->kind == 2 ? 0 : key->dashCount;
    int size = n * 4 + 112;
    VGIRenderState *s = vgiAllocTagged(VGI_QUEUE_TAG, size);
    float *m;
    int *dashes;
    float *from;

    if (s == 0)
        return 0;
    m = s->matrix;
    dashes = s->dashes;
    s->key = *key;
    s->clip = *clip;
    from = key->matrix;
    s->matrix[0] = from[0];
    s->matrix[1] = from[1];
    s->matrix[2] = from[2];
    s->matrix[3] = from[3];
    s->matrix[4] = from[4];
    s->matrix[5] = from[5];
    s->matrix[6] = from[6];
    s->matrix[7] = from[7];
    s->matrix[8] = from[8];
    s->key.matrix = m;
    if (n != 0) {
        memcpy(dashes, key->dashes, n * 4);
        s->key.dashes = dashes;
    }
    s->chain = vgiPathStroke(d->buf, d->list, &s->key, &s->clip, d->block);
    if (s->chain == 0) {
        vgiFreeTagged(VGI_QUEUE_TAG, s);
        return 0;
    }
    s->size = size + vgiChainSize(s->chain);
    s->refs = 1;
    return s;
}
