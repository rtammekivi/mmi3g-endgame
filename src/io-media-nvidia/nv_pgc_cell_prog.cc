/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct pq_sprm;
pq_sprm *pq_sprm_of(void *p) __asm__("FUN_08205b00");
int pq_agln(pq_sprm *s) __asm__("FUN_08260b80");

struct pq_nav {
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

struct pq_cell {
    unsigned cat;
    unsigned time;
    unsigned first;
    unsigned ilvu_end;
    unsigned last_vobu;
    unsigned last;
};

struct pq_info {
    virtual void v0();
    virtual void v1();
    virtual void *ctx();
    virtual pq_nav *nav();

    char pad4[8];
    pq_cell cells[255];
    unsigned hdr;
    char pad17f8[0x1cfc - 0x17f8];
    unsigned char progmap[256];

    unsigned prog_cell(unsigned pg)
    {
        if (pg == 0 || pg > (hdr >> 8 & 127))
            return 0;
        unsigned c = progmap[pg - 1];
        if ((cells[c - 1].cat >> 28 & 3) == 1)
            c += pq_agln(pq_sprm_of(nav()->sprm())) - 1;
        return c;
    }
    unsigned cell_prog(unsigned c) __asm__("FUN_0826b040");
};

unsigned pq_info::cell_prog(unsigned c)
{
    for (unsigned pg = hdr >> 8 & 127; pg != 0; pg--)
        if (c >= prog_cell(pg))
            return pg;
    return 0;
}
