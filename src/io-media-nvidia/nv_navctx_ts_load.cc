/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 */
__asm__(".set _ZTIi, d_082a9f28");

struct nt_regs;

struct nt_title {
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
    virtual nt_regs *regs();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual int open(const char *name, int x);
};

struct nt_vname {
    char d[28];
    nt_vname(const char *dir, int n);
    const char *str() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN8nt_vnameC1EPKci, FUN_0825a900");

struct nt_vbup {
    char d[28];
    nt_vbup(const char *dir, int n);
    const char *str() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN7nt_vbupC1EPKci, FUN_0825a980");

struct nt_name {
    char d[28];
    nt_name(const char *dir, int n);
    const char *str() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN7nt_nameC1EPKci, FUN_0825ac00");

struct nt_bup {
    char d[28];
    nt_bup(const char *dir, int n);
    const char *str() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN6nt_bupC1EPKci, FUN_0825acc0");

const char *nt_audio_dir(nt_regs *r) __asm__("FUN_082069c0");
const char *nt_play_dir(nt_regs *r) __asm__("FUN_08206a00");

struct nt_ts {
    int load(int f, int arg, int mask, int *out) __asm__("FUN_0826a380");
};

struct nt_ctx {
    virtual ~nt_ctx();
    virtual nt_title *title();
    char pad4[32];
    int f36;
    char pad40[0x500 - 40];
    nt_ts ats;
    char pad501[0x8ccc - 0x501];
    int f8ccc;
    char pad8cd0[0x9968 - 0x8cd0];
    nt_ts vts;
    bool retry(unsigned e) throw() __asm__("FUN_082054e0");
    int mask_of(int v) __asm__("FUN_08203920");
    int play(int a, int b, int c, int d, int e) __asm__("FUN_082039a0");
    int load_ats(int n) __asm__("FUN_081ffb60");
    int load_vts(int n) __asm__("FUN_081ffe80");
};

int nt_ctx::load_ats(int n)
{
    int ret;
    int out;
    int mask = mask_of(0);
    int f = f36;
    try {
        ret = ats.load(title()->open(nt_vname(nt_audio_dir(title()->regs()), 0).str(), f), n, mask, &out);
    } catch (int e) {
        ret = e;
    }
    if (retry(ret)) {
        try {
            ret = ats.load(title()->open(nt_vbup(nt_audio_dir(title()->regs()), 0).str(), f), n, mask, &out);
        } catch (int e) {
            ret = e;
        }
        if (ret)
            return ret;
    } else if (ret)
        return ret;
    return play(n, 0, f, out, 0);
}

int nt_ctx::load_vts(int n)
{
    int ret;
    int out;
    int mask = mask_of(0);
    int f = f8ccc;
    try {
        ret = vts.load(title()->open(nt_name(nt_play_dir(title()->regs()), 0).str(), f), n, mask, &out);
    } catch (int e) {
        ret = e;
    }
    if (retry(ret)) {
        try {
            ret = vts.load(title()->open(nt_bup(nt_play_dir(title()->regs()), 0).str(), f), n, mask, &out);
        } catch (int e) {
            ret = e;
        }
        if (ret)
            return ret;
    } else if (ret)
        return ret;
    return play(n, 1000, f, out, 0);
}
