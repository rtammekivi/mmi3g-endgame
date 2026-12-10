typedef struct {
    char pad0[14];
    unsigned short s14;
    char pad1[0x40 - 16];
    int a[15];
    int b[12];
    char pad3[0xe8 - 0x7c - 48];
    unsigned short se8;
    char pad4[0xf0 - 0xea];
    unsigned short sf0;
} Cfg;

extern int export_state(void *h, void *o, int mode);
extern int copy_info(void *h, void *o);
extern int export_levels(void *h, void *o);
extern int copy_info2(void *h, void *o);
extern int export_thresholds(void *h, void *o, int flag);
extern int export_modes(void *h, void *o);
extern int export_shorts(void *h, void *o);
extern int export_params(void *h, void *o);
extern int ex_11c34(void *h, void *o) __asm__("FUN_00011c34");
extern int ex_28b74(void *h, void *o) __asm__("FUN_00028b74");
extern int ex_c1d0(void *h, void *o) __asm__("FUN_0000c1d0");
extern int ex_1386c(void *h, void *o, int k) __asm__("FUN_0001386c");
extern int ex_217d8(void *h, void *o) __asm__("FUN_000217d8");
extern int ex_2b14c(void *h, void *o) __asm__("FUN_0002b14c");
extern int ex_1ad68(void *h, void *o) __asm__("FUN_0001ad68");
extern int ex_2d444(void *h, void *o) __asm__("FUN_0002d444");

int export_all(Cfg *h, char *o)
{
    int r;

    r = export_state(h, o, 1);
    if (r == 0)
        r = export_state(h, o + 32, 2);
    if (r == 0)
        r = ex_11c34(h, o + 64);
    if (r == 0)
        r = copy_info(h, o + 124);
    if (r == 0)
        r = export_levels(h, o + 0xe4);
    if (r == 0)
        r = ex_28b74(h, o + 0x88);
    if (r == 0 && h->a[0] != 1)
        r = ex_c1d0(h, o + 0x1a8);
    if (h->s14 > 1) {
        if (r == 0)
            r = copy_info2(h, o + 0x260);
        if (r == 0 && h->a[4] != 1)
            r = ex_1386c(h, o + 0x278, 0);
        if (r == 0 && h->a[9] != 1)
            r = ex_1386c(h, o + 0x310, 1);
        if (r == 0 && h->a[4] != 1)
            r = export_thresholds(h, o + 0x3a8, 0);
        if (r == 0 && h->a[9] != 1)
            r = export_thresholds(h, o + 0x3f0, 1);
    }
    if (h->s14 > 1) {
        if (r == 0 && h->a[14] != 1)
            r = export_modes(h, o + 0x438);
    }
    if (r == 0 && h->sf0 != 0)
        r = ex_217d8(h, o + 0x144);
    if (r == 0 && h->b[2] != 1)
        r = ex_2b14c(h, o + 0x480);
    if (r == 0 && h->b[5] != 1)
        r = export_shorts(h, o + 0x4c0);
    if (r == 0 && h->b[3] != 1 && h->b[4] != 2)
        r = export_params(h, o + 0x4e0);
    if (r == 0 && h->b[11] != 1)
        r = ex_1ad68(h, o + 0x56c);
    if (r == 0 && h->se8 != 0)
        r = ex_2d444(h, o + 0x50c);
    return r;
}
