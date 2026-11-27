/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct go_pgc;

struct go_out {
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
    virtual void set_range(int a, int b);
    virtual void v13();
    virtual void set_ats(int z, int a, int b, int c);
    virtual void set_sub(int z, int a, int b, int c);
    virtual void v16();
    virtual void set_audio(int n);
    virtual void v18();
    virtual void set_mode(int m);
};

struct go_sub {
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
    virtual int set(int v);
};

struct go_dvd {
    virtual void v0();
    virtual void v1();
    virtual go_out *out();
    virtual go_sub *sub();
    virtual void v4();
    virtual void v5();
    virtual void *info();
    virtual void *info2();
    virtual void *stream();
    virtual void v9();
    virtual void *disc();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual int stop(int a, int mode);
};

struct go_timer {
    int x0;
};

void go_timer_set(go_timer *t, int ms) __asm__("FUN_08166680");
int go_disc_type(void *disc) __asm__("FUN_08205d20");
int go_disc_pos(void *disc) __asm__("FUN_08205e00");
int go_cell_still(go_pgc *p, int n) __asm__("FUN_0826ab00");
int go_cell_check(go_pgc *p, int n) __asm__("FUN_0826ac40");
int go_cell_mode(go_pgc *p, int n) __asm__("FUN_0826ad60");
struct go_shuffle {
    int x0;
};

unsigned int go_shuffle_next(go_shuffle *s, unsigned int n) __asm__("FUN_082172c0");
unsigned int go_shuffle_rand(go_shuffle *s) __asm__("FUN_08217340");
int go_pgc_mode(go_pgc *p) __asm__("FUN_0826aae0");
unsigned int go_pgc_groups(go_pgc *p) __asm__("FUN_0826a7a0");
int go_pgc_still(go_pgc *p) __asm__("FUN_0826ab20");
int go_pgc_check(go_pgc *p) __asm__("FUN_0826ac00");
int go_pgc_title(go_pgc *p) __asm__("FUN_0826aa60");
struct go_disc_info {
    char pad0[40];
    int x40;
};

int go_pgc_type(go_pgc *p) __asm__("FUN_0826a880");
void go_disc_type_set(void *disc, int t) __asm__("FUN_082063c0");
go_disc_info *go_disc_info_get(void *disc) __asm__("FUN_08205ac0");
int go_title_ats(void *info) __asm__("FUN_08202e80");
int go_zone_lock(void *id) __asm__("FUN_08260f00");
void go_zone_set(void *id, int v) __asm__("FUN_08260e80");
int go_ats_valid(int ats) __asm__("FUN_0812c5e0");
int go_ats_def(int ats) __asm__("FUN_0812c600");
int go_pgc_sub(go_pgc *p) __asm__("FUN_0826ae00");
int go_zone_get(void *id) __asm__("FUN_08260a40");
void go_zone_put(void *id, int z) __asm__("FUN_08260a20");
int go_info_ats(void *info) __asm__("FUN_082033a0");
int go_info_find(void *info, int *z, int *n) __asm__("FUN_082034e0");
int go_info_a(void *info, int z) __asm__("FUN_08202f40");
int go_info_b(void *info, int z) __asm__("FUN_08203040");
int go_a_valid(int a) __asm__("FUN_0812c840");
int go_stream_ats(void *s, int a, int b, int n) __asm__("FUN_082078e0");
int go_sub_get(void *id) __asm__("FUN_08260ac0");
int go_sub_on(void *id) __asm__("FUN_08260b00");
void go_sub_put(void *id, int z, int on) __asm__("FUN_08260a60");
int go_info_subs(void *info) __asm__("FUN_08203440");
int go_info_sub_find(void *info, int *z, int *n) __asm__("FUN_08203600");
int go_info_sub(void *info, int z) __asm__("FUN_08203100");
int go_ats_sub(int ats) __asm__("FUN_0812c5c0");
int go_stream_sub(void *s, int a, int b, int n, int on) __asm__("FUN_08207940");
struct go_elem {
    char pad0[6];
    char f6[50];
};

struct go_tinfo {
    char pad0[40];
    go_elem arr[313];
    char pad44c8[0x44d0 - 40 - 313 * 56];
    int idx;
};

