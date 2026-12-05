/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 */
__asm__(".set _ZTIi, d_082a9f28");

struct mi_regs;

struct mi_title {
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
    virtual mi_regs *regs();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual int open(const char *name, int x);
};

struct mi_name {
    char d[28];
    mi_name(const char *dir, int n);
    const char *str() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN7mi_nameC1EPKci, FUN_0825a900");

struct mi_bup {
    char d[28];
    mi_bup(const char *dir, int n);
    const char *str() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN6mi_bupC1EPKci, FUN_0825a980");

const char *mi_audio_dir(mi_regs *r) __asm__("FUN_082069c0");

struct mi_ats {
    int load(int f, int t, int *a) __asm__("FUN_0826a220");
    int has(int t) __asm__("FUN_08268b60");
};

struct mi_ctx {
    virtual ~mi_ctx();
    virtual mi_title *title();
    char pad4[32];
    int f36;
    char pad40[0x500 - 40];
    mi_ats ats;
    bool retry(unsigned e) throw() __asm__("FUN_082054e0");
    bool valid(int t) { if (!f36) return false; if (ats.has(t) == 0) return false; return true; }
    int menu_id(int t, int *a) __asm__("FUN_082013a0");
};

int mi_ctx::menu_id(int t, int *a)
{
    if (__builtin_expect(!valid(t), 0))
        return 0x80000048;
    int ret;
    try {
        ret = ats.load(title()->open(mi_name(mi_audio_dir(title()->regs()), 0).str(), f36), t, a);
    } catch (int e) {
        ret = e;
    }
    if (retry(ret)) {
        try {
            ret = ats.load(title()->open(mi_bup(mi_audio_dir(title()->regs()), 0).str(), f36), t, a);
        } catch (int e) {
            ret = e;
        }
        if (ret)
            return ret;
    } else if (ret)
        return ret;
    return 0;
}
