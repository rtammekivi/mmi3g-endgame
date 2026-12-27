/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
struct NvStream;
struct NvStreamVt {
    void *v0[11];
    int (*rd_s8)(NvStream *s, char *p);
    int (*rd_u16)(NvStream *s, unsigned short *p);
    void *v13;
    int (*rd_u24)(NvStream *s, unsigned *p);
    void *v15;
    int (*rd_u32)(NvStream *s, unsigned *p);
    void *v17;
    int (*rd_u64)(NvStream *s, unsigned long long *p);
    void *v19[6];
    int (*wr_u16)(NvStream *s, const unsigned short *p);
    int (*wr_u32)(NvStream *s, const unsigned *p);
    int (*wr_u64)(NvStream *s, const unsigned long long *p);
    void *v28[7];
    const char *(*eol)(NvStream *s);
    int (*read)(NvStream *s, void *buf, long long *n);
    int (*write)(NvStream *s, const void *buf, long long *n);
};
struct NvStream {
    NvStreamVt *vt;
    int x4;
    int swap;
    int native;
    int order;
};

static inline unsigned long long sw64(const unsigned long long *p)
{
    return (*p << 56) | ((*p & 0xff00ULL) << 40) | ((*p & 0xff0000ULL) << 24) | ((*p & 0xff000000ULL) << 8)
        | ((*p >> 8) & 0xff000000ULL) | ((*p >> 24) & 0xff0000ULL) | ((*p >> 40) & 0xff00ULL) | (*p >> 56);
}

int nv_stream_wr_u64(NvStream *s, const unsigned long long *p) __asm__("FUN_081738a0");
int nv_stream_wr_u64(NvStream *s, const unsigned long long *p)
{
    unsigned long long v;
    int r;
    long long n = 8;
    if (s->swap) {
        v = sw64(p);
        r = s->vt->write(s, &v, &n);
    } else
        r = s->vt->write(s, p, &n);
    if (r < 0)
        return r;
    return 0;
}
