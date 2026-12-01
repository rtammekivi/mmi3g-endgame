#ifndef A2DG_H
#define A2DG_H

#include "hg.h"
#include "hgj.h"
#include "vg.h"

extern int hgjArrayLength(HGJArray *a);
extern void *hgjArrayBytes(HGJArray *a, int i, int n);
extern int *hgjArrayInts(HGJArray *a, int i, int n);
extern int *hgjArrayIntsRW2(HGJArray *a, int i, int n);
extern float *hgjArrayFloats(HGJArray *a, int i, int n);
extern float *hgjArrayFloatsRW2(HGJArray *a, int i, int n);
extern void hgjArrayRelease(HGJArray *a);

extern int hgObjectInit(void *obj, int type, int a, void (*destroy)(void *), void *ctx) __asm__("FUN_0001d904");
extern int hgObjectCreate(void *obj, int type, int a, void (*destroy)(void *), void *ctx) __asm__("FUN_0001d970");
extern void hgObjectDone(void *obj) __asm__("FUN_0001d9b8");
extern int hgObjectAbort(void *obj) __asm__("FUN_0001d9c4");

typedef struct A2DGTransform {
    int unk00[3];
    float m[9];
    int identity;
    int dirty;
    int strokeDirty;
    int fillDirty;
} A2DGTransform;

typedef struct A2DGPaint {
    void *ctx;
    int unk04[2];
    int type;
    VGPaint paint;
    A2DGTransform *transform;
} A2DGPaint;

typedef struct A2DGPath {
    void *ctx;
    int unk04[2];
    VGPath path;
} A2DGPath;

#endif
