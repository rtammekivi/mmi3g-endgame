/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static inline bool NV_FAILED(int r) { return r < 0; }
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

static inline void NvChk(int &r, int st)
{
    r = NV_FAILED(r) ? r : st;
}

struct NvMpegPsStreamParser {
    long long x0;
    unsigned limit;
    int x12;
    int x16;
    int x20;
    unsigned char id0[3];
    unsigned char id1[3];
    unsigned char id2[3];
    void *owner;
    unsigned need;
    char *buf;
    unsigned size;
    int x52;
    int x56;
    int x60;
    int x64;
    int state;
    unsigned remain;
    int x76;
    int mode;
    int x84;
    char *start;
    char *end;
    char *cur;
    char local[128];
    unsigned cnt;
    int x0e8;
    int x0ec;
    int x0f0[3];
    int x0fc[3];
    int en[3];
    unsigned misses;
    int x118;
    char *pkt;
    unsigned code;
    unsigned short len;
    unsigned char hdrlen;
    int x128;
    long long x12c;
    int x134;
    long long x138;
    int x140;
    int x144;
    int x148;

    int Peek8(unsigned off, unsigned char *v)
    {
        char *p = cur + off;
        if (p < end) {
            *v = *p;
            return 0;
        }
        need = p - end + 1;
        return 0x80000013;
    }
    int ReadPts(long long *out, unsigned off) __asm__("FUN_081297e0");
    int Peek16(unsigned off, unsigned short *v)
    {
        char *p = cur + off;
        if (p + 2 <= end) {
            *v = (unsigned char)p[0] << 8 | (unsigned char)p[1];
            return 0;
        }
        need = p - end + 2;
        return 0x80000013;
    }
    int Mpeg2Header() __asm__("FUN_08129bc0");
};

int NvMpegPsStreamParser:: Mpeg2Header()
{
    unsigned short flags;
    int r = Peek16(6, &flags);
    if (NV_SUCCEEDED(r) && __builtin_expect((flags & 0xc000) != 0x8000, 0))
        return 0x8000000a;
    NvChk(r, Peek8(8, &hdrlen));
    if (NV_FAILED(r))
        return r;
    hdrlen += 9;
    if (__builtin_expect(cur + hdrlen > end, 0)) {
        need = cur + hdrlen - end;
        return 0x80000013;
    }
    x128 = flags >> 7 & 1;
    if (x128) {
        NvChk(r, ReadPts(&x12c, 9));
        x134 = flags >> 6 & 1;
        if (x134)
            NvChk(r, ReadPts(&x138, 14));
        if (r < 0) {
            x128 = 0;
            x134 = 0;
        }
        return r;
    }
    return 0;
}
