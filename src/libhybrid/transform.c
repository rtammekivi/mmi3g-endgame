#include "a2dg.h"

typedef struct A2DGMatrix {
    float v[9];
} A2DGMatrix;

void A2DGTransform_destroy(A2DGTransform *t);
void A2DGTransform_setIdentity(A2DGTransform *t);
void A2DGTransform_update(A2DGTransform *t);
void A2DGTransform_changed(A2DGTransform *t);

void A2DGTransform_copy(A2DGTransform *dst, A2DGTransform *src)
{
    dst->identity = src->identity;
    *(A2DGMatrix *)dst->m = *(A2DGMatrix *)src->m;
    A2DGTransform_changed(dst);
}

void A2DGTransform_mul(A2DGTransform *dst, A2DGTransform *a, A2DGTransform *b)
{
    float *d, *x, *y;
    float a0, a1, a3, a4, b0, b1, b3, b4, b6, b7;
    float m0, m1, m3, m4, m6, m7;

    if (a->identity && b->identity) {
        A2DGTransform_setIdentity(dst);
        return;
    }
    if (a->identity) {
        A2DGTransform_copy(dst, b);
        return;
    }
    if (b->identity) {
        A2DGTransform_copy(dst, a);
        return;
    }
    d = dst->m;
    x = a->m;
    y = b->m;
    a0 = x[0];
    b0 = y[0];
    a3 = x[3];
    b1 = y[1];
    m0 = a0 * b0 + a3 * b1;
    b3 = y[3];
    b4 = y[4];
    m3 = a0 * b3 + a3 * b4;
    b6 = y[6];
    b7 = y[7];
    m6 = a0 * b6 + a3 * b7 + x[6];
    a1 = x[1];
    a4 = x[4];
    m1 = a1 * b0 + a4 * b1;
    m4 = a1 * b3 + a4 * b4;
    m7 = a1 * b6 + a4 * b7 + x[7];
    d[0] = m0;
    d[3] = m3;
    d[6] = m6;
    d[1] = m1;
    d[4] = m4;
    d[7] = m7;
    A2DGTransform_update(dst);
    A2DGTransform_changed(dst);
}

void A2DGTransform_update(A2DGTransform *t)
{
    float *m = t->m;

    t->identity = m[0] == 1.0f && m[3] == 0.0f && m[6] == 0.0f && m[1] == 0.0f && m[4] == 1.0f && m[7] == 0.0f;
}

void A2DGTransform_changed(A2DGTransform *t)
{
    t->fillDirty = 1;
    t->strokeDirty = 1;
    t->dirty = 1;
}

A2DGTransform *A2DGTransform_create(void *ctx)
{
    A2DGTransform *t = hgAllocChecked(ctx, 64, 0, 0, 0);

    if (t == 0)
        return 0;
    if (!hgObjectCreate(t, 4, 3, (void (*)(void *))A2DGTransform_destroy, ctx)) {
        hgFree(ctx, t);
        return 0;
    }
    t->unk00[2] = 0;
    t->identity = 0;
    A2DGTransform_setIdentity(t);
    A2DGTransform_changed(t);
    return t;
}

void A2DGTransform_destroy(A2DGTransform *t)
{
    hgObjectDone(t);
    hgFree(*(void **)t, t);
}

void A2DGTransform_setIdentity(A2DGTransform *t)
{
    if (t->identity == 1)
        return;
    t->m[0] = 1.0f;
    t->m[1] = 0.0f;
    t->m[2] = 0.0f;
    t->m[3] = 0.0f;
    t->m[4] = 1.0f;
    t->m[5] = 0.0f;
    t->m[6] = 0.0f;
    t->m[7] = 0.0f;
    t->m[8] = 1.0f;
    t->identity = 1;
    A2DGTransform_changed(t);
}

int A2DGTransform_isIdentity(A2DGTransform *t)
{
    return t->identity;
}

void A2DGTransform_set(A2DGTransform *t, HGJArray *a)
{
    void *ctx = *(void **)t;
    float *v;

    if (a == 0) {
        hgError(ctx, 1, "Null array");
        return;
    }
    if (hgjArrayLength(a) <= 5) {
        hgError(ctx, 5, "Invalid matrix array");
        return;
    }
    v = hgjArrayFloats(a, 0, 6);
    if (v == 0) {
        hgError(ctx, 3, 0);
        return;
    }
    t->m[0] = v[0];
    t->m[3] = v[1];
    t->m[6] = v[2];
    t->m[1] = v[3];
    t->m[4] = v[4];
    t->m[7] = v[5];
    hgjArrayRelease(a);
    A2DGTransform_update(t);
    A2DGTransform_changed(t);
}

