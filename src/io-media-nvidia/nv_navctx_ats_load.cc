/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 */
__asm__(".set _ZTIi, d_082a9f28");

struct na_regs;

struct na_title {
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
    virtual na_regs *regs();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual int open(const char *name, int x);
};

struct na_vname {
    char d[28];
    na_vname(const char *dir, int n);
    const char *str() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN8na_vnameC1EPKci, FUN_0825a900");

struct na_vbup {
    char d[28];
    na_vbup(const char *dir, int n);
    const char *str() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN7na_vbupC1EPKci, FUN_0825a980");

const char *na_audio_dir(na_regs *r) __asm__("FUN_082069c0");

struct na_ts {
    int load(int f, int arg, int mask, int *out) __asm__("FUN_0826a380");
};

struct na_cur {
    int f0;
    int f4;
};

struct na_ctx {
    virtual ~na_ctx();
    virtual na_title *title();
    char pad4[0xb98 - 4];
    int fb98;
    char padb9c[0x2048 - 0xb9c];
    na_ts ats;
    char pad2049[0x152fc - 0x2049];
    na_cur cur;
    bool retry(unsigned e) throw() __asm__("FUN_082054e0");
    int mask_of(int v) __asm__("FUN_08203920");
    int play(int a, int b, int c, int d, int e) __asm__("FUN_082039a0");
    int load_ats(int n) __asm__("FUN_082001c0");
};

int na_ctx::load_ats(int n)
{
    int ret;
    int out;
    int mask = mask_of(cur.f4);
    int f = fb98;
    try {
        ret = ats.load(title()->open(na_vname(na_audio_dir(title()->regs()), cur.f4).str(), f), n, mask, &out);
    } catch (int e) {
        ret = e;
    }
    if (retry(ret)) {
        try {
            ret = ats.load(title()->open(na_vbup(na_audio_dir(title()->regs()), cur.f4).str(), f), n, mask, &out);
        } catch (int e) {
            ret = e;
        }
        if (ret)
            return ret;
    } else if (ret)
        return ret;
    return play(n, cur.f4, f, out, 0);
}
