/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __udivdi3_i4=0x08045bac */
static inline bool NV_FAILED(int r) { return r < 0; }

struct NvAc3Ctl;

struct NvAc3St {
    int x0[2];
    NvAc3Ctl *ctl;
    char ev[0x18];
    void *ptr;
    unsigned long long dur;
    long long pos;
    int xb4;
    int xb8;
};

struct NvAc3Fmt {
    unsigned rate;
    int x4;
    int x8;
};

struct NvAc3Base {
    void *vt;
    char pad4[0x78];
};

struct NvAc3Time {
    unsigned long long pos;
    int valid;
    int x12;
};

struct NvAc3AInfo {
    int type;
    int pad4;
    unsigned x8;
    int x12;
    int x16;
    int x20;
};

struct NvAc3 : NvAc3Base, NvAc3St {
    char queue[0x68];
    char hdr[0x14];
    NvAc3Fmt fmt;
    int get_time(NvAc3Time *t) __asm__("FUN_08104420");
};

int nv_ev_init(void *e, int x) __asm__("FUN_0819b8e0");
int nv_ev_destroy(void *e) __asm__("FUN_0819bba0");
int nv_ev_start(void *e, int x, int a, int b) __asm__("FUN_0819bc60");
int nv_ev_dur(void *e, int x, unsigned long long *d) __asm__("FUN_0819be60");
int nv_ev_seek(void *e, unsigned long long pos) __asm__("FUN_0819bca0");
int nv_queue_init(void *q, int size) __asm__("FUN_08106ec0");
int nv_queue_destroy(void *q) __asm__("FUN_08106ee0");
int nv_ac3_sync(NvAc3 *s, int n, void *hdr) __asm__("FUN_08104d40");

int nv_ac3_src_open(NvAc3 *s, NvAc3Ctl *ctl) __asm__("FUN_081042c0");
int nv_ac3_src_open(NvAc3 *s, NvAc3Ctl *ctl)
{
    s->ctl = ctl;
    int r = nv_ev_init(s->ev, 0);
    if (__builtin_expect(NV_FAILED(r), 1))
        return r;
    r = nv_queue_init(s->queue, 0x1800000);
    if (NV_FAILED(r)) {
        nv_ev_destroy(s->ev);
        return r;
    }
    return 0;
}

int nv_ac3_src_close(NvAc3 *s) __asm__("FUN_08104340");
int nv_ac3_src_close(NvAc3 *s)
{
    nv_queue_destroy(s->queue);
    nv_ev_destroy(s->ev);
    return 0;
}

int nv_ac3_src_start(NvAc3 *s, int x) __asm__("FUN_08104380");
int nv_ac3_src_start(NvAc3 *s, int x)
{
    int r = nv_ev_dur(s->ev, x, &s->dur);
    if (__builtin_expect(NV_FAILED(r), 1))
        return r;
    r = nv_ev_start(s->ev, x, 0, 0);
    if (NV_FAILED(r))
        return r;
    r = nv_ac3_sync(s, 0xf00, s->hdr);
    if (NV_FAILED(r))
        return r;
    r = nv_ev_seek(s->ev, 0);
    if (NV_FAILED(r))
        return r;
    return 0;
}

int NvAc3:: get_time(NvAc3Time *t)
{
    NvAc3St *o = this;
    t->pos = o->dur * 720000 / fmt.rate;
    t->valid = 1;
    t->x12 = 1;
    return 0;
}

int nv_ac3_src_get_vinfo(NvAc3 *s, void *v) __asm__("FUN_08104480");
int nv_ac3_src_get_vinfo(NvAc3 *s, void *v)
{
    return 1;
}

int nv_ac3_src_get_ainfo(NvAc3 *s, NvAc3AInfo *a) __asm__("FUN_081044a0");
int nv_ac3_src_get_ainfo(NvAc3 *s, NvAc3AInfo *a)
{
    a->type = 28;
    a->x8 = s->fmt.rate;
    a->x20 = 16;
    a->x12 = s->fmt.x8;
    a->x16 = s->fmt.x4;
    return 0;
}
