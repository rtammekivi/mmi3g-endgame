/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct as_still {
    unsigned char x0;
    unsigned char x1;
    unsigned short s;
    unsigned short e;
};

struct as_ent {
    unsigned char x0;
    unsigned char x1;
    unsigned x4;
    unsigned x8;
};

struct as_info {
    void *vt;
    void *owner;
    unsigned hdr;
    char pad12[0x1554 - 12];
    as_still still[99];
    as_ent ent[1];

    unsigned first(unsigned n)
    {
        unsigned r = 0;
        if (n && n <= (hdr >> 8 & 127))
            r = (still[n - 1].s - (hdr >> 8 & 127) * 6) / 10;
        return r;
    }
    int count(unsigned n)
    {
        int r = 0;
        if (n && n <= (hdr >> 8 & 127))
            r = ((int)still[n - 1].e - (int)still[n - 1].s + 1) / 10;
        return r;
    }
    unsigned ent_x0(unsigned n, unsigned k) __asm__("FUN_0826f660");
    unsigned ent_x1(unsigned n, unsigned k) __asm__("FUN_0826f720");
    unsigned ent_x4(unsigned n, unsigned k) __asm__("FUN_0826f7e0");
};

unsigned as_info::ent_x0(unsigned n, unsigned k)
{
    unsigned r = 0;
    unsigned f = first(n);
    if (k && k <= (unsigned)count(n))
        r = ent[f + k - 1].x0;
    return r;
}

unsigned as_info::ent_x1(unsigned n, unsigned k)
{
    unsigned r = 0;
    unsigned f = first(n);
    if (k && k <= (unsigned)count(n))
        r = ent[f + k - 1].x1;
    return r;
}

unsigned as_info::ent_x4(unsigned n, unsigned k)
{
    unsigned r = 0;
    unsigned f = first(n);
    if (k && k <= (unsigned)count(n))
        r = ent[f + k - 1].x4;
    return r;
}
