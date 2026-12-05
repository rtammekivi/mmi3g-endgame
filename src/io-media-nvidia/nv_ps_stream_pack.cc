/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
__asm__(".set __divdi3, FUN_08045630");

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
    int code;
    unsigned short len;
    unsigned char hdrlen;
    int x128;
    long long x12c;
    int x134;
    long long x138;
    int x140;
    int x144;
    int x148;
    long long x14c;
    long long x154;
    int x15c;
    long long x160;
    int x168;
    long long pos;
    long long x174;
    long long x17c;
    long long x184;

    unsigned HeaderSize() { return x148 == 2 ? 9 : 7; }
    int ReadPts(long long *out, unsigned off) __asm__("FUN_081297e0");
    long long Rel(long long t) { return t >= x174 ? x17c + (t - x174) : 0; }
    long long Time(long long scr, unsigned ext)
    {
        long long t = scr * 100 / 9;
        long long e = ext ? ext / 27 : 0;
        return Rel(t + e);
    }
    int PackHeader() __asm__("FUN_08128720");
};

int NvMpegPsStreamParser:: PackHeader()
{
    if (__builtin_expect(code != 0x1ba, 0))
        return 0x8000000a;
    if (__builtin_expect(cur + 5 > end, 0)) {
        need = cur + 5 - end;
        return 0x80000013;
    }
    unsigned char *b = (unsigned char *)cur;
    if ((b[4] & 0xf0) == 0x20) {
        x148 = 1;
        char *p = cur + 12;
        if (__builtin_expect(p > end, 0)) {
            need = p - end + HeaderSize();
            return 0x80000013;
        }
        ReadPts(&x14c, 4);
        b = (unsigned char *)cur;
        x15c = 0;
        x168 = (b[9] & 0x7f) << 15 | b[10] << 7 | (b[11] & 0xfe) >> 1;
        if ((b[4] & 1) == 0 || (b[6] & 1) == 0 || (b[8] & 1) == 0 || (b[9] & 0x80) == 0 || (b[11] & 1) == 0)
            return 0x8000000a;
        cur = p;
    } else if ((b[4] & 0xc0) == 0x40) {
        x148 = 2;
        char *p = cur + 14;
        if (__builtin_expect(p > end, 0)) {
            need = p - end + HeaderSize();
            return 0x80000013;
        }
        p += b[13] & 7;
        if (__builtin_expect(p > end, 0)) {
            need = p - end + HeaderSize();
            return 0x80000013;
        }
        x14c = (unsigned long long)(b[4] & 0x38) << 27 | (unsigned long long)(b[4] & 3) << 28
            | (unsigned long long)b[5] << 20 | (unsigned long long)(b[6] & 0xf8) << 12
            | (unsigned long long)(b[6] & 3) << 13 | (unsigned long long)b[7] << 5
            | (unsigned long long)(b[8] & 0xf8) >> 3;
        if (b[4] & 0x20)
            x14c |= 0xfffffffe00000000LL;
        x15c = (b[8] & 3) << 7 | (b[9] & 0xfe) >> 1;
        x168 = b[10] << 14 | b[11] << 6 | (b[12] & 0xfc) >> 2;
        if ((b[4] & 4) == 0 || (b[6] & 4) == 0 || (b[8] & 4) == 0 || (b[9] & 1) == 0 || (b[12] & 3) != 3)
            return 0x8000000a;
        cur = p;
    }
    x14c += x154;
    if (x174 == 0 && (x14c || x15c)) {
        x17c = x174;
        long long t = Time(x14c, x15c);
        x17c = 0;
        if (t)
            x174 = t;
        else
            x174 = 1;
        x160 = 0;
    } else
        x160 = Time(x14c, x15c);
    limit = x168 * 400;
    x118 = 0;
    return 0;
}
