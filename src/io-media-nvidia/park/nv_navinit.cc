/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-regmove */
struct gm_dvd2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void *f32();
    virtual void v9();
    virtual void *f40();
};

struct gm_sub {
    virtual void v0();
    virtual void v1();
    virtual gm_dvd2 *get();
};

struct gm_arg {
    char pad0[96];
    unsigned char x96;
};

int gm_check(void *p, gm_arg *a) __asm__("FUN_082059a0");
int gm_setup(void *p, int b, unsigned char c) __asm__("FUN_08207340");
void gm_reset(void *p) __asm__("FUN_0820d1e0");
int gm_get_mode(void *p) __asm__("FUN_082073c0");
void gm_set_mode(void *p, int m) __asm__("FUN_08205aa0");
int gm_sub4(void *p) __asm__("FUN_08261ca0");

struct gm_s64 {
    int x0;
    char pad4[20 - 4];
    int x20;
    int x24;
    int x28;
    char pad32[40 - 32];
    int x40;
    int x44;
    int x48;
    char pad52[56 - 52];
    int x56;
};

struct gm_s124 {
    int x0;
    int x4;
    char pad8[16 - 8];
    int x16;
    char pad20[44 - 20];
    int x44;
    char pad48[56 - 48];
    int x56;
};

struct gm_ctl {
    int x0;
    int x4;
    char sub_[4];
    char pad12[64 - 12];
    gm_s64 s64;
    gm_s124 s124;

    gm_sub *sub() { return (gm_sub *)sub_; }
    int Init(gm_arg *a, int b) __asm__("FUN_0820c8e0");
    int Reset() __asm__("FUN_0820c9a0");
};

int gm_ctl::Init(gm_arg *a, int b)
{
    s124.x16 = 0;
    s124.x44 = -1;
    s124.x56 = 0;
    s124.x4 = 0;
    s64.x20 = 0;
    s64.x24 = 0;
    s64.x40 = 0;
    s64.x44 = 0;
    s64.x48 = 0;
    __asm__ volatile ("" : : "r" (a));
    s64.x0 = 0;
    s64.x56 = 0;
    s64.x28 = 0;
    int err = gm_check(sub()->get()->f40(), a);
    if (err)
        return err;
    err = gm_setup(sub()->get()->f32(), b, a->x96);
    if (err)
        return err;
    return 0;
}
