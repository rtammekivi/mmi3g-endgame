/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

static const long long NV_TIME_INVALID = (long long)0x8000000000000000ULL;

struct NvPsOwner;
struct NvPsOwnerVt {
    void *v[11];
    int (*error)(NvPsOwner *s, int code);
    int (*position)(NvPsOwner *s, long long t);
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
    int x168;
    long long pos;
    long long x174;
    long long x17c;
    long long x184;

    int Open(NvPsOwner *s) __asm__("FUN_08125080");
    int Nop() __asm__("FUN_081250a0");
    int Enable(unsigned char idx, int on) __asm__("FUN_081250c0");
    int GetNeed(unsigned *out) __asm__("FUN_08125180");
    int Feed(char *b, unsigned n, unsigned *used, int a4, int a5, int a6, int a7) __asm__("FUN_08125200");
    int Init() __asm__("FUN_081252e0");
    void ResetTimes() __asm__("FUN_08125420");
    int SetPosition(long long t) __asm__("FUN_08125480");
    int Sync() __asm__("FUN_081255c0");
    int Parse() __asm__("FUN_08125820");
    int ParseBuffered() __asm__("FUN_08126560");
    int Find() __asm__("FUN_08128560");
    unsigned HeaderSize() { return x148 == 2 ? 9 : 7; }
    void SaveTail()
    {
        cnt = end - cur;
        if (cnt < 3 && end > start + 3)
            cnt = 3;
        memcpy(local, end - cnt, cnt);
        cur = end;
    }
};

void NvMpegPsStreamParser:: ResetTimes()
{
    x128 = 0;
    x12c = NV_TIME_INVALID;
    x14c = 1;
    x154 = 0;
    x15c = 0;
    x174 = 1;
    x17c = 0;
    x184 = 0;
}
