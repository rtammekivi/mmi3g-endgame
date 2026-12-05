/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 */
__asm__(".set _ZTIi, d_082a9f28");

struct tl_regs;

struct tl_title {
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
    virtual tl_regs *regs();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual int open(const char *name, int x);
};

struct tl_name {
    char d[28];
    tl_name(const char *dir, int n);
    const char *str() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN7tl_nameC1EPKci, FUN_0825ac00");

struct tl_bup {
    char d[28];
    tl_bup(const char *dir, int n);
    const char *str() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN6tl_bupC1EPKci, FUN_0825acc0");

const char *tl_play_dir(tl_regs *r) __asm__("FUN_08206a00");

struct tl_vts {
    int load(int f, int n, int *out) __asm__("FUN_0826ed80");
};

struct tl_ctx {
    virtual ~tl_ctx();
    virtual tl_title *title();
    char pad4[0x9998 - 4];
    int f9998;
    char pad999c[0x9b3c - 0x999c];
    tl_vts vts;
    char pad9b3d[0x15304 - 0x9b3d];
    int f15304;
    bool retry(unsigned e) throw() __asm__("FUN_082054e0");
    int play(int a, int b, int c, int d, int e) __asm__("FUN_08204060");
    int load_title(int n) __asm__("FUN_082008c0");
};

int tl_ctx::load_title(int n)
{
    int ret;
    int out;
    int f = f9998;
    try {
        ret = vts.load(title()->open(tl_name(tl_play_dir(title()->regs()), f15304).str(), f), n, &out);
    } catch (int e) {
        ret = e;
    }
    if (retry(ret)) {
        try {
            ret = vts.load(title()->open(tl_bup(tl_play_dir(title()->regs()), f15304).str(), f), n, &out);
        } catch (int e) {
            ret = e;
        }
        if (ret)
            return ret;
    } else if (ret)
        return ret;
    return play(n, f15304, f, out, 1);
}
