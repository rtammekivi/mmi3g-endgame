/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 */
__asm__(".set _ZTIi, d_082a9f28");

struct al_regs;
struct al_stream;

struct al_title {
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
    virtual al_regs *regs();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual al_stream *open(const char *name, int c, int d);
};

struct al_name {
    char d[28];
    al_name(const char *dir, int n);
    const char *str() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN7al_nameC1EPKci, FUN_0825ac00");

struct al_bup {
    char d[28];
    al_bup(const char *dir, int n);
    const char *str() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN6al_bupC1EPKci, FUN_0825acc0");

struct al_vname {
    char d[28];
    al_vname(const char *dir, int n);
    const char *str() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN8al_vnameC1EPKci, FUN_0825a900");

struct al_vbup {
    char d[28];
    al_vbup(const char *dir, int n);
    const char *str() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN7al_vbupC1EPKci, FUN_0825a980");

struct al_atsi {
    void load(al_stream *s) throw(int) __asm__("FUN_0826b720");
};

struct al_info {
    void load(const char *name, int a) throw(int) __asm__("FUN_08267d20");
};

struct al_cur {
    int f0;
    int f4;
    int f8;
    int on;
    int a;
    int b;
    int c;
    int d;
};

const char *al_play_dir(al_regs *r) __asm__("FUN_08206a00");
const char *al_audio_dir(al_regs *r) __asm__("FUN_082069c0");
void al_notify(void *p, int n, int flag) __asm__("FUN_082043a0");

struct al_ctx {
    virtual void v0();
    virtual void v1();
    virtual al_title *title();
    char pad4[0xb74 - 4];
    al_info info;
    char padb75[0x606c - 0xb75];
    al_atsi atsi;
    char pad606d[0x152fc - 0x606d];
    al_cur cur;
    bool retry(unsigned e) throw() __asm__("FUN_082054e0");
    int load(int a, int b, int c, int d, int e) __asm__("FUN_082039a0");
};

int al_ctx::load(int a, int b, int c, int d, int e)
{
    if (cur.on && cur.a == b && cur.c == c && cur.d == d)
        return 0;
    int ret;
    if (b == 1000) {
        ret = 0;
        try {
            atsi.load(title()->open(al_name(al_play_dir(title()->regs()), 0).str(), c, d));
        } catch (int x) {
            ret = x;
        }
        if (retry(ret)) {
            ret = 0;
            try {
                atsi.load(title()->open(al_bup(al_play_dir(title()->regs()), 0).str(), c, d));
            } catch (int x) {
                ret = x;
            }
            if (ret)
                return ret;
        } else if (ret)
            return ret;
    } else {
        ret = 0;
        try {
            atsi.load(title()->open(al_vname(al_audio_dir(title()->regs()), b).str(), c, d));
        } catch (int x) {
            ret = x;
        }
        if (retry(ret)) {
            ret = 0;
            try {
                atsi.load(title()->open(al_vbup(al_audio_dir(title()->regs()), b).str(), c, d));
            } catch (int x) {
                ret = x;
            }
            if (ret)
                return ret;
        } else if (ret)
            return ret;
    }
    if (e) {
        ret = 0;
        try {
            info.load(al_vname(al_audio_dir(title()->regs()), cur.f4).str(), a);
        } catch (int x) {
            ret = x;
        }
        if (retry(ret)) {
            try {
                info.load(al_vbup(al_audio_dir(title()->regs()), cur.f4).str(), a);
            } catch (int x) {
            }
        } else if (ret)
            return ret;
    }
    cur.on = a;
    cur.a = b;
    cur.c = c;
    cur.d = d;
    al_notify(this, 1, 0);
    return 0;
}
