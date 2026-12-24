typedef union VGIMatrix {
    float m[3][3];
    struct {
        float sx, shx, tx;
        float shy, sy, ty;
        float w0, w1, w2;
    } e;
} VGIMatrix;

static __inline__ float hgMul(float a, float b)
{
    return a * b;
}

static __inline__ float vgiDet2(float a, float d, float b, float c)
{
    float t = b * c;

    return a * d - t;
}

static __inline__ float vgiDot3(float a, float b, float c, float x, float y, float z)
{
    return a * x + b * y + c * z;
}

int vgiMatrixInvert(VGIMatrix *out, const VGIMatrix *m)
{
    VGIMatrix t;
    VGIMatrix *row = out;
    float c0 = vgiDet2(m->m[1][1], m->m[2][2], m->m[2][1], m->m[1][2]);
    float c1 = vgiDet2(m->m[2][0], m->m[1][2], m->m[1][0], m->m[2][2]);
    float c2 = vgiDet2(m->m[1][0], m->m[2][1], m->m[2][0], m->m[1][1]);
    float det = vgiDot3(m->m[0][0], m->m[0][1], m->m[0][2], c0, c1, c2);

    if (det == 0.0f)
        return 0;
    det = 1.0f / det;
    row = &t;
    t.e.sx = m->e.sx;
    row->e.shx = m->e.shx;
    row->e.tx = m->e.tx;
    t.m[1][0] = m->m[1][0];
    t.m[1][1] = m->m[1][1];
    t.m[1][2] = m->m[1][2];
    t.m[2][0] = m->m[2][0];
    t.m[2][1] = m->m[2][1];
    t.m[2][2] = m->m[2][2];
    out->e.sx = hgMul(det, c0);
    out->e.shy = hgMul(det, c1);
    out->e.w0 = hgMul(det, c2);
    out->e.shx = hgMul(det, vgiDet2(t.m[2][1], row->e.tx, row->e.shx, t.m[2][2]));
    out->e.sy = hgMul(det, vgiDet2(t.m[0][0], t.m[2][2], t.m[2][0], row->e.tx));
    out->e.w1 = hgMul(det, vgiDet2(t.m[2][0], row->e.shx, t.m[0][0], t.m[2][1]));
    out->e.tx = hgMul(det, vgiDet2(row->e.shx, t.m[1][2], t.m[1][1], row->e.tx));
    out->e.ty = hgMul(det, vgiDet2(t.m[1][0], row->e.tx, t.m[0][0], t.m[1][2]));
    out->e.w2 = hgMul(det, vgiDet2(t.m[0][0], t.m[1][1], t.m[1][0], row->e.shx));
    return 1;
}