struct go_e16 {
    char b[16];
};

struct go_e18 {
    char b[18];
};

struct go_ptbl {
    char pad0[32];
    go_e16 a[8];
    go_e18 b[8];
};

go_pgc *go_get_pgc(void *info) __asm__("FUN_08202d00");
go_tinfo *go_tinfo_get(void *info) __asm__("FUN_08202cc0");
go_ptbl *go_ptbl_get(void *info) __asm__("FUN_08202c40");
int go_pgc_ka(go_pgc *p, int n) __asm__("FUN_0826f2e0");
int go_pgc_kb(go_pgc *p, int n) __asm__("FUN_0826f320");
int go_stream_title(void *s, go_elem *e, char *f) __asm__("FUN_082079a0");
int go_stream_prog(void *s, go_e16 *a, go_e18 *b) __asm__("FUN_08207a00");
void *go_info_vts(void *info) __asm__("FUN_08202c80");
int go_vts_ats(void *v) __asm__("FUN_081fe020");
int go_ats_valid2(int ats) __asm__("FUN_0812cc00");
int go_ats_def2(int ats) __asm__("FUN_0812cc20");
int go_stream_ats2(void *s, int ats, int v) __asm__("FUN_08207a60");
go_pgc *go_get_pgc2(void *info) __asm__("FUN_08202d20");
go_pgc *go_get_pgc3(void *info) __asm__("FUN_08202d40");
go_pgc *go_get_pgc4(void *info) __asm__("FUN_08202ce0");
void *go_info_audio(void *info) __asm__("FUN_08202dc0");
unsigned int go_audio_count(void *a) __asm__("FUN_0826ce60");
int go_audio_select(void *a, int f, int x, int *out) __asm__("FUN_0826d180");
int go_audio_set(void *a, unsigned int n) __asm__("FUN_0826d020");
int go_audio_end(void *a) __asm__("FUN_0826d160");
unsigned int go_audio_get(void *id) __asm__("FUN_08260d00");
void go_audio_put(void *id, unsigned int n) __asm__("FUN_08260ca0");
void go_disc_set(void *disc, int f) __asm__("FUN_08206740");
int go_stream_range(void *s, int a, int b, int f, int g) __asm__("FUN_08207880");

struct go_base {
    virtual void v0();
    virtual void v1();
    virtual go_dvd *dvd();
    virtual go_dvd *dvd2();
};

struct go_b0 {
    virtual void w0();
    virtual void w1();
    virtual void w2();
    virtual void w3();
    virtual void w4();
    virtual int resume();
    virtual void w6();
    virtual void w7();
    virtual void w8();
    virtual void w9();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual void w13();
    virtual void w14();
    virtual void w15();
    virtual void w16();
    virtual void w17();
    virtual void w18();
    virtual void w19();
    virtual void w20();
    virtual void w21();
    virtual int play_title(int n);
    int x4;
};

void *go_disc_id(void *disc) __asm__("FUN_08205ae0");
int go_disc_zone(void *id) __asm__("FUN_08260b80");
int go_stream_mode(void *s, int flag) __asm__("FUN_08209320");

int go_cells_base(void *cells) __asm__("FUN_0826da80");
int go_cells_count(void *cells) __asm__("FUN_0826daa0");
int go_cells_first(void *cells) __asm__("FUN_0826db00");
int go_cells_last(void *cells) __asm__("FUN_0826db40");
int go_cells_lbn(void *cells, int zone) __asm__("FUN_0826db60");
int go_cells_single(void *cells) __asm__("FUN_0826dca0");
int go_cells_has_first(void *cells) __asm__("FUN_0826dce0");
int go_cells_has(void *cells, int zone) __asm__("FUN_0826dd00");

