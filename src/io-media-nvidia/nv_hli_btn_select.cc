/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hs_sprm;
hs_sprm *hs_sprm_of(void *p) __asm__("FUN_08205b00");
hs_sprm *hs_sprm_id(void *p) __asm__("FUN_08205ae0");
unsigned hs_btnn(hs_sprm *s) __asm__("FUN_08260d00");
void hs_set_btnn(hs_sprm *s, unsigned n) __asm__("FUN_08260ca0");
int hs_disp_mode(hs_sprm *s) __asm__("FUN_08260ea0");

struct hs_nav {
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
    virtual void *disc();
    virtual void *sprm();
};

struct hs_spu {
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
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual int highlight(void *p, int s, int e, unsigned x0, unsigned x1, unsigned y0, unsigned y1, unsigned *col);
};

struct hs_dec {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual hs_spu *spu();
};

struct hs_btn {
    unsigned pos0;
    unsigned pos1;
    unsigned nb;
    unsigned cmd[2];
};

struct hs_info {
    virtual void v0();
    virtual void v1();
    virtual hs_nav *ctx();
    virtual hs_nav *nav();

    char pad4[8];
    int start;
    int sel;
    int fosl;
    unsigned short grp;
    unsigned char ofs;
    unsigned char nbtn;
    unsigned char nsl;
    unsigned char pad29;
    unsigned char fac;
    unsigned char pad31;
    unsigned colit[3][2];
    hs_btn btn[36];
    unsigned valid;
    unsigned shown;

    int active() __asm__("FUN_0826d160");
    int show(int act, void *p, int *aa) __asm__("FUN_0826d180");
    unsigned number(unsigned n) __asm__("FUN_0826d320");
    unsigned group() __asm__("FUN_0826d3a0");
    unsigned index(unsigned n) __asm__("FUN_0826d440");
};

int hs_info::active()
{
    if (!valid)
        return 0;
    return fosl == -1;
}

int hs_info::show(int act, void *p, int *aa)
{
    if (!valid && sel != -1)
        return 0;
    unsigned n = hs_btnn(hs_sprm_id(ctx()->disc()));
    if (n > nbtn) {
        n = nbtn;
        hs_set_btnn(hs_sprm_id(ctx()->disc()), n);
    }
    unsigned i = index(n);
    unsigned m = (btn[i].pos0 >> 22 & 3) - 1;
    unsigned *col;
    if (act)
        col = &colit[m][1];
    else
        col = &colit[m][0];
    if (aa)
        *aa = (btn[i].pos1 >> 22 & 3) == 1;
    shown = 1;
    return ((hs_dec *)ctx())->spu()->highlight(p, start, sel, btn[i].pos0 >> 12 & 0x3ff, btn[i].pos1 >> 12 & 0x3ff,
                                               btn[i].pos0 & 0x3ff, btn[i].pos1 & 0x3ff, col);
}

unsigned hs_info::number(unsigned n)
{
    if (!valid)
        return 0;
    if (n == 0)
        return hs_btnn(hs_sprm_id(ctx()->disc()));
    if (n <= ofs)
        return 0;
    unsigned k = n - ofs;
    if (k > nsl)
        return 0;
    return k;
}

unsigned hs_info::group()
{
    int mode = hs_disp_mode(hs_sprm_of(nav()->sprm()));
    unsigned mask;
    switch (mode) {
    case 1:
        mask = 4;
        break;
    case 2:
        mask = 2;
        break;
    default:
        mask = 1;
    }
    unsigned w = grp;
    if (mask & w >> 8)
        return 1;
    unsigned ng = w >> 12 & 3;
    if (ng <= 1)
        return 1;
    if (mask & w >> 4)
        return 2;
    if (ng <= 2)
        return 1;
    if (mask & w)
        return 3;
    return 1;
}

unsigned hs_info::index(unsigned n)
{
    unsigned g = group();
    unsigned i = n - 1;
    unsigned ng = grp >> 12 & 3;
    if (ng == 2)
        i += (g - 1) * 18;
    else if (ng == 3)
        i += (g - 1) * 12;
    return i;
}
