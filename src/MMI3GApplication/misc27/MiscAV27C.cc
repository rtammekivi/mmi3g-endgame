/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN9B0908e6fcC1Ev=0x085cfef0 _ZN9B0908e6fcD1Ev=0x0855e270 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9E090e4640C1Ev=0x085647e4 _ZN9L090e4640C1Ei=0x090e4510 _ZN9L090e4640D1Ev=0x0855e214 _ZN9L090e46406appendERK9E090e4640=0x085ce024 _ZN9L090e4640aSERKS_=0x08565584 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN9E090e4914C1Ev=0x08569d58 _ZN9E090e4914D1Ev=0x0855e270 _ZN9L090e4914C1Ei=0x090e44a0 _ZN9L090e4914D1Ev=0x08569d80 _ZN9L090e49146appendERK9E090e4914=0x085cf6b8 _ZN9L090e4914aSERKS_=0x0856ac90 */

#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock0908e6fc __asm__("d_09cf5e04");
extern const char file0908e6fc[] __asm__("s_0998f4a8");

struct B0908e6fc {
    char pad[104];
    B0908e6fc();
    ~B0908e6fc();
};

struct M0908e6fc {
    char pad[104];
    int set(const B0908e6fc &) __asm__("FUN_085655c4");
};

struct A0908e6fc {
    int m_0;
    long long m_4;
    int m_12;
    int m_16;
    M0908e6fc m_20;
    int m_124;
    CHBString m_128;
    CHBString m_132;
    CHBString m_136;
};

struct C0908e6fc {
    long long rdL() __asm__("FUN_086ffaec");
    int rdJ() __asm__("FUN_086ffcc0");
    void rdB(B0908e6fc &) __asm__("FUN_090e4640");
    CHBString rdS() __asm__("FUN_086fffa8");
    void f(A0908e6fc &p) __asm__("FUN_0908e6fc");
};

void C0908e6fc::f(A0908e6fc &p)
{
    if (!this)
        hbAssertFailed(1480, file0908e6fc);
    long long r0 = rdL();
    if (lockStatus(&lock0908e6fc) == -1) {
        p.m_4 = r0;
        int r1 = rdL();
        if (lockStatus(&lock0908e6fc) == -1) {
            p.m_12 = r1;
            int r2 = rdJ();
            if (lockStatus(&lock0908e6fc) == -1) {
                p.m_16 = r2;
                {
                    B0908e6fc b;
                    rdB(b);
                    if (lockStatus(&lock0908e6fc) != -1)
                        return;
                    p.m_20.set(b);
                }
                int r3 = rdL();
                if (lockStatus(&lock0908e6fc) == -1) {
                    p.m_124 = r3;
                    {
                        CHBString s;
                        s = rdS();
                        if (lockStatus(&lock0908e6fc) != -1)
                            return;
                        p.m_128 = s;
                    }
                    {
                        CHBString s;
                        s = rdS();
                        if (lockStatus(&lock0908e6fc) != -1)
                            return;
                        p.m_132 = s;
                    }
                    {
                        CHBString s;
                        s = rdS();
                        if (lockStatus(&lock0908e6fc) != -1)
                            return;
                        p.m_136 = s;
                    }
                }
            }
        }
    }
}

#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090e4640 __asm__("d_09cf5e04");
extern const char file090e4640[] __asm__("s_099b22c8");

struct E090e4640 {
    int m_0;
    int m_4;
    CHBString m_8;
    int m_12;
    int m_16;
    E090e4640();
};

struct L090e4640 {
    int m_count;
    int m_capacity;
    E090e4640 *m_data;
    E090e4640 m_default;
    L090e4640(int);
    ~L090e4640();
    void append(const E090e4640 &);
    L090e4640 &operator=(const L090e4640 &);
};

struct A090e4640 {
    short m_0;
    int m_4;
    L090e4640 m_8;
    L090e4640 m_40;
    L090e4640 m_72;
};

struct C090e4640 {
    int rdI() __asm__("FUN_086ffbb4");
    int rdJ() __asm__("FUN_086ffcc0");
    void rdE(E090e4640 &) __asm__("FUN_090dcecc");
    void f(A090e4640 &p) __asm__("FUN_090e4640");
};

void C090e4640::f(A090e4640 &p)
{
    if (!this)
        hbAssertFailed(2959, file090e4640);
    int r0 = rdI();
    if (lockStatus(&lock090e4640) == -1) {
        p.m_0 = r0;
        int r1 = rdJ();
        if (lockStatus(&lock090e4640) == -1) {
            p.m_4 = r1;
            {
            int n1 = rdI();
            if (lockStatus(&lock090e4640) == -1) {
                {
                    L090e4640 l(n1);
                    for (int i = 0; i < n1; i++) {
                        E090e4640 e;
                        rdE(e);
                        if (lockStatus(&lock090e4640) != -1)
                            return;
                        l.append(e);
                    }
                    p.m_8 = l;
                }
            int n2 = rdI();
            if (lockStatus(&lock090e4640) == -1) {
                {
                    L090e4640 l(n2);
                    for (int i = 0; i < n2; i++) {
                        E090e4640 e;
                        rdE(e);
                        if (lockStatus(&lock090e4640) != -1)
                            return;
                        l.append(e);
                    }
                    p.m_40 = l;
                }
            int n3 = rdI();
            if (lockStatus(&lock090e4640) == -1) {
                {
                    L090e4640 l(n3);
                    for (int i = 0; i < n3; i++) {
                        E090e4640 e;
                        rdE(e);
                        if (lockStatus(&lock090e4640) != -1)
                            return;
                        l.append(e);
                    }
                    p.m_72 = l;
                }
            }
            }
            }
            }
        }
    }
}

