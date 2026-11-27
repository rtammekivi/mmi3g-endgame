/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct go_pgc;

struct go_pos {
    int a;
    int b;
    go_pos() : a(0) {}
};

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
    virtual void v17();
    virtual int reset();
    virtual int set_pos(const go_pos &p);
    virtual int flush();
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
void go_timer_stop(go_timer *t) __asm__("FUN_08166900");
void *go_disc_cache(void *disc) __asm__("FUN_08205b20");
void go_cache_reset(void *c) __asm__("FUN_082670e0");
void go_id_reset(void *id) __asm__("FUN_08261320");
int go_stream_stop(void *s) __asm__("FUN_08208600");
void go_audio_reset(void *a) __asm__("FUN_0826ccc0");
int go_info_dvda3(void *info, int x) __asm__("FUN_081ffb60");
int go_info_dvda4(void *info, int x) __asm__("FUN_082001c0");
int go_info_dvda5(void *info, int x) __asm__("FUN_08200520");
int go_info_dvda6(void *info, int x) __asm__("FUN_081ffe80");
int go_info_has(void *info, unsigned int a, unsigned int b) __asm__("FUN_08201280");
int go_info_pos(void *info, unsigned int a, unsigned int b, unsigned int *pp, unsigned int *px, unsigned int *py) __asm__("FUN_08201c60");
void go_disc_mode(void *disc, int m) __asm__("FUN_08205e20");
void go_disc_title(void *disc, unsigned int a) __asm__("FUN_08206160");
void go_id_pos(void *id, unsigned int p) __asm__("FUN_08260be0");
void go_id_a(void *id, unsigned int a) __asm__("FUN_08260ba0");
void go_id_b(void *id, unsigned int b) __asm__("FUN_08260c60");
int go_info_has_trk(void *info, unsigned int a, unsigned int b) __asm__("FUN_082012e0");
int go_info_lookup(void *info, unsigned int a, unsigned int b, unsigned int *pa, unsigned int *pb, unsigned int *c) __asm__("FUN_08201da0");
int go_info_title(void *info, unsigned int t) __asm__("FUN_082008c0");
void go_disc_flag(void *disc, int f) __asm__("FUN_08205de0");
void go_id_trk(void *id, unsigned short n) __asm__("FUN_08261060");
void go_id_ta(void *id, unsigned short n) __asm__("FUN_082610a0");
void go_id_tb(void *id, unsigned short n) __asm__("FUN_08261120");
void go_id_tflag(void *id, int f) __asm__("FUN_082611a0");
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

struct go_rs {
    unsigned int cell : 8;
    unsigned int title : 7;
    unsigned int chap : 6;
    unsigned int : 11;
    unsigned int pos : 15;
    unsigned int prog : 7;
    unsigned int : 10;
};

int go_info_ff2c0(void *info, int x) __asm__("FUN_081ff2c0");
int go_info_track(void *info, unsigned int t, int x, unsigned int *pos) __asm__("FUN_08202780");
int go_info_cell(void *info, int e, int s) __asm__("FUN_082037c0");
void go_id_pos2(void *id, unsigned int p) __asm__("FUN_08260c20");

struct go_ats : go_b0, go_base {
    int x12;
    go_timer timer;
    char pad20[68 - 20];
    int x68;
    int x72;
    int x76;
    int x80;
    int x84;
    int x88;
    char pad92[100 - 92];
    int x100;
    int x104;
    int x108;
    int x112;
    int x116;
    char pad120[132 - 120];
    unsigned int x132;
    char pad136[140 - 136];
    int x140;
    go_shuffle shuffle;
    char pad148[172 - 148];
    int x172;
    int x176;
    int x180;
    int x184;
    go_rs rs;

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
    int Info(int x) __asm__("FUN_08214a80");
    int ClearPos() __asm__("FUN_08214ee0");
    int AudioChanged(unsigned int n) __asm__("FUN_082152e0");
    int EndA() __asm__("FUN_08215340");
    int EndB() __asm__("FUN_08215380");
    int Select(unsigned int a, unsigned int b, unsigned int *c) __asm__("FUN_08215440");
    int PlayTrack(unsigned int a, unsigned int b, unsigned int *c, int *d) __asm__("FUN_08215640");
    int Open(int type, int b, int c, int cell, int e) __asm__("FUN_082159c0");
    void SetCell(int cell) __asm__("FUN_08215d00");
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








int go_ats::Open(int type, int b, int c, int cell, int e)
{
    Stop();
    switch (type) {
    case 3: {
        int r = go_info_dvda3(dvd()->info(), c);
        if (r != 0)
            return Err(r);
        break;
    }
    case 4: {
        int r = go_info_ff2c0(dvd()->info(), b);
        if (r != 0)
            return Err(r);
        r = go_info_dvda4(dvd()->info(), c);
        if (r != 0)
            return Err(r);
        break;
    }
    default:
        return Err(0x8000002a);
    }
    go_disc_mode(dvd()->disc(), type);
    go_disc_set(dvd()->disc(), 0x10000);
    x88 = 0;
    go_disc_title(dvd()->disc(), 0);
    if (x180 != 0) {
        unsigned int pos = 0;
        int t = go_info_track(dvd()->info(), rs.title, 0, &pos);
        if (t != 0)
            return Err(t);
        go_id_pos(go_disc_id(dvd()->disc()), pos);
        go_id_a(go_disc_id(dvd()->disc()), rs.title);
        go_id_pos2(go_disc_id(dvd()->disc()), rs.pos);
    }
    SetCell(cell);
    x104 = cell;
    x108 = cell;
    int s2 = Start();
    if (s2 != 0)
        return Err(s2);
    int lbn;
    if (e != 0) {
        int s = go_sub_get(go_disc_id(dvd()->disc()));
        lbn = go_info_cell(dvd()->info(), e, s);
    } else {
        lbn = go_lbn_a(PgcGet(), x104);
    }
    return Seek(lbn);
}
