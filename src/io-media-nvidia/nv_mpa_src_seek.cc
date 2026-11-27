/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __fpscr_values=0x0837a6b4 __divdi3_i4=0x08045630 __udivdi3_i4=0x08045bac __udivsi3_i4=0x0804548c */
static inline bool NV_FAILED(int r) { return r < 0; }

struct NvMpaHdr {
    int x0;
    unsigned w;
    int x8;
    int xc;
    unsigned x10;
    int x14;
    int x18;
    int pad1c[2];
};

struct NvMpaTime {
    long long pos;
    int valid;
    int x12;
};

struct NvMpaAInfo {
    int type;
    int x4;
    int x8;
    int x12;
    int x16;
    int x20;
};

struct NvMpaSrc {
    void *vt;
    char pad4[0x44];
    volatile float speed;
    char pad4c[0x38];
    void *ctl;
    char demux[0x20];
    char ev[0x1c];
    unsigned long long dur;
    char info[8];
    unsigned long long start;
    unsigned long long end;
    char pade4[8];
    int res;
    unsigned rate;
    int xf4;
    int xf8;
    int xfc;
    int x100;
    int x104;
    int pad108;
    char queue[0x68];
    NvMpaHdr hdr;
    NvMpaHdr cur;
    int pad1bc;
    char tab[0x10];
    int x1d0;
    char pad1d4[0xc];
    int x1e0;
    char tab2[4];
    int flags;
    int x1ec;
    char pad1f0[0x6c];
    int x25c;
    long long frames_time(int v)
    {
        unsigned m = v * hdr.x18;
        unsigned k = 90000;
        return (long long)((unsigned long long)m * k) / hdr.x10;
    }
};

int nv_ev_init(void *e, int x) __asm__("FUN_0819b8e0");
int nv_ev_destroy(void *e) __asm__("FUN_0819bba0");
int nv_ev_dur(void *e, int x, unsigned long long *d) __asm__("FUN_0819be60");
int nv_ev_seek(void *e, unsigned long long pos) __asm__("FUN_0819bca0");
int nv_ev_tell(void *e, unsigned long long *pos) __asm__("FUN_0819be40");
int nv_dev_attach(void *d, void *e) __asm__("FUN_081986c0");
int nv_dev_close(void *d) __asm__("FUN_081986e0");
int nv_dev_start(void *d, int x) __asm__("FUN_08198700");
int nv_queue_init(void *q, int size) __asm__("FUN_08106ec0");
int nv_queue_destroy(void *q) __asm__("FUN_08106ee0");
int nv_mpa_scan(NvMpaSrc *s, void *info) __asm__("FUN_080f01c0");
int nv_mpa_f0460(NvMpaSrc *s) __asm__("FUN_080f0460");
int nv_mpa_f0920(NvMpaSrc *s) __asm__("FUN_080f0920");
int nv_mpa_get_rate(NvMpaSrc *s, unsigned *rate) __asm__("FUN_080f0ba0");
int nv_mpa_sync(NvMpaSrc *s, int n, NvMpaHdr *h) __asm__("FUN_080f0d40");
int nv_mpa_hdr_same(NvMpaHdr *a, NvMpaHdr *b) __asm__("FUN_080f1560");
int nv_mpa_tab_seek(void *t, NvMpaHdr *h, long long t0, long long *out) __asm__("FUN_080f1920");
int nv_mpa_tab2_seek(void *t, NvMpaHdr *h, long long t0, unsigned long long dur, long long *out) __asm__("FUN_080f1e20");

int nv_mpa_src_seek(NvMpaSrc *s, long long t, long long *out) __asm__("FUN_080ef660");
int nv_mpa_src_seek(NvMpaSrc *s, long long t, long long *out)
{
    unsigned long long dur = s->end - s->start;
    unsigned long long cur = 0;
    if (s->x1e0) {
        if (__builtin_expect(!nv_mpa_tab_seek(s->tab, &s->hdr, t, (long long *)&cur), 0))
            return 0x8000000f;
    } else if (s->x25c && (s->flags & 4)) {
        if (__builtin_expect(!nv_mpa_tab2_seek(s->tab2, &s->hdr, t, dur, (long long *)&cur), 0))
            return 0x8000000f;
    } else
        cur = (long long)(t * s->rate) / 720000;
    if (__builtin_expect(cur >= dur, 0))
        return 0x8000000f;
    int r = nv_ev_seek(s->ev, s->start + cur);
    if (!(r >= 0))
        return r;
    int found = 0;
    do {
        r = nv_mpa_sync(s, 0x8000, &s->cur);
        if (NV_FAILED(r))
            return r;
        if (!nv_mpa_hdr_same(&s->hdr, &s->cur))
            continue;
        found = 1;
    } while (!found);
    r = nv_ev_tell(s->ev, &cur);
    if (__builtin_expect(NV_FAILED(r), 1))
        return r;
    r = nv_ev_seek(s->ev, cur - 4);
    if (NV_FAILED(r))
        return r;
    *out = t;
    return 0;
}
