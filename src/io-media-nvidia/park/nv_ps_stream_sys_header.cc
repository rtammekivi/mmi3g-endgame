/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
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
    int SystemHeader() __asm__("FUN_08128c40");
};

int NvMpegPsStreamParser:: SystemHeader()
{
    if (__builtin_expect(code == 0x1bb, 1)) {
        unsigned char *p = (unsigned char *)cur;
        if (p + 6 <= (unsigned char *)end) {
            unsigned char *n = p + p[5] + 6;
            if (n <= (unsigned char *)end) {
                x84 = p[10] >> 1 & 1;
                cur = (char *)n;
                return 0;
            }
            need = (char *)n - end + HeaderSize();
            return 0x80000013;
        }
        need = (char *)p - end + HeaderSize() + 6;
        return 0x80000013;
    }
    return 0x8000000a;
}
