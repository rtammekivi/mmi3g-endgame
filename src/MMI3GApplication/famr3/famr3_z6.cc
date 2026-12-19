/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct Pin {
    char pad[28];
    char *m28;
    char pad2[4];
    struct Lst *m36;
};
struct Lst {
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
    virtual void on17(int a, int b);
};
struct Sub {
    char *at(int k) { return (char *)this + k; }
};
int k5086cf228(void *p, unsigned short v) __asm__("FUN_086cdf58");
int k6086cf228(void *p) __asm__("FUN_08763ca8");
int kdone086cf228(void *p) __asm__("FUN_08c6d43a");
struct P086cf228 {
    char pad[64];
    Pin in;
    int f(int v) __asm__("FUN_086cf228");
};
int P086cf228::f(int v)
{
    if (!k5086cf228(in.m28 + 4416, v))
        return 0;
    if (!k6086cf228(in.m28 + 4416))
        return 0;
    bool t;
    if (kdone086cf228(in.m28 + 4416))
        t = 1;
    else
        t = 0;
    return t;
}
