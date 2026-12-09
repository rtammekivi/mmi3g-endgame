/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gp_dvd {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void *info();
    virtual void v7();
    virtual void *stream();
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

struct gp_pgc;

void gp_disc_set(void *disc, int f) __asm__("FUN_08206740");
int gp_disc_type(void *disc) __asm__("FUN_08205d20");
int gp_stream_mode(void *s, int flag) __asm__("FUN_08209320");
int gp_play_pg(void *s, int x) __asm__("FUN_08208560");
gp_pgc *gp_pgc_get(void *a) __asm__("FUN_082145e0");
int gp_pgc_ok(gp_pgc *p, int n) __asm__("FUN_0826ad60");
void *gp_title_pgc(void *info) __asm__("FUN_08202d60");
int gp_pgc_lbn(void *p) __asm__("FUN_0826c640");

struct gp_ats : gp_b0, gp_base {
    char pad12[72 - 12];
    int x72;

    int Speed(int speed) __asm__("FUN_08216160");
    int Flag() __asm__("FUN_08215f00");
    int Look(int speed) __asm__("FUN_082163c0");
    int Jump(int cell) __asm__("FUN_082117a0");
    int Resume() __asm__("FUN_08212a80");
    int Seek(int lbn) __asm__("FUN_08212760");
    int CurPg() __asm__("FUN_08215420");
};

int gp_ats::Speed(int speed)
{
    int r;
    int cur = Flag();
    __asm__ ("" : "+r" (cur));
    gp_disc_set(dvd()->disc(), speed);
    do {
        if (__builtin_expect(cur == 0x10000, 0)) {
            if (gp_stream_mode(dvd()->stream(), speed) != 0 && gp_disc_type(dvd()->disc()) != 8 && x72 == 0)
                return gp_play_pg(dvd()->stream(), speed);
        } else if (gp_stream_mode(dvd()->stream(), cur) != 0) {
            if (speed == 0x10000 && gp_pgc_ok(gp_pgc_get(this), CurPg())) {
                r = Look(speed);
                if (r)
                    return Jump(r);
                return Seek(gp_pgc_lbn(gp_title_pgc(dvd()->info())));
            } else if (gp_stream_mode(dvd()->stream(), speed) != 0 && x72 == 0)
                return gp_play_pg(dvd()->stream(), speed);
        } else
            break;
        r = Look(speed);
        if (r)
            return Jump(r);
        return Resume();
    } while (0);
    r = Look(speed);
    if (__builtin_expect(r, 0))
        return Jump(r);
    if (__builtin_expect(gp_stream_mode(dvd()->stream(), speed) != 0, 1))
        return Seek(gp_pgc_lbn(gp_title_pgc(dvd()->info())));
    return Resume();
}
