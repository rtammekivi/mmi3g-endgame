/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

struct NvLpcmInfo {
    int channels;
    int bits;
    int bytes;
    int rate;
};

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
    int LpcmInfo(NvLpcmInfo *o) __asm__("FUN_08127360");
};

int NvMpegPsStreamParser:: LpcmInfo(NvLpcmInfo *o)
{
    unsigned char b = 0;
    int r = Peek8(hdrlen + 5, &b);
    if (!NV_SUCCEEDED(r))
        return r;
    switch (b & 0xc0) {
    case 0x00: o->bits = 16; break;
    case 0x40: o->bits = 20; break;
    case 0x80: o->bits = 24; break;
    default: o->bits = 0; break;
    }
    switch (b & 0x30) {
    case 0x00: o->rate = 48000; break;
    case 0x10: o->rate = 96000; break;
    default: o->rate = 0; break;
    }
    o->channels = (b & 7) + 1;
    o->bytes = (o->bits - 1) / 8 + 1;
    return r;
}
