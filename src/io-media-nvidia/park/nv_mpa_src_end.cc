/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -fno-strict-aliasing */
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

int nv_mpa_find_end(NvMpaSrc *s) __asm__("FUN_080f0920");
int nv_mpa_find_end(NvMpaSrc *s)
{
    NvMpaHdr tmp;
    unsigned long long q;
    int shift = 0;
    int found;
    if (__builtin_expect(s->dur < s->hdr.x1c, 0))
        return 0x80000018;
    unsigned long long p = s->dur - s->hdr.x1c;
    if (p > s->start)
    do {
        int r = nv_ev_seek(s->ev, p);
        if (NV_FAILED(r))
            return r;
        found = 0;
        unsigned n = s->hdr.x1c;
        while (n) {
            r = nv_mpa_sync(s, n, &tmp);
            if (r == 0x80000018 || !nv_mpa_hdr_same(&tmp, &s->hdr)) {
                if (found)
                    return 0;
                if (r == 0x80000018 || !NV_FAILED(r))
                    break;
                return r;
            }
            if (NV_FAILED(r))
                return r;
            nv_ev_tell(s->ev, &q);
            found = 1;
            s->end = q + tmp.x1c - 4;
            n = s->hdr.x1c - (unsigned)(q - p);
        }
        if (p < n)
            return 0x80000018;
        p -= (n - 4) << shift++;
    } while (p > s->start);
    return 0x80000018;
}
