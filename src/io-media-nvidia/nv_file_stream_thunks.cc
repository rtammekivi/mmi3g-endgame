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

int nv_sf_m_2f80(char *p, int a, int b, int c) __asm__("FUN_08172f80");
int nv_sf_m_30c0(char *p, int a, int b, int c) __asm__("FUN_081730c0");
int nv_stream_set_order(NvStream *s, int order) __asm__("FUN_08173200");
int nv_stream_rd_u8(NvStream *s, unsigned char *p) __asm__("FUN_08173220");
int nv_stream_rd_s8(NvStream *s, char *p) __asm__("FUN_08173240");
int nv_stream_rd_u16(NvStream *s, unsigned short *p) __asm__("FUN_08173260");
int nv_stream_rd_s16(NvStream *s, short *p) __asm__("FUN_081732c0");
int nv_stream_rd_u24(NvStream *s, unsigned *p) __asm__("FUN_081732e0");
int nv_stream_rd_s24(NvStream *s, int *p) __asm__("FUN_08173360");
int nv_stream_rd_u32(NvStream *s, unsigned *p) __asm__("FUN_08173380");
int nv_stream_rd_s32(NvStream *s, int *p) __asm__("FUN_081733e0");
int nv_stream_rd_u64(NvStream *s, unsigned long long *p) __asm__("FUN_08173400");
int nv_stream_rd_s64(NvStream *s, long long *p) __asm__("FUN_08173500");
int nv_stream_rd_f32(NvStream *s, float *p) __asm__("FUN_08173520");
int nv_stream_rd_str(NvStream *s, char *buf, int size) __asm__("FUN_081735a0");
int nv_stream_rd_line(NvStream *s, char *buf, int size) __asm__("FUN_08173640");
int nv_stream_wr_u8(NvStream *s, const unsigned char *p) __asm__("FUN_08173740");
int nv_stream_wr_s8(NvStream *s, const char *p) __asm__("FUN_08173760");
int nv_stream_wr_u16(NvStream *s, const unsigned short *p) __asm__("FUN_08173780");
int nv_stream_wr_s16(NvStream *s, const short *p) __asm__("FUN_081737e0");
int nv_stream_wr_u32(NvStream *s, const unsigned *p) __asm__("FUN_08173800");
int nv_stream_wr_s32(NvStream *s, const int *p) __asm__("FUN_08173880");
int nv_stream_wr_u64(NvStream *s, const unsigned long long *p) __asm__("FUN_081738a0");
int nv_stream_wr_s64(NvStream *s, const long long *p) __asm__("FUN_081739c0");
int nv_stream_wr_f32(NvStream *s, const float *p) __asm__("FUN_081739e0");
int nv_stream_wr_str(NvStream *s, const char *str) __asm__("FUN_08173a60");
int nv_stream_wr_line(NvStream *s, const char *str) __asm__("FUN_08173aa0");

int nv_stream_read(NvStream *s, void *buf, long long *n) __asm__("FUN_08173b20");
int nv_stream_read(NvStream *s, void *buf, long long *n)
{
    int off = *(int *)((char *)s->vt - 148);
    NvFileBaseVt *vt = *(NvFileBaseVt **)((char *)s + off);
    return vt->read((NvFileBase *)((char *)s + off), *n, buf, n);
}

int nv_stream_write(NvStream *s, const void *buf, long long *n) __asm__("FUN_08173b60");
int nv_stream_write(NvStream *s, const void *buf, long long *n)
{
    int off = *(int *)((char *)s->vt - 148);
    NvFileBaseVt *vt = *(NvFileBaseVt **)((char *)s + off);
    return vt->write((NvFileBase *)((char *)s + off), *n, buf, n);
}

int th_08173ba0(char *p, int a, int b, int c)
{
    return nv_sf_m_2f80(p + *(int *)(*(char **)p - 20), a, b, c);
}

int th_08173bc0(char *p, int a, int b, int c)
{
    return nv_sf_m_30c0(p + *(int *)(*(char **)p - 20), a, b, c);
}

int th_08173be0(char *p, int a, int b, int c)
{
    return ((int (*)(char *, int, int, int))nv_stream_set_order)(p + *(int *)(*(char **)p - 40), a, b, c);
}

int th_08173c00(char *p, int a, int b, int c)
{
    return ((int (*)(char *, int, int, int))nv_stream_rd_u8)(p + *(int *)(*(char **)p - 48), a, b, c);
}

int th_08173c20(char *p, int a, int b, int c)
{
    return ((int (*)(char *, int, int, int))nv_stream_rd_s8)(p + *(int *)(*(char **)p - 52), a, b, c);
}

