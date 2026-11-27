/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __fpscr_values=0x0837a6b4 __udivsi3_i4=0x0804548c */
static inline bool NV_FAILED(int r) { return r < 0; }

struct NvMpaHdr {
    int x0;
    unsigned w;
    int x8;
    int xc;
    unsigned x10;
    unsigned x14;
    int x18;
    unsigned x1c;
    int x20;
};

struct NvMpaSrc {
    void *vt;
    char pad4[0xa4];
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
    int x108;
    char queue[0x68];
    NvMpaHdr hdr;
    NvMpaHdr cur;
};

int nv_ev_seek(void *e, unsigned long long pos) __asm__("FUN_0819bca0");
int nv_ev_tell(void *e, unsigned long long *pos) __asm__("FUN_0819be40");
int nv_mpa_sync(NvMpaSrc *s, int n, NvMpaHdr *h) __asm__("FUN_080f0d40");
int nv_mpa_prev(NvMpaSrc *s, int n, NvMpaHdr *h) __asm__("FUN_080f0ee0");
bool nv_mpa_hdr_same(NvMpaHdr *a, NvMpaHdr *b) __asm__("FUN_080f1560");

int nv_mpa_step(NvMpaSrc *s, float speed) __asm__("FUN_080f0aa0");
int nv_mpa_step(NvMpaSrc *s, float speed)
{
    unsigned long long pos = 0;
    nv_ev_tell(s->ev, &pos);
    int r;
    if (speed > 0.0) {
        r = nv_ev_seek(s->ev, pos + (s->cur.x1c * 10 - 40));
        if (__builtin_expect(NV_FAILED(r), 1)) {
            s->x104 = s->x108;
            return r;
        }
        r = nv_mpa_sync(s, 0x8000, &s->cur);
        if (NV_FAILED(r))
            return r;
        return 0;
    }
    r = nv_ev_seek(s->ev, pos - (s->cur.x1c * 10 - 40));
    if (NV_FAILED(r)) {
        s->x104 = s->x108;
        return r;
    }
    r = nv_mpa_prev(s, 0x8000, &s->cur);
    if (NV_FAILED(r))
        return r;
    return 0;
}
