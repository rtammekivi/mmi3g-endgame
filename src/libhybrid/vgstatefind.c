#include <string.h>

typedef struct VGISource {
    int unk00[9];
    int numSegments;
    int unk28[15];
    int dirty;
} VGISource;

typedef struct VGIRenderState {
    int refs;
    int key[11];
    int clip[5];
    void *chain;
    int size;
} VGIRenderState;

typedef struct VGIPathData {
    void *list;
    void *buf;
    void *array;
    VGIRenderState *states[64];
    VGIRenderState *spare[64];
    VGISource *sources[64];
    VGISource *spareSources[64];
} VGIPathData;

typedef struct VGIStrokeKey {
    VGISource *source;
} VGIStrokeKey;

extern VGIRenderState *vgiRenderStateCreate(VGIPathData *d, VGIStrokeKey *key, void *clip);
extern void vgiRefRelease(VGIRenderState *s);
extern int vgiStateEqual(VGIRenderState *s, VGIStrokeKey *key, void *clip);

VGIRenderState *vgiRenderStateFind(VGIPathData *d, VGIStrokeKey *key, void *clip)
{
    VGISource *source = key->source;
    VGIRenderState *s = 0;
    int i, j, n, total;

    if (source->numSegments <= 7)
        return vgiRenderStateCreate(d, key, clip);
    if (source->dirty) {
        source->dirty = 0;
        for (i = 0; i < 64; i++) {
            if (d->sources[i] == source) {
                vgiRefRelease(d->states[i]);
                d->states[i] = 0;
                d->sources[i] = 0;
            }
            if (d->spareSources[i] == source) {
                vgiRefRelease(d->spare[i]);
                d->spare[i] = 0;
                d->spareSources[i] = 0;
            }
        }
    } else {
        for (i = 0; i < 64; i++) {
            if (d->sources[i] == source && vgiStateEqual(d->states[i], key, clip)) {
                d->states[i]->refs++;
                return d->states[i];
            }
        }
        for (i = 0; i < 64; i++) {
            if (d->spareSources[i] == source && vgiStateEqual(d->spare[i], key, clip)) {
                s = d->spare[i];
                d->spare[i] = 0;
                d->spareSources[i] = 0;
                break;
            }
        }
    }
    if (s == 0) {
        s = vgiRenderStateCreate(d, key, clip);
        if (s == 0)
            return 0;
    }
    n = 0;
    total = s->size;
    for (i = 0; i < 64; i++) {
        if (d->sources[i] != 0) {
            total += d->states[i]->size;
            d->states[n] = d->states[i];
            d->sources[n] = d->sources[i];
            n++;
        }
    }
    i = 64 - n;
    if (i > 0) {
        memset(&d->states[n], 0, i * 4);
        memset(&d->sources[n], 0, i * 4);
    }
    for (j = 0; j < n; j++)
        if (s->size >= d->states[j]->size)
            break;
    while (n == 64 || total > 0x20000) {
        if (j == n)
            return s;
        n--;
        total -= d->states[n]->size;
        vgiRefRelease(d->states[n]);
        d->states[n] = 0;
        d->sources[n] = 0;
    }
    for (i = n; i > j; i--) {
        d->states[i] = d->states[i - 1];
        d->sources[i] = d->sources[i - 1];
    }
    d->states[j] = s;
    d->sources[j] = source;
    s->refs++;
    return s;
}
