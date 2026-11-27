/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gp_dvd {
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
    virtual void *disc();
};

struct gp_base {
    virtual void v0();
    virtual void v1();
    virtual gp_dvd *dvd();
};

struct gp_b0 {
    virtual void w0();
    int x4;
};

int gp_disc_pos(void *disc) __asm__("FUN_08205e00");

struct gp_ats : gp_b0, gp_base {
    char pad12[124 - 12];
    int x124;
    int x128;

    int DiscEnd() __asm__("FUN_08216640");
    int Silent() __asm__("FUN_082166a0");
};

int gp_ats::DiscEnd()
{
    if (x128 == 0)
        return 0;
    if (gp_disc_pos(dvd()->disc()) == 7)
        return Silent();
    return 0;
}
