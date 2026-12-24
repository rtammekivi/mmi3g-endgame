typedef struct VGIVec {
    float x, y;
} VGIVec;

typedef struct VGIStroker {
    char pad000[0x1c];
    int active;
    char pad020[0x10c - 0x20];
    VGIVec points[4];
    char pad12c[0x238 - 0x12c];
    void *chain;
} VGIStroker;

typedef struct VGIPath {
    int unk00[8];
    char *segments;
    int numSegments;
} VGIPath;

typedef struct VGIStrokeKey {
    VGIPath *path;
} VGIStrokeKey;

extern const int vgiStrokeCoords[] __asm__("d_00049af0") __attribute__((visibility("hidden")));
extern void vgiChainListReset(void *l);
extern int hgObjMarked(void *o);
extern void *vgiChainTake(void *l);
extern int vgiStrokeSetup(VGIStroker *c, VGIStrokeKey *key, void *clip) __asm__("FUN_00038b7c");
extern float vgiArrayGet(VGIPath *p, int i);
extern void vgiStrokeLevels(VGIStroker *c, int n);
extern void vgiStrokeStart(VGIStroker *c, int closed);
extern void vgiStrokeEnd(VGIStroker *c);
extern void vgiStrokeDegenerate(VGIStroker *c);
extern void vgiStrokeQuad(VGIStroker *c);
extern void vgiStrokeCubic(VGIStroker *c);
extern void vgiStrokeArc(VGIStroker *c, VGIVec p0, float rx, float ry, float angle, int op, VGIVec end);

static __inline__ VGIVec vgiVecMake(float x, float y)
{
    VGIVec r;

    r.x = x;
    r.y = y;
    return r;
}

static __inline__ void vgiVecSet(VGIVec *r, float x, float y)
{
    r->x = x;
    r->y = y;
}

static __inline__ void vgiVecAdd(VGIVec *r, const VGIVec *a, const VGIVec *b)
{
    r->x = a->x + b->x;
    r->y = a->y + b->y;
}

static __inline__ void vgiVecSub(VGIVec *r, const VGIVec *a, const VGIVec *b)
{
    r->x = a->x - b->x;
    r->y = a->y - b->y;
}

static __inline__ float hgOffset(int rel, float a, float b)
{
    if (rel)
        return a + b;
    return a;
}

static __inline__ float hgOffset2(int rel, float a, float b)
{
    if (rel)
        a += b;
    return a;
}

static __inline__ float hgSub(float a, float b)
{
    return a - b;
}

static __inline__ int vgiIsMove(int s)
{
    return (s & 30) == 2;
}

