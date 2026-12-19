/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN2T1C1Ev=0x0922be68 _ZN2T1D1Ev=0x0922bec0 _ZN2T2C1Ev=0x0922c250 _ZN2T2D1Ev=0x0922c2a8 _ZN2T3C1Ev=0x0922b688 _ZN2T3D1Ev=0x0922b6e0 _ZN2T4C1Ev=0x0922b9ac _ZN2T4D1Ev=0x0922ba04 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 memcpy=0x08049910 */
class T1 {
public:
    T1();
    ~T1();
    int parse(void *m) __asm__("FUN_0922bee0");
    int m_0[3];
    int m_12;
    int m_16;
    int m_20[4];
};
class T2 {
public:
    T2();
    ~T2();
    int parse(void *m) __asm__("FUN_0922c2c8");
    int m_0[3];
    int m_12;
    int m_16;
    int m_20[4];
};
class T3 {
public:
    T3();
    ~T3();
    int parse(void *m) __asm__("FUN_0922b700");
    void fix() __asm__("FUN_0922b894");
    int m_0[3];
    int m_12;
    int m_16;
    int m_20[4];
};
class T4 {
public:
    T4();
    ~T4();
    int parse(void *m) __asm__("FUN_0922ba24");
    int m_0[3];
    int m_12;
    int m_16;
    int m_20[4];
};
#include "CHBString.h"
extern "C" void *memcpy(void *, const void *, unsigned);
struct Q {
    const char *name;
    int kind;
    const char *value;
    int ptr;
};
int parse(void *msg, Q *q, int n) __asm__("FUN_09229828");
extern const Q t82f8 __asm__("d_099e82f8");
int f0922c078(char *self, int b, int c, void *d) __asm__("FUN_0922c078");
int f0922c078(char *self, int b, int c, void *d)
{
    T1 t;
    if (t.parse(d))
        b = 1;
    return (*(int (**)(char *, int, int, int, int))(*(char **)self + 64 + 28))(self, b, t.m_16, t.m_12, c);
}
int f0922c0e0(char *self, int b, int c, void *d) __asm__("FUN_0922c0e0");
int f0922c0e0(char *self, int b, int c, void *d)
{
    T1 t;
    if (!b && t.parse(d))
        b = 1;
    return (*(int (**)(char *, int, int, int, int))(*(char **)self + 28))(self, b, t.m_16, t.m_12, c);
}
int f0922c460(char *self, int b, int c, void *d) __asm__("FUN_0922c460");
int f0922c460(char *self, int b, int c, void *d)
{
    T2 t;
    if (!b && t.parse(d))
        b = 1;
    return (*(int (**)(char *, int, int, int, int))(*(char **)self + 64 + 56))(self, b, t.m_16, t.m_12, c);
}
int f0922bcb0(char *self, int b, int c, void *d) __asm__("FUN_0922bcb0");
int f0922bcb0(char *self, int b, int c, void *d)
{
    T3 t;
    T4 u;
    if (!b) {
        if (t.parse(d))
            b = 1;
        else if (u.parse(d)) {
            t.fix();
            b = 1;
        }
    }
    return (*(int (**)(char *, int, int, int, int, int, int))(*(char **)self + 64 + 20))(self, b, t.m_16, t.m_12, u.m_16, u.m_12, c);
}
int f0922bbb4(char *self, int b, int c, void *d) __asm__("FUN_0922bbb4");
int f0922bbb4(char *self, int b, int c, void *d)
{
    T3 t;
    T4 u;
    Q q;
    memcpy(&q, &t82f8, sizeof q);
    if (!parse(d, &q, 1))
        b = 1;
    else if (t.parse(d))
        b = 1;
    else if (u.parse(d)) {
        t.fix();
        b = 1;
    }
    CHBString s(q.value);
    return (*(int (**)(char *, int, CHBString &, int, int, int, int, int))(*(char **)self + 124 + 8))(self, b, s, t.m_16, t.m_12, u.m_16, u.m_12, c);
}
