/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __udivdi3_i4=0x08045bac _ZNSs4_Rep11_S_terminalE=0x08380540 */
struct NvStr {
    struct Rep {
        static const char terminal __asm__("_ZNSs4_Rep11_S_terminalE");
        unsigned len;
        unsigned cap;
        int ref;
    };
    char *p;
    char *data() const { return p; }
    Rep *rep() const { return &((reinterpret_cast<Rep *>(data()))[-1]); }
    unsigned size() const { return rep()->len; }
    const char *c_str() const
    {
        unsigned n = size();
        data()[n] = Rep::terminal;
        return data();
    }
};

struct FqEv {
    int x[6];
    FqEv();
    ~FqEv();
    int length(const char *name, unsigned long long *v) __asm__("FUN_0819be60");
};
__asm__(".set _ZN4FqEvC1Ev, FUN_0819ab40\n"
        ".set _ZN4FqEvD1Ev, FUN_0819b1a0");

struct NvVq {
    char pad[0x298];
    NvStr name;
    int type;
    char pad2a0[0x2d8 - 0x2a0];
    int rate;
};

struct NvVqDur {
    long long t;
    int valid;
    int x;
};

int nv_vq_duration(NvVq *q, NvVqDur *out) __asm__("FUN_080e6740");
int nv_vq_duration(NvVq *const q, NvVqDur *out)
{
    if (q->type == 12) {
        FqEv ev;
        unsigned long long v;
        ev.length(q->name.c_str(), &v);
        unsigned long long t = v * 8 / q->rate * 90000;
        out->t = t;
        out->valid = 1;
        out->x = 0;
    } else {
        out->t = 0;
        out->valid = 0;
        out->x = 0;
    }
    return 0;
}
