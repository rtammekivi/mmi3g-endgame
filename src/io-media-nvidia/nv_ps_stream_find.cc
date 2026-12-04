/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static inline bool NV_FAILED(int r) { return r < 0; }
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

static inline int NvChk(int &r, int st)
{
    r = NV_FAILED(r) ? r : st;
    return r;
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

    unsigned HeaderSize() { return x148 == 2 ? 9 : 7; }
    int Read32(unsigned *v)
    {
        char *p = cur;
        if (p + 4 <= end) {
            *v = p[0] << 24 | (unsigned char)p[1] << 16 | (unsigned char)p[2] << 8 | (unsigned char)p[3];
            return 0;
        }
        need = p - end + 4;
        return 0x80000013;
    }
    int Find() __asm__("FUN_08128560");
};

int NvMpegPsStreamParser:: Find()
{
    if (__builtin_expect(cur + HeaderSize() > end, 0)) {
        need = HeaderSize();
        return 0x80000013;
    }
    int r = 0;
    while (!NV_FAILED(NvChk(r, Read32(&code))) && code <= 1)
        cur++;
    if (NV_SUCCEEDED(r) && code > 0x1af && code <= 0x1ff) {
        pkt = cur;
        return 0;
    }
    if (code == 0)
        need = HeaderSize() - 2;
    else if (code == 1)
        need = HeaderSize() - 3;
    else {
        need = 64;
        if (r == (int)0x80000013)
            r = 0x8000000a;
    }
    pkt = 0;
    code = 0;
    return NV_FAILED(r) ? r : 0x8000000a;
}