int go_lbn_a(go_pgc *p, int n) __asm__("FUN_0826acc0");
int go_lbn_b(go_pgc *p, int n) __asm__("FUN_0826ad00");
int go_cell_last(go_pgc *p, int n) __asm__("FUN_0826ad40");
int go_cell_multi(go_pgc *p, int n) __asm__("FUN_0826ada0");
int go_cell_next(go_pgc *p, int n, int zone, int *out) __asm__("FUN_0826aee0");
int go_cell_prev(go_pgc *p, int n, int zone, int *out) __asm__("FUN_0826af80");
int go_cell_group(go_pgc *p, int n) __asm__("FUN_0826b040");
int go_cell_angle(go_pgc *p, int n, int zone) __asm__("FUN_0826b120");
int go_cell_fwd(go_pgc *p, int n, int base) __asm__("FUN_0826b180");
int go_cell_back(go_pgc *p, int n, int base) __asm__("FUN_0826b1a0");
int go_cell_end(go_pgc *p, int n, int base) __asm__("FUN_0826b1c0");

struct go_ats : go_b0, go_base {
    int x12;
    go_timer timer;
    char pad20[100 - 20];
    int x100;
    int x104;
    int x108;
    int x112;
    char pad116[140 - 116];
    int x140;
    go_shuffle shuffle;
    char pad148[172 - 148];
    int x172;
    int x176;

    int Locate(int n, void *cells, int *lbn, int *a, int *b) __asm__("FUN_08212ce0");
    int Locate2(int n, void *cells, int *lbn, int *a, int *b) __asm__("FUN_08212f60");
    int Next() __asm__("FUN_08213160");
    int NoCell() __asm__("FUN_08213320");
    int NextFwd() __asm__("FUN_082133c0");
    int NextBack() __asm__("FUN_082134a0");
    int SetA(int n) __asm__("FUN_08212420");
    int Seek(int lbn) __asm__("FUN_08212760");
    int Last() __asm__("FUN_082136c0");
    int End() __asm__("FUN_082138e0");
    int Start() __asm__("FUN_08213a00");
    int InitRange() __asm__("FUN_08213ac0");
    int InitB() __asm__("FUN_08213c80");
    int InitD() __asm__("FUN_08213ec0");
    int InitC() __asm__("FUN_08213f40");
    int InitTitle() __asm__("FUN_082141a0");
    int InitProg(int n) __asm__("FUN_082142a0");
    int InitAudio() __asm__("FUN_082143e0");
    go_pgc *Pgc2() __asm__("FUN_082145a0");
    go_pgc *PgcGet() __asm__("FUN_082145e0");
    go_pgc *Pgc3() __asm__("FUN_08214620");
    go_pgc *CurPgc() __asm__("FUN_08214660");
    int SelAudio(unsigned int n, int play) __asm__("FUN_082146a0");
    int SetAudio(unsigned int n, int quiet) __asm__("FUN_08214860");
    int PlayGroup(unsigned int g) __asm__("FUN_08211d20");
    int Finish(int a) __asm__("FUN_08211ae0");
    int Mode(int f) __asm__("FUN_08215fc0");
    int Restart()
    {
        go_disc_set(dvd()->disc(), 0x10000);
        int r = go_stream_range(dvd()->stream(), x172, x176, Mode(0x10000), 0);
        if (r != 0)
            return Err(r);
        return resume();
    }
    void Stop() __asm__("FUN_08214bc0");
    int Cur() __asm__("FUN_08215420");
    int Err(int r) __asm__("FUN_082117a0");
    int Flag() __asm__("FUN_08215f00");
    int Skip(void *cells, int flag) __asm__("FUN_08215f80");
};


int go_ats::Locate2(int n, void *cells, int *lbn, int *a, int *b)
{
    int base = go_cells_base(cells);
    int zone = go_disc_zone(go_disc_id(dvd()->disc()));
    if (Flag() >= 0) {
        if (Flag() == 0x10000) {
            if (go_cell_end(PgcGet(), n, base) != 0)
                return 0;
        }
        if (go_cell_next(PgcGet(), n, zone, a) != 0) {
            *lbn = go_lbn_a(PgcGet(), *a);
            if (go_cell_last(PgcGet(), *a) != 0) {
                if (Flag() != 0x10000)
                    return 0;
                *b = go_cells_last(cells);
            }
        } else {
            return 0;
        }
    } else {
        if (go_cell_prev(PgcGet(), n, zone, a) == 0)
            return 0;
        if (go_cell_last(PgcGet(), *a) != 0)
            return 0;
        *lbn = go_lbn_b(PgcGet(), *a);
    }
    if (x140 == 1) {
        if (go_cell_group(PgcGet(), n) != go_cell_group(PgcGet(), *a))
            return 0;
    }
    return 1;
}

