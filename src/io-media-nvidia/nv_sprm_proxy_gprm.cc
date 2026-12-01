/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct pg_gprm {
    unsigned short get(int i) __asm__("FUN_08266fe0");
};

struct pg_sprm;
pg_gprm *pg_gprm_of(pg_sprm *s) __asm__("FUN_08205b40");

struct pg_nav {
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
    virtual pg_sprm *sprm();
};

struct pg_title {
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
    virtual int reg(int i);
};

struct pg_owner {
    virtual void v0();
    virtual void v1();
    virtual pg_title *title();
    virtual pg_nav *nav();
};

struct pg_ix {
    virtual void f0();
};

struct pg_proxy : pg_ix, pg_owner {
    unsigned short gprm(int i) __asm__("FUN_082667a0");
    int title_reg(int i) __asm__("FUN_08266800");
};

unsigned short pg_proxy::gprm(int i)
{
    return pg_gprm_of(nav()->sprm())->get(i);
}

int pg_proxy::title_reg(int i)
{
    return title()->reg(i);
}
