/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct pf_cell {
    unsigned cat;
    unsigned time;
    unsigned first;
    unsigned ilvu_end;
    unsigned last_vobu;
    unsigned last;
};

struct pf_pos {
    unsigned short vob;
    unsigned char cell;
    unsigned char pad;
};

struct pf_info {
    void *vt;
    char pad4[8];
    pf_cell cells[255];
    unsigned counts;
    char pad17f8[0x1d60 - 0x17f8];
    pf_pos pos[255];

    int find_cell(unsigned vob, unsigned cell, unsigned sector) __asm__("FUN_0826ae20");
};

int pf_info::find_cell(unsigned vob, unsigned cell, unsigned sector)
{
    unsigned i, k = 0;
    for (i = 0; i < (counts & 0xff); i++) {
        if (pos[i].vob == vob && pos[i].cell == cell)
            return i + 1;
        k = i;
    }
    if (pos[k].vob == vob && pos[k].cell != cell)
        return k + 1;
    for (i = 0; i < (counts & 0xff); i++)
        if (sector >= cells[i].first && sector <= cells[i].last)
            return i + 1;
    return 0;
}
