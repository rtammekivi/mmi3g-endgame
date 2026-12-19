/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct PL {
    void **at(int i) __asm__("FUN_0805f3e4");
    char b[16];
};
void base0850b794(void *p) __asm__("FUN_08c6d80c");
void each0850b794(void *e) __asm__("FUN_0809e5c4");
struct V0850b794 {
    char pad[426];
    unsigned char n;
    char pad3[13];
    PL l0;
    PL l1;
    void f() __asm__("FUN_0850b794");
};
void V0850b794::f()
{
    base0850b794(this);
    int i;
    for (i = 0; i < n; i++)
        each0850b794(*l0.at(i));
    for (i = 0; i < n; i++)
        each0850b794(*l1.at(i));
}

void base0850b868(void *p) __asm__("FUN_08c6d80c");
void each0850b868(void *e) __asm__("FUN_0809e5c4");
struct V0850b868 {
    char pad[426];
    unsigned char n;
    char pad3[13];
    PL l0;
    PL l1;
    void f() __asm__("FUN_0850b868");
};
void V0850b868::f()
{
    base0850b868(this);
    int i;
    for (i = 0; i < n; i++)
        each0850b868(*l0.at(i));
    for (i = 0; i < n; i++)
        each0850b868(*l1.at(i));
}

void base0850ba38(void *p) __asm__("FUN_08c6d80c");
void each0850ba38(void *e) __asm__("FUN_0809e5c4");
struct V0850ba38 {
    char pad[426];
    unsigned char n;
    char pad3[13];
    PL l0;
    PL l1;
    void f() __asm__("FUN_0850ba38");
};
void V0850ba38::f()
{
    base0850ba38(this);
    int i;
    for (i = 0; i < n; i++)
        each0850ba38(*l0.at(i));
    for (i = 0; i < n; i++)
        each0850ba38(*l1.at(i));
}

void base0850be0c(void *p) __asm__("FUN_08c6d80c");
void each0850be0c(void *e) __asm__("FUN_0809e5c4");
struct V0850be0c {
    char pad[426];
    unsigned char n;
    char pad3[13];
    PL l0;
    PL l1;
    void f() __asm__("FUN_0850be0c");
};
void V0850be0c::f()
{
    base0850be0c(this);
    int i;
    for (i = 0; i < n; i++)
        each0850be0c(*l0.at(i));
    for (i = 0; i < n; i++)
        each0850be0c(*l1.at(i));
}