#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090dd070 __asm__("d_09cf5e04");
extern const char file090dd070[] __asm__("s_099b22c8");

struct A090dd070 {
    CHBString m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    CHBString m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    CHBString m_52;
    CHBString m_56;
};

struct C090dd070 {
    int rdI() __asm__("FUN_086ffbb4");
    int rdJ() __asm__("FUN_086ffcc0");
    CHBString rdS() __asm__("FUN_086fffa8");
    void f(A090dd070 &p) __asm__("FUN_090dd070");
};

void C090dd070::f(A090dd070 &p)
{
    if (!this)
        hbAssertFailed(3467, file090dd070);
    {
        CHBString s;
        s = rdS();
        if (lockStatus(&lock090dd070) != -1)
            return;
        p.m_0 = s;
    }
    int r1 = rdJ();
    if (lockStatus(&lock090dd070) != -1)
        return;
    p.m_4 = r1;
    int r2 = rdJ();
    if (lockStatus(&lock090dd070) != -1)
        return;
    p.m_8 = r2;
    int r3 = rdI();
    if (lockStatus(&lock090dd070) != -1)
        return;
    p.m_12 = r3;
    int r4 = rdI();
    if (lockStatus(&lock090dd070) != -1)
        return;
    p.m_16 = r4;
    int r5 = rdI();
    if (lockStatus(&lock090dd070) != -1)
        return;
    p.m_48 = r5;
    int r6 = rdI();
    if (lockStatus(&lock090dd070) != -1)
        return;
    p.m_20 = r6;
    int r7 = rdI();
    if (lockStatus(&lock090dd070) != -1)
        return;
    p.m_24 = r7;
    int r8 = rdI();
    if (lockStatus(&lock090dd070) != -1)
        return;
    p.m_28 = r8;
    {
        CHBString s;
        s = rdS();
        if (lockStatus(&lock090dd070) != -1)
            return;
        p.m_32 = s;
    }
    int r9 = rdJ();
    if (lockStatus(&lock090dd070) != -1)
        return;
    p.m_36 = r9;
    int r10 = rdI();
    if (lockStatus(&lock090dd070) != -1)
        return;
    p.m_40 = r10;
    int r11 = rdI();
    if (lockStatus(&lock090dd070) != -1)
        return;
    p.m_44 = (unsigned short)r11;
    {
        CHBString s;
        s = rdS();
        if (lockStatus(&lock090dd070) != -1)
            return;
        p.m_52 = s;
    }
    {
        CHBString s;
        s = rdS();
        if (lockStatus(&lock090dd070) != -1)
            return;
        p.m_56 = s;
    }
}

#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090e4914 __asm__("d_09cf5e04");
extern const char file090e4914[] __asm__("s_099b22c8");

struct E090e4914 {
    char pad[116];
    E090e4914();
    ~E090e4914();
};

struct L090e4914 {
    int m_count;
    int m_capacity;
    E090e4914 *m_data;
    E090e4914 m_default;
    L090e4914(int);
    ~L090e4914();
    void append(const E090e4914 &);
    L090e4914 &operator=(const L090e4914 &);
};

struct A090e4914 {
    L090e4914 m_0;
    CHBString m_128;
    int m_132;
    int m_136;
};

struct C090e4914 {
    int rdI() __asm__("FUN_086ffbb4");
    long long rdL() __asm__("FUN_086ffaec");
    CHBString rdS() __asm__("FUN_086fffa8");
    void rdE(E090e4914 &) __asm__("FUN_090e4848");
    void f(A090e4914 &p) __asm__("FUN_090e4914");
};

void C090e4914::f(A090e4914 &p)
{
    if (!this)
        hbAssertFailed(3214, file090e4914);
    int n = rdI();
    if (lockStatus(&lock090e4914) == -1) {
        {
            L090e4914 l(n);
            for (int i = 0; i < n; i++) {
                E090e4914 e;
                rdE(e);
                if (lockStatus(&lock090e4914) != -1)
                    return;
                l.append(e);
            }
            p.m_0 = l;
        }
        {
            CHBString s;
            s = rdS();
            if (lockStatus(&lock090e4914) != -1)
                return;
            p.m_128 = s;
        }
        int r1 = rdL();
        if (lockStatus(&lock090e4914) == -1) {
            p.m_132 = r1;
            int r2 = rdL();
            if (lockStatus(&lock090e4914) == -1)
                p.m_136 = r2;
        }
    }
}
