/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gp_nav {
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
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual int resume(int *cell, int *flag);
};

struct gp_dvd {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual gp_nav *nav();
    virtual void v4();
    virtual void v5();
    virtual void *info();
    virtual void v7();
    virtual void *stream();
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

int gp_stream_stop(void *s) __asm__("FUN_08208600");
int gp_stream_mode(void *s, int flag) __asm__("FUN_08209320");
int gp_stream_range(void *s, int a, int b, int f, int g) __asm__("FUN_08207880");
int gp_info_cell(void *info, int cell) __asm__("FUN_08200c40");
int gp_info_lbn(void *info) __asm__("FUN_08203780");
void *gp_title_pgc(void *info) __asm__("FUN_08202d60");
void *gp_title_cells(void *info) __asm__("FUN_08202d80");
int gp_pgc_lbn(void *p) __asm__("FUN_0826c640");
int gp_cells_base(void *cells) __asm__("FUN_0826da80");

struct gp_ats : gp_b0, gp_base {
    char pad12[68 - 12];
    int x68;
    char pad72[84 - 72];
    int x84;
    char pad88[96 - 88];
    int x96;
    char pad100[104 - 100];
    int x104;
    int x108;
    char pad112[172 - 112];
    int x172;
    int x176;

    int Look(int speed) __asm__("FUN_082163c0");
    int Mode(int f) __asm__("FUN_08215fc0");
    int Err(int r) __asm__("FUN_082117a0");
};

int gp_ats::Look(int speed)
{
    int r = gp_stream_stop(dvd()->stream());
    if (r)
        return r;
    int cell;
    int flag;
    r = dvd()->nav()->resume(&cell, &flag);
    if (r) {
        if (x68 == 0)
            cell = gp_pgc_lbn(gp_title_pgc(dvd()->info()));
        else if (x84 != 0)
            cell = gp_cells_base(gp_title_cells(dvd()->info()));
        else
            cell = x96;
        r = gp_stream_range(dvd()->stream(), x172, x176, Mode(speed), 0);
    } else {
        if (gp_stream_mode(dvd()->stream(), speed) == 0)
            flag = 0;
        r = gp_stream_range(dvd()->stream(), x172, x176, Mode(speed), flag);
    }
    if (r == 0) {
        r = gp_info_cell(dvd()->info(), cell);
        if (r == 0) {
            int *p = (int *)((char *)this + 64);
            int lbn = gp_info_lbn(dvd()->info());
            p[10] = lbn;
            p[11] = lbn;
            __asm__ volatile ("" : : "r" (this));
            return 0;
        }
    }
    return Err(r);
}
