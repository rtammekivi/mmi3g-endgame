/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __divdi3_i4=0x08045630 __fpscr_values=0x0837a6b4 */
struct NvAc3Ctl;

struct NvAc3St {
    int x0[2];
    NvAc3Ctl *ctl;
    char ev[0x18];
    void *ptr;
    unsigned long long dur;
    int xac;
    volatile int xb0;
    int xb4;
    volatile int xb8;
};

struct NvAc3Fmt {
    unsigned rate;
    int x4;
    int x8;
};

struct NvAc3Base {
    void *vt;
    char pad4[0x44];
    volatile float speed;
    char pad4c[0x30];
};

struct NvAc3 : NvAc3Base, NvAc3St {
    char queue[0x68];
    char hdr[0x14];
    NvAc3Fmt fmt;
    int seek(long long t, long long *out) __asm__("FUN_081044e0");
    int set_speed(float f) __asm__("FUN_08104580");
};

long long __divdi3(long long a, long long b) __asm__("__divdi3_i4");
int nv_ev_seek(void *e, unsigned long long pos) __asm__("FUN_0819bca0");

int NvAc3:: seek(long long t, long long *out)
{
    long long pos = t * fmt.rate / 720000;
    NvAc3St *o = this;
    if (__builtin_expect((unsigned long long)pos < o->dur, 1)) {
        int r = nv_ev_seek(ev, pos);
        if (r < 0)
            return r;
        *out = t;
        return 0;
    }
    return 0x8000000f;
}

int NvAc3:: set_speed(float f)
{
    speed = f;
    if (f == 1.0) {
        xb0 = 0;
        xac = 0;
        xb8 = 1;
        xb4 = 1;
        return 0;
    }
    if (f == 0.0) {
        xb0 = 0;
        xac = 0;
        xb8 = 0;
        xb4 = 0;
        return 0;
    }
    xb8 = (unsigned)(fmt.x4 * 100) / 1536000;
    float sp = speed;
    if (sp > 0.0)
        xb0 = xb8 * ((unsigned)(sp + 0.99) - 1);
    else if (sp < 0.0)
        xb0 = xb8 * ((unsigned)(-sp + 0.99) + 1);
    xac = xb0;
    xb4 = xb8;
    return 0;
}
