/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 */
__asm__(".set _ZTIi, d_082a9f28");

struct ai_regs;

struct ai_title {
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
    virtual ai_regs *regs();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual int open(const char *name, int x);
};

struct ai_name {
    char d[28];
    ai_name(const char *dir, int n);
    const char *str() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN7ai_nameC1EPKci, FUN_0825a900");

struct ai_bup {
    char d[28];
    ai_bup(const char *dir, int n);
    const char *str() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN6ai_bupC1EPKci, FUN_0825a980");

const char *ai_audio_dir(ai_regs *r) __asm__("FUN_082069c0");

struct ai_ats {
    int load(int f, int t, int *a) __asm__("FUN_0826a220");
    int has(int t) __asm__("FUN_08267480");
};

struct ai_ctx {
    virtual ~ai_ctx();
    virtual ai_title *title();
    char pad4[0xb98 - 4];
    int fb98;
    char padb9c[0x2048 - 0xb9c];
    ai_ats ats;
    char pad2049[0x15300 - 0x2049];
    int f15300;
    bool retry(unsigned e) throw() __asm__("FUN_082054e0");
    bool valid(int t) { if (!fb98) return false; if (ats.has(t) == 0) return false; return true; }
    int ats_id(int t, int *a) __asm__("FUN_08201960");
};

int ai_ctx::ats_id(int t, int *a)
{
    if (!f15300)
        return 0x80000043;
    if (__builtin_expect(!valid(t), 0))
        return 0x80000048;
    int ret;
    try {
        ret = ats.load(title()->open(ai_name(ai_audio_dir(title()->regs()), f15300).str(), fb98), t, a);
    } catch (int e) {
        ret = e;
    }
    if (retry(ret)) {
        try {
            ret = ats.load(title()->open(ai_bup(ai_audio_dir(title()->regs()), f15300).str(), fb98), t, a);
        } catch (int e) {
            ret = e;
        }
        if (ret)
            return ret;
    } else if (ret)
        return ret;
    return 0;
}
