/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hb_sprm;
hb_sprm *hb_sprm_of(void *p) __asm__("FUN_08205b00");
unsigned hb_btnn(hb_sprm *s) __asm__("FUN_08260d00");

struct hb_nav {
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

struct hb_btn {
    unsigned pos0;
    unsigned pos1;
    unsigned nb;
    unsigned cmd[2];
};

struct hb_info {
    virtual void v0();
    virtual void v1();
    virtual void *ctx();
    virtual hb_nav *nav();

    char pad4[12];
    int sel;
    int fosl;
    unsigned short grp;
    unsigned char ofs;
    unsigned char nbtn;
    unsigned char nsl;
    unsigned char pad29;
    unsigned char fac;
    char pad31[25];
    hb_btn btn[36];
    unsigned valid;

    unsigned index(unsigned n) __asm__("FUN_0826d440");
    unsigned btn_count() __asm__("FUN_0826ce60");
    unsigned up(unsigned n) __asm__("FUN_0826ce80");
    unsigned down(unsigned n) __asm__("FUN_0826cee0");
    unsigned left(unsigned n) __asm__("FUN_0826cf20");
    unsigned right(unsigned n) __asm__("FUN_0826cf60");
    unsigned forced_act() __asm__("FUN_0826cfa0");
};

unsigned hb_info::btn_count()
{
    if (!valid)
        return 0;
    return nbtn;
}

unsigned hb_info::up(unsigned n)
{
    if (!valid)
        return 0;
    return btn[index(n)].nb >> 24 & 63;
}

unsigned hb_info::down(unsigned n)
{
    if (!valid)
        return 0;
    return btn[index(n)].nb >> 16 & 63;
}

unsigned hb_info::left(unsigned n)
{
    if (!valid)
        return 0;
    return btn[index(n)].nb >> 8 & 63;
}

unsigned hb_info::right(unsigned n)
{
    if (!valid)
        return 0;
    return btn[index(n)].nb & 63;
}

unsigned hb_info::forced_act()
{
    if (!valid)
        return 0;
    if (fosl != -1)
        return 0;
    unsigned c = fac;
    if (c == 0)
        return 0;
    if (c != 63)
        return c;
    return hb_btnn(hb_sprm_of(nav()->sprm()));
}
