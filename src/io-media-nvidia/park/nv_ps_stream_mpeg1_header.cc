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
    int Mpeg1Header() __asm__("FUN_08129900");
};

int NvMpegPsStreamParser:: Mpeg1Header()
{
    unsigned char b;
    int r = 0;
    unsigned char off = 6;
    unsigned char n = 0;
    __asm__ ("" : "+m" (n));
    for (;;) {
        r = Peek8(off, &b);
        __asm__ ("" : "+m" (r));
        if (__builtin_expect(!NV_SUCCEEDED(r) || !(b == 0xff && n <= 15), 0))
            break;
        off++;
        n++;
    }
    if (__builtin_expect(NV_FAILED(r), 0))
        return r;
    if ((b & 0xc0) == 0x40) {
        off += 2;
        NvChk(r, Peek8(off, &b));
    }
    if (__builtin_expect(NV_FAILED(r), 1))
        return r;
    x128 = 0;
    x134 = 0;
    if ((b & 0xf0) == 0x20) {
        NvChk(r, ReadPts(&x12c, off));
        if (NV_FAILED(r))
            return r;
        x128 = NV_SUCCEEDED(r);
        off += 5;
    } else if ((b & 0xf0) == 0x30) {
        NvChk(r, ReadPts(&x12c, off));
        if (NV_FAILED(r))
            return r;
        x128 = NV_SUCCEEDED(r);
        off += 5;
        NvChk(r, ReadPts(&x138, off));
        if (NV_FAILED(r))
            return r;
        x134 = NV_SUCCEEDED(r);
        off += 5;
    } else if (b == 0x0f)
        off++;
    if (NV_FAILED(r))
        return r;
    unsigned char c = 0;
    NvChk(r, Peek8(off - 1, &c));
    hdrlen = NV_SUCCEEDED(r) ? off : 0;
    return r;
}
