/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
#define NV_FAILED(r) ((unsigned)(r) >> 31)
#define NV_SUCCEEDED(r) __builtin_expect(~(unsigned)(r) >> 31, 1)

struct NvVideoSeqInfo {
    unsigned width;
    unsigned height;
    float aspect;
    float fps;
    unsigned bitrate;
};

struct NvAudioInfo {
    int channels;
    int bits;
    int bytes;
    int rate;
    int bitrate;
};

struct NvPsOwner;
struct NvPsOwnerVt {
    int (*begin)(NvPsOwner *s, int id, unsigned n, int *ok);
    int (*base)(NvPsOwner *s, long long *t);
    void *v2;
    int (*audio)(NvPsOwner *s, int a, int fmt, NvAudioInfo *info);
    int (*video)(NvPsOwner *s, int a, unsigned limit, bool mpeg2, NvVideoSeqInfo *info);
    void *v5;
    int (*video_mask)(NvPsOwner *s, int mask);
    int (*sub_mask)(NvPsOwner *s, int mask);
    int (*audio_mask)(NvPsOwner *s, int mask);
    int (*stream)(NvPsOwner *s, long long pos, unsigned limit, int a, int b);
    void *v10;
    int (*error)(NvPsOwner *s, int code);
};
struct NvPsOwner {
    NvPsOwnerVt *vt;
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
    NvPsOwner *owner;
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
    unsigned x168;
    long long pos;
    long long x174;
    long long x17c;
    long long x184;

    int Sync() __asm__("FUN_081255c0");
    int Parse() __asm__("FUN_08125820");
    int Find() __asm__("FUN_08128560");
    int PackHeader() __asm__("FUN_08128720");
    int SystemHeader() __asm__("FUN_08128c40");
    void Read32(char *p, unsigned *v)
    {
        if (__builtin_expect(p + 4 > end, 0))
            { need = p + 4 - end; }
        else
            { *v = (unsigned char)p[0] << 24 | (unsigned char)p[1] << 16 | (unsigned char)p[2] << 8 | (unsigned char)p[3]; }
    }
    int SeqHeader(unsigned off, unsigned limit, NvVideoSeqInfo *o) __asm__("FUN_08128ce0");
};

int NvMpegPsStreamParser:: Parse()
{
    register int pin_d0 __asm__ ("r0");
    register int pin_d1 __asm__ ("r3");
    register int pin_d2 __asm__ ("r2");
    register int pin_d3 __asm__ ("r8");
    register int pin_d4 __asm__ ("r11");
    register int pin_d5 __asm__ ("r11");
    NvVideoSeqInfo vinfo;
    NvAudioInfo ainfo;
    int r;

    if (end - cur > 188 && cur[0] == 0x47 && cur[188] == 0x47) {
        owner->vt->error(owner, 0x8000001b);
        __asm__ volatile ("" : "=r" (pin_d0));
        __asm__ volatile ("" : "=r" (pin_d4));
        return 0x8000000a;
    }
    r = Sync();
    __asm__ volatile ("" : "=r" (pin_d1));
    if (!NV_SUCCEEDED(r)) {
        __asm__ ("" : : "r" (pin_d4));
        x0 += end - start;
        __asm__ ("" : : "r" (pin_d0));
        cur = start;
        end = start;
        __asm__ ("" : : "r" (pin_d1));
        return 0;
    }
    if (code == 0x1ba) {
        x144 = 1;
        if (NV_FAILED(PackHeader()))
            { return 0; }
        __asm__ volatile ("" : "=r" (pin_d3));
        if (NV_FAILED(Find()))
            { return 0; }
    }
    x140 = 0;
    __asm__ ("" : : "r" (pin_d3));
    switch (code) {
    case 0x1ba:
        x144 = 1;
        PackHeader();
        break;
    case 0x1bb:
        r = SystemHeader();
        if (r == (int)0x80000013)
            { return 0; }
        __asm__ volatile ("" : "=r" (pin_d2));
        if (NV_FAILED(r))
            { return r; }
        mode = 1;
        x144 = 1;
        break;
    case 0x1bd:
    case 0x1c0: case 0x1c1: case 0x1c2: case 0x1c3: case 0x1c4: case 0x1c5: case 0x1c6: case 0x1c7:
    case 0x1d0: case 0x1d1: case 0x1d2: case 0x1d3: case 0x1d4: case 0x1d5: case 0x1d6: case 0x1d7:
        mode = 1;
        if (x144 == 1)
            { break; }
        x140 = code & 7;
        owner->vt->audio_mask(owner, 0xffff);
        __asm__ volatile ("" : "=r" (pin_d5));
        owner->vt->sub_mask(owner, 0xffff);
        __asm__ ("" : : "r" (pin_d2));
        x12 = 15;
        __asm__ ("" : : "r" (pin_d5));
        x20 = 15;
        { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
        Read32(cur + 8, &x168);
        *(volatile __typeof__(x144) *)&x144 = 4;
        *(long *)&state = (long)(9);
        limit = x168 * 400;
        x168 = (x168 >> 14) & 0x3ffff;
        x160 = 0;
        x174 = 0;
        if (NV_FAILED(owner->vt->base(owner, &x17c)))
            { x17c = 0; }
        ainfo.bitrate = limit;
        owner->vt->stream(owner, x0, limit, 0, 1);
        x0e8 = 1;
        owner->vt->audio(owner, x140, 2, &ainfo);
        { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
        break;
    case 0x1b3:
    case 0x1e0:
        mode = 1;
        if (x144 == 1)
            { break; }
        owner->vt->video_mask(owner, 0xffff);
        owner->vt->sub_mask(owner, 0xffff);
        x16 = 15;
        x12 = 11;
        x20 = 15;
        SeqHeader(0, 0x80, &vinfo);
        { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
        x144 = 3;
        state = 8;
        x168 = vinfo.bitrate;
        limit = vinfo.bitrate * 400;
        x160 = 0;
        x174 = 0;
        if (NV_FAILED(owner->vt->base(owner, &x17c)))
            { x17c = 0; }
        owner->vt->stream(owner, x0, limit, 0, 1);
        { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
        x0e8 = 1;
        owner->vt->video(owner, x140, limit, 1, &vinfo);
        break;
    }
    x0 += cur - start;
    if (mode && !x0e8) {
        owner->vt->stream(owner, x0, limit, x84, x144 != 1);
        x0e8 = 1;
    }
    return 0;
}
