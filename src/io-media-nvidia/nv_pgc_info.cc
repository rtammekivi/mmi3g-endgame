/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct pg_sprm;
pg_sprm *pg_sprm_of(void *p) __asm__("FUN_08205b00");
int pg_agln(pg_sprm *s) __asm__("FUN_08260b80");
int pg_aspect_mode(pg_sprm *s) __asm__("FUN_08260ea0");
void *pg_vts_attr(void *p) __asm__("FUN_08202e80");
int pg_is_wide(void *v) __asm__("FUN_0812c5e0");

struct pg_cmds;
int pg_cmds_get(pg_cmds *c, void *ctx) __asm__("FUN_08266940");
int pg_cmds_cell(pg_cmds *c, void *ctx, int n) __asm__("FUN_08266ae0");

struct pg_nav {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void *vts();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void *sprm();
};

struct pg_cell {
    unsigned cat;
    unsigned time;
    unsigned first;
    unsigned ilvu_end;
    unsigned last_vobu;
    unsigned last;
};

struct pg_audio {
    unsigned short : 8;
    unsigned short num : 3;
    unsigned short : 4;
    unsigned short avail : 1;
};

struct pg_subp {
    unsigned ps : 5;
    unsigned : 3;
    unsigned lb : 5;
    unsigned : 3;
    unsigned wide : 5;
    unsigned : 3;
    unsigned sd : 5;
    unsigned : 2;
    unsigned avail : 1;
};

struct pg_mode {
    unsigned char count : 7;
    unsigned char shuffle : 1;
};

struct pg_info {
    virtual void v0();
    virtual void v1();
    virtual void *ctx();
    virtual pg_nav *nav();

    char pad4[8];
    pg_cell cells[255];
    unsigned hdr;
    unsigned time;
    unsigned prohibited;
    unsigned short audio[8];
    unsigned subp[32];
    unsigned short next;
    unsigned short prev;
    unsigned short goup;
    unsigned char mode;
    unsigned char still;
    unsigned palette[16];
    char pad18d8[10];
    unsigned char ncellcmds;
    char pad18e3;
    char pre[8];
    char post[8];
    char cell[8];
    char pad18fc[0x1cfc - 0x18fc];
    unsigned char progmap[256];

    int num_prog() __asm__("FUN_0826a7a0");
    int num_cells() __asm__("FUN_0826a7c0");
    int prog_cell(int pg) __asm__("FUN_0826a7e0");
    unsigned *playback_time() __asm__("FUN_0826a880");
    unsigned *cell_time(int c) __asm__("FUN_0826a8a0");
    int cell_b21(int c) __asm__("FUN_0826a8c0");
    int audio_avail(int n) __asm__("FUN_0826a8e0");
    int subp_avail(int n) __asm__("FUN_0826a900");
    int audio_num(int n) __asm__("FUN_0826a920");
    int subp_stream(int n) __asm__("FUN_0826a940");
    unsigned prohibited_ops() __asm__("FUN_0826aa40");
    unsigned short next_pgc() __asm__("FUN_0826aa60");
    unsigned short prev_pgc() __asm__("FUN_0826aa80");
    unsigned short goup_pgc() __asm__("FUN_0826aaa0");
    int play_count() __asm__("FUN_0826aac0");
    int play_mode() __asm__("FUN_0826aae0");
    int cell_cmd(int c) __asm__("FUN_0826ab00");
    int still_time() __asm__("FUN_0826ab20");
    unsigned audio_mask() __asm__("FUN_0826ab40");
    unsigned subp_mask() __asm__("FUN_0826ab80");
    int pre_cmds() __asm__("FUN_0826abc0");
    int post_cmds() __asm__("FUN_0826ac00");
    int cell_cmds(int c) __asm__("FUN_0826ac40");
    unsigned cell_first(int c) __asm__("FUN_0826acc0");
    unsigned cell_ilvu_end(int c);
    unsigned cell_last_vobu(int c) __asm__("FUN_0826ad00");
    unsigned cell_last(int c);
    int cell_b25(int c) __asm__("FUN_0826ad40");
    int cell_b22(int c) __asm__("FUN_0826ad60");
    int cell_b27(int c);
    int cell_angle_first(int c) __asm__("FUN_0826ada0");
    int cell_in_angle(int c) __asm__("FUN_0826ade0");
    unsigned *pal() __asm__("FUN_0826ae00");
};

