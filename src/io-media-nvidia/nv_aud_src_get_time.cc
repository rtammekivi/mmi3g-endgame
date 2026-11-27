/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __udivdi3_i4=0x08045bac */
struct NvAudCtl;

struct NvAudSt {
    int x0[2];
    NvAudCtl *ctl;
    char ev[0x18];
    void *ptr;
    unsigned long long dur;
    long long pos;
    int xb4;
    unsigned long long Dur() { return dur; }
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

struct NvAudTime {
    unsigned long long pos;
    int valid;
    int x12;
};

struct NvAud : NvAudBase, NvAudSt {
    char queue[0x68];
    char hdr[0x1c];
    NvAudFmt fmt;
    int get_time(NvAudTime *t) __asm__("FUN_080f2ac0");
};

int NvAud:: get_time(NvAudTime *t)
{
    unsigned rate = fmt.rate;
    if (__builtin_expect(rate != 0, 1)) {
        NvAudSt *o = this;
        t->pos = o->dur * 720000 / rate;
        t->valid = 1;
    } else {
        t->pos = 0;
        t->valid = rate;
    }
    t->x12 = 0;
    return 0;
}
