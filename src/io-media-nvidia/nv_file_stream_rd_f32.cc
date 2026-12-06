/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */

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


int nv_stream_rd_f32(NvStream *s, float *p) __asm__("FUN_08173520");
int nv_stream_rd_f32(NvStream *s, float *p)
{
    unsigned char b[4];
    long long n = 4;
    if (s->swap) {
        int r = s->vt->read(s, b, &n);
        if (r < 0)
            return r;
        unsigned char *d = (unsigned char *)p;
        *d++ = b[3];
        *d++ = b[2];
        *d++ = b[1];
        *d = b[0];
    } else {
        int r = s->vt->read(s, p, &n);
        if (__builtin_expect(r < 0, 1))
            return r;
    }
    return 0;
}
