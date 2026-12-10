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

extern int vgiFixedBatch(VGIEdge *dst, VGIEdge *src, int n, int bits, int limit) __asm__("FUN_0002e898");
extern void vgiEdgeFinish(void *c) __asm__("FUN_0003bed4");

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
