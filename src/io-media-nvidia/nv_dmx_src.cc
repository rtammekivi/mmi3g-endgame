/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: __fpscr_values=0x0837a6b4 __divdi3_i4=0x08045630 __movstr_i4_even=0x0804506c */
static inline bool NV_FAILED(int r) { return r < 0; }
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

struct NvBuf;
struct NvBufVt {
    void *v0;
    int (*release)(NvBuf *b);
};
struct NvBuf {
    NvBufVt *vt;
};

struct NvDmxBlob {
    int w[256];
};

struct NvDmxCtl;

struct NvDmx {
    void *vt;
    char pad4[0x44];
    volatile float speed;
    char pad4c[0x34];
    char x80[8];
    NvDmxCtl *ctl;
    char demux[0x994];
    char ev[0x1c];
    char queue[0x68];
    NvBuf *pa;
    NvBuf *pb;
    unsigned long long dur;
    long long step;
    unsigned skip;
    int trick;
    int done;
    int has_audio;
    int fourcc;
    int width;
    int height;
    unsigned num;
    unsigned den;
    float aspect;
    int has_blob;
    NvDmxBlob blob;
    short fmt;
    short padeea;
    int xeec;
    int xef0;
    int xef4;
    int xef8;
    long long t;
    int valid;
};

struct NvDmxVInfo {
    char pad0[0x10];
    int has_blob;
    NvDmxBlob blob;
    char pad414[0x2c];
    int fourcc;
    int pad444;
    int width;
    int height;
    float aspect;
    float ratio;
};

struct NvDmxAInfo {
    int type;
    int pad4;
    int x8;
    int x12;
    int x16;
    int x20;
    int pad24[8];
    int x56;
};

struct NvDmxTime {
    long long pos;
    int valid;
    int x12;
};

int nv_ev_init(void *e, int x) __asm__("FUN_0819b8e0");
int nv_ev_destroy(void *e) __asm__("FUN_0819bba0");
int nv_ev_start(void *e, int x, int a, int b) __asm__("FUN_0819bc60");
int nv_ev_dur(void *e, int x, unsigned long long *d) __asm__("FUN_0819be60");
int nv_queue_init(void *q, int size) __asm__("FUN_08106ec0");
int nv_queue_destroy(void *q) __asm__("FUN_08106ee0");
int nv_dmx_open(void *d, void *x) __asm__("FUN_08113d40");
int nv_dmx_close(void *d) __asm__("FUN_08113e60");
int nv_dmx_start(void *d) __asm__("FUN_08113d20");
int nv_dmx_parse(void *d, NvDmx *s) __asm__("FUN_08113fc0");
int nv_dmx_seek(void *d, long long t, long long e, long long *out) __asm__("FUN_081168e0");

int nv_dmx_src_open(NvDmx *s, NvDmxCtl *ctl) __asm__("FUN_080f86c0");
int nv_dmx_src_open(NvDmx *s, NvDmxCtl *ctl)
{
    s->ctl = ctl;
    int r = nv_ev_init(s->ev, 0);
    if (__builtin_expect(NV_FAILED(r), 1))
        return r;
    r = nv_dmx_open(s->demux, s->x80);
    if (NV_FAILED(r)) {
        nv_ev_destroy(s->ev);
        return r;
    }
    r = nv_queue_init(s->queue, 0x1800000);
    if (NV_FAILED(r)) {
        nv_dmx_close(s->demux);
        nv_ev_destroy(s->ev);
        return r;
    }
    return 0;
}

int nv_dmx_src_close(NvDmx *s) __asm__("FUN_080f8780");
int nv_dmx_src_close(NvDmx *s)
{
    nv_queue_destroy(s->queue);
    nv_dmx_close(s->demux);
    nv_ev_destroy(s->ev);
    return 0;
}

int nv_dmx_src_start(NvDmx *s, int x) __asm__("FUN_080f87c0");
int nv_dmx_src_start(NvDmx *s, int x)
{
    int r = nv_ev_start(s->ev, x, 0, 0);
    if (__builtin_expect(NV_FAILED(r), 1))
        return r;
    r = nv_dmx_start(s->demux);
    if (NV_FAILED(r))
        return r;
    r = nv_ev_dur(s->ev, x, &s->dur);
    if (NV_FAILED(r))
        return r;
    s->done = 0;
    do {
        r = nv_dmx_parse(s->demux, s);
        if (NV_FAILED(r))
            return r;
    } while (!s->done);
    return 0;
}

int nv_dmx_src_get_time(NvDmx *s, NvDmxTime *t) __asm__("FUN_080f8880");
int nv_dmx_src_get_time(NvDmx *s, NvDmxTime *t)
{
    t->pos = s->t * 9 / 100;
    int v = s->valid;
    t->valid = v;
    t->x12 = v;
    return 0;
}

int nv_dmx_src_get_vinfo(NvDmx *s, NvDmxVInfo *v) __asm__("FUN_080f88e0");
int nv_dmx_src_get_vinfo(NvDmx *s, NvDmxVInfo *v)
{
    v->fourcc = s->fourcc;
    v->width = s->width;
    v->height = s->height;
    v->aspect = s->aspect;
    if (s->den)
        v->ratio = (float)s->num / (float)s->den;
    int hb = s->has_blob;
    v->has_blob = hb;
    if (hb)
        v->blob = s->blob;
    return 0;
}

int nv_dmx_src_get_ainfo(NvDmx *s, NvDmxAInfo *a) __asm__("FUN_080f89c0");
int nv_dmx_src_get_ainfo(NvDmx *s, NvDmxAInfo *a)
{
    int type;
    s->has_audio = 0;
    switch (s->fmt) {
    case 0:
        return 1;
    case 1:
        type = 31;
        break;
    case 80:
        type = 29;
        break;
    case 85:
        type = 1;
        break;
    case 0x160:
    case 0x161:
    case 0x162:
    case 0x163:
        type = 2;
        break;
    case 0x2000:
        type = 28;
        break;
    default:
        return 0x80000018;
    }
    a->type = type;
    s->has_audio = 1;
    a->x8 = s->xef8;
    a->x20 = s->xef4;
    a->x12 = s->xeec;
    a->x16 = s->xef0;
    a->x56 = 1;
    return 0;
}

int nv_dmx_src_seek(NvDmx *s, long long t, long long *out, long long e) __asm__("FUN_080f8ac0");
int nv_dmx_src_seek(NvDmx *s, long long t, long long *out, long long e)
{
    long long pos;
    long long a = t * 100 / 9;
    long long b = e * 100 / 9;
    *out = 0;
    int r = nv_dmx_seek(s->demux, a, b, &pos);
    if (NV_SUCCEEDED(r))
        *out = pos * 9 / 100;
    return r;
}
