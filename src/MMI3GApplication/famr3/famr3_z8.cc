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
char *sub086cf854(void *p) __asm__("FUN_087665d0");
int g1086cf854(void *p) __asm__("FUN_0809d03c");
int g2086cf854(void *p) __asm__("FUN_0809d630");
struct P086cf854 {
    char pad[64];
    Pin in;
    void h() __asm__("FUN_086cf854");
};
void P086cf854::h()
{
    char *s = sub086cf854(in.m28);
    unsigned char a = g1086cf854(s + 432);
    int b = g2086cf854(s + 672);
    in.m36->on17(a, b);
}
