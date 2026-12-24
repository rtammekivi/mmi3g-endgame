typedef struct VGIVec {
    float x, y;
} VGIVec;

typedef struct VGIMatrix9 {
    float m[9];
} VGIMatrix9;

typedef struct VGIPathBox VGIPathBox;

extern int vgiArcSetup(float rx, float ry, float angle, const VGIVec *p0, const VGIVec *args, VGIVec *from, VGIVec *to, VGIMatrix9 *m, int op) __asm__("FUN_0002d9f4");
extern int vgiArcToCubics(VGIVec *out, const VGIVec *p0, const VGIVec *args, const VGIVec *from, const VGIVec *to,
    const VGIMatrix9 *m, int flip) __asm__("FUN_0002e01c");
extern void vgiBoundsCubic(VGIPathBox *b, int tight, const VGIVec *p0, const VGIVec *p1, const VGIVec *p2, const VGIVec *p3);
extern void vgiBoundsExtend(VGIPathBox *b, int tight, const VGIVec *p);

static __inline__ void vgiVecAdd(VGIVec *r, const VGIVec *a, const VGIVec *b)
{
    r->x = a->x + b->x;
    r->y = a->y + b->y;
}

static __inline__ void vgiMatrixIdentity(VGIMatrix9 *m)
{
    float one = 1.0f;
    float zero = 0.0f;

    m->m[0] = one;
    m->m[1] = zero;
    m->m[2] = zero;
    m->m[3] = zero;
    m->m[4] = one;
    m->m[5] = zero;
    m->m[6] = zero;
    m->m[7] = zero;
    m->m[8] = one;
}

void vgiBoundsArc(VGIPathBox *b, int tight, const VGIVec *p0, const VGIVec *args, float rx, float ry, float angle, int op)
{
    VGIMatrix9 m;
    VGIVec pts[16];
    VGIVec from;
    VGIVec to;

    vgiMatrixIdentity(&m);
    if (vgiArcSetup(rx, ry, angle, p0, args, &from, &to, &m, op)) {
        int flip = 0;
        int n, i;

        if (op == 20 | op == 24)
            flip = 1;
        n = vgiArcToCubics(pts, p0, args, &from, &to, &m, flip);
        for (i = 0; i < n; i++) {
            vgiBoundsCubic(b, tight, &pts[i * 3], &pts[i * 3 + 1], &pts[i * 3 + 2], &pts[i * 3 + 3]);
        }
    } else {
        VGIVec end;

        vgiVecAdd(&end, p0, args);
        vgiBoundsExtend(b, tight, p0);
        vgiBoundsExtend(b, tight, &end);
    }
}
