/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-if-conversion */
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

__asm__(".set __divdi3, FUN_08045630");
__asm__(".set __udivdi3, FUN_08045bac");

void nv_ps_trace_tcf(void) __asm__("FUN_08128520");
void nv_trace_nop(struct nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");

extern const char s_scr[] __asm__("s_082b294c");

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

struct NvPsOwner;
struct NvPsOwnerVt {
    void *v0;
    int (*pos)(NvPsOwner *s, long long *t);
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
    unsigned long long fileoff;
    int x64;
    int state;
    unsigned remain;
    unsigned x76;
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
    unsigned x15c;
    long long x160;
    int x168;
    long long pos;
    long long x174;
    long long x17c;
    unsigned long long x184;

    int Mpeg1Header() __asm__("FUN_08129900");
    int Mpeg2Header() __asm__("FUN_08129bc0");
    int Pes(int priv) __asm__("FUN_08129120");
    long long ScrTime()
    {
        long long t = x14c * 100 / 9;
        return t >= x174 ? x17c + (t - x174) : 0;
    }
};

#define NV_PS_TIME(t) ((t) >= x174 ? x17c + ((t) - x174) : 0)

int NvMpegPsStreamParser:: Pes(int priv)
{
    int r;

    x128 = 0;
    x134 = 0;
    x12c = 0;
    x138 = 0;
    hdrlen = 0;
    x140 = 0;
    if (__builtin_expect(cur + 6 > end, 0)) {
        need = cur + 6 - end;
        return 0x80000013;
    }
    int k = 4;
    len = (unsigned char)cur[k] << 8 | (unsigned char)cur[5];
    if (len == 0)
        return 0;
    len += 6;
    if (__builtin_expect(x148 == 1, 0))
        r = Mpeg1Header();
    else if (__builtin_expect(x148 == 2, 1))
        r = Mpeg2Header();
    else
        return 0x8000000a;
    if (NV_FAILED(r)) {
        int ret = 0;
        if (!priv)
            ret = r;
        return ret;
    }
    nv_trace_nop(nv_trace_get(), 4, s_scr, (int)fileoff, (int)x14c, (int)(ScrTime() / 1000),
                 (int)(ScrTime() % 1000), x128 ? (const char *)0x082b2944 : (const char *)0x082b2948, (int)x12c,
                 x134 ? (const char *)0x082b2774 : (const char *)0x082b2948, (int)x138, (int)(x174 * 9 / 100),
                 (int)x154, (int)(x17c / 1000));
    if (fileoff <= x184 && x184 != 0) {
        if (fileoff == 0)
            x12c = 18000;
        else
            x12c = x184 / fileoff + 18000;
    } else {
        if (x128 && x17c == 0) {
            long long t;
            if (__builtin_expect(~(unsigned)owner->vt->pos(owner, &t) >> 31, 1)) {
                if (__builtin_expect(x174 == 0, 1)) {
                    long long s = x14c;
                    unsigned d = x15c;
                    if (s == 0)
                        if (d == 0 && x128 && x12c > 18000) {
                            s = x12c - 18000;
                            x154 = s;
                        }
                    x17c = 0;
                    long long v = s * 100 / 9;
                    long long q = d ? d / 27 : 0;
                    v += q;
                    if (v >= x174 && (v = x17c + (v - x174)) != 0)
                        x174 = v;
                    else
                        x174 = 1;
                    long long u = x12c * 100 / 9;
                    if (NV_PS_TIME(u))
                        x174 += 1;
                    x160 = 0;
                }
                if (t == 0)
                    x17c = 1;
                else
                    x17c = t;
                x184 = fileoff;
                return r;
            }
        }
        if (x128 && x17c != 0) {
            unsigned long long p = fileoff;
            if (x184 < p && x12c * 100 / 9 < x174 && x12c > 18000) {
                x154 = x12c - x14c - 18000;
                x174 = x17c;
                x14c += x154;
                x160 = ScrTime();
                x184 = p;
            }
        }
    }
    return r;
bad:
    return 0x8000000a;
}
