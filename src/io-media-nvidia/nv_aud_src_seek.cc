/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __divdi3_i4=0x08045630 */
static inline bool NV_FAILED(int r) { return r < 0; }

struct NvAudCtl;

struct NvAudSt {
    int x0[2];
    NvAudCtl *ctl;
    char ev[0x18];
    void *ptr;
    unsigned long long dur;
    long long pos;
    int xb4;
};

struct NvAudFmt {
    unsigned rate;
    int x4;
    int x8;
};

struct NvAudBase {
    void *vt;
    char pad4[0x78];
};

long long __divdi3(long long a, long long b) __asm__("__divdi3_i4");
int nv_ev_seek(void *e, unsigned long long pos) __asm__("FUN_0819bca0");

struct NvAud : NvAudBase, NvAudSt {
    char queue[0x68];
    char hdr[0x1c];
    NvAudFmt fmt;
    int seek(long long t, long long *out) __asm__("FUN_080f2b80");
};

int NvAud:: seek(long long t, long long *out)
{
    unsigned rate = fmt.rate;
    if (__builtin_expect(!rate, 0))
        return 0x8000000a;
    unsigned long long v = __divdi3(t * (long long)rate, 720000);
    if (__builtin_expect(v >= dur, 0))
        return 0x8000000f;
    int r = nv_ev_seek(ev, v);
    if (NV_FAILED(r))
        return r;
    pos = t;
    xb4 = 0;
    *out = t;
    return 0;
}
