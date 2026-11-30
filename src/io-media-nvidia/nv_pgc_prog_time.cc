/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvHmsf {
    unsigned char h;
    unsigned char m;
    unsigned char s;
    unsigned char f;
    NvHmsf();
    NvHmsf(const NvHmsf &o);
    NvHmsf &operator+=(const NvHmsf &o);
};

struct pt_sprm;
pt_sprm *pt_sprm_of(void *p) __asm__("FUN_08205b00");
int pt_agln(pt_sprm *s) __asm__("FUN_08260b80");

struct pt_nav {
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
    virtual void *sprm();
};

struct pt_cell {
    unsigned cat;
    NvHmsf time;
    unsigned first;
    unsigned ilvu_end;
    unsigned last_vobu;
    unsigned last;
};

struct pt_info {
    virtual void v0();
    virtual void v1();
    virtual void *ctx();
    virtual pt_nav *nav();

    char pad4[8];
    pt_cell cells[255];
    unsigned hdr;
    char pad17f8[0x1cfc - 0x17f8];
    unsigned char progmap[256];

    unsigned prog_cell(unsigned pg)
    {
        if (pg == 0 || pg > (hdr >> 8 & 127))
            return 0;
        unsigned c = progmap[pg - 1];
        if ((cells[c - 1].cat >> 28 & 3) == 1)
            c += pt_agln(pt_sprm_of(nav()->sprm())) - 1;
        return c;
    }
    NvHmsf prog_time(unsigned pg) __asm__("FUN_0826b240");
    NvHmsf prog_start(unsigned pg) __asm__("FUN_0826b3e0");
};

NvHmsf pt_info::prog_time(unsigned pg)
{
    unsigned first = prog_cell(pg);
    unsigned last;
    if (pg == (hdr >> 8 & 127))
        last = hdr & 0xff;
    else
        last = prog_cell(pg + 1) - 1;
    NvHmsf t;
    for (unsigned i = first; i <= last; i++)
        if ((cells[i - 1].cat >> 30 & 3) < 2)
            t += cells[i - 1].time;
    return t;
}

NvHmsf pt_info::prog_start(unsigned pg)
{
    unsigned last = prog_cell(pg);
    NvHmsf t;
    for (unsigned i = 1; i < last; i++)
        if ((cells[i - 1].cat >> 30 & 3) < 2)
            t += cells[i - 1].time;
    return t;
}
