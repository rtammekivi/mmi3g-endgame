/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fo_sub {
    virtual int m0();
    virtual int m1();
    virtual int m2();
    virtual int m3();
    virtual int m4();
    virtual int m5();
    virtual int m6();
    virtual int m7();
    virtual int m8();
    virtual int m9(int a, int b, int c);
    virtual int m10(int a, int b, int c);
};

struct fo_owner {
    char pad[0x214];
    fo_sub *sub;
};

int fo_owner_call9(fo_owner *p, int a, int b, int c) __asm__("FUN_0818b060");
int fo_owner_call9(fo_owner *p, int a, int b, int c)
{
    p->sub->m9(a, b, c);
    return 0;
}

int fo_owner_call10(fo_owner *p, int a, int b, int c) __asm__("FUN_0818b080");
int fo_owner_call10(fo_owner *p, int a, int b, int c)
{
    return p->sub->m10(a, b, c);
}
