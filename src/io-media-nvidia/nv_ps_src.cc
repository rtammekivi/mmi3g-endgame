/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __fpscr_values=0x0837a6b4 __fixdfdi=0x08045b10 __divdi3_i4=0x08045630 */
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

template <class T> struct NvPtr {
    T *m_pT;
    void release()
    {
        T *p = m_pT;
        if (p) {
            m_pT = 0;
            p->vt->release(p);
        }
    }
};

struct NvPsCtl;
struct NvPsCtlVt {
    void *v[5];
    int (*done)(NvPsCtl *c);
    int (*fail)(NvPsCtl *c, int err);
};
struct NvPsCtl {
    NvPsCtlVt *vt;
};

struct NvPs;
struct NvPsVt {
    void *v[17];
    int (*f17)(NvPs *s);
};

struct NvPs {
    NvPsVt *vt;
    char pad4[0x44];
    volatile float speed;
    char pad4c[0x34];
    char x80[8];
    NvPsCtl *ctl;
    char demux[0xc04];
    char ev[0x1c];
    char queue[0x68];
    NvPtr<NvBuf> ptr;
    unsigned long long dur;
    int has_dur;
    int pad24;
    unsigned rate;
    int pad2c;
    int d30;
    int pad34;
    int d38;
    int d3c;
    float d40;
    float d44;
    int pad48;
    int d4c;
    unsigned d50;
    int d54;
    int d58;
    int pad5c;
    int d60;
    int pad64;
    int d68;
    long long d6c;
    int d74;
    int d78;
    int pad7c;
    int pad80;
    int d84;
    int d88;
    int active;
    long long limit;
    long long cur;
    long long step;
    int mode;
};

struct NvPsVInfo {
    char pad0[0x440];
    int fourcc;
    int pad444;
    int x448;
    int x44c;
    float x450;
    float x454;
};

struct NvPsAInfo {
    int type;
    int pad4[2];
    int x12;
    int x16;
    int x20;
    int pad24[8];
    int x56;
    int x60;
};

struct NvPsTime {
    long long pos;
    int valid;
    int x12;
};

int nv_ev_init(void *e, int x) __asm__("FUN_0819b8e0");
int nv_ev_destroy(void *e) __asm__("FUN_0819bba0");
int nv_ev_start(void *e, int x, int a, int b) __asm__("FUN_0819bc60");
int nv_ev_dur(void *e, int x, unsigned long long *d) __asm__("FUN_0819be60");
int nv_ev_seek(void *e, unsigned long long pos) __asm__("FUN_0819bca0");
int nv_ev_tell(void *e, unsigned long long *pos) __asm__("FUN_0819be40");
int nv_ev_read(void *e, unsigned long long n, unsigned char *buf, unsigned long long *got) __asm__("FUN_0819cb20");
int nv_ps_open(void *d, void *x) __asm__("FUN_08122540");
int nv_ps_close(void *d) __asm__("FUN_08122580");
int nv_ps_start(void *d) __asm__("FUN_08122760");
int nv_ps_process(void *d, void *s) __asm__("FUN_081229c0");
int nv_ps_seek(void *d, void *s, long long t, long long *out) __asm__("FUN_081235e0");
int nv_ps_get_pos(void *d, long long *out) __asm__("FUN_08124460");
int nv_queue_init(void *q, int size) __asm__("FUN_08106ec0");
int nv_queue_destroy(void *q) __asm__("FUN_08106ee0");
int nv_src_notify(NvPs *s, int x) __asm__("FUN_080f77a0");

int nv_ps_src_open(NvPs *s, NvPsCtl *ctl) __asm__("FUN_080eb720");
int nv_ps_src_open(NvPs *s, NvPsCtl *ctl)
{
    s->ctl = ctl;
    int r = nv_ev_init(s->ev, 0);
    if (__builtin_expect(NV_FAILED(r), 1))
        return r;
    r = nv_ps_open(s->demux, s->x80);
    if (NV_FAILED(r)) {
        nv_ev_destroy(s->ev);
        return r;
    }
    r = nv_queue_init(s->queue, 0x1800000);
    if (NV_FAILED(r)) {
        nv_ps_close(s->demux);
        nv_ev_destroy(s->ev);
        return r;
    }
    return 0;
}

int nv_ps_src_close(NvPs *s) __asm__("FUN_080eb7e0");
int nv_ps_src_close(NvPs *s)
{
    nv_ps_close(s->demux);
    nv_queue_destroy(s->queue);
    nv_ev_destroy(s->ev);
    return 0;
}

int nv_ps_src_start(NvPs *s, int x) __asm__("FUN_080eb820");
int nv_ps_src_start(NvPs *s, int x)
{
    int r = nv_ev_start(s->ev, x, 0, 0);
    if (__builtin_expect(NV_FAILED(r), 1))
        return r;
    r = nv_ps_start(s->demux);
    if (NV_FAILED(r))
        return r;
    r = nv_ev_dur(s->ev, x, &s->dur);
    if (NV_FAILED(r))
        return r;
    s->has_dur = 0;
    s->d6c = s->dur;
    s->d30 = 0;
    s->d4c = 0;
    do {
        r = nv_ps_process(s->demux, s);
        if (NV_FAILED(r))
            return r;
    } while (!s->has_dur);
    return 0;
}

int nv_ps_src_get_time(NvPs *s, NvPsTime *t) __asm__("FUN_080eb8e0");
int nv_ps_src_get_time(NvPs *s, NvPsTime *t)
{
    long long pos;
    int r = nv_ps_get_pos(s->demux, &pos);
    bool ok = NV_SUCCEEDED(r);
    if (ok) {
        t->pos = pos * 9 / 100;
        t->valid = 1;
    } else {
        t->pos = 0;
        t->valid = ok;
    }
    t->x12 = 1;
    return 0;
}

int nv_ps_src_get_vinfo(NvPs *s, NvPsVInfo *v) __asm__("FUN_080eb960");
int nv_ps_src_get_vinfo(NvPs *s, NvPsVInfo *v)
{
    if (!s->d30)
        return 1;
    v->fourcc = 0x4745504d;
    v->x448 = s->d38;
    v->x44c = s->d3c;
    v->x450 = s->d40;
    v->x454 = s->d44;
    return 0;
}

int nv_ps_src_get_ainfo(NvPs *s, NvPsAInfo *a) __asm__("FUN_080eb9c0");
int nv_ps_src_get_ainfo(NvPs *s, NvPsAInfo *a)
{
    if (!s->d4c)
        return 1;
    switch (s->d50) {
    case 0:
        a->type = 28;
        a->x12 = s->d54;
        a->x16 = s->d60;
        break;
    case 1:
        a->type = 31;
        a->x20 = s->d58;
        a->x12 = s->d54;
        a->x16 = s->d60;
        break;
    case 2:
        a->type = 29;
        break;
    case 3:
        a->type = 30;
        a->x12 = s->d54;
        a->x16 = s->d60;
        break;
    case 5:
        a->type = 1;
        break;
    default:
        return 0x80000018;
    }
    a->x56 = 2;
    a->x60 = 1;
    return 0;
}

int nv_ps_src_seek(NvPs *s, long long t, long long *out) __asm__("FUN_080ebac0");
int nv_ps_src_seek(NvPs *s, long long t, long long *out)
{
    long long v = t * 100 / 9;
    long long cur = 0;
    int r = nv_ps_seek(s->demux, s, v, &cur);
    if (NV_SUCCEEDED(r))
        *out = cur * 9 / 100;
    return r;
}
