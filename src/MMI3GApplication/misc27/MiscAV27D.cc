/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN2XBC1Ev=0x085bf8a4 _ZN2XBD1Ev=0x085bf930 _ZN2XBaSERKS_=0x085bf9c8 _ZN2E2C1Ev=0x085bd1a8 _ZN2E2D1Ev=0x085bd210 _ZN2L2C1Ei=0x085bd474 _ZN2L2D1Ev=0x085bd638 _ZN2L26appendERK2E2=0x085bedfc _ZN2L2aSERKS_=0x085be258 _ZN2E3C1Ev=0x085bf414 _ZN2E3D1Ev=0x085bf4d0 _ZN2L3C1Ei=0x085bd4e4 _ZN2L3D1Ev=0x085bd694 _ZN2L36appendERK2E3=0x085bef84 _ZN2L3aSERKS_=0x085be2c4 _ZN2E4C1Ev=0x085bfd98 _ZN2E4D1Ev=0x085bfd48 _ZN2L4C1Ei=0x085bd554 _ZN2L4D1Ev=0x085bd6f0 _ZN2L46appendERK2E4=0x085bf10c _ZN2L4aSERKS_=0x085be330 _ZN2E5C1Ev=0x085c0080 _ZN2E5D1Ev=0x085c00f4 _ZN2L5C1Ei=0x085bd5c8 _ZN2L5D1Ev=0x085bd750 _ZN2L56appendERK2E5=0x085bf294 _ZN2L5aSERKS_=0x085be3a0 */
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock0908e8a0 __asm__("d_09cf5e04");
extern const char file0908e8a0[] __asm__("s_0998f4a8");

struct XB {
    char pad[28];
    XB();
    ~XB();
    XB &operator=(const XB &);
};

struct E2 {
    char pad[20];
    E2();
    ~E2();
};

struct L2 {
    int m_count;
    int m_capacity;
    E2 *m_data;
    E2 m_default;
    L2(int);
    ~L2();
    void append(const E2 &);
    L2 &operator=(const L2 &);
};

struct E3 {
    char pad[48];
    E3();
    ~E3();
};

struct L3 {
    int m_count;
    int m_capacity;
    E3 *m_data;
    E3 m_default;
    L3(int);
    ~L3();
    void append(const E3 &);
    L3 &operator=(const L3 &);
};

struct E4 {
    char pad[140];
    E4();
    ~E4();
};

struct L4 {
    int m_count;
    int m_capacity;
    E4 *m_data;
    E4 m_default;
    L4(int);
    ~L4();
    void append(const E4 &);
    L4 &operator=(const L4 &);
};

struct E5 {
    char pad[24];
    E5();
    ~E5();
};

struct L5 {
    int m_count;
    int m_capacity;
    E5 *m_data;
    E5 m_default;
    L5(int);
    ~L5();
    void append(const E5 &);
    L5 &operator=(const L5 &);
};

struct A0908e8a0 {
    int m_0;
    long long m_4;
    int m_12;
    CHBString m_16;
    int m_20;
    int m_24;
    XB m_28;
    L2 m_56;
    L3 m_88;
    L4 m_148;
    L5 m_300;
};

struct C0908e8a0 {
    int rdI() __asm__("FUN_086ffbb4");
    long long rdL() __asm__("FUN_086ffaec");
    CHBString rdS() __asm__("FUN_086fffa8");
    void rdX(XB &) __asm__("FUN_0908b818");
    void rd2(E2 &) __asm__("FUN_0908b9b8");
    void rd3(E3 &) __asm__("FUN_0908ba80");
    void rd4(E4 &) __asm__("FUN_0908e6fc");
    void rd5(E5 &) __asm__("FUN_0908bc8c");
    void f(A0908e8a0 &p) __asm__("FUN_0908e8a0");
};

void C0908e8a0::f(A0908e8a0 &p)
{
    if (!this)
        hbAssertFailed(733, file0908e8a0);
    long long r0 = rdL();
    if (lockStatus(&lock0908e8a0) != -1)
        return;
    p.m_4 = r0;
    int r1 = rdL();
    if (lockStatus(&lock0908e8a0) != -1)
        return;
    p.m_12 = r1;
    {
        CHBString s;
        s = rdS();
        if (lockStatus(&lock0908e8a0) != -1)
            return;
        p.m_16 = s;
    }
    int r2 = rdI();
    if (lockStatus(&lock0908e8a0) != -1)
        return;
    p.m_20 = r2;
    int r3 = rdI();
    if (lockStatus(&lock0908e8a0) != -1)
        return;
    p.m_24 = r3;
    {
        XB x;
        rdX(x);
        if (lockStatus(&lock0908e8a0) != -1)
            return;
        p.m_28 = x;
    }
    int n2 = rdI();
    if (lockStatus(&lock0908e8a0) != -1)
        return;
    {
        L2 l(n2);
        for (int i = 0; i < n2; i++) {
            E2 e;
            rd2(e);
            if (lockStatus(&lock0908e8a0) != -1)
                return;
            l.append(e);
        }
        p.m_56 = l;
    }
    int n3 = rdI();
    if (lockStatus(&lock0908e8a0) != -1)
        return;
    {
        L3 l(n3);
        for (int i = 0; i < n3; i++) {
            E3 e;
            rd3(e);
            if (lockStatus(&lock0908e8a0) != -1)
                return;
            l.append(e);
        }
        p.m_88 = l;
    }
    int n4 = rdI();
    if (lockStatus(&lock0908e8a0) != -1)
        return;
    {
        L4 l(n4);
        for (int i = 0; i < n4; i++) {
            E4 e;
            rd4(e);
            if (lockStatus(&lock0908e8a0) != -1)
                return;
            l.append(e);
        }
        p.m_148 = l;
    }
    int n5 = rdI();
    if (lockStatus(&lock0908e8a0) != -1)
        return;
    {
        L5 l(n5);
        for (int i = 0; i < n5; i++) {
            E5 e;
            rd5(e);
            if (lockStatus(&lock0908e8a0) != -1)
                return;
            l.append(e);
        }
        p.m_300 = l;
    }
}
