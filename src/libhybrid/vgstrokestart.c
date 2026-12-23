typedef struct VGIPair {
    int x, y;
} VGIPair;

typedef struct VGIStroker {
    char pad000[0x1c];
    int active;
    char pad020[4];
    int cap;
    int join;
    char pad02c[0x100 - 0x2c];
    int dashStart;
    int dashPhase;
    int dashed;
    char pad10c[0x160 - 0x10c];
    VGIPair first;
    char pad168[0x180 - 0x168];
    int firstExp;
    char pad184[0x1a0 - 0x184];
    int mode;
    int fill;
    VGIPair turn;
    char pad1b0[0x1bc - 0x1b0];
    int flags;
    int phase;
    char pad1c4[0x1f0 - 0x1c4];
    VGIPair last;
    int lastExp;
    int started;
    char pad200[0x220 - 0x200];
    int count;
    int closed;
} VGIStroker;

typedef struct VGIStrokeBox {
    int unk00[9];
    int mode;
} VGIStrokeBox;

extern void vgiStrokeFlush(VGIStroker *c, int n) __asm__("FUN_0003a090");
extern int vgiMapPoint(VGIStroker *c, VGIPair p);

static __inline__ VGIPair vgiPairZero(void)
{
    VGIPair r;

    r.x = 0;
    r.y = 0;
    return r;
}

void vgiStrokeStart(VGIStroker *c, int closed)
{
    VGIStrokeBox *box;
    int mode;

    vgiStrokeFlush(c, 1);
    if (c->active == 0) {
        c->last = c->first;
        c->lastExp = c->firstExp;
        c->started = 0;
        c->mode = 0;
        return;
    }
    box = (VGIStrokeBox *)((char *)c + 380);
    mode = 0;
    if (c->cap == 0x1700 || c->join != 0x1801)
        mode = 1;
    box->mode = mode;
    c->fill = (c->mode | closed) != 0;
    if (c->dashed != 0) {
        c->flags = c->dashStart;
        c->phase = c->dashPhase;
    }
    c->turn = vgiPairZero();
    c->started = (c->flags & 1) == 0 && vgiMapPoint(c, c->first) != 0;
    c->count = c->started == 0;
    c->closed = (c->started != 0) & (closed != 0);
}
