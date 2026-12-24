typedef struct VGIBox {
    int x0, y0, x1, y1;
} VGIBox;

typedef struct VGIRaster {
    char pad000[0x12c];
    int width;
    int height;
    int count;
    int clipCount;
    int busy;
    VGIBox bounds;
    VGIBox clip[32];
} VGIRaster;

static __inline__ int vgiMin(int a, int b)
{
    if (b < a)
        a = b;
    return a;
}

static __inline__ int vgiMax(int a, int b)
{
    if (b > a)
        a = b;
    return a;
}

static __inline__ int vgiMax0(int v)
{
    return v & ~(v >> 31);
}

static __inline__ void vgiBoxSet(VGIBox *b, int x0, int y0, int x1, int y1)
{
    b->x0 = x0;
    b->y0 = y0;
    b->x1 = x1;
    b->y1 = y1;
}

static __inline__ int vgiAtMost(unsigned a, unsigned b)
{
    return a <= b;
}

static __inline__ int vgiBoxEmpty(int x0, int y0, int x1, int y1)
{
    return x0 >= x1 || y0 >= y1;
}

typedef struct VGIRasterState {
    int unk00[12];
    int width;
    int height;
    int count;
    int clipCount;
} VGIRasterState;

int vgiRasterSetClip(VGIRaster *r, const VGIBox *rects, unsigned n)
{
    int w, h;
    register VGIRasterState *s __asm__("r3");
    int i;
    VGIBox *out;

    if (r == 0 || r->busy != 0)
        return 3;
    if (!vgiAtMost(n, 32))
        return 2;
    s = (VGIRasterState *)((char *)r + 0xfc);
    w = s->width;
    h = s->height;
    if (n == 0) {
        vgiBoxSet(&r->clip[0], 0, 0, w, h);
        s->clipCount = 1;
    } else {
        out = r->clip;
        for (i = n - 1; i >= 0; i--, rects++) {
            int x0 = vgiMax0(rects->x0);
            int y0 = vgiMax0(rects->y0);
            int x1 = vgiMin(rects->x1, w);
            int y1 = vgiMin(rects->y1, h);

            if (!vgiBoxEmpty(x0, y0, x1, y1)) {
                vgiBoxSet(out, x0, y0, x1, y1);
                out++;
            }
        }
        r->clipCount = out - r->clip;
        if (r->clipCount == 0) {
            vgiBoxSet(&r->bounds, 0, 0, 0, 0);
            return 0;
        }
    }
    {
        int x0 = w;
        int y0 = h;
        int x1 = 0;
        int y1 = 0;
        const VGIBox *p = r->clip;
        int k;

        for (k = r->clipCount - 1; k >= 0; k--, p++) {
            x0 = vgiMin(x0, p->x0);
            y0 = vgiMin(y0, p->y0);
            x1 = vgiMax(x1, p->x1);
            y1 = vgiMax(y1, p->y1);
        }
        vgiBoxSet(&r->bounds, x0, y0, x1, y1);
    }
    return 0;
}
