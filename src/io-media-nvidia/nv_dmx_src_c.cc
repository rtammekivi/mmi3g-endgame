/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: fprintf=0x0804557c __divdi3_i4=0x08045630 __movstr_i4_even=0x0804506c */
extern "C" {
int fprintf(void *f, const char *fmt, ...);
}
extern const char s_assert[] __asm__("s_082b01f4");
extern const char s_m_pt[] __asm__("s_082b0238");
extern const char s_nvptr_h[] __asm__("s_082b0240");
#define NV_STDERR ((void *)0x08380678)
static inline bool NV_FAILED(int r) { return r < 0; }

struct NvBuf;
struct NvBufVt {
    void *v0;
    int (*release)(NvBuf *b);
};
struct NvBuf {
    NvBufVt *vt;
    unsigned char *data;
    int x8;
    int x12;
    unsigned len;
    long long pts;
};

template <class T> struct NvPtr {
    T *m_pT;
    T *operator->()
    {
        (m_pT) || (fprintf(NV_STDERR, s_assert, s_nvptr_h, 0x85, s_m_pt) && --*(volatile int *)0);
        return m_pT;
    }
    void release()
    {
        T *p = m_pT;
        if (p) {
            m_pT = 0;
            p->vt->release(p);
        }
    }
};

struct NvDmxPkt {
    unsigned char type;
    char pad1[3];
    int x4;
    long long t;
};

struct NvDmx;
struct NvDmxVt {
    void *v[31];
    int (*put)(NvDmx *s, unsigned n, NvDmxPkt *p, NvPtr<NvBuf> *b);
};

struct NvDmxCtl;
struct NvDmxCtlVt {
    void *v[5];
    void (*done)(NvDmxCtl *c);
};
struct NvDmxCtl {
    NvDmxCtlVt *vt;
};

struct NvDmxInfo {
    int w[0x10c];
};

struct NvDmxTime {
    long long t;
    int valid;
};

struct NvDmx {
    NvDmxVt *vt;
    char pad4[0x44];
    volatile float speed;
    char pad4c[0x34];
    char x80[8];
    NvDmxCtl *ctl;
    char demux[0x994];
    char ev[0x1c];
    char queue[0x68];
    NvPtr<NvBuf> pa;
    NvPtr<NvBuf> pb;
    unsigned long long dur;
    long long step;
    unsigned skip;
    int trick;
    int done;
    int has_audio;
    NvDmxInfo info;
    NvDmxTime tv;
};

int nv_queue_get(void *q, NvBuf **b, int t) __asm__("FUN_08106f00");
void nv_src_notify(NvDmx *s, int x) __asm__("FUN_080f77a0");
int nv_ev_seek(void *e, unsigned long long pos) __asm__("FUN_0819bca0");
int nv_ev_tell(void *e, unsigned long long *pos) __asm__("FUN_0819be40");
int nv_ev_read(void *e, unsigned long long n, unsigned char *buf, unsigned long long *got) __asm__("FUN_0819cb20");

int nv_dmx_src_check(NvDmx *s, int x, unsigned n) __asm__("FUN_080f9220");
int nv_dmx_src_check(NvDmx *s, int x, unsigned n)
{
    unsigned long long pos;
    int r = nv_ev_tell(s->ev, &pos);
    if (r < 0)
        return r;
    if (pos + n > s->dur)
        return 0x8000000a;
    return 0;
}

int nv_dmx_src_read(NvDmx *s, int x, unsigned n, unsigned char *buf) __asm__("FUN_080f9280");
int nv_dmx_src_read(NvDmx *s, int x, unsigned n, unsigned char *buf)
{
    if (n == 0)
        return 0;
    unsigned long long got;
    int r = nv_ev_read(s->ev, n, buf, &got);
    if (r < 0)
        return r;
    if (got < n)
        return 0x8000000a;
    return 0;
}

int nv_dmx_src_packet(NvDmx *s, int x, unsigned n, NvDmxPkt *p) __asm__("FUN_080f92e0");
int nv_dmx_src_packet(NvDmx *s, int x, unsigned n, NvDmxPkt *p)
{
    if (p->type == 0) {
        double sp = s->speed;
        if ((sp > 1.0 || sp < 0.0) && !p->x4) {
            unsigned long long pos;
            int r = nv_ev_tell(s->ev, &pos);
            if (NV_FAILED(r))
                return r;
            r = nv_ev_seek(s->ev, pos + n);
            if (NV_FAILED(r))
                return r;
            return 0;
        }
        return s->vt->put(s, n, p, &s->pa);
    }
    if (p->type == 1 && s->has_audio)
        return s->vt->put(s, n, p, &s->pb);
    return 0;
}

int nv_dmx_src_put(NvDmx *s, unsigned n, NvDmxPkt *p, NvPtr<NvBuf> *b) __asm__("FUN_080f93c0");
int nv_dmx_src_put(NvDmx *s, unsigned n, NvDmxPkt *p, NvPtr<NvBuf> *b)
{
    if (!b->m_pT) {
        int r = nv_queue_get(s->queue, &b->m_pT, n + 0x4000);
        if (NV_FAILED(r))
            return r;
        (*b)->len = n;
        unsigned long long got;
        r = nv_ev_read(s->ev, n, (*b)->data, &got);
        if (NV_FAILED(r)) {
            b->release();
            return r;
        }
        if (got < n) {
            b->release();
            return 0x8000000a;
        }
    }
    if (p->t != (long long)0x8000000000000000ULL)
        (*b)->pts = p->t * 9 / 100;
    return 0;
}

int nv_dmx_src_set_info(NvDmx *s, const NvDmxInfo *i) __asm__("FUN_080f95e0");
int nv_dmx_src_set_info(NvDmx *s, const NvDmxInfo *i)
{
    s->info = *i;
    return 0;
}

int nv_dmx_src_set_time(NvDmx *s, const NvDmxTime *t) __asm__("FUN_080f9600");
int nv_dmx_src_set_time(NvDmx *s, const NvDmxTime *t)
{
    s->tv = *t;
    s->done = 1;
    return 0;
}

int nv_dmx_src_done(NvDmx *s) __asm__("FUN_080f9620");
int nv_dmx_src_done(NvDmx *s)
{
    s->ctl->vt->done(s->ctl);
    nv_src_notify(s, 0);
    return 0;
}
