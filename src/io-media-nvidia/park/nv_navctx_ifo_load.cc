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
    const char *str() throw() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN7ns_nameC1EPKci, FUN_0825ac00");

struct ns_bup {
    char d[28];
    ns_bup(const char *dir, int n);
    const char *str() throw() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN6ns_bupC1EPKci, FUN_0825acc0");

struct ns_vname {
    char d[28];
    ns_vname(const char *dir, int n);
    const char *str() throw() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN8ns_vnameC1EPKci, FUN_0825a900");

struct ns_vbup {
    char d[28];
    ns_vbup(const char *dir, int n);
    const char *str() throw() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN7ns_vbupC1EPKci, FUN_0825a980");

struct ns_amgi {
    void load(const char *name) throw(int) __asm__("FUN_08268ee0");
};

struct ns_atsi {
    void load(const char *name) throw(int) __asm__("FUN_08267ba0");
};

struct ns_vmgi {
    void load(const char *name) throw(int) __asm__("FUN_08270640");
};

struct ns_vtsi {
    void load(const char *name) throw(int) __asm__("FUN_0826ebc0");
};

struct ns_vmg {
    void load(const char *name) throw(int) __asm__("FUN_081fdec0");
};

const char *ns_audio_dir(ns_regs *r) __asm__("FUN_082069c0");
const char *ns_play_dir(ns_regs *r) __asm__("FUN_08206a00");

struct ns_ctx {
    virtual ~ns_ctx();
    virtual ns_title *title();
    int f4;
    ns_amgi amgi;
    char pad9[0xb74 - 9];
    ns_atsi atsi;
    char padb75[0x8cb0 - 0xb75];
    ns_vmgi vmgi;
    char pad8cb1[0x997c - 0x8cb1];
    ns_vtsi vtsi;
    char pad997d[0x9b50 - 0x997d];
    ns_vmg vmg;
    char pad9b51[0x15300 - 0x9b51];
    int cur_atsi;
    int cur_vtsi;
    int cur_x;
    bool retry(unsigned e) throw() __asm__("FUN_082054e0");
    int load_amgi() __asm__("FUN_081fee40");
    int load_vmgi() __asm__("FUN_081ff080");
    int load_atsi(int n) __asm__("FUN_081ff2c0");
    int load_vtsi(int n) __asm__("FUN_081ff520");
    int load_vmg() __asm__("FUN_081ff780");
};

int ns_ctx::load_atsi(int n)
{
    if (n == cur_atsi)
        return 0;
    int ret = 0;
    try {
        ns_vname name(ns_audio_dir(title()->regs()), n);
        const char *s = name.str();
        atsi.load(s);
    } catch (int e) {
        ret = e;
        { register int z __asm__("r1"); __asm__ volatile ("" : "=z" (z)); }
    }
    if (retry(ret)) {
        ret = 0;
        try {
            ns_vbup bup(ns_audio_dir(title()->regs()), n);
            const char *s = bup.str();
            __asm__ volatile ("" : : "r" (s));
            atsi.load(s);
        } catch (int e) {
            ret = e;
        }
        if (ret)
            return ret;
    } else if (ret)
        return ret;
    cur_atsi = n;
    return 0;
}

int ns_ctx::load_vtsi(int n)
{
    if (n == cur_vtsi)
        return 0;
    int ret = 0;
    try {
        ns_name name(ns_play_dir(title()->regs()), n);
        const char *s = name.str();
        vtsi.load(s);
    } catch (int e) {
        ret = e;
        { register int z __asm__("r1"); __asm__ volatile ("" : "=z" (z)); }
    }
    if (retry(ret)) {
        ret = 0;
        try {
            ns_bup bup(ns_play_dir(title()->regs()), n);
            const char *s = bup.str();
            __asm__ volatile ("" : : "r" (s));
            vtsi.load(s);
        } catch (int e) {
            ret = e;
        }
        if (ret)
            return ret;
    } else if (ret)
        return ret;
    cur_vtsi = n;
    return 0;
}
