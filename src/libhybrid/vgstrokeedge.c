typedef struct VGIPair {
    int x, y;
} VGIPair;

typedef struct VGIEdgeSrc {
    int unk00[2];
    int a;
    int b;
    int unk10[4];
    int scale;
    VGIPair v[2];
} VGIEdgeSrc;

typedef struct VGIEdge {
    union {
        int w[8];
        VGIPair pr[4];
    };
} VGIEdge;

extern int vgiFixedBatch(VGIEdge *dst, VGIEdge *src, int n, int bits, int limit);
extern void vgiEdgeFinish(char *c);

void vgiEdgeSet(char *c, VGIPair p, int unused, VGIPair s)
{
    VGIEdge *e = (VGIEdge *)(c + 300);
    VGIEdgeSrc *src = (VGIEdgeSrc *)(c + 444);

    if (src->scale > 0) {
        int n;
        e->pr[0] = src->v[0];
        e->pr[1] = src->v[1];
        e->pr[2] = s;
        e->pr[3] = p;
        n = vgiFixedBatch(e, e, 4, 29, 256);
        *(int *)(c + 332) = src->a + n;
        *(int *)(c + 336) = src->b + n;
        e->w[2] = (e->w[2] >> 14) * src->scale + e->w[0];
        e->w[3] = (e->w[3] >> 14) * src->scale + e->w[1];
        e->w[4] = e->w[6] - (e->w[4] >> 14) * src->scale;
        e->w[5] = e->w[7] - (e->w[5] >> 14) * src->scale;
        vgiEdgeFinish(c);
    }
}

typedef struct VGIStrokeOut {
    int unk00[13];
    VGIPair origin;
} VGIStrokeOut;

typedef struct VGIStrokeIn {
    int unk00[9];
    VGIPair p[3];
} VGIStrokeIn;

extern void vgiStrokeFlush(char *c, int n) __asm__("FUN_0003a090");
extern void vgiCubicWalk(char *c, VGIPair o, int depth, VGIPair a, VGIPair b, VGIPair d) __asm__("FUN_0003bf88");

static __inline__ VGIPair vgiPairSub(VGIPair a, VGIPair b)
{
    VGIPair r;

    r.x = a.x - b.x;
    r.y = a.y - b.y;
    return r;
}

void vgiEdgeFinish(char *c)
{
    VGIStrokeOut *out;
    VGIStrokeIn *in;
    VGIPair o, a, b, d;

    vgiStrokeFlush(c, 4);
    out = (VGIStrokeOut *)(c + 380);
    in = (VGIStrokeIn *)(c + 316);
    o = in->p[0];
    out->origin = o;
    a = vgiPairSub(in->p[1], o);
    b = vgiPairSub(in->p[2], o);
    d = vgiPairSub(*(VGIPair *)(c + 376), o);
    vgiCubicWalk(c, o, 8, a, b, d);
}
