/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 */
__asm__(".set _ZTIi, d_082a9f28");

struct nc_regs;

struct nc_title {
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
    virtual nc_regs *regs();
    virtual void v11();
    virtual void v12();
};

struct nc_vname {
    char d[28];
    nc_vname(const char *dir, int n);
    const char *str() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN8nc_vnameC1EPKci, FUN_0825a900");

struct nc_vbup {
    char d[28];
    nc_vbup(const char *dir, int n);
    const char *str() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN7nc_vbupC1EPKci, FUN_0825a980");

const char *nc_audio_dir(nc_regs *r) __asm__("FUN_082069c0");

struct nc_vmgi {
    void load(const char *name) throw(int) __asm__("FUN_08269120");
};

struct nc_atsi {
    void load(const char *name) throw(int) __asm__("FUN_08267e20");
};

struct nc_cur {
    int f0;
    int f4;
};

struct nc_ctx {
    virtual ~nc_ctx();
    virtual nc_title *title();
    int f4;
    nc_vmgi vmgi;
    char pad9[0xb74 - 9];
    nc_atsi atsi;
    char padb75[0x152fc - 0xb75];
    nc_cur cur;
    bool retry(unsigned e) throw() __asm__("FUN_082054e0");
    int load_info() __asm__("FUN_08202860");
};

int nc_ctx::load_info()
{
    int ret = 0;
    try {
        vmgi.load(nc_vname(nc_audio_dir(title()->regs()), 0).str());
    } catch (int e) {
        ret = e;
    }
    if (retry(ret)) {
        ret = 0;
        try {
            vmgi.load(nc_vbup(nc_audio_dir(title()->regs()), 0).str());
        } catch (int e) {
            ret = e;
        }
        if (ret)
            return ret;
    } else if (ret)
        return ret;
    if (!cur.f4)
        return 0;
    ret = 0;
    try {
        atsi.load(nc_vname(nc_audio_dir(title()->regs()), cur.f4).str());
    } catch (int e) {
        ret = e;
    }
    if (retry(ret)) {
        ret = 0;
        try {
            atsi.load(nc_vbup(nc_audio_dir(title()->regs()), cur.f4).str());
        } catch (int e) {
            ret = e;
        }
        if (ret)
            return ret;
    } else if (ret)
        return ret;
    return 0;
}
