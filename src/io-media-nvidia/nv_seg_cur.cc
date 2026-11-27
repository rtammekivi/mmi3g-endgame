/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gi_ent {
    unsigned char count;
    unsigned char flags;
    unsigned short base;
    int x4;
};

struct gi_tab {
    char pad0[20];
    unsigned short sel[32];
    gi_ent ent[99];
    unsigned short pos[1604];
    char padff4[0xffc - 0xff4];
    int cur;

    unsigned short *cur_sel() __asm__("FUN_081fe020");
};

unsigned short *gi_tab::cur_sel()
{
    int i = 0;
    if (cur)
        i = ent[cur].flags & 3;
    return &sel[i];
}
