/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __udivsi3_i4=0x0804548c */
void *hh_vts_attr(void *p) __asm__("FUN_08202e80");
int hh_v_format(void *v) __asm__("FUN_0812c5c0");

struct hh_dec {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void *title();
};

struct hh_btn {
    unsigned pos0;
    unsigned pos1;
    unsigned nb;
    unsigned cmd[2];
};

struct hh_info {
    virtual void v0();
    virtual void v1();
    virtual hh_dec *ctx();
    virtual void *nav();

    char pad4[20];
    unsigned short grp;
    unsigned char ofs;
    unsigned char nbtn;
    char pad28[28];
    hh_btn btn[36];
    unsigned valid;

    void clear() __asm__("FUN_0826ccc0");
    unsigned hit(unsigned x, unsigned y, unsigned w, unsigned h) __asm__("FUN_0826cce0");
    unsigned btn_count() __asm__("FUN_0826ce60");
    unsigned group() __asm__("FUN_0826d3a0");
};

void hh_info::clear()
{
    valid = 0;
}

unsigned hh_info::hit(unsigned x, unsigned y, unsigned w, unsigned h)
{
    if (!valid)
        return 0;
    unsigned g = group();
    unsigned lines = hh_v_format(hh_vts_attr(ctx()->title())) == 0 ? 480 : 576;
    x = x * 720 / w;
    y = y * lines / h;
    unsigned base;
    unsigned ng = grp >> 12 & 3;
    if (ng == 2)
        base = (g - 1) * 18;
    else if (ng == 3)
        base = (g - 1) * 12;
    else
        base = 0;
    for (unsigned i = 0; i < btn_count(); i++) {
        if (x >= (btn[base + i].pos0 >> 12 & 0x3ff) && x <= (btn[base + i].pos0 & 0x3ff)
            && y >= (btn[base + i].pos1 >> 12 & 0x3ff)
            && y <= (btn[base + i].pos1 & 0x3ff))
            return i + 1;
    }
    return 0;
}