int th_08173c40(char *p, int a, int b, int c)
{
    return ((int (*)(char *, int, int, int))nv_stream_rd_u16)(p + *(int *)(*(char **)p - 56), a, b, c);
}

int th_08173c60(char *p, int a, int b, int c)
{
    return ((int (*)(char *, int, int, int))nv_stream_rd_s16)(p + *(int *)(*(char **)p - 60), a, b, c);
}

int th_08173c80(char *p, int a, int b, int c)
{
    return ((int (*)(char *, int, int, int))nv_stream_rd_u24)(p + *(int *)(*(char **)p - 64), a, b, c);
}

int th_08173ca0(char *p, int a, int b, int c)
{
    return ((int (*)(char *, int, int, int))nv_stream_rd_s24)(p + *(int *)(*(char **)p - 68), a, b, c);
}

int th_08173cc0(char *p, int a, int b, int c)
{
    return ((int (*)(char *, int, int, int))nv_stream_rd_u32)(p + *(int *)(*(char **)p - 72), a, b, c);
}

int th_08173ce0(char *p, int a, int b, int c)
{
    return ((int (*)(char *, int, int, int))nv_stream_rd_s32)(p + *(int *)(*(char **)p - 76), a, b, c);
}

int th_08173d00(char *p, int a, int b, int c)
{
    return ((int (*)(char *, int, int, int))nv_stream_rd_u64)(p + *(int *)(*(char **)p - 80), a, b, c);
}

int th_08173d20(char *p, int a, int b, int c)
{
    return ((int (*)(char *, int, int, int))nv_stream_rd_s64)(p + *(int *)(*(char **)p - 84), a, b, c);
}

int th_08173d40(char *p, int a, int b, int c)
{
    return ((int (*)(char *, int, int, int))nv_stream_rd_f32)(p + *(int *)(*(char **)p - 88), a, b, c);
}

int th_08173d60(char *p, int a, int b, int c)
{
    return ((int (*)(char *, int, int, int))nv_stream_rd_str)(p + *(int *)(*(char **)p - 92), a, b, c);
}

int th_08173d80(char *p, int a, int b, int c)
{
    return ((int (*)(char *, int, int, int))nv_stream_rd_line)(p + *(int *)(*(char **)p - 96), a, b, c);
}

int th_08173da0(char *p, int a, int b, int c)
{
    return ((int (*)(char *, int, int, int))nv_stream_wr_u8)(p + *(int *)(*(char **)p - 104), a, b, c);
}

int th_08173dc0(char *p, int a, int b, int c)
{
    return ((int (*)(char *, int, int, int))nv_stream_wr_s8)(p + *(int *)(*(char **)p - 120), a, b, c);
}

int th_08173de0(char *p, int a, int b, int c)
{
    return ((int (*)(char *, int, int, int))nv_stream_wr_u16)(p + *(int *)(*(char **)p - 108), a, b, c);
}

int th_08173e00(char *p, int a, int b, int c)
{
    return ((int (*)(char *, int, int, int))nv_stream_wr_s16)(p + *(int *)(*(char **)p - 124), a, b, c);
}

int th_08173e20(char *p, int a, int b, int c)
{
    return ((int (*)(char *, int, int, int))nv_stream_wr_u32)(p + *(int *)(*(char **)p - 112), a, b, c);
}

int th_08173e40(char *p, int a, int b, int c)
{
    return ((int (*)(char *, int, int, int))nv_stream_wr_s32)(p + *(int *)(*(char **)p - 128), a, b, c);
}

int th_08173e60(char *p, int a, int b, int c)
{
    return ((int (*)(char *, int, int, int))nv_stream_wr_u64)(p + *(int *)(*(char **)p - 116), a, b, c);
}

int th_08173e80(char *p, int a, int b, int c)
{
    return ((int (*)(char *, int, int, int))nv_stream_wr_s64)(p + *(int *)(*(char **)p - 132), a, b, c);
}

int th_08173ea0(char *p, int a, int b, int c)
{
    return ((int (*)(char *, int, int, int))nv_stream_wr_f32)(p + *(int *)(*(char **)p - 136), a, b, c);
}

int th_08173ec0(char *p, int a, int b, int c)
{
    return ((int (*)(char *, int, int, int))nv_stream_wr_str)(p + *(int *)(*(char **)p - 140), a, b, c);
}

int th_08173ee0(char *p, int a, int b, int c)
{
    return ((int (*)(char *, int, int, int))nv_stream_wr_line)(p + *(int *)(*(char **)p - 144), a, b, c);
}