void *vgiPathStroke(VGIStroker *c, void *list, VGIStrokeKey *key, void *clip, int *block)
{
    float pts[6];
    VGIVec end, cur, delta;
    int i, k;
    VGIVec start, ctl;
    int open;
    VGIPath *path;
    void *chain;
    int j;

    start = vgiVecMake(0.0f, 0.0f);
    cur = vgiVecMake(0.0f, 0.0f);
    ctl = vgiVecMake(0.0f, 0.0f);
    open = 0;
    path = key->path;
    c->chain = list;
    vgiChainListReset(list);
    if (vgiStrokeSetup(c, key, clip) == 0) {
        c->chain = 0;
        return vgiChainTake(list);
    }
    i = 0;
    k = 0;
    while (i < path->numSegments) {
        unsigned char seg = path->segments[i];
        int op = seg & 30;
        int rel = seg & 1;
        int n = vgiStrokeCoords[op >> 1];
        int arc = 0;
        VGIVec refl;

        if (op == 18 || op == 20 || op == 22 || op == 24)
            arc = 1;
        refl = vgiVecMake(0.0f, 0.0f);
        delta = vgiVecMake(0.0f, 0.0f);
        if (hgObjMarked(list))
            break;
        for (j = 0; j < n; j++)
            pts[j] = vgiArrayGet(path, k++);
        if (op == 0) {
            end = start;
        } else if (op == 6) {
            {
                float v;

                if (rel)
                    v = pts[0] + cur.x;
                else
                    v = pts[0];
                end.x = v;
            }
            end.y = cur.y;
        } else if (op == 8) {
            end.x = cur.x;
            {
                float v;

                if (rel)
                    v = pts[0] + cur.y;
                else
                    v = pts[0];
                end.y = v;
            }
        } else if (arc) {
            if (rel) {
                delta = vgiVecMake(pts[3], pts[4]);
                vgiVecAdd(&end, &delta, &cur);
            } else {
                end = vgiVecMake(pts[3], pts[4]);
                vgiVecSub(&delta, &end, &cur);
            }
        } else {
            if (rel) {
                for (j = 0; j < n; j += 2) {
                    pts[j] += cur.x;
                    pts[j + 1] += cur.y;
                }
            }
            end = vgiVecMake(pts[n - 2], pts[n - 1]);
        }
        if (op == 14 || op == 16) {
            refl.x = hgSub(cur.x * 2.0f, ctl.x);
            refl.y = hgSub(cur.y * 2.0f, ctl.y);
        }
        if (!open && op != 2) {
            int closed = 1;

            if (c->active) {
                closed = 0;
                for (j = i; j < path->numSegments; j++) {
                    int o = path->segments[j] & 30;

                    closed = o == 0;
                    if (closed || o == 2)
                        break;
                }
            }
            c->points[0] = cur;
            vgiStrokeLevels(c, 1);
            vgiStrokeStart(c, closed);
            open = 1;
        }
        ctl = end;
        switch (op) {
        case 2:
            start = end;
            break;
        case 0:
        case 4:
        case 6:
        case 8:
            c->points[0] = cur;
            c->points[1] = end;
            vgiStrokeLevels(c, 2);
            vgiStrokeDegenerate(c);
            break;
        case 10:
            ctl = vgiVecMake(pts[0], pts[1]);
            c->points[0] = cur;
            c->points[1] = ctl;
            c->points[2] = end;
            vgiStrokeLevels(c, 3);
            vgiStrokeQuad(c);
            break;
        case 12:
            ctl = vgiVecMake(pts[2], pts[3]);
            c->points[0] = cur;
            c->points[1] = vgiVecMake(pts[0], pts[1]);
            c->points[2] = ctl;
            c->points[3] = end;
            vgiStrokeLevels(c, 4);
            vgiStrokeCubic(c);
            break;
        case 14:
            ctl = refl;
            c->points[0] = cur;
            c->points[1] = ctl;
            c->points[2] = end;
            vgiStrokeLevels(c, 3);
            vgiStrokeQuad(c);
            break;
        case 16:
            ctl = vgiVecMake(pts[0], pts[1]);
            c->points[0] = cur;
            c->points[1] = refl;
            c->points[2] = ctl;
            c->points[3] = end;
            vgiStrokeLevels(c, 4);
            vgiStrokeCubic(c);
            break;
        default:
            vgiStrokeArc(c, cur, pts[0], pts[1], pts[2], op, delta);
            break;
        }
        cur = end;
        i++;
        if (open) {
            int move = 1;
            int closed;

            if (i < path->numSegments)
                {
                move = vgiIsMove(path->segments[i]);
            }
            closed = op == 0;
            if (closed | move) {
                if (closed > 0 || c->active) {
                    c->points[0] = cur;
                } else {
                    c->points[0] = cur;
                    c->points[1] = start;
                    vgiStrokeLevels(c, 2);
                    vgiStrokeDegenerate(c);
                    c->points[0] = start;
                }
                vgiStrokeLevels(c, 1);
                vgiStrokeEnd(c);
                open = 0;
            }
        }
    }
    chain = vgiChainTake(list);
    c->chain = 0;
    if (chain == 0)
        return 0;
    return chain;
}
