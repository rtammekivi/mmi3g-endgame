/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti083be4a8 __asm__("d_09cd9a50");
extern const char m083be4a8[] __asm__("s_094f178c");
int *g083be4a8(void *) __asm__("FUN_0805f3e4");
struct O083be4a8 {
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
    virtual int run(int);
};
int f083be4a8(char *self) __asm__("FUN_083be4a8");
int f083be4a8(char *self)
{
    CHBTrace t(&ti083be4a8);
    int r = 0;
    register int id __asm__("r5") = *(int *)(self + 36);
    if (id < 0) {
        t.warning(m083be4a8);
        return -1;
    }
    if (*(O083be4a8 **)(self + 28)) {
        int *a = g083be4a8(self + 48);
        r = (*(O083be4a8 **)(self + 28))->run(*a);
    }
    return r;
}

extern const CHBTraceInfo ti083be524 __asm__("d_09cd9a50");
extern const char m083be524[] __asm__("s_094f17bc");
int *g083be524(void *) __asm__("FUN_0805f3e4");
struct O083be524 {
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
    virtual int run(int);
};
int f083be524(char *self) __asm__("FUN_083be524");
int f083be524(char *self)
{
    CHBTrace t(&ti083be524);
    int r = -1;
    register int id __asm__("r5") = *(int *)(self + 36);
    if (id < 0) {
        t.warning(m083be524);
        return -1;
    }
    if (*(O083be524 **)(self + 28)) {
        int *a = g083be524(self + 48);
        r = (*(O083be524 **)(self + 28))->run(*a);
    }
    return r;
}

extern const CHBTraceInfo ti083be5a0 __asm__("d_09cd9a50");
extern const char m083be5a0[] __asm__("s_094f17ec");
int *g083be5a0(void *) __asm__("FUN_0805f3e4");
struct O083be5a0 {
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
    virtual int run(int);
};
int f083be5a0(char *self) __asm__("FUN_083be5a0");
int f083be5a0(char *self)
{
    CHBTrace t(&ti083be5a0);
    int r = -1;
    register int id __asm__("r5") = *(int *)(self + 36);
    if (id < 0) {
        t.warning(m083be5a0);
        return -1;
    }
    if (*(O083be5a0 **)(self + 28)) {
        int *a = g083be5a0(self + 48);
        r = (*(O083be5a0 **)(self + 28))->run(*a);
    }
    return r;
}

extern const CHBTraceInfo ti083be61c __asm__("d_09cd9a50");
extern const char m083be61c[] __asm__("s_094f181c");
int *g083be61c(void *) __asm__("FUN_0805f3e4");
struct O083be61c {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual int run(int);
};
int f083be61c(char *self) __asm__("FUN_083be61c");
int f083be61c(char *self)
{
    CHBTrace t(&ti083be61c);
    int r = -1;
    register int id __asm__("r5") = *(int *)(self + 36);
    if (id < 0) {
        t.warning(m083be61c);
        return -1;
    }
    if (*(O083be61c **)(self + 28)) {
        int *a = g083be61c(self + 48);
        r = (*(O083be61c **)(self + 28))->run(*a);
    }
    return r;
}
