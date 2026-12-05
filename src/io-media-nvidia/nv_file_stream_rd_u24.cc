/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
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

int nv_stream_rd_u24(NvStream *s, unsigned *p) __asm__("FUN_081732e0");
int nv_stream_rd_u24(NvStream *s, unsigned *p)
{
    struct { unsigned char b[4]; int lo; union { int v; char c; } hi; } l;
    l.lo = 3;
    l.hi.v = 0;
    unsigned char *b = l.b;
    int r = s->vt->read(s, b, (long long *)&l.lo);
    if (r < 0)
        return r;
    if (s->swap)
        *p = (b[0] << 16) | (b[1] << 8) | b[2];
    else
        *p = b[0] | (b[1] << 8) | (b[2] << 16);
    return 0;
}
