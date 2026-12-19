/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct PL {
    void **at(int i) __asm__("FUN_0805f3e4");
    char b[16];
};
void base084ed5bc(void *p) __asm__("FUN_08c6d80c");
void each084ed5bc(void *e) __asm__("FUN_0809e5c4");
struct V084ed5bc {
    char pad[426];
    unsigned char n;
    char pad3[13];
    PL l0;
    PL l1;
    PL l2;
    PL l3;
    PL l4;
    void f() __asm__("FUN_084ed5bc");
};
void V084ed5bc::f()
{
    base084ed5bc(this);
    int i;
    for (i = 0; i < n; i++)
        each084ed5bc(*l0.at(i));
    for (i = 0; i < n; i++)
        each084ed5bc(*l1.at(i));
    for (i = 0; i < n; i++)
        each084ed5bc(*l2.at(i));
    for (i = 0; i < n; i++)
        each084ed5bc(*l3.at(i));
    for (i = 0; i < n; i++)
        each084ed5bc(*l4.at(i));
}

void base0850bc38(void *p) __asm__("FUN_08c6d80c");
void each0850bc38(void *e) __asm__("FUN_0809e5c4");
struct V0850bc38 {
    char pad[426];
    unsigned char n;
    char pad3[13];
    PL l0;
    PL l1;
    PL l2;
    PL l3;
    PL l4;
    void f() __asm__("FUN_0850bc38");
};
void V0850bc38::f()
{
    base0850bc38(this);
    int i;
    for (i = 0; i < n; i++)
        each0850bc38(*l0.at(i));
    for (i = 0; i < n; i++)
        each0850bc38(*l1.at(i));
    for (i = 0; i < n; i++)
        each0850bc38(*l2.at(i));
    for (i = 0; i < n; i++)
        each0850bc38(*l3.at(i));
    for (i = 0; i < n; i++)
        each0850bc38(*l4.at(i));
}
