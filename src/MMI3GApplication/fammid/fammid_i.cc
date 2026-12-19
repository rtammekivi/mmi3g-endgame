/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti083ce194 __asm__("d_09cd9f68");
extern const char m1083ce194[] __asm__("s_094f6f60");
extern const char m2083ce194[] __asm__("s_094f6f88");
int snd083ce194(void *q, int id, int a, int b, int c, int d) __asm__("FUN_0808028c");
int *en083ce194() __asm__("FUN_0804acc0");
struct O083ce194 {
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
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void fail(const int &e);
    char pad[128];
    char m[4];
    char q[60];
    int h;
    void f() __asm__("FUN_083ce194");
};
void O083ce194::f()
{
    CHBTrace t(&ti083ce194);
    t.info(m1083ce194);
    if (!snd083ce194(m, 1280, 0, 0, 0, h)) {
        int e = *en083ce194();
        t.error(m2083ce194, e);
        if (e == 13)
            fail(8);
    }
}

extern const CHBTraceInfo ti083ce23c __asm__("d_09cd9f68");
extern const char m1083ce23c[] __asm__("s_094f6fbc");
extern const char m2083ce23c[] __asm__("s_094f6fe0");
int snd083ce23c(void *q, int id, int a, int b, int c, int d) __asm__("FUN_0808028c");
int *en083ce23c() __asm__("FUN_0804acc0");
struct O083ce23c {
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
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void fail(const int &e);
    char pad[128];
    char m[4];
    char q[60];
    int h;
    void f() __asm__("FUN_083ce23c");
};
void O083ce23c::f()
{
    CHBTrace t(&ti083ce23c);
    t.info(m1083ce23c);
    if (!snd083ce23c(m, 1281, 0, 0, 0, h)) {
        int e = *en083ce23c();
        t.error(m2083ce23c, e);
        if (e == 13)
            fail(8);
    }
}

extern const CHBTraceInfo ti083ce2e4 __asm__("d_09cd9f68");
extern const char m1083ce2e4[] __asm__("s_094f7014");
extern const char m2083ce2e4[] __asm__("s_094f703c");
int snd083ce2e4(void *q, int id, int a, int b, int c, int d) __asm__("FUN_0808028c");
int *en083ce2e4() __asm__("FUN_0804acc0");
struct O083ce2e4 {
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
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void fail(const int &e);
    char pad[128];
    char m[4];
    char q[60];
    int h;
    void f() __asm__("FUN_083ce2e4");
};
void O083ce2e4::f()
{
    CHBTrace t(&ti083ce2e4);
    t.info(m1083ce2e4);
    if (!snd083ce2e4(m, 1282, 0, 0, 0, h)) {
        int e = *en083ce2e4();
        t.error(m2083ce2e4, e);
        if (e == 13)
            fail(8);
    }
}

extern const CHBTraceInfo ti083ce448 __asm__("d_09cd9f68");
extern const char m1083ce448[] __asm__("s_094f70e0");
extern const char m2083ce448[] __asm__("s_094f710c");
int snd083ce448(void *q, int id, int a, int b, int c, int d) __asm__("FUN_0808028c");
int *en083ce448() __asm__("FUN_0804acc0");
struct O083ce448 {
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
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void fail(const int &e);
    char pad[128];
    char m[4];
    char q[60];
    int h;
    void f() __asm__("FUN_083ce448");
};
void O083ce448::f()
{
    CHBTrace t(&ti083ce448);
    t.info(m1083ce448);
    if (!snd083ce448(m, 1285, 0, 0, 0, h)) {
        int e = *en083ce448();
        t.error(m2083ce448, e);
        if (e == 13)
            fail(8);
    }
}