int go_ats::Next()
{
    if (go_disc_type(dvd()->disc()) == 3 && Flag() == 0x10000) {
        if (go_cell_mode(PgcGet(), x108) != 0) {
            dvd()->out()->set_mode(0xff);
            return dvd()->stop(0, 8);
        }
        int v = go_cell_still(PgcGet(), x108);
        if (v != 0) {
            if (v != 0xff)
                go_timer_set(&timer, v * 1000);
            dvd()->out()->set_mode(v);
            return dvd()->stop(0, 7);
        }
        Stop();
        return NoCell();
    }
    Stop();
    if (Flag() >= 0)
        return NextFwd();
    return NextBack();
}

int go_ats::NoCell()
{
    Stop();
    if (x140 == 0) {
        int c = Cur();
        int r = go_cell_check(PgcGet(), c);
        if (r != 0)
            return Err(r);
    }
    return NextFwd();
}

int go_ats::NextFwd()
{
    int c = Cur();
    int zone = go_disc_zone(go_disc_id(dvd()->disc()));
    int a;
    if (go_cell_next(PgcGet(), c, zone, &a) == 0)
        return Last();
    if (go_cell_group(PgcGet(), c) != go_cell_group(PgcGet(), a))
        return Last();
    return SetA(a);
}

int go_ats::NextBack()
{
    int c = Cur();
    int zone = go_disc_zone(go_disc_id(dvd()->disc()));
    int a;
    if (go_cell_prev(PgcGet(), c, zone, &a) == 0)
        return Restart();
    if (x140 == 1 && go_cell_group(PgcGet(), c) != go_cell_group(PgcGet(), a))
        return Restart();
    int n = a;
    x104 = n;
    x108 = n;
    return Seek(go_lbn_b(PgcGet(), n));
}

int go_ats::Last()
{
    int c = Cur();
    unsigned int g = go_cell_group(PgcGet(), c);
    if (x140 == 1)
        return PlayGroup(g);
    switch (go_pgc_mode(PgcGet())) {
    case 0:
        g++;
        if (g <= go_pgc_groups(PgcGet()))
            return PlayGroup(g);
        break;
    case 1:
        if (x112 != 0) {
            x112--;
            unsigned int n = go_pgc_groups(PgcGet());
            g = go_shuffle_next(&shuffle, n);
            return PlayGroup(g);
        }
        break;
    case 2:
        if (x112 != 0) {
            x112--;
            g = go_shuffle_rand(&shuffle);
            return PlayGroup(g);
        }
        break;
    default:
        return Err(0x80000043);
    }
    int v = go_pgc_still(PgcGet());
    if (v != 0) {
        if (v != 0xff)
            go_timer_set(&timer, v * 1000);
        dvd()->out()->set_mode(v);
        return dvd()->stop(0, 6);
    }
    return End();
}

int go_ats::End()
{
    Stop();
    go_disc_set(dvd()->disc(), 0x10000);
    if (x140 == 2)
        return Finish(1);
    int r = go_pgc_check(PgcGet());
    if (r != 0)
        return Err(r);
    int n = go_pgc_title(PgcGet());
    if (n != 0)
        return play_title(n);
    return dvd()->stop(0, 5);
}

int go_ats::Start()
{
    int t = go_pgc_type(PgcGet());
    go_disc_type_set(dvd()->disc(), t);
    int r;
    if ((r = InitRange()) != 0 || (r = InitB()) != 0 || (r = InitC()) != 0 || (r = InitD()) != 0)
        return Err(r);
    return 0;
}

int go_ats::InitRange()
{
    x172 = go_title_ats(dvd()->info());
    int lock = go_zone_lock(go_disc_id(dvd()->disc()));
    if (go_ats_valid(x172) == 0)
        x176 = 0;
    else if (lock == 0) {
        if (go_ats_def(x172) == 0) {
            if (go_disc_info_get(dvd()->disc())->x40 == 2)
                x176 = 1;
            else
                x176 = 2;
        } else
            x176 = go_ats_def(x172);
    } else
        x176 = 0;
    int r = go_stream_range(dvd()->stream(), x172, x176, Mode(Flag()), 0);
    if (r != 0)
        return Err(r);
    dvd()->out()->set_range(x172, x176);
    go_zone_set(go_disc_id(dvd()->disc()), x176);
    return 0;
}

