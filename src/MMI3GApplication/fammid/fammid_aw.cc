/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct X08324918 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual int ready();
    int m[8];
    int h;
};
extern char cb08324918[] __asm__("FUN_083246b4");
int g08324918(int h, void *cb, int a) __asm__("FUN_0804aaac");
int f08324918(X08324918 *x, int a) __asm__("FUN_08324918");
int f08324918(X08324918 *x, int a)
{
    if (!x->ready())
        return 0;
    g08324918(x->h, cb08324918, a);
    return 1;
}

struct X08324988 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual int ready();
    int m[8];
    int h;
};
extern char cb08324988[] __asm__("FUN_083246c8");
int g08324988(int h, void *cb, int a) __asm__("FUN_0804bd0c");
int f08324988(X08324988 *x, int a) __asm__("FUN_08324988");
int f08324988(X08324988 *x, int a)
{
    if (!x->ready())
        return 0;
    g08324988(x->h, cb08324988, a);
    return 1;
}
