/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern struct nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

extern "C" {
int atexit(void (*fn)(void));
void *_Znaj(unsigned int n);
}

void nv_ps_trace_tcf(void) __asm__("FUN_08128520");
void nv_trace_nop(struct nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");

extern const char s_flush[] __asm__("s_082b2520");

static inline struct nv_trace *nv_trace_get(void)
{
    if (__builtin_expect(nv_trace_guard == 0, 0)) {
        struct nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(nv_ps_trace_tcf);
    }
    return &nv_trace_obj;
}

static const long long NV_TIME_INVALID = (long long)0x8000000000000000ULL;

struct NvPsOwner;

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

    int Flush() __asm__("FUN_08126220");
    unsigned HeaderSize() { return x148 == 2 ? 9 : 7; }
    void ResetTimes()
    {
        x128 = 0;
        { int z_; __asm__ volatile ("" : "=z" (z_)); }
        x12c = NV_TIME_INVALID;
        x14c = 1;
        x154 = 0;
        x15c = 0;
        x174 = 1;
        x184 = 0;
        x17c = 0;
    }
};

int NvMpegPsStreamParser:: Flush()
{
    nv_trace *t = nv_trace_get();
    int &z = x64;
    nv_trace_nop(t, 4, s_flush);
    x0ec = 0;
    remain = 0;
    { int z_; __asm__ volatile ("" : "=z" (z_)); }
    x76 = 0;
    switch (x148) {
    case 1:
        need = 19;
        break;
    case 2:
        need = 23;
        break;
    case 0:
    default:
        need = HeaderSize();
        break;
    }
    cur = 0;
    cnt = 0;
    len = 0;
    z = 0;
    end = 0;
    start = 0;
    pkt = 0;
    buf = 0;
    size = 0;
    code = 0;
    x128 = 0;
    pos = NV_TIME_INVALID;
    x138 = 0;
    x134 = 0;
    x12c = 0;
    x14c = 0;
    for (unsigned i = 0; i < 3; i++)
        x0fc[i] = 1;
    if (x144 == 3) {
        state = 8;
        ResetTimes();
    } else if (x144 == 4) {
        ResetTimes();
        state = 9;
    } else {
        x14c = 0;
        state = 3;
    }
    return 0;
}
