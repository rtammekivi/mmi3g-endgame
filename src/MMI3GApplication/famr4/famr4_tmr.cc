/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:       _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
class CHBTimer;
int hbTimerEquals(CHBTimer *a, CHBTimer *b) __asm__("FUN_080949b0");
struct CHBTimerStop {
    void stop() __asm__("FUN_08094a38");
};
extern const CHBTraceInfo ti088e7c50 __asm__("d_09d02404");
extern const char m088e7c50[] __asm__("s_096aefcc");
struct O088e7c50 {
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
    virtual void run(const int &);
};
void f088e7c50(char *self, char *ev) __asm__("FUN_088e7c50");
void f088e7c50(char *self, char *ev)
{
    CHBTrace t(&ti088e7c50);
    char *sub = self + 64;
    CHBTimer *tm = *(CHBTimer **)(sub + 24);
    if (!tm)
        return;
    if (hbTimerEquals(*(CHBTimer **)(ev + 20), tm)) {
        ((CHBTimerStop *)*(CHBTimer **)(sub + 24))->stop();
        t.info(m088e7c50);
        O088e7c50 *o = (O088e7c50 *)(*(char **)(self + 48) + 536);
        o->run(4);
    }
}

extern const CHBTraceInfo ti088e82d4 __asm__("d_09d02460");
extern const char m088e82d4[] __asm__("s_096af1fc");
struct O088e82d4 {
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
    virtual void run(const int &);
};
void f088e82d4(char *self, char *ev) __asm__("FUN_088e82d4");
void f088e82d4(char *self, char *ev)
{
    CHBTrace t(&ti088e82d4);
    char *sub = self + 64;
    CHBTimer *tm = *(CHBTimer **)(sub + 48);
    if (!tm)
        return;
    if (hbTimerEquals(*(CHBTimer **)(ev + 20), tm)) {
        ((CHBTimerStop *)*(CHBTimer **)(sub + 48))->stop();
        t.info(m088e82d4);
        O088e82d4 *o = (O088e82d4 *)(*(char **)(self + 48) + 536);
        o->run(4);
    }
}

extern const CHBTraceInfo ti088e89e4 __asm__("d_09d024a4");
extern const char m088e89e4[] __asm__("s_096af47c");
struct O088e89e4 {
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
    virtual void run(const int &);
};
void f088e89e4(char *self, char *ev) __asm__("FUN_088e89e4");
void f088e89e4(char *self, char *ev)
{
    CHBTrace t(&ti088e89e4);
    char *sub = self + 64;
    CHBTimer *tm = *(CHBTimer **)(sub + 28);
    if (!tm)
        return;
    if (hbTimerEquals(*(CHBTimer **)(ev + 20), tm)) {
        ((CHBTimerStop *)*(CHBTimer **)(sub + 28))->stop();
        t.info(m088e89e4);
        O088e89e4 *o = (O088e89e4 *)(*(char **)(self + 48) + 536);
        o->run(4);
    }
}

extern const CHBTraceInfo ti088e8f08 __asm__("d_09d024e8");
extern const char m088e8f08[] __asm__("s_096af650");
struct O088e8f08 {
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
    virtual void run(const int &);
};
void f088e8f08(char *self, char *ev) __asm__("FUN_088e8f08");
void f088e8f08(char *self, char *ev)
{
    CHBTrace t(&ti088e8f08);
    char *sub = self + 64;
    CHBTimer *tm = *(CHBTimer **)(sub + 28);
    if (!tm)
        return;
    if (hbTimerEquals(*(CHBTimer **)(ev + 20), tm)) {
        ((CHBTimerStop *)*(CHBTimer **)(sub + 28))->stop();
        t.info(m088e8f08);
        O088e8f08 *o = (O088e8f08 *)(*(char **)(self + 48) + 536);
        o->run(4);
    }
}

extern const CHBTraceInfo ti088e9c44 __asm__("d_09d0257c");
extern const char m088e9c44[] __asm__("s_096afb5c");
struct O088e9c44 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void run(const int &);
};
void f088e9c44(char *self, char *ev) __asm__("FUN_088e9c44");
void f088e9c44(char *self, char *ev)
{
    CHBTrace t(&ti088e9c44);
    char *sub = self + 64;
    CHBTimer *tm = *(CHBTimer **)(sub + 32);
    if (!tm)
        return;
    if (hbTimerEquals(*(CHBTimer **)(ev + 20), tm)) {
        ((CHBTimerStop *)*(CHBTimer **)(sub + 32))->stop();
        t.info(m088e9c44);
        O088e9c44 *o = (O088e9c44 *)(*(char **)(self + 48) + 536);
        o->run(4);
    }
}

extern const CHBTraceInfo ti088ea30c __asm__("d_09d025c0");
extern const char m088ea30c[] __asm__("s_096afd5c");
struct O088ea30c {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void run(const int &);
};
void f088ea30c(char *self, char *ev) __asm__("FUN_088ea30c");
void f088ea30c(char *self, char *ev)
{
    CHBTrace t(&ti088ea30c);
    char *sub = self + 64;
    CHBTimer *tm = *(CHBTimer **)(sub + 28);
    if (!tm)
        return;
    if (hbTimerEquals(*(CHBTimer **)(ev + 20), tm)) {
        ((CHBTimerStop *)*(CHBTimer **)(sub + 28))->stop();
        t.info(m088ea30c);
        O088ea30c *o = (O088ea30c *)(*(char **)(self + 48) + 536);
        o->run(4);
    }
}
