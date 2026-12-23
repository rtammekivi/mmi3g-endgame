typedef struct VGIVec3 {
    float x, y, z;
} VGIVec3;

typedef struct VGIMatrix {
    float m[3][3];
} VGIMatrix;

static __inline__ float hgAdd(float a, float b)
{
    return a + b;
}

static __inline__ float hgMul(float a, float b)
{
    return a * b;
}

static __inline__ float vgiDot3(float a, float b, float c, float x, float y, float z)
{
    return hgAdd(hgAdd(hgMul(x, a), hgMul(y, b)), hgMul(z, c));
}

void vgiMatrixApply(VGIVec3 *out, const VGIMatrix *m, const VGIVec3 *v)
{
    VGIVec3 t;

    t.x = v->x;
    t.y = v->y;
    t.z = v->z;
    out->x = vgiDot3(m->m[0][0], m->m[0][1], m->m[0][2], t.x, t.y, t.z);
    out->y = vgiDot3(m->m[1][0], m->m[1][1], m->m[1][2], t.x, t.y, t.z);
    out->z = vgiDot3(m->m[2][0], m->m[2][1], m->m[2][2], t.x, t.y, t.z);
}
