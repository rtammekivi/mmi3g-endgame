/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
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
int g1086cec50(void *p) __asm__("FUN_0809d03c");
int g2086cec50(void *p) __asm__("FUN_0809d630");
struct P086cec50 {
    char pad[64];
    Pin in;
    void b(unsigned char *x, int *y) __asm__("FUN_086cec50");
};
void P086cec50::b(unsigned char *x, int *y)
{
    *x = g1086cec50(((Sub *)(in.m28 + 8032))->at(432));
    *y = g2086cec50(((Sub *)(in.m28 + 8032))->at(672));
}

int g1086ced78(void *p) __asm__("FUN_0809d03c");
int g2086ced78(void *p) __asm__("FUN_0809d630");
struct P086ced78 {
    char pad[64];
    Pin in;
    void b(unsigned char *x, int *y) __asm__("FUN_086ced78");
};
void P086ced78::b(unsigned char *x, int *y)
{
    *x = g1086ced78(((Sub *)(in.m28 + 8728))->at(432));
    *y = g2086ced78(((Sub *)(in.m28 + 8728))->at(648));
}
