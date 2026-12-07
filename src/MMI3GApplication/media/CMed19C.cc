/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN4Tmp1C1Ev=0x085f7164 _ZN4Tmp1D1Ev=0x085f71c8 _ZN4Tmp2C1Ev=0x085f73cc _ZN4Tmp2D1Ev=0x085f7430 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

int strncmp(const char *a, const char *b, unsigned n) __asm__("FUN_0804b0cc");

struct Tmp1 {
    Tmp1();
    ~Tmp1();
    int m_kind;
    CHBString m_msg;
};

struct Tmp2 {
    Tmp2();
    ~Tmp2();
    int m_kind;
    CHBString m_msg;
};

extern const char k0[] __asm__("s_0959286c");
extern const char k1[] __asm__("s_09592880");
extern const char k2[] __asm__("s_09592884");
extern const char k3[] __asm__("s_09592888");
extern const char k4[] __asm__("s_0959288c");
extern const char k5[] __asm__("s_09592890");
extern const char k6[] __asm__("s_09592894");
extern const char k7[] __asm__("s_09592898");
extern const char k8[] __asm__("s_095928ac");
extern const char k9[] __asm__("s_095928b4");
extern const char k10[] __asm__("s_095928bc");
extern const char k11[] __asm__("s_095928c4");
extern const char k12[] __asm__("s_095928d0");
extern const char k13[] __asm__("s_095928d8");
extern const char k14[] __asm__("s_095928e4");
extern const char k15[] __asm__("s_095928fc");

struct H1085de598 {
    void handle(const Tmp1 &t) __asm__("FUN_085de37c");
    char m_pad[4];
};

struct H2085de598 {
    void handle(const Tmp2 &t) __asm__("FUN_085de57c");
    char m_pad[4];
};

extern const CHBTraceInfo trace085de598 __asm__("d_09ce1d08");
extern const char i1085de598[] __asm__("s_09592870");
extern const char i2085de598[] __asm__("s_0959289c");
extern const char i3085de598[] __asm__("s_095928e8");
extern const char i4085de598[] __asm__("s_09592900");

class Cls085de598 {
public:
    void f(const char *a, const char *b, const CHBString &msg) __asm__("FUN_085de598");
    char m_pad0[108];
    H1085de598 m_6c;
    char m_pad1[0x80 - 108 - sizeof(H1085de598)];
    H2085de598 m_80;
    void post(unsigned id) __asm__("FUN_085f866c");
};

void Cls085de598::f(const char *a, const char *b, const CHBString &msg)
{
    CHBTrace trace(&trace085de598);
    if (strncmp(a, k0, 3) == 0) {
        trace.info(i1085de598);
        int kind = 7;
        if (strncmp(b, k1, 3) == 0)
            kind = 1;
        else if (strncmp(b, k2, 3) == 0)
            kind = 2;
        else if (strncmp(b, k3, 3) == 0)
            kind = 3;
        else if (strncmp(b, k4, 3) == 0)
            kind = 4;
        else if (strncmp(b, k5, 3) == 0)
            kind = 5;
        else if (strncmp(b, k6, 3) == 0)
            kind = 6;
        Tmp1 t;
        t.m_kind = kind;
        t.m_msg = msg;
        m_6c.handle(t);
        post(0xc0000000);
    } else if (strncmp(a, k7, 3) == 0) {
        trace.info(i2085de598);
        int kind = 0x1be;
        if (strncmp(b, k8, 3) == 0)
            kind = 0x1b9;
        else if (strncmp(b, k9, 3) == 0)
            kind = 0x1ba;
        else if (strncmp(b, k10, 3) == 0)
            kind = 0x1bb;
        else if (strncmp(b, k11, 3) == 0)
            kind = 0x1bc;
        else if (strncmp(b, k12, 3) == 0)
            kind = 0x1bd;
        else
            strncmp(b, k13, 3);
        Tmp2 t;
        t.m_kind = kind;
        t.m_msg = msg;
        m_80.handle(t);
        post(0xc0000001);
    } else if (strncmp(a, k14, 3) == 0) {
        trace.info(i3085de598);
    } else if (strncmp(a, k15, 3) == 0) {
        trace.info(i4085de598);
    }
}

struct H1085de958 {
    void handle(const Tmp1 &t) __asm__("FUN_085de870");
    char m_pad[4];
};

