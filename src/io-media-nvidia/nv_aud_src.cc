/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __udivdi3_i4=0x08045bac __divdi3_i4=0x08045630 */
static inline bool NV_FAILED(int r) { return r < 0; }

struct NvAud;
struct NvAudVt {
    void *v[17];
    int (*f17)(NvAud *s);
};

struct NvAudCtl;

struct NvAudSt {
    int x0[2];
    NvAudCtl *ctl;
    char ev[0x18];
    void *ptr;
    unsigned long long dur;
    long long pos;
    int xb4;
};

struct NvAudFmt {
    unsigned rate;
    int x4;
    int x8;
};

struct NvAud {
    NvAudVt *vt;
    char pad4[0x78];
    NvAudSt o;
    char queue[0x68];
    char hdr[0x1c];
    NvAudFmt fmt;
};

struct NvAudTime {
    unsigned long long pos;
    int valid;
    int x12;
};

struct NvAudAInfo {
    int type;
    int pad4;
    unsigned x8;
    int x12;
    int x16;
    int x20;
};

unsigned long long __udivdi3(unsigned long long a, unsigned long long b) __asm__("__udivdi3_i4");
long long __divdi3(long long a, long long b) __asm__("__divdi3_i4");
int nv_ev_init(void *e, int x) __asm__("FUN_0819b8e0");
int nv_ev_destroy(void *e) __asm__("FUN_0819bba0");
int nv_ev_start(void *e, int x, int a, int b) __asm__("FUN_0819bc60");
int nv_ev_dur(void *e, int x, unsigned long long *d) __asm__("FUN_0819be60");
int nv_ev_seek(void *e, unsigned long long pos) __asm__("FUN_0819bca0");
int nv_queue_init(void *q, int size) __asm__("FUN_08106ec0");
int nv_queue_destroy(void *q) __asm__("FUN_08106ee0");
int nv_aud_sync(NvAud *s, int n, void *hdr) __asm__("FUN_080f3120");

int nv_aud_src_open(NvAud *s, NvAudCtl *ctl) __asm__("FUN_080f2940");
int nv_aud_src_open(NvAud *s, NvAudCtl *ctl)
{
    s->o.ctl = ctl;
    int r = nv_ev_init(s->o.ev, 0);
    if (__builtin_expect(NV_FAILED(r), 1))
        return r;
    r = nv_queue_init(s->queue, 0x1800000);
    if (NV_FAILED(r)) {
        nv_ev_destroy(s->o.ev);
        return r;
    }
    return 0;
}

int nv_aud_src_close(NvAud *s) __asm__("FUN_080f29c0");
int nv_aud_src_close(NvAud *s)
{
    nv_queue_destroy(s->queue);
    nv_ev_destroy(s->o.ev);
    return 0;
}

int nv_aud_src_start(NvAud *s, int x) __asm__("FUN_080f2a00");
int nv_aud_src_start(NvAud *s, int x)
{
    int r = nv_ev_dur(s->o.ev, x, &s->o.dur);
    if (__builtin_expect(NV_FAILED(r), 1))
        return r;
    r = nv_ev_start(s->o.ev, x, 0, 0);
    if (NV_FAILED(r))
        return r;
    r = nv_aud_sync(s, 0x2000, s->hdr);
    if (NV_FAILED(r))
        return r;
    r = nv_ev_seek(s->o.ev, 0);
    if (NV_FAILED(r))
        return r;
    s->o.pos = 0;
    s->o.xb4 = 0;
    return 0;
}

