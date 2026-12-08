/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 */
extern "C" void *memset(void *d, int c, unsigned int n);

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

    int Init() __asm__("FUN_081252e0");
};

int NvMpegPsStreamParser:: Init()
{
    mode = 0;
    state = 1;
    x84 = 0;
    remain = 0;
    x76 = 0;
    cur = 0;
    end = 0;
    start = 0;
    buf = 0;
    x64 = 0;
    size = 0;
    x0e8 = 0;
    pkt = 0;
    cnt = 0;
    x140 = 0;
    memset(local, 0, sizeof(local));
    need = 6;
    len = 0;
    x138 = 0;
    hdrlen = 0;
    pos = NV_TIME_INVALID;
    x12c = 0;
    x14c = 0;
    x154 = 0;
    x160 = 0;
    x0 = 0;
    x174 = 0;
    x17c = 0;
    code = 0;
    x184 = 0;
    x128 = 0;
    x134 = 0;
    x0ec = 0;
    misses = 0;
    x118 = 0;
    x144 = 0;
    x148 = 0;
    x15c = 0;
    x168 = 0;
    limit = 0;
    for (unsigned char i = 0; i < 3; i++) {
        en[i] = i != 2;
        x0f0[i] = 1;
        id0[i] = 0xff;
        id1[i] = 0xff;
        x0fc[i] = 0;
        id2[i] = 0xff;
    }
    x12 = 12;
    x16 = 9;
    x20 = 13;
    return 0;
}
