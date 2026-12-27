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

struct go_shuffle {
    int x0;
};

int go_sub_get(void *id) __asm__("FUN_08260ac0");
void go_audio_put(void *id, unsigned int n) __asm__("FUN_08260ca0");
int go_info_dvda5(void *info, int x) __asm__("FUN_08200520");
void go_disc_mode(void *disc, int m) __asm__("FUN_08205e20");
void go_disc_title(void *disc, unsigned int a) __asm__("FUN_08206160");
void go_id_pos(void *id, unsigned int p) __asm__("FUN_08260be0");
void go_id_a(void *id, unsigned int a) __asm__("FUN_08260ba0");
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

int go_lbn_a(go_pgc *p, int n) __asm__("FUN_0826acc0");
int go_cell_multi(go_pgc *p, int n) __asm__("FUN_0826ada0");
int go_cell_angle(go_pgc *p, int n, int zone) __asm__("FUN_0826b120");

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
int go_info_track(void *info, unsigned int t, int *vts, unsigned int *pos) __asm__("FUN_08202780");
int go_info_cell(void *info, int e, int s) __asm__("FUN_082037c0");
void go_id_pos2(void *id, unsigned int p) __asm__("FUN_08260c20");

int go_cell_a(go_pgc *p, int n) __asm__("FUN_0826ade0");
int go_info_time(void *info, int t) __asm__("FUN_08200c40");
void *go_ctx_angle(void *info) __asm__("FUN_08202d60");
int go_angle_find(void *p, int a, int *out) __asm__("FUN_0826c6a0");
int go_shuffle_assign(go_shuffle *d, const go_shuffle *s) __asm__("FUN_082172a0");
struct go_ats;
int go_rsm_clear(go_ats *a) __asm__("FUN_082118c0");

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
    go_shuffle saved;

    int Resume() __asm__("FUN_0820fb60");

    int Seek(int lbn) __asm__("FUN_08212760");
    int Start() __asm__("FUN_08213a00");
    go_pgc *PgcGet() __asm__("FUN_082145e0");
    void SetCell(int cell) __asm__("FUN_08215d00");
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
    int Err(int r) __asm__("FUN_082117a0");
};

int go_ats::Resume()
{
    Stop();
    if (x180 == 0)
        return Err(0x80000047);
    go_rsm_clear(this);
    int vts;
    unsigned int pos;
    int r = go_info_track(dvd()->info(), rs.title, &vts, &pos);
    if (r != 0)
        return Err(r);
    go_disc_mode(dvd()->disc(), 5);
    go_disc_set(dvd()->disc(), 0x10000);
    x88 = r;
    go_id_a(go_disc_id(dvd()->disc()), rs.title);
    go_id_pos(go_disc_id(dvd()->disc()), pos);
    go_audio_put(go_disc_id(dvd()->disc()), rs.chap);
    go_id_pos2(go_disc_id(dvd()->disc()), rs.pos);
    SetCell(rs.cell);
    x112 = rs.prog;
    go_shuffle_assign(&shuffle, &saved);
    x104 = rs.cell;
    x108 = rs.cell;
    r = go_info_ff2c0(dvd()->info(), vts);
    if (r != 0)
        return Err(r);
    go_disc_title(dvd()->disc(), rs.title);
    r = go_info_dvda5(dvd()->info(), rs.pos);
    if (r != 0)
        return Err(r);
    r = Start();
    if (r != 0)
        return Err(r);
    int time = x184;
    if (go_cell_a(PgcGet(), x104) && !go_cell_multi(PgcGet(), x104)) {
        int zone = go_disc_zone(go_disc_id(dvd()->disc()));
        x104 = go_cell_angle(PgcGet(), rs.cell, zone);
        x108 = x104;
        if (time != 0) {
            r = go_info_time(dvd()->info(), time);
            if (r != 0)
                return Err(r);
            int n;
            if (go_angle_find(go_ctx_angle(dvd()->info()), zone, &n))
                time = n;
        }
    }
    int lbn;
    if (time != 0) {
        int s = go_sub_get(go_disc_id(dvd()->disc()));
        lbn = go_info_cell(dvd()->info(), time, s);
    } else {
        lbn = go_lbn_a(PgcGet(), x104);
    }
    return Seek(lbn);
}