int pg_info::num_prog()
{
    return hdr >> 8 & 127;
}

int pg_info::num_cells()
{
    return hdr & 0xff;
}

int pg_info::prog_cell(int pg)
{
    if (pg == 0 || pg > (hdr >> 8 & 127))
        return 0;
    int c = progmap[pg - 1];
    if ((cells[c - 1].cat >> 28 & 3) == 1)
        c += pg_agln(pg_sprm_of(nav()->sprm())) - 1;
    return c;
}

unsigned *pg_info::playback_time()
{
    return &time;
}

unsigned *pg_info::cell_time(int c)
{
    return &cells[c - 1].time;
}

int pg_info::cell_b21(int c)
{
    return cells[c - 1].cat >> 21 & 1;
}

int pg_info::audio_avail(int n)
{
    return audio[n] >> 15 & 1;
}

int pg_info::subp_avail(int n)
{
    return subp[n] >> 31 & 1;
}

int pg_info::audio_num(int n)
{
    return audio[n] >> 8 & 7;
}

int pg_info::subp_stream(int n)
{
    int m = pg_aspect_mode(pg_sprm_of(nav()->sprm()));
    void *v = pg_vts_attr(nav()->vts());
    switch (m) {
    case 0:
        if (!pg_is_wide(v))
            return subp[n] >> 24 & 31;
        return subp[n] >> 16 & 31;
    case 1:
        return subp[n] & 31;
    case 2:
        return subp[n] >> 8 & 31;
    }
    return 0;
}

unsigned pg_info::prohibited_ops()
{
    return prohibited;
}

unsigned short pg_info::next_pgc()
{
    return next;
}

unsigned short pg_info::prev_pgc()
{
    return prev;
}

unsigned short pg_info::goup_pgc()
{
    return goup;
}

int pg_info::play_count()
{
    return (mode & 127) + 1;
}

int pg_info::play_mode()
{
    unsigned m = mode;
    int r = 0;
    if (m)
        r = (m >> 7 & 1) ? 2 : 1;
    return r;
}

int pg_info::cell_cmd(int c)
{
    return cells[c - 1].cat >> 8 & 0xff;
}

int pg_info::still_time()
{
    return still;
}

unsigned pg_info::audio_mask()
{
    unsigned m = 0;
    for (unsigned i = 0; i < 8; i++)
        if (audio[i] >> 15 & 1)
            m |= 1 << i;
    return m;
}

unsigned pg_info::subp_mask()
{
    unsigned m = 0;
    for (unsigned i = 0; i < 32; i++)
        if (subp[i] >> 31 & 1)
            m |= 1 << i;
    return m;
}

int pg_info::pre_cmds()
{
    return pg_cmds_get((pg_cmds *)pre, ctx());
}

int pg_info::post_cmds()
{
    return pg_cmds_get((pg_cmds *)post, ctx());
}

int pg_info::cell_cmds(int c)
{
    unsigned n = cells[c - 1].cat & 0xff;
    if (n == 0 || n > ncellcmds)
        return 0;
    return pg_cmds_cell((pg_cmds *)cell, ctx(), n - 1);
}

unsigned pg_info::cell_first(int c)
{
    return cells[c - 1].first;
}

unsigned pg_info::cell_ilvu_end(int c)
{
    unsigned a = cells[c - 1].ilvu_end;
    unsigned b = cells[c - 1].last;
    if (a > b)
        return b;
    return a;
}

unsigned pg_info::cell_last_vobu(int c)
{
    return cells[c - 1].last_vobu;
}

unsigned pg_info::cell_last(int c)
{
    return cells[c - 1].last;
}

int pg_info::cell_b25(int c)
{
    return cells[c - 1].cat >> 25 & 1;
}

int pg_info::cell_b22(int c)
{
    return cells[c - 1].cat >> 22 & 1;
}

int pg_info::cell_b27(int c)
{
    return cells[c - 1].cat >> 27 & 1;
}

int pg_info::cell_angle_first(int c)
{
    int r = 0;
    if ((cells[c - 1].cat >> 28 & 3) == 1 && (cells[c - 1].cat >> 24 & 1))
        r = 1;
    return r;
}

int pg_info::cell_in_angle(int c)
{
    return (cells[c - 1].cat >> 28 & 3) == 1;
}

unsigned *pg_info::pal()
{
    return palette;
}
