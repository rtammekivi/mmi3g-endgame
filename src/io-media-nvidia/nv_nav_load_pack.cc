/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvHmsf {
    unsigned char h;
    unsigned char m;
    unsigned char s;
    unsigned char f;
    NvHmsf();
    NvHmsf operator+(const NvHmsf &o) const __asm__("FUN_081131e0");
};

struct go_pgc {
    int x0;
    int x4;
    int x8;

    NvHmsf cell_offset(int cell) __asm__("FUN_0826b500");
    int angle_index(int cell) __asm__("FUN_0826b6a0");
    int in_angle(int cell) __asm__("FUN_0826ade0");
    int multi(int cell) __asm__("FUN_0826ada0");
    int mode(int cell) __asm__("FUN_0826ad60");
    int valid(int cell) __asm__("FUN_0826a8c0");
};

struct go_dsi {
    NvHmsf *search() __asm__("FUN_0826c680");
    int mode() __asm__("FUN_0826c620");
    int get24() __asm__("FUN_0826c660");
};

struct go_hli {
    int update(int force, int p) __asm__("FUN_0826ca80");
    unsigned int buttons() __asm__("FUN_0826ce60");
};

struct go_info {
    int load_pci(int p) __asm__("FUN_08200d00");
    int load_dsi(int p) __asm__("FUN_08200f80");
    go_dsi *dsi() __asm__("FUN_08202d60");
    void *cells() __asm__("FUN_08202da0");
    go_hli *hli() __asm__("FUN_08202dc0");
    int cur_cell() __asm__("FUN_08203780");
    int caps() __asm__("FUN_082010c0");
};

struct go_gprm {
    void timer_start() __asm__("FUN_08267100");
};

struct go_sprm {
    void timer_check() __asm__("FUN_082611e0");
};

struct go_disc {
    go_gprm *gprm() __asm__("FUN_08205b20");
    go_sprm *sprm() __asm__("FUN_08205ae0");
    int mode() __asm__("FUN_08205d20");
    void set_start(const NvHmsf &t) __asm__("FUN_082064c0");
    void set_w1(int v) __asm__("FUN_08206820");
    void set_w3(int v) __asm__("FUN_08206880");
};

struct go_stream {
    int set2(int a, int b) __asm__("FUN_08207680");
};

struct go_dec {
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
    virtual int set_mode(int m);
};

struct go_dvd {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual go_dec *dec();
    virtual void v4();
    virtual void v5();
    virtual go_info *info();
    virtual void v7();
    virtual go_stream *stream();
    virtual void v9();
    virtual go_disc *disc();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual int stop(int a, int mode);
};

struct go_base {
    virtual void v0();
    virtual void v1();
    virtual go_dvd *dvd();
};

struct go_b0 {
    virtual void w0();
    int x4;
};

struct go_ats : go_b0, go_base {
    char pad12[64 - 12];
    int x64;
    int x68;
    char pad72[88 - 72];
    int x88;
    char pad92[100 - 92];
    int x100;
    int x104;
    int x108;
    char pad112[168 - 112];
    int x168;

    int LoadNav(int buf, int pts) __asm__("FUN_08210f60");
    go_pgc *PgcGet() __asm__("FUN_082145e0");
    void SetOffset(int cell, NvHmsf t) __asm__("FUN_08215d40");
    int Locate(int n, void *cells, int *lbn, int *a, int *b) __asm__("FUN_08212ce0");
    int Flag() __asm__("FUN_08215f00");
    int Started(int r) __asm__("FUN_08211880");
    int Exec(int st) __asm__("FUN_0820df40");
    int Go(int st) __asm__("FUN_0820d320");
};

int go_ats::LoadNav(int buf, int pts)
{
    int still = 0;
    int r = dvd()->info()->load_pci(buf);
    if (r != 0)
        return Started(r);
    r = dvd()->info()->load_dsi(buf);
    if (r != 0)
        return Started(r);
    x100 = pts;
    go_dsi *dsi = dvd()->info()->dsi();
    void *cells = dvd()->info()->cells();
    go_hli *hli = dvd()->info()->hli();
    hli->update(x68, pts);
    if (x68 != 0) {
        if (hli->buttons() != 0 && x88 != 0)
            still = 1;
        dvd()->disc()->gprm()->timer_start();
        dvd()->disc()->sprm()->timer_check();
    }
    int cell;
    if (PgcGet()->x8 == 1)
        cell = x108;
    else
        cell = dvd()->info()->cur_cell();
    NvHmsf off = PgcGet()->cell_offset(cell);
    NvHmsf t = off + *dsi->search();
    if (x108 != cell || x68 != 0) {
        x108 = cell;
        SetOffset(cell, t);
        int n = PgcGet()->angle_index(cell);
        dvd()->disc()->set_w1(n);
        if (PgcGet()->in_angle(cell) && !PgcGet()->multi(cell))
            dvd()->disc()->set_w3(1);
        else if (!PgcGet()->in_angle(x104) || !PgcGet()->multi(x104))
            dvd()->disc()->set_w3(0);
    } else {
        dvd()->disc()->set_start(t);
    }
    x68 = 0;
    int m = dsi->mode();
    if (x168 != m) {
        r = dvd()->dec()->set_mode(m);
        if (r != 0)
            return Started(r);
        x168 = m;
    }
    int lbn, a, b;
    bool play = true;
    if (Locate(cell, cells, &lbn, &a, &b))
        play = Flag() == 0x10000 && PgcGet()->mode(cell);
    if (play) {
        r = dvd()->stream()->set2(x100, dsi->get24());
        if (r != 0)
            return Started(r);
    }
    if (dvd()->disc()->mode() == 4) {
        if (dvd()->info()->caps() & 0x80000)
            still = 1;
    }
    if (Flag() != 0x10000 && dvd()->disc()->mode() != 4 && PgcGet()->valid(cell)) {
        x64 = 1;
        return Go(0x10000);
    }
    if (x88 != 0)
        return dvd()->stop(0, 4);
    if (still)
        return Exec(Flag());
    return dvd()->stop(0, 3);
}
