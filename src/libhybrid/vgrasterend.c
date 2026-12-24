typedef struct VGIEdge {
    int x;
    int slope;
    unsigned span;
    int next;
} VGIEdge;

typedef struct VGIBox {
    int x0, y0, x1, y1;
} VGIBox;

typedef struct VGIRasterJob {
    void *user;
    void *callback;
    unsigned alpha;
    int mode;
    int unk10;
    int cellCount;
    int winding;
    void *paint;
    VGIBox box;
    VGIBox clip;
    char pad40[96 - 64];
    int rows[1];
} VGIRasterJob;

typedef struct VGIRaster {
    VGIEdge *pool;
    void *(*realloc)(void *, unsigned);
    VGIEdge **cells;
    VGIEdge *edges;
    VGIRasterJob *jobs[64];
    char pad110[0x124 - 0x110];
    int maxEdges;
    int numEdges;
    int width;
    int height;
    int count;
    int clipCount;
    int busy;
    char pad140[0x150 - 0x140];
    VGIBox clips[1];
} VGIRaster;

extern void vgiWordFill(int *p, int v, unsigned n);
extern int vgiRasterFlush(VGIRaster *r);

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

static __inline__ int vgiRasterGrow(VGIRaster *r)
{
    int n = vgiMax(r->maxEdges * 9 >> 3, 32);
    VGIEdge *p = r->realloc(r->pool, n * 20);

    if (p == 0)
        return 1;
    r->pool = p;
    r->edges = p;
    r->cells = (VGIEdge **)(p + n);
    r->maxEdges = n;
    return 0;
}

static __inline__ VGIEdge *vgiRasterNode(VGIRaster *r, VGIRasterJob *j)
{
    VGIEdge *e;

    if (r->numEdges >= r->maxEdges) {
        if (vgiRasterGrow(r))
            return 0;
    }
    e = &r->edges[r->numEdges++];
    j->cellCount++;
    return e;
}

static __inline__ int vgiJobVisible(const VGIRasterJob *j)
{
    return j->box.y0 < j->clip.y1 && j->box.y1 > j->clip.y0 && j->box.x0 < j->clip.x1 && j->box.x1 > j->clip.x0 && j->box.y0 < j->box.y1 && j->box.x0 < j->box.x1;
}

static __inline__ void vgiWallSet(VGIEdge *e, int x, int slope, int y0, int y1, int flip)
{
    unsigned s;

    e->x = x << 15;
    e->slope = slope;
    s = y0 | (y1 - 1) << 15;
    s |= 0x40000000;
    s |= flip << 31;
    e->span = s;
}

static __inline__ __attribute__((always_inline)) int vgiRasterWall(VGIRaster *r, VGIRasterJob *j, int x, int y0, int y1)
{
    VGIEdge *e;
    int flip = 0;
    int zero = 0;

    if (x >= j->box.x1)
        return 0;
    if (y0 > y1) {
        int t = y0;

        y0 = y1;
        y1 = t;
        flip = 1;
    }
    if (y0 >= j->box.y1)
        return 0;
    if (y1 <= j->box.y0)
        return 0;
    y0 = vgiMax(y0, j->box.y0);
    y1 = vgiMin(y1, j->box.y1);
    if (y0 >= y1)
        return 0;
    e = vgiRasterNode(r, j);
    if (e == 0) {
        vgiWordFill(j->rows, -1, r->height);
        r->count--;
        vgiRasterFlush(r);
        r->busy = 0;
        return 1;
    }
    vgiWallSet(e, x, zero, y0 << 4, y1 << 4, flip);
    e->next = j->rows[y0];
    j->rows[y0] = e - r->edges;
    return zero;
}

int vgiRasterEnd(VGIRaster *r, int discard)
{
    VGIRasterJob *j;
    int i;

    if (r == 0 || r->busy != 1)
        return 3;
    r->busy = 0;
    j = r->jobs[r->count - 1];
    if (j->cellCount == 0 && j->winding == 0) {
        r->count--;
        return 0;
    }
    if (discard || !vgiJobVisible(j)) {
        if (j->box.y0 < j->box.y1)
            vgiWordFill(&j->rows[j->box.y0], -1, j->box.y1 - j->box.y0);
        r->count--;
        return 0;
    }
    if (r->height > 0) {
        for (i = r->clipCount - 1; i >= 0; i--) {
            VGIBox *c = &r->clips[i];

            if (vgiRasterWall(r, j, c->x0, c->y1, c->y0) || vgiRasterWall(r, j, c->x1, c->y0, c->y1))
                return 1;
        }
    }
    return 0;
}