void A2DGTransform_getMatrix(A2DGTransform *t, HGJArray *a)
{
    void *ctx = *(void **)t;
    float *v;

    if (a == 0) {
        hgError(ctx, 1, "Null array");
        return;
    }
    if (hgjArrayLength(a) <= 5) {
        hgError(ctx, 5, "Invalid matrix array");
        return;
    }
    v = hgjArrayFloatsRW2(a, 0, 6);
    if (v == 0) {
        hgError(ctx, 3, 0);
        return;
    }
    v[0] = t->m[0];
    v[1] = t->m[3];
    v[2] = t->m[6];
    v[3] = t->m[1];
    v[4] = t->m[4];
    v[5] = t->m[7];
    hgjArrayRelease(a);
}

void A2DGTransform_preMultiply(A2DGTransform *t, A2DGTransform *o)
{
    A2DGTransform_mul(t, o, t);
}

void A2DGTransform_postMultiply(A2DGTransform *t, A2DGTransform *o)
{
    A2DGTransform_mul(t, t, o);
}

A2DGTransform *A2DGTransform_multiply(A2DGTransform *t, A2DGTransform *o)
{
    A2DGTransform *r = A2DGTransform_create(*(void **)t);

    if (r == 0)
        return 0;
    A2DGTransform_mul(r, t, o);
    return r;
}

static __inline__ int A2DGFloatDiffers(float a, float b)
{
    return a != b;
}

static __inline__ float A2DGSin(float x)
{
    HGFloat u;
    float f;

    u.f = x;
    u.i = hgSin(u.i);
    f = u.f;
    return f;
}

static __inline__ float A2DGCos(float x)
{
    HGFloat u;
    float f;

    u.f = x;
    u.i = hgCos(u.i);
    f = u.f;
    return f;
}

void A2DGTransform_postTranslate(A2DGTransform *t, float tx, float ty)
{
    float *m;

    if (tx == 0.0f && ty == 0.0f)
        return;
    m = t->m;
    if (t->identity) {
        t->m[6] = tx;
        t->m[7] = ty;
        t->identity = !A2DGFloatDiffers(tx, 0.0f) && !A2DGFloatDiffers(ty, 0.0f);
    } else {
        float m6 = m[6];
        float m0 = m[0];
        float m3 = m[3];
        float m7;
        float m1;
        float m4;

        m[6] = m6 + (m0 * tx + m3 * ty);
        m7 = m[7];
        m1 = m[1];
        m4 = m[4];
        m[7] = m7 + (m1 * tx + m4 * ty);
        A2DGTransform_update(t);
    }
    A2DGTransform_changed(t);
}

void A2DGTransform_postRotate(A2DGTransform *t, float degrees)
{
    float r = degrees * 0.017453292f;
    float s;
    float c;
    float ns;
    float *m;

    s = A2DGSin(r);
    c = A2DGCos(r);
    ns = -s;
    m = t->m;
    if (t->identity) {
        t->m[4] = c;
        m[0] = c;
        t->m[3] = ns;
        t->m[1] = s;
        if (A2DGFloatDiffers(degrees, 0.0f))
            t->identity = 0;
        else
            A2DGTransform_update(t);
    } else {
        float m0 = m[0];
        float m3 = m[3];
        float m1 = m[1];
        float m4 = m[4];

        m[0] = m0 * c + m3 * s;
        m[3] = m0 * ns + m3 * c;
        m[1] = m1 * c + m4 * s;
        m[4] = m1 * ns + m4 * c;
        A2DGTransform_update(t);
    }
    A2DGTransform_changed(t);
}

void A2DGTransform_postScale(A2DGTransform *t, float sx, float sy)
{
    float *m = t->m;

    if (t->identity) {
        m[0] = sx;
        t->m[4] = sy;
        t->identity = !A2DGFloatDiffers(sx, 1.0f) && !A2DGFloatDiffers(sy, 1.0f);
    } else {
        m[0] *= sx;
        m[3] *= sy;
        m[1] *= sx;
        m[4] *= sy;
    }
    A2DGTransform_changed(t);
}
