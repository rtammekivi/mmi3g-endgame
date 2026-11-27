/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvHmsf {
    unsigned char h;
    unsigned char m;
    unsigned char s;
    unsigned char f;
    NvHmsf();
    NvHmsf operator-(const NvHmsf &o) const;
};

struct go_pgc;

struct go_dvd {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void *info();
    virtual void v7();
    virtual void *stream();
};

void *go_cell_info(void *info) __asm__("FUN_08202da0");
int go_time_lookup(void *info, const NvHmsf &t, int *cell, int *lbn) __asm__("FUN_08202020");
int go_stream_play_b(void *s, int first, int last, int flag) __asm__("FUN_08208160");
int go_stream_pause(void *s) __asm__("FUN_08208520");
int go_cell_of(go_pgc *p, int n) __asm__("FUN_0826a7e0");
NvHmsf go_cell_time(go_pgc *p, int cell) __asm__("FUN_0826b3e0");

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
    char pad12[72 - 12];
    int x72;
    char pad76[104 - 76];
    int x104;
    int x108;

    int Seek(int lbn) __asm__("FUN_08212760");
    int Restart() __asm__("FUN_08212a80");
    int SeekTime(const NvHmsf &t) __asm__("FUN_08212b20");
    int PlayB(int lbn, int flag) __asm__("FUN_08212c00");
    int Pause() __asm__("FUN_08212c80");
    int Locate(int n, void *cells, int *lbn, int *a, int *b) __asm__("FUN_08212ce0");
    int NoCell() __asm__("FUN_08213320");
    int Err(int r) __asm__("FUN_082117a0");
    int Started(int r) __asm__("FUN_08211880");
    void SetOffset(int n, NvHmsf t) __asm__("FUN_08215d40");
};

go_pgc *go_pgc_get(go_ats *a) __asm__("FUN_082145e0");

int go_ats::Restart()
{
    int a, b, lbn;
    void *cells = go_cell_info(dvd()->info());
    if (Locate(x104, cells, &lbn, &a, &b) != 0) {
        x104 = a;
        x108 = a;
        return Seek(lbn);
    }
    return NoCell();
}

int go_ats::SeekTime(const NvHmsf &t)
{
    int cell, lbn;
    int r = go_time_lookup(dvd()->info(), t, &cell, &lbn);
    if (r != 0)
        return Err(r);
    int n = go_cell_of(go_pgc_get(this), cell);
    NvHmsf start = go_cell_time(go_pgc_get(this), n);
    NvHmsf off = t - start;
    SetOffset(cell, off);
    x104 = cell;
    x108 = cell;
    return Seek(lbn);
}

int go_ats::PlayB(int lbn, int flag)
{
    int r = go_stream_play_b(dvd()->stream(), lbn, lbn, flag);
    if (r == 0)
        return 0;
    return Started(r);
}

int go_ats::Pause()
{
    int r = go_stream_pause(dvd()->stream());
    if (r == 0) {
        x72 = 1;
        return 0;
    }
    return Started(r);
}

__asm__(".set _ZNK6NvHmsfmiERKS_, FUN_081132e0");
