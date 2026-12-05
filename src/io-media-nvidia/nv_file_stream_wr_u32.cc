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

static inline unsigned sw32(unsigned v)
{
    return v << 24 | (v << 8 & 0xff0000) | (v >> 8 & 0xff00) | v >> 24;
}

int nv_stream_wr_u32(NvStream *s, const unsigned *p) __asm__("FUN_08173800");
int nv_stream_wr_u32(NvStream *s, const unsigned *p)
{
    unsigned v;
    int r;
    long long n = 4;
    if (s->swap) {
        v = sw32(*p);
        r = s->vt->write(s, &v, &n);
    } else
        r = s->vt->write(s, p, &n);
    if (r < 0)
        return r;
    return 0;
}
