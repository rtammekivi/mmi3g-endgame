/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static inline bool NV_FAILED(int r) { return r < 0; }
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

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

    int ReadPts(long long *out, unsigned off) __asm__("FUN_081297e0");
};

int NvMpegPsStreamParser:: ReadPts(long long *out, unsigned off)
{
    unsigned char *p = (unsigned char *)cur + off;
    if (__builtin_expect(p + 5 <= (unsigned char *)end, 1)) {
        if (__builtin_expect((p[0] & 1) == 0, 0) || (p[2] & 1) == 0 || (p[4] & 1) == 0)
            return 0x8000000a;
        long long t = (long long)(p[0] & 0x0e) << 29 | (long long)p[1] << 22 | (long long)(p[2] & 0xfe) << 14
                | (long long)p[3] << 7 | (unsigned long long)(p[4] & 0xfe) >> 1;
        if (p[0] & 8)
            t |= (long long)0xfffffffe00000000ULL;
        *out = t;
        return 0;
    }
    need = (char *)p - end + 5;
    return 0x80000013;
}
