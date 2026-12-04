/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-regmove -fno-expensive-optimizations */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c memcpy=0x0804524c memset=0x08045954 */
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
void *memcpy(void *d, const void *s, unsigned int n);
void *memset(void *d, int c, unsigned int n);
}

__asm__(".set __divdi3, FUN_08045630");

void nv_ps_trace_tcf(void) __asm__("FUN_08128520");
void nv_trace_nop(struct nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");

extern const char s_skipped[] __asm__("s_082b24e4");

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

static inline bool NV_FAILED(int r) { return r < 0; }
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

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
    int Skip() __asm__("FUN_081260a0");
    int Deliver(char *p, unsigned n) __asm__("FUN_08126160");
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

int NvMpegPsStreamParser:: Deliver(char *p, unsigned n)
{
    unsigned used;

    if (n && cnt && (unsigned)(p - local) + n >= cnt) {
        n = (p - local) + n - cnt;
        p = buf;
        start = buf;
        if (cur >= local && cur < local + cnt)
            cur = buf;
        end = buf + size;
        cnt = 0;
    }
    if (__builtin_expect(p + n > end, 1)) {
        used = end - p;
        need = p + n - end;
        state = 4;
        remain = n - used;
    } else {
        used = n;
        remain = 0;
    }
    if (cur < p + used)
        cur = p + used;
    return remain ? 3 : 0;
}
