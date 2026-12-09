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

static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

int nv_stream_rd_line(NvStream *s, char *buf, int size) __asm__("FUN_08173640");
int nv_stream_rd_line(NvStream *s, char *buf, int size)
{
    if (!buf)
        return 0x8000000e;
    *buf = 0;
    if (size <= 0)
        return 0x8000000f;
    char *d = buf;
    bool any = false;
    char c;
    while (--size != 0 && NV_SUCCEEDED(s->vt->rd_s8(s, &c))) {
        any = true;
        if (c != '\r' && c != '\n') {
            *d++ = c;
            continue;
        }
        if (c == '\r' && NV_SUCCEEDED(s->vt->rd_s8(s, &c)) && c != '\n') {
            int off = *(int *)((char *)s->vt - 148);
            NvFileBaseVt *bv = *(NvFileBaseVt **)((char *)s + off);
            bv->seek((NvFileBase *)((char *)s + off), -1, 2);
        }
        break;
    }
    *d = 0;
    if (any)
        return 0;
    return 0x8000000a;
}
