/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct ag_prg {
    unsigned cat;
    unsigned char x4;
    unsigned x8;
    unsigned x12;
    unsigned x16;
    unsigned x20;
};

struct ag_cell {
    unsigned char x0;
    unsigned x4;
    unsigned x8;
};

struct ag_still {
    unsigned char x0;
    unsigned char x1;
    unsigned short s;
    unsigned short e;
};

struct ag_info {
    void *vt;
    void *owner;
    unsigned hdr;
    char pad12[12];
    ag_prg prg[99];
    ag_cell cell[255];
    ag_still still[99];

    unsigned prg_count() __asm__("FUN_0826f2a0");
    unsigned cell_count() __asm__("FUN_0826f2c0");
    unsigned prg_type(unsigned n) __asm__("FUN_0826f2e0");
    unsigned prg_x(unsigned n) __asm__("FUN_0826f320");
    unsigned prg_x4(unsigned n) __asm__("FUN_0826f360");
    unsigned prg_x8(unsigned n) __asm__("FUN_0826f3a0");
    unsigned prg_x12(unsigned n) __asm__("FUN_0826f3e0");
    unsigned prg_x16(unsigned n) __asm__("FUN_0826f420");
    unsigned cell_x0(unsigned n) __asm__("FUN_0826f460");
    unsigned cell_x4(unsigned n) __asm__("FUN_0826f4a0");
    unsigned cell_x8(unsigned n) __asm__("FUN_0826f4c0");
    unsigned still_x0(unsigned n) __asm__("FUN_0826f4e0");
    unsigned still_hi(unsigned n) __asm__("FUN_0826f520");
    unsigned still_lo(unsigned n) __asm__("FUN_0826f560");
    unsigned still_first(unsigned n) __asm__("FUN_0826f5a0");
    int still_count(unsigned n) __asm__("FUN_0826f600");
};

unsigned ag_info::prg_count()
{
    return hdr >> 8 & 127;
}

unsigned ag_info::cell_count()
{
    return hdr & 0xff;
}

unsigned ag_info::prg_type(unsigned n)
{
    unsigned r = 0;
    if (n && n <= (hdr >> 8 & 127))
        r = prg[n - 1].cat >> 27 & 7;
    return r;
}

unsigned ag_info::prg_x(unsigned n)
{
    unsigned r = 0;
    if (n && n <= (hdr >> 8 & 127))
        r = prg[n - 1].cat >> 16 & 15;
    return r;
}

unsigned ag_info::prg_x4(unsigned n)
{
    unsigned r = 0;
    if (n && n <= (hdr >> 8 & 127))
        r = prg[n - 1].x4;
    return r;
}

unsigned ag_info::prg_x8(unsigned n)
{
    if (n && n <= (hdr >> 8 & 127))
        return prg[n - 1].x8;
    return 0;
}

unsigned ag_info::prg_x12(unsigned n)
{
    if (n && n <= (hdr >> 8 & 127))
        return prg[n - 1].x12;
    return 0;
}

unsigned ag_info::prg_x16(unsigned n)
{
    if (n && n <= (hdr >> 8 & 127))
        return prg[n - 1].x16;
    return 0;
}

unsigned ag_info::cell_x0(unsigned n)
{
    unsigned r = 0;
    if (n && n <= (hdr & 0xff))
        r = cell[n - 1].x0;
    return r;
}

unsigned ag_info::cell_x4(unsigned n)
{
    unsigned r = 0;
    if (n && n <= (hdr & 0xff))
        r = cell[n - 1].x4;
    return r;
}

unsigned ag_info::cell_x8(unsigned n)
{
    unsigned r = 0;
    if (n && n <= (hdr & 0xff))
        r = cell[n - 1].x8;
    return r;
}

unsigned ag_info::still_x0(unsigned n)
{
    unsigned r = 0;
    if (n && n <= (hdr >> 8 & 127))
        r = still[n - 1].x0;
    return r;
}

unsigned ag_info::still_hi(unsigned n)
{
    unsigned r = 0;
    if (n && n <= (hdr >> 8 & 127))
        r = still[n - 1].x1 >> 2 & 3;
    return r;
}

unsigned ag_info::still_lo(unsigned n)
{
    unsigned r = 0;
    if (n && n <= (hdr >> 8 & 127))
        r = still[n - 1].x1 & 3;
    return r;
}

unsigned ag_info::still_first(unsigned n)
{
    unsigned r = 0;
    if (n && n <= (hdr >> 8 & 127))
        r = (still[n - 1].s - (hdr >> 8 & 127) * 6) / 10;
    return r;
}

int ag_info::still_count(unsigned n)
{
    int r = 0;
    if (n && n <= (hdr >> 8 & 127))
        r = ((int)still[n - 1].e - (int)still[n - 1].s + 1) / 10;
    return r;
}
