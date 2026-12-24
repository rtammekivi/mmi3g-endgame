typedef struct VGIVec {
    float x, y;
} VGIVec;

typedef struct VGIPath {
    int unk00[8];
    char *segments;
    int numSegments;
    int unk28[4];
    int boundsValid;
    float minX, minY, maxX, maxY;
    int tightValid;
    float tightMinX, tightMinY, tightMaxX, tightMaxY;
} VGIPath;

extern const int vgiSegmentCoords[] __asm__("d_00049918") __attribute__((visibility("hidden")));
extern float vgiArrayGet(VGIPath *p, int i);
extern void vgiBoundsExtend(VGIPath *b, int tight, const VGIVec *p);
extern void vgiBoundsQuad(VGIPath *b, int tight, const VGIVec *p0, const VGIVec *p1, const VGIVec *p2);
extern void vgiBoundsCubic(VGIPath *b, int tight, const VGIVec *p0, const VGIVec *p1, const VGIVec *p2, const VGIVec *p3);
extern void vgiBoundsArc(VGIPath *b, int tight, const VGIVec *p0, const VGIVec *args, float rx, float ry, float angle, int op);

static __inline__ float hgAdd(float a, float b)
{
    return a + b;
}

static __inline__ float hgSub(float a, float b)
{
    return a - b;
}

static __inline__ void vgiVecSet(VGIVec *r, float x, float y)
{
    r->x = x;
    r->y = y;
}

static __inline__ void vgiVecCopy(VGIVec *r, const VGIVec *a)
{
    r->x = a->x;
    r->y = a->y;
}

static __inline__ void vgiVecAdd(VGIVec *r, const VGIVec *a, const VGIVec *b)
{
    r->x = hgAdd(a->x, b->x);
    r->y = hgAdd(a->y, b->y);
}

static __inline__ void vgiVecSub(VGIVec *r, const VGIVec *a, const VGIVec *b)
{
    r->x = hgSub(a->x, b->x);
    r->y = hgSub(a->y, b->y);
}

