/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 */
__asm__(".set _ZTIi, d_082a9f28");

struct ti_regs;

struct ti_title {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual ti_regs *regs();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual int open(const char *name, int x);
};

struct ti_name {
    char d[28];
    ti_name(const char *dir, int n);
    const char *str() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN7ti_nameC1EPKci, FUN_0825ac00");

struct ti_bup {
    char d[28];
    ti_bup(const char *dir, int n);
    const char *str() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN6ti_bupC1EPKci, FUN_0825acc0");

const char *ti_play_dir(ti_regs *r) __asm__("FUN_08206a00");

struct ti_vts {
    int load(int f, int t, int *a) __asm__("FUN_0826a220");
    int has(int t) __asm__("FUN_08270340");
};

struct ti_ctx {
    virtual ~ti_ctx();
    virtual ti_title *title();
    char pad4[0x8ccc - 4];
    int f8ccc;
    char pad8cd0[0x9968 - 0x8cd0];
    ti_vts vts;
    bool retry(unsigned e) throw() __asm__("FUN_082054e0");
    bool valid(int t) { if (!f8ccc) return false; if (vts.has(t) == 0) return false; return true; }
    int title_id(int t, int *a) __asm__("FUN_08201680");
};

int ti_ctx::title_id(int t, int *a)
{
    if (__builtin_expect(!valid(t), 0))
        return 0x80000048;
    int ret;
    try {
        ret = vts.load(title()->open(ti_name(ti_play_dir(title()->regs()), 0).str(), f8ccc), t, a);
    } catch (int e) {
        ret = e;
    }
    if (retry(ret)) {
        try {
            ret = vts.load(title()->open(ti_bup(ti_play_dir(title()->regs()), 0).str(), f8ccc), t, a);
        } catch (int e) {
            ret = e;
        }
        if (ret)
            return ret;
    } else if (ret)
        return ret;
    return 0;
}
