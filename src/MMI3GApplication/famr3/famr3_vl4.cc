/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct PL {
    void **at(int i) __asm__("FUN_0805f3e4");
    char b[16];
};
void base0850b6c0(void *p) __asm__("FUN_08c6d80c");
void each0850b6c0(void *e) __asm__("FUN_0809e5c4");
struct V0850b6c0 {
    char pad[426];
    unsigned char n;
    char pad3[13];
    PL l0;
    PL l1;
    PL l2;
    PL l3;
    void f() __asm__("FUN_0850b6c0");
};
void V0850b6c0::f()
{
    base0850b6c0(this);
    int i;
    for (i = 0; i < n; i++)
        each0850b6c0(*l0.at(i));
    for (i = 0; i < n; i++)
        each0850b6c0(*l1.at(i));
    for (i = 0; i < n; i++)
        each0850b6c0(*l2.at(i));
    for (i = 0; i < n; i++)
        each0850b6c0(*l3.at(i));
}

void base0850bb64(void *p) __asm__("FUN_08c6d80c");
void each0850bb64(void *e) __asm__("FUN_0809e5c4");
struct V0850bb64 {
    char pad[426];
    unsigned char n;
    char pad3[13];
    PL l0;
    PL l1;
    PL l2;
    PL l3;
    void f() __asm__("FUN_0850bb64");
};
void V0850bb64::f()
{
    base0850bb64(this);
    int i;
    for (i = 0; i < n; i++)
        each0850bb64(*l0.at(i));
    for (i = 0; i < n; i++)
        each0850bb64(*l1.at(i));
    for (i = 0; i < n; i++)
        each0850bb64(*l2.at(i));
    for (i = 0; i < n; i++)
        each0850bb64(*l3.at(i));
}

void base0850bd38(void *p) __asm__("FUN_08c6d80c");
void each0850bd38(void *e) __asm__("FUN_0809e5c4");
struct V0850bd38 {
    char pad[426];
    unsigned char n;
    char pad3[13];
    PL l0;
    PL l1;
    PL l2;
    PL l3;
    void f() __asm__("FUN_0850bd38");
};
void V0850bd38::f()
{
    base0850bd38(this);
    int i;
    for (i = 0; i < n; i++)
        each0850bd38(*l0.at(i));
    for (i = 0; i < n; i++)
        each0850bd38(*l1.at(i));
    for (i = 0; i < n; i++)
        each0850bd38(*l2.at(i));
    for (i = 0; i < n; i++)
        each0850bd38(*l3.at(i));
}
