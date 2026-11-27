/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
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

static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

int nv_stream_rd_u16(NvStream *s, unsigned short *p) __asm__("FUN_08173260");
int nv_stream_rd_u16(NvStream *s, unsigned short *p)
{
    long long n = 2;
    int r = s->vt->read(s, p, &n);
    if (r < 0)
        return r;
    if (s->swap)
        *p = (*p << 8) | (*p >> 8);
    return 0;
}

int nv_stream_rd_u24(NvStream *s, unsigned *p) __asm__("FUN_081732e0");
int nv_stream_rd_u24(NvStream *s, unsigned *p)
{
    unsigned char b[4];
    long long n = 3;
    int r = s->vt->read(s, b, &n);
    if (r < 0)
        return r;
    if (s->swap)
        *p = (b[0] << 16) | (b[1] << 8) | b[2];
    else
        *p = b[0] | (b[1] << 8) | (b[2] << 16);
    return 0;
}

int nv_stream_rd_u32(NvStream *s, unsigned *p) __asm__("FUN_08173380");
int nv_stream_rd_u32(NvStream *s, unsigned *p)
{
    long long n = 4;
    int r = s->vt->read(s, p, &n);
    if (r < 0)
        return r;
    if (s->swap) {
        unsigned v = *p;
        *p = (v << 24) | ((v & 0xff00) << 8) | ((v >> 8) & 0xff00) | (v >> 24);
    }
    return 0;
}

int nv_stream_rd_u64(NvStream *s, unsigned long long *p) __asm__("FUN_08173400");
int nv_stream_rd_u64(NvStream *s, unsigned long long *p)
{
    long long n = 8;
    int r = s->vt->read(s, p, &n);
    if (r < 0)
        return r;
    if (s->swap) {
        unsigned long long v = *p;
        *p = (v << 56) | ((v & 0xff00ULL) << 40) | ((v & 0xff0000ULL) << 24) | ((v & 0xff000000ULL) << 8)
            | ((v >> 8) & 0xff000000ULL) | ((v >> 24) & 0xff0000ULL) | ((v >> 40) & 0xff00ULL) | (v >> 56);
    }
    return 0;
}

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
        d[0] = b[3];
        d[1] = b[2];
        d[2] = b[1];
        d[3] = b[0];
    } else {
        int r = s->vt->read(s, p, &n);
        if (r < 0)
            return r;
    }
    return 0;
}

int nv_stream_rd_str(NvStream *s, char *buf, int size) __asm__("FUN_081735a0");
int nv_stream_rd_str(NvStream *s, char *buf, int size)
{
    if (!buf)
        return 0x8000000e;
    *buf = 0;
    char *d = buf;
    if (size <= 0)
        return 0x8000000f;
    for (;;) {
        if (--size == 0)
            break;
        char c;
        if (!NV_SUCCEEDED(s->vt->rd_s8(s, &c)))
            break;
        if (c == 0)
            break;
        *d++ = c;
    }
    *d = 0;
    if (*buf == 0)
        return 0x8000000a;
    return 0;
}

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
    for (;;) {
        if (--size == 0)
            break;
        char c;
        if (!NV_SUCCEEDED(s->vt->rd_s8(s, &c)))
            break;
        any = true;
        if (c != '\r' && c != '\n') {
            *d++ = c;
            continue;
        }
        if (c == '\r' && NV_SUCCEEDED(s->vt->rd_s8(s, &c)) && c != '\n') {
            NvFileBase *b = (NvFileBase *)((char *)s + *(int *)((char *)s->vt - 148));
            b->vt->seek(b, -1, 2);
        }
        break;
    }
    *d = 0;
    if (any)
        return 0;
    return 0x8000000a;
}

int nv_stream_wr_u16(NvStream *s, const unsigned short *p) __asm__("FUN_08173780");
int nv_stream_wr_u16(NvStream *s, const unsigned short *p)
{
    unsigned short v;
    int r;
    long long n = 2;
    if (s->swap) {
        v = (*p << 8) | (*p >> 8);
        r = s->vt->write(s, &v, &n);
    } else
        r = s->vt->write(s, p, &n);
    if (r < 0)
        return r;
    return 0;
}

int nv_stream_wr_u32(NvStream *s, const unsigned *p) __asm__("FUN_08173800");
int nv_stream_wr_u32(NvStream *s, const unsigned *p)
{
    unsigned v;
    int r;
    long long n = 4;
    if (s->swap) {
        unsigned x = *p;
        v = (x << 24) | ((x & 0xff00) << 8) | ((x >> 8) & 0xff00) | (x >> 24);
        r = s->vt->write(s, &v, &n);
    } else
        r = s->vt->write(s, p, &n);
    if (r < 0)
        return r;
    return 0;
}

int nv_stream_wr_u64(NvStream *s, const unsigned long long *p) __asm__("FUN_081738a0");
int nv_stream_wr_u64(NvStream *s, const unsigned long long *p)
{
    unsigned long long v;
    int r;
    long long n = 8;
    if (s->swap) {
        unsigned long long x = *p;
        v = (x << 56) | ((x & 0xff00ULL) << 40) | ((x & 0xff0000ULL) << 24) | ((x & 0xff000000ULL) << 8)
            | ((x >> 8) & 0xff000000ULL) | ((x >> 24) & 0xff0000ULL) | ((x >> 40) & 0xff00ULL) | (x >> 56);
        r = s->vt->write(s, &v, &n);
    } else
        r = s->vt->write(s, p, &n);
    if (r < 0)
        return r;
    return 0;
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
