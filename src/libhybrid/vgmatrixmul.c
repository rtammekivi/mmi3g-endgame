typedef struct VGIMatrix {
    float m00, m01, m02;
    float m10, m11, m12;
    float m20, m21, m22;
} VGIMatrix;

static __inline__ float hgAdd(float a, float b)
{
    return a + b;
}

static __inline__ float hgMul(float a, float b)
{
    return a * b;
}

static __inline__ void vgiMatrixCopy(VGIMatrix *d, const VGIMatrix *s)
{
    d->m00 = s->m00;
    d->m01 = s->m01;
    d->m02 = s->m02;
    d->m10 = s->m10;
    d->m11 = s->m11;
    d->m12 = s->m12;
    d->m20 = s->m20;
    d->m21 = s->m21;
    d->m22 = s->m22;
}

#define VGI_DOT3(dst, a0, b0, a1, b1, a2, b2) \
    do { \
        float p0 = (a0), q0 = (b0), p1 = (a1), q1 = (b1), p2 = (a2), q2 = (b2); \
        (dst) = hgAdd(hgMul(p0, q0), hgMul(p1, q1)) + hgMul(p2, q2); \
    } while (0)

void vgiMatrixMul(VGIMatrix *out, const VGIMatrix *a, const VGIMatrix *b)
{
    VGIMatrix t;
    float c00, c01, c02, c10, c11, c12, c20, c21, c22;

    VGI_DOT3(c00, a->m00, b->m00, a->m01, b->m10, a->m02, b->m20);
    VGI_DOT3(c01, a->m00, b->m01, a->m01, b->m11, a->m02, b->m21);
    VGI_DOT3(c02, a->m00, b->m02, a->m01, b->m12, a->m02, b->m22);
    VGI_DOT3(c10, a->m10, b->m00, a->m11, b->m10, a->m12, b->m20);
    VGI_DOT3(c11, a->m10, b->m01, a->m11, b->m11, a->m12, b->m21);
    VGI_DOT3(c12, a->m10, b->m02, a->m11, b->m12, a->m12, b->m22);
    VGI_DOT3(c20, a->m20, b->m00, a->m21, b->m10, a->m22, b->m20);
    VGI_DOT3(c21, a->m20, b->m01, a->m21, b->m11, a->m22, b->m21);
    VGI_DOT3(c22, a->m20, b->m02, a->m21, b->m12, a->m22, b->m22);
    t.m00 = c00;
    t.m01 = c01;
    c01 = 0.0f;
    t.m02 = c02;
    c02 = 0.0f;
    t.m10 = c10;
    t.m11 = c11;
    t.m12 = c12;
    t.m20 = c20;
    t.m21 = c21;
    t.m22 = c22;
    vgiMatrixCopy(out, &t);
}
