/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memmove=0x080450d8 */
extern "C" void *memmove(void *d, const void *s, unsigned n);

static inline bool NV_FAILED(int r) { return r < 0; }

struct NvMpaHdr {
    int x0;
    unsigned w;
    int x8;
    int xc;
    unsigned x10;
    int x14;
    int x18;
    unsigned x1c;
    int x20;
};

struct NvMpaSrc {
    void *vt;
    char pad4[0xa4];
    char ev[0x4c];
    int xf4;
};

int nv_ev_read(void *e, unsigned long long n, unsigned char *buf, unsigned long long *got) __asm__("FUN_0819cb20");
int nv_ev_read_at(void *e, unsigned long long pos, unsigned char *buf, unsigned long long n, unsigned long long *got) __asm__("FUN_0819cd00");
int nv_ev_seek(void *e, unsigned long long pos) __asm__("FUN_0819bca0");
int nv_ev_tell(void *e, unsigned long long *pos) __asm__("FUN_0819be40");
int nv_mpa_hdr_parse(NvMpaHdr *h, unsigned char *w) __asm__("FUN_080f1040");

int nv_mpa_sync(NvMpaSrc *s, int n, NvMpaHdr *h) __asm__("FUN_080f0d40");
int nv_mpa_sync(NvMpaSrc *s, int n, NvMpaHdr *h)
{
    unsigned char w[4] = { 0 };
    unsigned long long got;
    while (n--) {
        int r = nv_ev_read(s->ev, 1, &w[3], &got);
        if (NV_FAILED(r))
            return r;
        if (nv_mpa_hdr_parse(h, w))
            return 0;
        memmove(w, w + 1, 3);
    }
    return 0x80000018;
}

int nv_mpa_sync_back(NvMpaSrc *s, int n, NvMpaHdr *h) __asm__("FUN_080f0de0");
int nv_mpa_sync_back(NvMpaSrc *s, int n, NvMpaHdr *h)
{
    unsigned char w[4] = { 0 };
    unsigned long long pos;
    unsigned long long got;
    nv_ev_tell(s->ev, &pos);
    while (n-- && --pos != ~0ULL) {
        int r = nv_ev_read_at(s->ev, pos, w, 1, &got);
        if (NV_FAILED(r))
            return r;
        if (nv_mpa_hdr_parse(h, w))
            return 0;
        memmove(w + 1, w, 3);
    }
    return 0x80000018;
}

int nv_mpa_prev(NvMpaSrc *s, int n, NvMpaHdr *h) __asm__("FUN_080f0ee0");
int nv_mpa_prev(NvMpaSrc *s, int n, NvMpaHdr *h)
{
    unsigned long long pos = 0;
    nv_ev_tell(s->ev, &pos);
    if (__builtin_expect(pos <= h->x1c, 0))
        return 0x8000001c;
    pos -= h->x1c;
    int r = nv_ev_seek(s->ev, pos);
    if (NV_FAILED(r))
        return r;
    unsigned long long cur = 0;
    r = nv_mpa_sync(s, 0x8000, h);
    if (NV_FAILED(r))
        return r;
    nv_ev_tell(s->ev, &cur);
    cur -= 4;
    if (cur > pos + h->x1c) {
        long long p = pos - 2 * h->x1c;
        if (p >= 0)
            r = nv_ev_seek(s->ev, p);
        else
            r = nv_ev_seek(s->ev, 0);
        if (NV_FAILED(r))
            return r;
        s->xf4++;
        return 0;
    }
    r = nv_ev_seek(s->ev, pos);
    if (NV_FAILED(r))
        return r;
    return 0;
}