struct H2085de958 {
    void handle(const Tmp2 &t) __asm__("FUN_085de920");
    char m_pad[4];
};

extern const CHBTraceInfo trace085de958 __asm__("d_09ce1cfc");
extern const char i1085de958[] __asm__("s_09592910");
extern const char i2085de958[] __asm__("s_09592924");
extern const char i3085de958[] __asm__("s_09592938");
extern const char i4085de958[] __asm__("s_09592950");

class Cls085de958 {
public:
    void f(const char *a, const char *b, const CHBString &msg) __asm__("FUN_085de958");
    char m_pad0[108];
    H1085de958 m_6c;
    char m_pad1[0x80 - 108 - sizeof(H1085de958)];
    H2085de958 m_80;
    void post(unsigned id) __asm__("FUN_085f866c");
};

void Cls085de958::f(const char *a, const char *b, const CHBString &msg)
{
    CHBTrace trace(&trace085de958);
    if (strncmp(a, k0, 3) == 0) {
        trace.info(i1085de958);
        int kind = 7;
        if (strncmp(b, k1, 3) == 0)
            kind = 1;
        else if (strncmp(b, k2, 3) == 0)
            kind = 2;
        else if (strncmp(b, k3, 3) == 0)
            kind = 3;
        else if (strncmp(b, k4, 3) == 0)
            kind = 4;
        else if (strncmp(b, k5, 3) == 0)
            kind = 5;
        else if (strncmp(b, k6, 3) == 0)
            kind = 6;
        Tmp1 t;
        t.m_kind = kind;
        t.m_msg = msg;
        m_6c.handle(t);
        post(0xc0000000);
    } else if (strncmp(a, k7, 3) == 0) {
        trace.info(i2085de958);
        int kind = 0x1be;
        if (strncmp(b, k8, 3) == 0)
            kind = 0x1b9;
        else if (strncmp(b, k9, 3) == 0)
            kind = 0x1ba;
        else if (strncmp(b, k10, 3) == 0)
            kind = 0x1bb;
        else if (strncmp(b, k11, 3) == 0)
            kind = 0x1bc;
        else if (strncmp(b, k12, 3) == 0)
            kind = 0x1bd;
        else
            strncmp(b, k13, 3);
        Tmp2 t;
        t.m_kind = kind;
        t.m_msg = msg;
        m_80.handle(t);
        post(0xc0000001);
    } else if (strncmp(a, k14, 3) == 0) {
        trace.info(i3085de958);
    } else if (strncmp(a, k15, 3) == 0) {
        trace.info(i4085de958);
    }
}

extern const CHBTraceInfo traceTop __asm__("d_09ce1d20");
extern const char delim19C[] __asm__("s_09592964");
extern const char t1[] __asm__("s_09592968");
extern const char t2[] __asm__("s_09592990");
extern const char t3[] __asm__("s_095929c4");
extern const char t4[] __asm__("s_095929e8");
extern const char p1[] __asm__("s_0959298c");
extern const char p2[] __asm__("s_095929c0");
extern const char p3[] __asm__("s_095929e4");
CHBString left19C(CHBString *s, int n) __asm__("FUN_080793a8");
char *strcpy(char *d, const char *s) __asm__("FUN_08048cd0");
char *strtok(char *s, const char *delim) __asm__("FUN_0804b3dc");

struct Src19C {
    char m_pad[20];
    CHBString m_20;
};

class Top19C {
public:
    void top(Src19C *o) __asm__("FUN_085debc8");
};

void Top19C::top(Src19C *o)
{
    CHBTrace trace(&traceTop);
    char buf[20];
    CHBString tail = o->m_20.mid(o->m_20.length() - 12);
    const char *p = left19C(&o->m_20, 17).c_str();
    strcpy(buf, p);
    char *a = strtok(buf, delim19C);
    char *b = strtok(0, delim19C);
    char *c = strtok(0, delim19C);
    char *d = strtok(0, delim19C);
    char *e = strtok(0, delim19C);
    if (!d) {
        trace.info(t1, buf);
        return;
    }
    if (e && !strncmp(d, p1, 3)) {
        trace.info(t2, e);
        return;
    }
    if (!strncmp(a, p2, 3)) {
        trace.info(t3);
        ((Cls085de598 *)this)->f(b, c, tail);
        return;
    }
    if (!strncmp(a, p3, 3)) {
        trace.info(t4);
        ((Cls085de958 *)this)->f(b, c, tail);
    }
}
