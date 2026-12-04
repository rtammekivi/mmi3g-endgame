/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static inline bool NV_FAILED(int r) { return r < 0; }

struct NvVideoSeqInfo {
    unsigned width;
    unsigned height;
    float aspect;
    float fps;
    unsigned bitrate;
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

    unsigned Read32(unsigned off, int *rc)
    {
        unsigned v;
        int r;
        unsigned char *p = (unsigned char *)cur + off;
        if (__builtin_expect(p + 4 <= (unsigned char *)end, 1)) {
            v = p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3];
            r = 0;
        } else {
            need = (char *)p - end + 4;
            r = 0x80000013;
        }
        *rc = NV_FAILED(*rc) ? *rc : r;
        return v;
    }
    void Read32(unsigned off, unsigned &v, int *rc)
    {
        int r;
        unsigned char *p = (unsigned char *)cur + off;
        if (__builtin_expect(p + 4 <= (unsigned char *)end, 1)) {
            v = p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3];
            r = 0;
        } else {
            need = (char *)p - end + 4;
            r = 0x80000013;
        }
        *rc = NV_FAILED(*rc) ? *rc : r;
    }
    int SeqHeader(unsigned off, unsigned limit, NvVideoSeqInfo *o) __asm__("FUN_08128ce0");
};

int NvMpegPsStreamParser::SeqHeader(unsigned off, unsigned limit, NvVideoSeqInfo *o)
{
    int rc = 0;
    for (;;) {
        if (off + 4 >= limit)
            return 1;
        if (Read32(off, &rc) == 0x1b3)
            break;
        off++;
    }
    unsigned w;
    Read32(off + 4, w, &rc);
    o->width = (w >> 20) & 0xfff;
    o->height = (w >> 8) & 0xfff;
    unsigned ar = (w >> 4) & 15;
    unsigned fr = w & 15;
    switch (ar) {
    case 1:
        o->aspect = (float)o->width / (float)o->height;
        break;
    case 3:
        o->aspect = 16.0f / 9.0f;
        break;
    case 4:
        o->aspect = 2.0f;
        break;
    case 2:
    default:
        o->aspect = 4.0f / 3.0f;
        break;
    }
    switch (fr) {
    case 1:
        o->fps = 24000.0f / 1001;
        break;
    case 2:
        o->fps = 24.0f;
        break;
    case 3:
        o->fps = 25.0f;
        break;
    case 4:
        o->fps = 30000.0f / 1001;
        break;
    case 5:
        o->fps = 30.0f;
        break;
    case 6:
        o->fps = 50.0f;
        break;
    case 7:
        o->fps = 60000.0f / 1001;
        break;
    case 8:
        o->fps = 60.0f;
        break;
    default:
        o->fps = 0.0f;
        break;
    }
    Read32(off + 8, w, &rc);
    o->bitrate = (w >> 14) & 0x3ffff;
    return rc;
}
