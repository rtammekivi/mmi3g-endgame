/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct PL {
    void **at(int i) __asm__("FUN_0805f3e4");
    char b[16];
};
void base084ed30c(void *p) __asm__("FUN_08c6d80c");
void each084ed30c(void *e) __asm__("FUN_0809e5c4");
struct V084ed30c {
    char pad[426];
    unsigned char n;
    char pad3[13];
    PL l0;
    PL l1;
    PL l2;
    PL l3;
    PL l4;
    PL l5;
    PL l6;
    void f() __asm__("FUN_084ed30c");
};
void V084ed30c::f()
{
    base084ed30c(this);
    int i;
    for (i = 0; i < n; i++)
        each084ed30c(*l0.at(i));
    for (i = 0; i < n; i++)
        each084ed30c(*l1.at(i));
    for (i = 0; i < n; i++)
        each084ed30c(*l2.at(i));
    for (i = 0; i < n; i++)
        each084ed30c(*l3.at(i));
    for (i = 0; i < n; i++)
        each084ed30c(*l4.at(i));
    for (i = 0; i < n; i++)
        each084ed30c(*l5.at(i));
    for (i = 0; i < n; i++)
        each084ed30c(*l6.at(i));
}

void base084ed464(void *p) __asm__("FUN_08c6d80c");
void each084ed464(void *e) __asm__("FUN_0809e5c4");
struct V084ed464 {
    char pad[426];
    unsigned char n;
    char pad3[13];
    PL l0;
    PL l1;
    PL l2;
    PL l3;
    PL l4;
    PL l5;
    PL l6;
    void f() __asm__("FUN_084ed464");
};
void V084ed464::f()
{
    base084ed464(this);
    int i;
    for (i = 0; i < n; i++)
        each084ed464(*l0.at(i));
    for (i = 0; i < n; i++)
        each084ed464(*l1.at(i));
    for (i = 0; i < n; i++)
        each084ed464(*l2.at(i));
    for (i = 0; i < n; i++)
        each084ed464(*l3.at(i));
    for (i = 0; i < n; i++)
        each084ed464(*l4.at(i));
    for (i = 0; i < n; i++)
        each084ed464(*l5.at(i));
    for (i = 0; i < n; i++)
        each084ed464(*l6.at(i));
}

void base084ed6bc(void *p) __asm__("FUN_08c6d80c");
void each084ed6bc(void *e) __asm__("FUN_0809e5c4");
struct V084ed6bc {
    char pad[426];
    unsigned char n;
    char pad3[13];
    PL l0;
    PL l1;
    PL l2;
    PL l3;
    PL l4;
    PL l5;
    PL l6;
    void f() __asm__("FUN_084ed6bc");
};
void V084ed6bc::f()
{
    base084ed6bc(this);
    int i;
    for (i = 0; i < n; i++)
        each084ed6bc(*l0.at(i));
    for (i = 0; i < n; i++)
        each084ed6bc(*l1.at(i));
    for (i = 0; i < n; i++)
        each084ed6bc(*l2.at(i));
    for (i = 0; i < n; i++)
        each084ed6bc(*l3.at(i));
    for (i = 0; i < n; i++)
        each084ed6bc(*l4.at(i));
    for (i = 0; i < n; i++)
        each084ed6bc(*l5.at(i));
    for (i = 0; i < n; i++)
        each084ed6bc(*l6.at(i));
}
