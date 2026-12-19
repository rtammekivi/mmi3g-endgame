/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct W0832b6fc {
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
    virtual int put(int n, const void *p);
    int m4, m8, m12, m16, m20, m24;
    int f(int v) __asm__("FUN_0832b6fc");
};
int W0832b6fc::f(int v)
{
    if (m24 + 2 > m8)
        return 0;
    int t = v;
    return put(2, &t);
}

struct W0832b73a {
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
    virtual int put(int n, const void *p);
    int m4, m8, m12, m16, m20, m24;
    int f(int v) __asm__("FUN_0832b73a");
};
int W0832b73a::f(int v)
{
    if (m24 + 4 > m8)
        return 0;
    int t = v;
    return put(4, &t);
}
