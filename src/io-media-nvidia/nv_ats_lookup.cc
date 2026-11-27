/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __udivsi3_i4=0x0804548c */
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
    virtual void *sel();
};

struct gp_base {
    virtual void v0();
    virtual void v1();
    virtual gp_dvd *dvd();
    virtual gp_dvd *dvd2();
};

struct gp_b0 {
    virtual void w0();
    int x4;
};

struct gp_rate {
    int x0;
    unsigned int unit;
};

gp_rate *gp_rate_get(void *s) __asm__("FUN_08207420");
int gp_stream_mode(void *s, int flag) __asm__("FUN_08209320");
int gp_cells_count(void *cells) __asm__("FUN_0826daa0");
int gp_cells_fwd(void *cells) __asm__("FUN_0826dac0");
int gp_cells_last(void *cells) __asm__("FUN_0826dae0");
int gp_cells_at(void *cells, int n) __asm__("FUN_0826db80");
int gp_cells_step(void *cells, int dir, unsigned int n) __asm__("FUN_0826dbe0");

struct gp_ats : gp_b0, gp_base {
};

void gp_lookup(gp_ats *a, void *cells, int speed, int *c, int *p, int *q) __asm__("FUN_08216020");
void gp_lookup(gp_ats *a, void *cells, int speed, int *c, int *p, int *q)
{
    gp_rate *r = gp_rate_get(a->dvd2()->sel());
    if (gp_stream_mode(a->dvd2()->sel(), speed) != 0) {
        *c = gp_cells_count(cells);
        *p = gp_cells_at(cells, 20);
        *q = 0;
    } else if (speed >= 0) {
        if (speed > 0x80000)
            *c = gp_cells_fwd(cells);
        else if ((unsigned int)speed <= r->unit)
            *c = gp_cells_count(cells);
        else
            *c = gp_cells_last(cells);
        *p = gp_cells_step(cells, 1, speed / (r->unit * 2));
        *q = 1;
    } else {
        *c = gp_cells_fwd(cells);
        *p = gp_cells_step(cells, -1, -speed / (r->unit * 2));
        *q = 2;
    }
}
