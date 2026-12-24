typedef struct VGIBox {
    int x0, y0, x1, y1;
} VGIBox;

typedef struct VGIRect {
    int x, y, w, h;
} VGIRect;

typedef struct VGIRaster VGIRaster;

typedef struct VGIPathOwner {
    int unk00[0x103];
    VGIBox clip[32];
} VGIPathOwner;

typedef struct VGIClipJob {
    VGIRaster *raster;
    int serial;
    int unk08[4];
    int clipped;
    int count;
    VGIRect *rects;
} VGIClipJob;

typedef struct VGIClipBounds {
    float x0, y0, x1, y1;
    int serial;
} VGIClipBounds;

extern int hgHeapCellSize(VGIRaster *r);
extern int hgHeapField130(VGIRaster *r);
extern int vgiRasterSetClip(VGIRaster *r, const VGIBox *rects, unsigned n);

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

static __inline__ int vgiAddSat(int a, int b)
{
    int s = a + b;

    return s < a ? 0x7fffffff : s;
}

int vgiClipBounds(VGIPathOwner *o, VGIClipJob *job, VGIClipBounds *out)
{
    int n = 0;
    int x0, y0, x1, y1;
    int i;

    if (job->clipped == 0) {
        x0 = y0 = 0x80000000;
        x1 = y1 = 0x7fffffff;
    } else {
        x0 = y0 = 0x7fffffff;
        x1 = y1 = 0x80000000;
        for (i = 0; i < job->count; i++) {
            const VGIRect *r = &job->rects[i];
            VGIBox *b = &o->clip[n];

            if (r->w > 0 && r->h > 0) {
                b->x0 = r->x;
                b->y0 = r->y;
                b->x1 = vgiAddSat(r->x, r->w);
                b->y1 = vgiAddSat(r->y, r->h);
                x0 = vgiMin(x0, b->x0);
                y0 = vgiMin(y0, b->y0);
                x1 = vgiMax(x1, b->x1);
                y1 = vgiMax(y1, b->y1);
                n++;
            }
        }
    }
    x0 = vgiMax0(x0);
    y0 = vgiMax0(y0);
    x1 = vgiMin(x1, hgHeapCellSize(job->raster));
    y1 = vgiMin(y1, hgHeapField130(job->raster));
    if (x0 >= x1 || y0 >= y1)
        return 0;
    vgiRasterSetClip(job->raster, o->clip, n);
    out->x0 = x0;
    out->y0 = y0;
    out->x1 = x1;
    out->y1 = y1;
    out->serial = job->serial;
    return 1;
}
