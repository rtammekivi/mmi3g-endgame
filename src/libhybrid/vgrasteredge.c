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
    char pad010[0x124 - 0x10];
    int maxEdges;
    int numEdges;
    int width;
    int height;
    int count;
    int clipCount;
    int busy;
} VGIRaster;

extern int vgiEdgeCut(int y0, int x0, int y1, int x1, int x) __asm__("FUN_0003fb74");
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

static __inline__ int vgiAbs(int x)
{
    int s = x >> 31;

    return (s ^ x) - s;
}

static __inline__ int vgiJobShift(VGIRasterJob *j)
{
    return j->mode == 0 ? 4 : 0;
}

static __inline__ int vgiEdgeSlope(int x0, int y0, int x1, int y1)
{
    int d = x1 - x0;
    unsigned n;

    if (d == 0 || y0 == y1)
        return 0;
    d = vgiAbs(d);
    n = d;
    n <<= 6;
    d = n / (unsigned)(y1 - y0);
    if (x1 < x0)
        d = -d;
    return d;
}

static __inline__ int vgiEdgeStart(int x0, int y0, int slope)
{
    return (x0 << 6) - (y0 & 15) * slope;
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

static __inline__ void vgiEdgeSet(VGIEdge *e, int x, int slope, int y0, int y1, int flip, int start, int end)
{
    e->x = x * 2 | end;
    e->slope = slope * 2 | start;
    e->span = (y1 - 1) << 15 | y0 | flip << 31;
}

#define VGI_SWAP(a, b) { int t = a; a = b; b = t; }

int vgiRasterEdge(VGIRaster *r, VGIRasterJob *j, int x0, int y0, int x1, int y1)
{
    int winding = 0;
    int flip = 0;
    int shift = vgiJobShift(j);
    int right;
    int bottom;
    int top;
    int left;
    int slope;
    int x;
    int minX, minY, maxX, maxY;
    VGIEdge *e;
    int *row;

    y0 >>= 4;
    y1 >>= 4;
    if (y0 >= y1 && (y0 > y1 || x0 > x1)) {
        VGI_SWAP(x0, x1);
        VGI_SWAP(y0, y1);
        flip = 1;
    }
    minX = j->clip.x0;
    minY = j->clip.y0;
    maxX = j->clip.x1;
    maxY = j->clip.y1;
    if (minY == maxY || minX == maxX)
        return 0;
    bottom = maxY << 4;
    if (y0 >= bottom) {
        j->box.y1 = maxY;
        return 0;
    }
    left = minX << 8;
    top = minY << 4;
    if (y1 <= top) {
        if (x0 > x1) {
            VGI_SWAP(x0, x1);
            flip ^= 1;
        }
        if (left >= x0 && x1 > left) {
            j->winding += 1 - flip * 2;
            j->box.x0 = minX;
        }
        j->box.y0 = minY;
        return 0;
    }
    if (x1 < x0) {
        VGI_SWAP(x0, x1);
        VGI_SWAP(y0, y1);
        flip ^= 1;
    }
    if (x1 <= left) {
        j->box.x0 = minX;
        return 0;
    }
    right = maxX << 8;
    if (x0 >= right) {
        j->box.x1 = maxX;
        return 0;
    }
    if (x0 <= left) {
        y0 = vgiEdgeCut(y0, x0, y1, x1, left);
        x0 = left;
        j->box.x0 = minX;
    }
    if (x1 > right) {
        y1 = vgiEdgeCut(y0, x0, y1, x1, right);
        x1 = right;
        j->box.x1 = maxX;
    }
    if (x0 == left) {
        if (y0 < top || (y0 <= top && y1 <= top)) {
            winding = 1 - flip * 2;
            j->winding += winding;
            j->box.x0 = minX;
            j->box.y0 = minY;
            if (shift != 0 && y1 >> 4 <= top >> 4)
                return 0;
        }
    } else if (y0 >> shift == y1 >> shift) {
        return 0;
    }
    if (y1 < y0) {
        VGI_SWAP(x0, x1);
        VGI_SWAP(y0, y1);
        flip ^= 1;
    }
    if (y1 <= top) {
        j->box.y0 = minY;
        return 0;
    }
    if (y0 >= bottom) {
        j->box.y1 = maxY;
        return 0;
    }
    slope = vgiEdgeSlope(x0, y0, x1, y1);
    if (y1 > bottom) {
        x1 -= (y1 - bottom) * slope >> 6;
        y1 = bottom;
    }
    if (y0 < top) {
        x0 -= (y0 - top) * slope >> 6;
        y0 = top;
    }
    x = vgiEdgeStart(x0, y0, slope);
    j->box.y0 = vgiMin(j->box.y0, y0 >> 4);
    j->box.x0 = vgiMin(j->box.x0, vgiMin(x0, x1) >> 8);
    j->box.y1 = vgiMin(vgiMax(j->box.y1, (y1 >> 4) + 1), j->clip.y1);
    j->box.x1 = vgiMax(j->box.x1, (vgiMax(x0, x1) + 255) >> 8);
    if (shift != 0) {
        x += slope << 4;
        y0 &= -16;
        y1 &= -16;
        if (y1 == top) {
            int start = x0 == left;
            int end = x1 == left;

            if (start | end)
                j->winding += 1 - (end ^ flip) * 2;
            return 0;
        }
        if (y0 == y1 && (x0 > left && x1 > left))
            return 0;
    }
    e = vgiRasterNode(r, j);
    if (e == 0) {
        vgiWordFill(j->rows, -1, r->height);
        r->count--;
        vgiRasterFlush(r);
        r->busy = 0;
        return 1;
    }
    vgiEdgeSet(e, x, slope, y0, y1, flip, x0 == left && winding == 0, x1 == left);
    e->next = j->rows[y0 >> 4];
    j->rows[y0 >> 4] = e - r->edges;
    return 0;
}
