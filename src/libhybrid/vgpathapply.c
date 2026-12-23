typedef struct VGIPathOwner VGIPathOwner;
typedef struct VGIPathCall VGIPathCall;
typedef struct VGIClipJob VGIClipJob;

typedef struct VGISegList VGISegList;

typedef struct VGISegHead {
    int unk00;
    VGISegList *first;
} VGISegHead;

typedef struct VGIRenderState {
    int unk00[16];
    VGISegHead segs;
} VGIRenderState;

typedef struct VGIPoint {
    int x, y;
} VGIPoint;

typedef struct VGIClipBounds {
    float x0, y0, x1, y1;
    int serial;
} VGIClipBounds;

extern int vgiClipBounds(VGIPathOwner *o, VGIClipJob *job, VGIClipBounds *out);
extern VGIRenderState *vgiRenderStateFind(VGIPathOwner *o, VGIPathCall *c, VGIClipBounds *b);
extern int vgiPathDataFlush(VGIPathOwner *o);
extern int vgiFenceSync(VGIClipJob *job);
extern int vgiSegListDraw(VGIClipJob *job, VGISegList *s, int x, int y) __asm__("FUN_00038878");
extern void vgiRefRelease(VGIRenderState *s);

static __inline__ VGISegList *vgiSegFirst(VGISegHead *h)
{
    return h->first;
}

int vgiPathApply(VGIPathOwner *o, VGIPathCall *c, VGIClipJob *job)
{
    VGIClipBounds b;
    VGIRenderState *s;
    VGIPoint p;

    if (!vgiClipBounds(o, job, &b))
        return 1;
    s = vgiRenderStateFind(o, c, &b);
    if (s == 0) {
        if (vgiPathDataFlush(o) | vgiFenceSync(job))
            s = vgiRenderStateFind(o, c, &b);
        if (s == 0)
            return 0;
    }
    p.x = 0x40000;
    p.y = 0x40000;
    if (vgiSegListDraw(job, vgiSegFirst(&s->segs), p.x, p.y)) {
        vgiRefRelease(s);
        return 1;
    }
    if (vgiFenceSync(job) && vgiSegListDraw(job, vgiSegFirst(&s->segs), p.x, p.y)) {
        vgiRefRelease(s);
        return 1;
    }
    {
        int result = 0;

        if (vgiPathDataFlush(o))
            result = vgiSegListDraw(job, vgiSegFirst(&s->segs), p.x, p.y);
        vgiRefRelease(s);
        return result;
    }
}
