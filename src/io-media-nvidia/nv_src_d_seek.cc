/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
struct NvSrcFmt {
    char pad0[8];
    int x8;
    int x12;
    int x16;
    unsigned rate;
    unsigned start;
    unsigned size;
    unsigned block;
};

struct NvSrcD {
    void *vt;
    char pad4[0xa4];
    char ev[0x14];
    NvSrcFmt fmt;
    int seek(long long t, long long *out) __asm__("FUN_080e50a0");
};

int nv_ev_seek(void *e, unsigned long long pos) __asm__("FUN_0819bca0");

int NvSrcD:: seek(long long t, long long *out)
{
    long long blk = t * fmt.rate / 90000;
    unsigned long long pos = fmt.start + blk * fmt.block;
    if (pos >= fmt.size)
        return (int)0x8000000f;
    int r = nv_ev_seek(ev, pos);
    if (r < 0)
        return r;
    *out = t;
    return 0;
}
