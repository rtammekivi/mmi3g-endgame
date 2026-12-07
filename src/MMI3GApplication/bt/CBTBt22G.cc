/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace0898454c __asm__("d_09d06788");
extern char objA0898454c[] __asm__("d_09d06484");
extern char objB0898454c[] __asm__("d_09d06788");
extern char *gObj0898454c __asm__("d_09a5045c");
void look0898454c(char *a, char *b, int *v) __asm__("FUN_0807c07c");
int put0898454c(char *o, int *v) __asm__("FUN_08824d5c");

class CSms22G {
public:
    int f0898454c() __asm__("FUN_0898454c");
};

int CSms22G::f0898454c()
{
    int fr0 = 0;
    int fr1;
    int fr2;
    int fr3;
    look0898454c(objB0898454c, objA0898454c, &fr0);
    switch (fr0) {
    case 0:
        fr1 = fr0;
        put0898454c(gObj0898454c, &fr1);
        break;
    case 1:
        fr2 = fr0;
        put0898454c(gObj0898454c, &fr2);
        break;
    default:
        fr3 = 2;
        put0898454c(gObj0898454c, &fr3);
        break;
    }
    return 0;
}

struct Ctl22G {
    char m_0[0x14];
    int m_14;
};

struct Obj22H {
    char m_0[0x118];
    Ctl22G *m_118;
    Ctl22G *const &p() const { return m_118; }
};

extern const CHBTraceInfo trace08970b60 __asm__("d_09d05ebc");
Obj22H *getObj22G(int p) __asm__("FUN_08968034");

class CSms22H {
public:
    void f08970b60() __asm__("FUN_08970b60");

private:
    char m_0[8];
    int m_8;
};

void CSms22H::f08970b60()
{
    CHBTrace trace(&trace08970b60);
    if (getObj22G(m_8)->p())
        getObj22G(m_8)->p()->m_14 = 0;
}

struct Sess22G {
    char m_0[24];
    CHBString m_18;
};

extern const CHBTraceInfo trace08971268 __asm__("d_09d05d9c");
Sess22G *getSess22G(void *self) __asm__("FUN_08970588");
void *getObj22H(int p) __asm__("FUN_08968024");
int use22G(void *o, CHBString *s, int kind) __asm__("FUN_08970188");

class CSms22I {
public:
    void f08971268() __asm__("FUN_08971268");

private:
    char m_0[8];
    int m_8;
};

void CSms22I::f08971268()
{
    CHBTrace trace(&trace08971268);
    Sess22G *s = getSess22G(this);
    if (s) {
        int kind = 0x81;
        if (*s->m_18.c_str() == '+')
            kind += 16;
        use22G(getObj22H(m_8), &s->m_18, kind);
    }
}