void vgiPathUpdateBounds(VGIPath *p, int tight)
{
    VGIVec start, cur, ctl;
    int i, k = 0;

    if (tight) {
        p->tightValid = 1;
        p->tightMinX = 3.40282347e+38f;
        p->tightMinY = 3.40282347e+38f;
        p->tightMaxX = -3.40282347e+38f;
        p->tightMaxY = -3.40282347e+38f;
    } else {
        p->boundsValid = 1;
        p->minX = 3.40282347e+38f;
        p->minY = 3.40282347e+38f;
        p->maxX = -3.40282347e+38f;
        p->maxY = -3.40282347e+38f;
    }
    vgiVecSet(&start, 0.0f, 0.0f);
    vgiVecSet(&cur, 0.0f, 0.0f);
    vgiVecSet(&ctl, 0.0f, 0.0f);
    for (i = 0; i < p->numSegments; i++) {
        unsigned char seg = p->segments[i];
        int op = seg & 30;
        int rel = seg & 1;
        int n = vgiSegmentCoords[op >> 1];

        switch (op) {
        case 0: {
            VGIVec d;

            vgiVecSub(&d, &start, &cur);
            vgiBoundsExtend(p, tight, &cur);
            vgiBoundsExtend(p, tight, &start);
            vgiVecCopy(&ctl, &start);
            vgiVecCopy(&cur, &start);
            break;
        }
        case 2: {
            VGIVec e;

            vgiVecSet(&e, vgiArrayGet(p, k), vgiArrayGet(p, k + 1));
            if (rel == 1)
                vgiVecAdd(&e, &e, &cur);
            vgiVecCopy(&start, &e);
            vgiVecCopy(&ctl, &e);
            vgiVecCopy(&cur, &e);
            break;
        }
        case 4: {
            VGIVec e, d;

            vgiVecSet(&e, vgiArrayGet(p, k), vgiArrayGet(p, k + 1));
            if (rel == 1)
                vgiVecAdd(&e, &e, &cur);
            vgiVecSub(&d, &e, &cur);
            vgiBoundsExtend(p, tight, &cur);
            vgiBoundsExtend(p, tight, &e);
            vgiVecCopy(&ctl, &e);
            vgiVecCopy(&cur, &e);
            break;
        }
        case 6: {
            VGIVec e, d;

            vgiVecSet(&e, vgiArrayGet(p, k), cur.y);
            if (rel == 1)
                e.x = hgAdd(e.x, cur.x);
            vgiVecSub(&d, &e, &cur);
            vgiBoundsExtend(p, tight, &cur);
            vgiBoundsExtend(p, tight, &e);
            vgiVecCopy(&ctl, &e);
            vgiVecCopy(&cur, &e);
            break;
        }
        case 8: {
            VGIVec e, d;

            vgiVecSet(&e, cur.x, vgiArrayGet(p, k));
            if (rel == 1)
                e.y = hgAdd(e.y, cur.y);
            vgiVecSub(&d, &e, &cur);
            vgiBoundsExtend(p, tight, &cur);
            vgiBoundsExtend(p, tight, &e);
            vgiVecCopy(&ctl, &e);
            vgiVecCopy(&cur, &e);
            break;
        }
        case 10: {
            VGIVec c, e;

            vgiVecSet(&c, vgiArrayGet(p, k), vgiArrayGet(p, k + 1));
            vgiVecSet(&e, vgiArrayGet(p, k + 2), vgiArrayGet(p, k + 3));
            if (rel == 1) {
                vgiVecAdd(&c, &c, &cur);
                vgiVecAdd(&e, &e, &cur);
            }
            vgiBoundsQuad(p, tight, &cur, &c, &e);
            vgiVecCopy(&ctl, &c);
            vgiVecCopy(&cur, &e);
            break;
        }
        case 14: {
            VGIVec c, e;

            vgiVecAdd(&c, &cur, &cur);
            vgiVecSub(&c, &c, &ctl);
            vgiVecSet(&e, vgiArrayGet(p, k), vgiArrayGet(p, k + 1));
            if (rel == 1)
                vgiVecAdd(&e, &e, &cur);
            vgiBoundsQuad(p, tight, &cur, &c, &e);
            vgiVecCopy(&ctl, &c);
            vgiVecCopy(&cur, &e);
            break;
        }
        case 12: {
            VGIVec c0, c1, e;

            vgiVecSet(&c0, vgiArrayGet(p, k), vgiArrayGet(p, k + 1));
            vgiVecSet(&c1, vgiArrayGet(p, k + 2), vgiArrayGet(p, k + 3));
            vgiVecSet(&e, vgiArrayGet(p, k + 4), vgiArrayGet(p, k + 5));
            if (rel == 1) {
                vgiVecAdd(&c0, &c0, &cur);
                vgiVecAdd(&c1, &c1, &cur);
                vgiVecAdd(&e, &e, &cur);
            }
            vgiBoundsCubic(p, tight, &cur, &c0, &c1, &e);
            vgiVecCopy(&ctl, &c1);
            vgiVecCopy(&cur, &e);
            break;
        }
        case 16: {
            VGIVec c0, c1, e;

            vgiVecAdd(&c0, &cur, &cur);
            vgiVecSub(&c0, &c0, &ctl);
            vgiVecSet(&c1, vgiArrayGet(p, k), vgiArrayGet(p, k + 1));
            vgiVecSet(&e, vgiArrayGet(p, k + 2), vgiArrayGet(p, k + 3));
            if (rel == 1) {
                vgiVecAdd(&c1, &c1, &cur);
                vgiVecAdd(&e, &e, &cur);
            }
            vgiBoundsCubic(p, tight, &cur, &c0, &c1, &e);
            vgiVecCopy(&ctl, &c1);
            vgiVecCopy(&cur, &e);
            break;
        }
        default: {
            float rx = vgiArrayGet(p, k);
            float ry = vgiArrayGet(p, k + 1);
            float angle = vgiArrayGet(p, k + 2);
            VGIVec e, d;

            vgiVecSet(&e, vgiArrayGet(p, k + 3), vgiArrayGet(p, k + 4));
            if (rel == 1) {
                vgiVecCopy(&d, &e);
                vgiVecAdd(&e, &e, &cur);
            } else {
                vgiVecSub(&d, &e, &cur);
            }
            vgiBoundsArc(p, tight, &cur, &d, rx, ry, angle, op);
            vgiVecCopy(&ctl, &e);
            vgiVecCopy(&cur, &e);
            break;
        }
        }
        k += n;
    }
}
