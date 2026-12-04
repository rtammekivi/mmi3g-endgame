/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 */
__asm__(".set _ZTIi, d_082a9f28");

struct vl_regs;
struct vl_stream;

struct vl_title {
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
    virtual vl_regs *regs();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual vl_stream *open(const char *name, int c, int d);
};

struct vl_name {
    char d[28];
    vl_name(const char *dir, int n);
    const char *str() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN7vl_nameC1EPKci, FUN_0825ac00");

struct vl_bup {
    char d[28];
    vl_bup(const char *dir, int n);
    const char *str() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN6vl_bupC1EPKci, FUN_0825acc0");

struct vl_vtsi {
    void load(vl_stream *s) throw(int) __asm__("FUN_0826f8a0");
};

struct vl_cur {
    int f0;
    int f4;
    int f8;
    int on;
    int a;
    int b;
    int c;
    int d;
};

const char *vl_play_dir(vl_regs *r) __asm__("FUN_08206a00");
void vl_notify(void *p, int n, int flag) __asm__("FUN_082043a0");

struct vl_ctx {
    virtual void v0();
    virtual void v1();
    virtual vl_title *title();
    char pad4[0xab54 - 4];
    vl_vtsi vtsi;
    char padab55[0x152fc - 0xab55];
    vl_cur cur;
    bool retry(unsigned e) throw() __asm__("FUN_082054e0");
    int load(int a, int b, int c, int d) __asm__("FUN_08204060");
};

int vl_ctx::load(int a, int b, int c, int d)
{
    if (cur.on && cur.b == b && cur.c == c && cur.d == d)
        return 0;
    int ret = 0;
    try {
        vtsi.load(title()->open(vl_name(vl_play_dir(title()->regs()), b).str(), c, d));
    } catch (int e) {
        ret = e;
    }
    if (retry(ret)) {
        ret = 0;
        try {
            vtsi.load(title()->open(vl_bup(vl_play_dir(title()->regs()), b).str(), c, d));
        } catch (int e) {
            ret = e;
        }
        if (ret)
            return ret;
    } else if (ret)
        return ret;
    cur.on = a;
    cur.b = b;
    cur.c = c;
    cur.d = d;
    vl_notify(this, 1, 0);
    return 0;
}
