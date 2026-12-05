/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 */
__asm__(".set _ZTIi, d_082a9f28");

struct nb_regs;

struct nb_title {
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
    virtual nb_regs *regs();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual int open(const char *name, int x);
};

struct nb_vname {
    char d[28];
    nb_vname(const char *dir, int n);
    const char *str() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN8nb_vnameC1EPKci, FUN_0825a900");

struct nb_vbup {
    char d[28];
    nb_vbup(const char *dir, int n);
    const char *str() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN7nb_vbupC1EPKci, FUN_0825a980");

const char *nb_audio_dir(nb_regs *r) __asm__("FUN_082069c0");

struct nb_sprm {
    void set_pgcn(int v) __asm__("FUN_08260c20");
};
nb_sprm *nb_sprm_of(nb_regs *r) __asm__("FUN_08205ae0");

struct nb_ts {
    int load(int f, int arg, int mask, int *out) __asm__("FUN_08268700");
};

struct nb_cur {
    int f0;
    int f4;
};

struct nb_ctx {
    virtual ~nb_ctx();
    virtual nb_title *title();
    char pad4[0xb94 - 4];
    int fb94;
    char padb9c[0x2034 - 0xb98];
    nb_ts ats;
    char pad2049[0x152fc - 0x2035];
    nb_cur cur;
    bool retry(unsigned e) throw() __asm__("FUN_082054e0");
    int mask_of(int v) __asm__("FUN_08203920");
    int play(int a, int b, int c, int d, int e) __asm__("FUN_082039a0");
    int load_ats_pgc(int n) __asm__("FUN_08200520");
};

int nb_ctx::load_ats_pgc(int n)
{
    int ret;
    int out;
    int mask = mask_of(cur.f4);
    int f = fb94;
    try {
        ret = ats.load(title()->open(nb_vname(nb_audio_dir(title()->regs()), cur.f4).str(), f), n, mask, &out);
    } catch (int e) {
        ret = e;
    }
    if (retry(ret)) {
        try {
            ret = ats.load(title()->open(nb_vbup(nb_audio_dir(title()->regs()), cur.f4).str(), f), n, mask, &out);
        } catch (int e) {
            ret = e;
        }
        if (ret)
            return ret;
    } else if (ret)
        return ret;
    nb_sprm_of(title()->regs())->set_pgcn(n);
    return play(n, cur.f4, f, out, 1);
}
