/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fn_sub {
    virtual int m0();
    virtual int m1();
    virtual int m2();
    virtual int m3();
    virtual int m4();
    virtual int m5();
    virtual int m6();
    virtual int m7();
    virtual int m8();
    virtual int m9();
    virtual int m10();
    virtual int m11();
    virtual int m12();
    virtual int m13();
    virtual int m14();
    virtual int m15();
    virtual int m16();
};

struct fn_owner {
    char pad[0x214];
    fn_sub *sub;
};

int fn_owner_call16(fn_owner *p) __asm__("FUN_08187de0");
int fn_owner_call16(fn_owner *p)
{
    int r = p->sub->m16();
    if (r < 0)
        return r;
    return 0;
}
