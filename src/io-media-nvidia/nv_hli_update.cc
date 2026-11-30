/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hu_sprm;
hu_sprm *hu_sprm_id(void *p) __asm__("FUN_08205ae0");
unsigned hu_btnn(hu_sprm *s) __asm__("FUN_08260d00");
void hu_set_btnn(hu_sprm *s, unsigned n) __asm__("FUN_08260ca0");

struct hu_disc {
    int set_q(int a, int b, int c, int d) __asm__("FUN_08206920");
};

struct hu_dev {
    int set1(void *p, int a, int b) __asm__("FUN_08207620");
};

struct hu_spu {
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
    virtual void v18();
    virtual int unhighlight();
};

struct hu_ctx {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual hu_spu *spu();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual hu_dev *dev();
    virtual void v9();
    virtual hu_disc *disc();
};

struct hu_btn {
    unsigned pos0;
    unsigned pos1;
    unsigned nb;
    unsigned cmd[2];
};

struct hu_info {
    virtual void v0();
    virtual void v1();
    virtual hu_ctx *ctx();
    virtual void *nav();

    char pad4[4];
    unsigned short status;
    char pad10[6];
    int sel;
    int fosl;
    unsigned short grp;
    unsigned char ofs;
    unsigned char nbtn;
    unsigned char nsl;
    unsigned char fosl_btn;
    unsigned char fac;
    unsigned char pad31;
    unsigned colit[3][2];
    hu_btn btn[36];
    unsigned valid;
    unsigned shown;

    int update(int force, void *p) __asm__("FUN_0826ca80");
    int show(int act, void *p, int *aa) __asm__("FUN_0826d180");
};

int hu_info::update(int force, void *p)
{
    unsigned st = status;
    if (st == 1) {
        valid = st;
        if (fosl_btn)
            hu_set_btnn(hu_sprm_id(ctx()->disc()), fosl_btn);
        if (fac)
            ctx()->dev()->set1(p, fosl, fac);
        unsigned n = hu_btnn(hu_sprm_id(ctx()->disc()));
        if (n == 0) {
            n = 1;
            hu_set_btnn(hu_sprm_id(ctx()->disc()), 1);
        }
        ctx()->disc()->set_q(n, nbtn, nsl, ofs);
        return show(0, p, 0);
    }
    if (st == 0 && (force || sel != -1)) {
        valid = st;
        if (shown) {
            ctx()->spu()->unhighlight();
            shown = st;
        }
        ctx()->disc()->set_q(0, 0, 0, st);
    }
    return 0;
}
