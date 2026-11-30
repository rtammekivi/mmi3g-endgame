/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvFileBase;
struct NvFileBaseVt {
    void *v0[5];
    int (*seek)(NvFileBase *f, long long off, int whence);
    void *v6[3];
    int (*read)(NvFileBase *f, long long n, void *buf, long long *got);
    void *v10[13];
    int (*write)(NvFileBase *f, long long n, const void *buf, long long *done);
};
struct NvFileBase {
    NvFileBaseVt *vt;
};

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

int nv_stream_set_order(NvStream *s, int order) __asm__("FUN_08173200");
int nv_stream_set_order(NvStream *s, int order)
{
    s->order = order;
    s->swap = order != s->native;
    return 0;
}

int nv_stream_rd_u8(NvStream *s, unsigned char *p) __asm__("FUN_08173220");
int nv_stream_rd_u8(NvStream *s, unsigned char *p)
{
    long long n = 1;
    return s->vt->read(s, p, &n);
}

int nv_stream_rd_s8(NvStream *s, char *p) __asm__("FUN_08173240");
int nv_stream_rd_s8(NvStream *s, char *p)
{
    long long n = 1;
    return s->vt->read(s, p, &n);
}

int nv_stream_rd_u16(NvStream *s, unsigned short *p) __asm__("FUN_08173260");
int nv_stream_rd_u16(NvStream *s, unsigned short *p)
{
    union { long long v; int w[2]; } n;
    n.w[0] = 2;
    n.w[1] = 0;
    int r = s->vt->read(s, p, &n.v);
    if (r < 0)
        return r;
    if (s->swap)
        *p = (*p << 8) | (*p >> 8);
    return 0;
}
