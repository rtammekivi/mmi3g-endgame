/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: strlen=0x08045d20 */
extern "C" unsigned strlen(const char *s);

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

int nv_stream_wr_s64(NvStream *s, const long long *p) __asm__("FUN_081739c0");
int nv_stream_wr_s64(NvStream *s, const long long *p)
{
    return s->vt->wr_u64(s, (const unsigned long long *)p);
}

int nv_stream_wr_f32(NvStream *s, const float *p) __asm__("FUN_081739e0");
int nv_stream_wr_f32(NvStream *s, const float *p)
{
    unsigned char b[4];
    int r;
    long long n = 4;
    if (s->swap) {
        const unsigned char *q = (const unsigned char *)p;
        b[3] = *q++;
        b[2] = *q++;
        b[1] = *q++;
        b[0] = *q;
        r = s->vt->write(s, b, &n);
    } else
        r = s->vt->write(s, p, &n);
    if (r < 0)
        return r;
    return 0;
}

int nv_stream_wr_str(NvStream *s, const char *str) __asm__("FUN_08173a60");
int nv_stream_wr_str(NvStream *s, const char *str)
{
    long long n = strlen(str);
    return s->vt->write(s, str, &n);
}

int nv_stream_wr_line(NvStream *s, const char *str) __asm__("FUN_08173aa0");
int nv_stream_wr_line(NvStream *s, const char *str)
{
    long long n = strlen(str);
    int r = s->vt->write(s, str, &n);
    if (__builtin_expect(r >= 0, 0)) {
        const char *eol = s->vt->eol(s);
        n = strlen(eol);
        r = s->vt->write(s, eol, &n);
    }
    return r;
}
