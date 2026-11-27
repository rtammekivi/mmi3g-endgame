/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hc_Part {
    int n;
    int x;
};

extern const int hc_tab_p[5][3] __asm__("hc_mbt_tab_p");
extern const int hc_tab_b[23][3] __asm__("hc_mbt_tab_b");
extern const hc_Part hc_tab_part[17] __asm__("hc_mbt_tab_part");
__asm__(".set hc_mbt_tab_p, d_082bf5f7 + 0x139\n"
        ".set hc_mbt_tab_b, d_082bf5f7 + 0x175\n"
        ".set hc_mbt_tab_part, d_082bf5f7 + 0x289");

int hc_mb_part_pred(unsigned t, int i) __asm__("FUN_0824d940");
int hc_mb_part_pred(unsigned t, int i)
{
    if (i > 1)
        return -1;
    if (t == 0)
        return 3;
    if (t - 1 < 24)
        return 5;
    if (t - 32 <= 4)
        return hc_tab_p[t - 32][i];
    if (t - 64 > 22)
        return -1;
    return hc_tab_b[t - 64][i];
}

int hc_mb_part_pred2(unsigned t, int i, int x) __asm__("FUN_0824d9c0");
int hc_mb_part_pred2(unsigned t, int i, int x)
{
    if (t == 0 && x != 0)
        return 4;
    return hc_mb_part_pred(t, i);
}

int hc_sub_part_num(unsigned t) __asm__("FUN_0824da00");
int hc_sub_part_num(unsigned t)
{
    if (t > 16)
        return -1;
    return hc_tab_part[t].n;
}

int hc_is_i16(int t) __asm__("FUN_0824da20");
int hc_is_i16(int t)
{
    return (unsigned)(t - 1) < 24;
}

int hc_is_inter(int t) __asm__("FUN_0824da40");
int hc_is_inter(int t)
{
    return (unsigned)t > 25;
}
