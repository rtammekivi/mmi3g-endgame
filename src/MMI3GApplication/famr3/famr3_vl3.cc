/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct PL {
    void **at(int i) __asm__("FUN_0805f3e4");
    char b[16];
};
void base0850b514(void *p) __asm__("FUN_08c6d80c");
void each0850b514(void *e) __asm__("FUN_0809e5c4");
struct V0850b514 {
    char pad[426];
    unsigned char n;
    char pad3[13];
    PL l0;
    PL l1;
    PL l2;
    void f() __asm__("FUN_0850b514");
};
void V0850b514::f()
{
    base0850b514(this);
    int i;
    for (i = 0; i < n; i++)
        each0850b514(*l0.at(i));
    for (i = 0; i < n; i++)
        each0850b514(*l1.at(i));
    for (i = 0; i < n; i++)
        each0850b514(*l2.at(i));
}

void base0850b614(void *p) __asm__("FUN_08c6d80c");
void each0850b614(void *e) __asm__("FUN_0809e5c4");
struct V0850b614 {
    char pad[426];
    unsigned char n;
    char pad3[13];
    PL l0;
    PL l1;
    PL l2;
    void f() __asm__("FUN_0850b614");
};
void V0850b614::f()
{
    base0850b614(this);
    int i;
    for (i = 0; i < n; i++)
        each0850b614(*l0.at(i));
    for (i = 0; i < n; i++)
        each0850b614(*l1.at(i));
    for (i = 0; i < n; i++)
        each0850b614(*l2.at(i));
}

void base0850bab8(void *p) __asm__("FUN_08c6d80c");
void each0850bab8(void *e) __asm__("FUN_0809e5c4");
struct V0850bab8 {
    char pad[426];
    unsigned char n;
    char pad3[13];
    PL l0;
    PL l1;
    PL l2;
    void f() __asm__("FUN_0850bab8");
};
void V0850bab8::f()
{
    base0850bab8(this);
    int i;
    for (i = 0; i < n; i++)
        each0850bab8(*l0.at(i));
    for (i = 0; i < n; i++)
        each0850bab8(*l1.at(i));
    for (i = 0; i < n; i++)
        each0850bab8(*l2.at(i));
}