int go_ats::InitB()
{
    int z = go_zone_get(go_disc_id(dvd()->disc()));
    int n = 0;
    int ats = go_info_ats(dvd()->info());
    int b = 0;
    int a = 0;
    if (go_disc_type(dvd()->disc()) == 4)
        return 0;
    if (go_info_find(dvd()->info(), &z, &n) != 0) {
        a = go_info_a(dvd()->info(), z);
        if (go_a_valid(a) != 0)
            b = go_info_b(dvd()->info(), z);
    }
    int r = go_stream_ats(dvd()->stream(), a, b, n);
    if (r != 0)
        return Err(r);
    dvd()->out()->set_ats(z, ats, a, b);
    if (go_disc_pos(dvd()->disc()) == 5)
        go_zone_put(go_disc_id(dvd()->disc()), z);
    return 0;
}

int go_ats::InitD()
{
    int v = go_pgc_sub(PgcGet());
    int r = dvd()->sub()->set(v);
    if (r == 0)
        return 0;
    return Err(r);
}

int go_ats::InitC()
{
    int z = go_sub_get(go_disc_id(dvd()->disc()));
    int n = 0;
    int on = go_sub_on(go_disc_id(dvd()->disc()));
    int subs = go_info_subs(dvd()->info());
    int s = 0;
    if (go_info_sub_find(dvd()->info(), &z, &n) != 0) {
        s = go_info_sub(dvd()->info(), z);
        if (go_disc_pos(dvd()->disc()) != 5)
            on = 1;
    } else {
        on = 0;
    }
    if (z == 62 || z == 63)
        on = 0;
    int r = go_stream_sub(dvd()->stream(), go_ats_sub(go_title_ats(dvd()->info())), s, n, on);
    if (r != 0)
        return Err(r);
    dvd()->out()->set_sub(z, subs, on, s);
    if (go_disc_pos(dvd()->disc()) == 5)
        go_sub_put(go_disc_id(dvd()->disc()), z, on);
    return 0;
}

int go_ats::InitTitle()
{
    go_tinfo *a = go_tinfo_get(dvd()->info());
    go_elem *e = &a->arr[a->idx];
    go_tinfo *b = go_tinfo_get(dvd()->info());
    char *f = b->arr[b->idx].f6;
    int r = go_stream_title(dvd()->stream(), e, f);
    if (r == 0)
        return 0;
    return Err(r);
}

int go_ats::InitProg(int n)
{
    int k = go_pgc_ka(go_get_pgc(dvd()->info()), n);
    go_e16 *a = &go_ptbl_get(dvd()->info())->a[k];
    int m = go_pgc_kb(go_get_pgc(dvd()->info()), n);
    go_e18 *b = &go_ptbl_get(dvd()->info())->b[m];
    int r = go_stream_prog(dvd()->stream(), a, b);
    if (r == 0)
        return 0;
    return Err(r);
}

int go_ats::InitAudio()
{
    int ats = go_vts_ats(go_info_vts(dvd()->info()));
    int lock = go_zone_lock(go_disc_id(dvd()->disc()));
    if (go_ats_valid2(ats) == 0)
        x176 = 0;
    else if (lock == 0) {
        if (go_ats_def2(ats) == 0) {
            if (go_disc_info_get(dvd()->disc())->x40 == 2)
                x176 = 1;
            else
                x176 = 2;
        } else
            x176 = go_ats_def2(ats);
    } else
        x176 = 0;
    int r = go_stream_ats2(dvd()->stream(), ats, x176);
    if (r != 0)
        return Err(r);
    go_zone_set(go_disc_id(dvd()->disc()), x176);
    return 0;
}

go_pgc *go_ats::Pgc2()
{
    return go_get_pgc2(dvd2()->info2());
}

go_pgc *go_ats::PgcGet()
{
    return go_get_pgc3(dvd()->info());
}

go_pgc *go_ats::Pgc3()
{
    return go_get_pgc4(dvd2()->info2());
}

go_pgc *go_ats::CurPgc()
{
    return go_get_pgc(dvd()->info());
}

