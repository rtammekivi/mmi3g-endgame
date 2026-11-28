/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-cse-skip-blocks */
/* asmtree-syms: puts=0x080452ac */
struct gm_obj4 {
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
    virtual int f88(int x);
    virtual int f92();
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
    virtual int f148();
    virtual int f152();
};

struct gm_dvd4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual gm_obj4 *obj();
    virtual void v4();
    virtual void v5();
    virtual void *info();
    virtual void v7();
    virtual void *f32();
    virtual void v9();
    virtual void *f40();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual int f64(int a, int b);
};

struct gm_sub4 {
    virtual void v0();
    virtual void v1();
    virtual gm_dvd4 *get();
};

int gm_dom(void *p) __asm__("FUN_08205d20");
void *gm_pg4(void *p) __asm__("FUN_082145e0");
int gm_cur_pg4(void *p) __asm__("FUN_08215420");
int gm_pg_valid4(void *pg, int n) __asm__("FUN_0826a8c0");
void *gm_vmg(void *p) __asm__("FUN_08205ae0");
int gm_vmg_cur(void *p) __asm__("FUN_08260d00");
void *gm_pgc4(void *p) __asm__("FUN_08202dc0");
int gm_pgc_next(void *p, int n) __asm__("FUN_0826ce80");
int gm_pgc_prev(void *p, int n) __asm__("FUN_0826cee0");
int gm_pgc_up(void *p, int n) __asm__("FUN_0826cf20");
int gm_pgc_goup(void *p, int n) __asm__("FUN_0826cf60");
int gm_pgc_pg(void *p, int n) __asm__("FUN_0826d320");
int gm_state(void *p) __asm__("FUN_08215f00");
int gm_jump(void *p, int st) __asm__("FUN_08216160");
void gm_set_st(void *p, int st) __asm__("FUN_08206740");
int gm_pgc_has(void *p) __asm__("FUN_0826ce60");
void gm_lock(void *p) __asm__("FUN_08166900");
void *gm_vts(void *p) __asm__("FUN_08205b20");
void gm_vts_set(void *p, int x) __asm__("FUN_08267120");
void gm_vmg_set(void *p, int x) __asm__("FUN_08261340");
int gm_play_pg(void *p, int x) __asm__("FUN_08208560");
extern "C" int puts(const char *s);
extern const char gm_s_wake[] __asm__("s_082bbdc4");

struct gm_nc4;
int gm_err(gm_nc4 *p, int code) __asm__("FUN_082117a0");
int gm_link_pgc(gm_nc4 *p, int n, int x) __asm__("FUN_082146a0");
int gm_link_pg(gm_nc4 *p, int n, int x) __asm__("FUN_08214860");

struct gm_nc4 {
    virtual void v0();
    virtual void v1();
    virtual int v2();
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
    virtual int f64();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();

    int x4;
    char sub_[4];
    char pad12[16 - 12];
    char lock[88 - 16];
    int x88;
    char pad92[180 - 92];
    int x180;

    gm_sub4 *sub() { return (gm_sub4 *)sub_; }
    int Go(int st) __asm__("FUN_0820d320");
    int Op620() __asm__("FUN_0820d620");
    int Op720() __asm__("FUN_0820d720");
    int Op820() __asm__("FUN_0820d820");
    int Next() __asm__("FUN_0820d860");
    int Prev() __asm__("FUN_0820d920");
    int Up() __asm__("FUN_0820d9e0");
    int GoUp() __asm__("FUN_0820daa0");
    int Top() __asm__("FUN_0820db60");
    int Pg(int n) __asm__("FUN_0820dbe0");
    int Resume() __asm__("FUN_0820dca0");
    int Menu() __asm__("FUN_0820dd60");
    int Exec(int st) __asm__("FUN_0820df40");
    int ExecCur() __asm__("FUN_0820dea0");
    void Wake() __asm__("FUN_0820dee0");
};

int gm_nc4::Go(int st)
{
    if (st == 0)
        return Menu();
    if (st == gm_state(this) && gm_dom(sub()->get()->f40()) != 4)
        return 0;
    int pg = gm_cur_pg4(this);
    switch (gm_dom(sub()->get()->f40())) {
    case 7:
        if (gm_pgc_has(gm_pgc4(sub()->get()->info())))
            return gm_err(this, 0x8000002c);
    case 6:
        if (gm_pg_valid4(gm_pg4(this), pg))
            return gm_err(this, 0x8000002c);
        gm_lock(lock);
        gm_set_st(sub()->get()->f40(), st);
        return v2();
    case 4:
        if (st != 0x10000 && gm_pg_valid4(gm_pg4(this), pg))
            break;
        return Exec(st);
    case 3:
    case 8: {
        if (st != 0x10000 && gm_pg_valid4(gm_pg4(this), pg))
            break;
        int r = gm_jump(this, st);
        if (r)
            return gm_err(this, r);
        if (st == 0x10000)
            sub()->get()->obj()->f88(1);
        else
            sub()->get()->obj()->f88(0);
        return 0;
    }
    default:
        return gm_err(this, 0x8000002b);
    }
    return gm_err(this, 0x8000002c);
}
