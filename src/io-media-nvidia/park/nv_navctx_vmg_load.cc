/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 */
__asm__(".set _ZTIi, d_082a9f28");

struct ns_regs;

struct ns_title {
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
    virtual ns_regs *regs();
};

struct ns_name {
    char d[28];
    ns_name(const char *dir, int n);
    const char *str() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN7ns_nameC1EPKci, FUN_0825ac00");

struct ns_bup {
    char d[28];
    ns_bup(const char *dir, int n);
    const char *str() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN6ns_bupC1EPKci, FUN_0825acc0");

struct ns_vmg {
    void load(const char *name) throw(int) __asm__("FUN_081fdec0");
};

const char *ns_play_dir(ns_regs *r) __asm__("FUN_08206a00");

struct ns_ctx {
    virtual ~ns_ctx();
    virtual ns_title *title();
    char pad[0x9b50 - 4];
    ns_vmg vmg;
    bool retry(unsigned e) __asm__("FUN_082054e0");
    int load_vmg() __asm__("FUN_081ff780");
};

int ns_ctx::load_vmg()
{
    ns_name name(ns_play_dir(title()->regs()), 0x5356);
    int ret = 0;
    try {
        vmg.load(name.str());
    } catch (int e) {
        ret = e;
    }
    if (retry(ret)) {
        ns_bup bup(ns_play_dir(title()->regs()), 0x5356);
        ret = 0;
        try {
            vmg.load(bup.str());
        } catch (int e) {
            ret = e;
        }
    }
    if (ret)
        return ret;
    return 0;
}
