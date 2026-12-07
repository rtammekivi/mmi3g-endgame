/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

struct P2 {
    int a, b;
};

extern char lock0908b818 __asm__("d_09cf5e04");
extern const char file0908b818[] __asm__("d_0998f4a8");
struct Q0908b818 {
    char c;
};
struct A0908b818 {
    char m_pad0[4];
    CHBString m_4;
    CHBString m_8;
    CHBString m_12;
    CHBString m_16;
    CHBString m_20;
    CHBString m_24;
};
struct C0908b818 {
    CHBString opG086fffa8_0() __asm__("FUN_086fffa8");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(A0908b818 &p) __asm__("FUN_0908b818");
};

void C0908b818::f(A0908b818 &p)
{
    if (!this)
        hbAssertFailed(1144, file0908b818);
    {
        CHBString s;
        s = opG086fffa8_0();
        if (lockStatus(&lock0908b818) != -1)
            return;
        p.m_4 = s;
    }
    {
        CHBString s;
        s = opG086fffa8_0();
        if (lockStatus(&lock0908b818) != -1)
            return;
        p.m_8 = s;
    }
    {
        CHBString s;
        s = opG086fffa8_0();
        if (lockStatus(&lock0908b818) != -1)
            return;
        p.m_12 = s;
    }
    {
        CHBString s;
        s = opG086fffa8_0();
        if (lockStatus(&lock0908b818) != -1)
            return;
        p.m_16 = s;
    }
    {
        CHBString s;
        s = opG086fffa8_0();
        if (lockStatus(&lock0908b818) != -1)
            return;
        p.m_20 = s;
    }
    {
        CHBString s;
        s = opG086fffa8_0();
        if (lockStatus(&lock0908b818) != -1)
            return;
        p.m_24 = s;
    }
}

extern char lock0908b9b8 __asm__("d_09cf5e04");
extern const char file0908b9b8[] __asm__("d_0998f4a8");
struct Q0908b9b8 {
    char c;
};
struct A0908b9b8 {
    char m_pad0[4];
    long long m_4;
    CHBString m_12;
    int m_16;
};
struct C0908b9b8 {
    long long op086ffaec_0() __asm__("FUN_086ffaec");
    CHBString opG086fffa8_1() __asm__("FUN_086fffa8");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(A0908b9b8 &p) __asm__("FUN_0908b9b8");
};

void C0908b9b8::f(A0908b9b8 &p)
{
    if (!this)
        hbAssertFailed(1256, file0908b9b8);
    long long r0 = op086ffaec_0();
    if (lockStatus(&lock0908b9b8) == -1) {
        p.m_4 = r0;
        {
            CHBString s;
            s = opG086fffa8_1();
            if (lockStatus(&lock0908b9b8) != -1)
                return;
            p.m_12 = s;
        }
        int r2 = (int)op086ffaec_0();
        if (lockStatus(&lock0908b9b8) == -1) {
            p.m_16 = r2;
        }
    }
}

extern char lock0908ba80 __asm__("d_09cf5e04");
extern const char file0908ba80[] __asm__("d_0998f4a8");
struct Q0908ba80 {
    char c;
};
struct A0908ba80 {
    char m_pad0[4];
    long long m_4;
    int m_12;
    CHBString m_16;
    CHBString m_20;
    CHBString m_24;
    CHBString m_28;
    char m_pad32[4];
    CHBString m_36;
    CHBString m_40;
    CHBString m_44;
};
struct C0908ba80 {
    long long op086ffaec_0() __asm__("FUN_086ffaec");
    CHBString opG086fffa8_1() __asm__("FUN_086fffa8");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(A0908ba80 &p) __asm__("FUN_0908ba80");
};

void C0908ba80::f(A0908ba80 &p)
{
    if (!this)
        hbAssertFailed(1323, file0908ba80);
    long long r0 = op086ffaec_0();
    if (lockStatus(&lock0908ba80) == -1) {
        p.m_4 = r0;
        int r1 = (int)op086ffaec_0();
        if (lockStatus(&lock0908ba80) == -1) {
            p.m_12 = r1;
            {
                CHBString s;
                s = opG086fffa8_1();
                if (lockStatus(&lock0908ba80) != -1)
                    return;
                p.m_16 = s;
            }
            {
                CHBString s;
                s = opG086fffa8_1();
                if (lockStatus(&lock0908ba80) != -1)
                    return;
                p.m_20 = s;
            }
            {
                CHBString s;
                s = opG086fffa8_1();
                if (lockStatus(&lock0908ba80) != -1)
                    return;
                p.m_24 = s;
            }
            {
                CHBString s;
                s = opG086fffa8_1();
                if (lockStatus(&lock0908ba80) != -1)
                    return;
                p.m_28 = s;
            }
            {
                CHBString s;
                s = opG086fffa8_1();
                if (lockStatus(&lock0908ba80) != -1)
                    return;
                p.m_36 = s;
            }
            {
                CHBString s;
                s = opG086fffa8_1();
                if (lockStatus(&lock0908ba80) != -1)
                    return;
                p.m_40 = s;
            }
            {
                CHBString s;
                s = opG086fffa8_1();
                if (lockStatus(&lock0908ba80) != -1)
                    return;
                p.m_44 = s;
            }
        }
    }
}

extern char lock0908bc8c __asm__("d_09cf5e04");
extern const char file0908bc8c[] __asm__("d_0998f4a8");
struct Q0908bc8c {
    char c;
};
struct A0908bc8c {
    char m_pad0[4];
    long long m_4;
    int m_12;
    CHBString m_16;
    CHBString m_20;
};
struct C0908bc8c {
    long long op086ffaec_0() __asm__("FUN_086ffaec");
    CHBString opG086fffa8_1() __asm__("FUN_086fffa8");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(A0908bc8c &p) __asm__("FUN_0908bc8c");
};

void C0908bc8c::f(A0908bc8c &p)
{
    if (!this)
        hbAssertFailed(1619, file0908bc8c);
    long long r0 = op086ffaec_0();
    if (lockStatus(&lock0908bc8c) == -1) {
        p.m_4 = r0;
        int r1 = (int)op086ffaec_0();
        if (lockStatus(&lock0908bc8c) == -1) {
            p.m_12 = r1;
            {
                CHBString s;
                s = opG086fffa8_1();
                if (lockStatus(&lock0908bc8c) != -1)
                    return;
                p.m_16 = s;
            }
            {
                CHBString s;
                s = opG086fffa8_1();
                if (lockStatus(&lock0908bc8c) != -1)
                    return;
                p.m_20 = s;
            }
        }
    }
}

extern char lock0908bd88 __asm__("d_09cf5e04");
extern const char file0908bd88[] __asm__("d_0998f4a8");
struct Q0908bd88 {
    char c;
};
struct A0908bd88 {
    char m_pad0[4];
    CHBString m_4;
    CHBString m_8;
    CHBString m_12;
    CHBString m_16;
    CHBString m_20;
    CHBString m_24;
};
struct C0908bd88 {
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A0908bd88 &p) __asm__("FUN_0908bd88");
};

void C0908bd88::f(const A0908bd88 &p)
{
    if (!this)
        hbAssertFailed(1201, file0908bd88);
    {
        CHBString s(p.m_4);
        opStr(s);
        if (lockStatus(&lock0908bd88) != -1)
            return;
    }
    {
        CHBString s(p.m_8);
        opStr(s);
        if (lockStatus(&lock0908bd88) != -1)
            return;
    }
    {
        CHBString s(p.m_12);
        opStr(s);
        if (lockStatus(&lock0908bd88) != -1)
            return;
    }
    {
        CHBString s(p.m_16);
        opStr(s);
        if (lockStatus(&lock0908bd88) != -1)
            return;
    }
    {
        CHBString s(p.m_20);
        opStr(s);
        if (lockStatus(&lock0908bd88) != -1)
            return;
    }
    {
        CHBString s(p.m_24);
        opStr(s);
        if (lockStatus(&lock0908bd88) != -1)
            return;
    }
}

extern char lock0908bed0 __asm__("d_09cf5e04");
extern const char file0908bed0[] __asm__("d_0998f4a8");
struct Q0908bed0 {
    char c;
};
struct A0908bed0 {
    char m_pad0[4];
    int m_4;
    int m_8;
    CHBString m_12;
    int m_16;
};
struct C0908bed0 {
    void op087000d4_0(P2) __asm__("FUN_087000d4");
    void op087000d4_1(int, int) __asm__("FUN_087000d4");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A0908bed0 &p) __asm__("FUN_0908bed0");
};

void C0908bed0::f(const A0908bed0 &p)
{
    if (!this)
        hbAssertFailed(1289, file0908bed0);
    op087000d4_0(*(const P2 *)&p.m_4);
    if (lockStatus(&lock0908bed0) == -1) {
        {
            CHBString s(p.m_12);
            opStr(s);
            if (lockStatus(&lock0908bed0) != -1)
                return;
        }
        op087000d4_1(p.m_16, 0);
        lockStatus(&lock0908bed0);
    }
}

extern char lock090910e4 __asm__("d_09cf5e04");
extern const char file090910e4[] __asm__("d_09991830");
struct Q090910e4 {
    char c;
};
struct A090910e4 {
    unsigned short m_0;
    char m_pad2[2];
    CHBString m_4;
};
struct C090910e4 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090910e4 &p) __asm__("FUN_090910e4");
};

void C090910e4::f(const A090910e4 &p)
{
    if (!this)
        hbAssertFailed(745, file090910e4);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090910e4) == -1) {
        {
            CHBString s(p.m_4);
            opStr(s);
            if (lockStatus(&lock090910e4) != -1)
                return;
        }
    }
}

extern char lock0909121c __asm__("d_09cf5e04");
extern const char file0909121c[] __asm__("d_09991830");
struct Q0909121c {
    char c;
};
struct A0909121c {
    int m_0;
    int m_4;
    unsigned char m_8;
    unsigned char m_9;
    unsigned char m_10;
    char m_pad11[1];
    CHBString m_12;
    CHBString m_16;
    CHBString m_20;
    CHBString m_24;
};
struct C0909121c {
    void op08700344_0(int) __asm__("FUN_08700344");
    void op08700200_1(int) __asm__("FUN_08700200");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A0909121c &p) __asm__("FUN_0909121c");
};

void C0909121c::f(const A0909121c &p)
{
    if (!this)
        hbAssertFailed(943, file0909121c);
    op08700344_0(p.m_0);
    if (lockStatus(&lock0909121c) == -1) {
        op08700344_0(p.m_4);
        if (lockStatus(&lock0909121c) == -1) {
            op08700200_1(p.m_8);
            if (lockStatus(&lock0909121c) == -1) {
                op08700200_1(p.m_9);
                if (lockStatus(&lock0909121c) == -1) {
                    op08700200_1(p.m_10);
                    if (lockStatus(&lock0909121c) == -1) {
                        {
                            CHBString s(p.m_12);
                            opStr(s);
                            if (lockStatus(&lock0909121c) != -1)
                                return;
                        }
                        {
                            CHBString s(p.m_16);
                            opStr(s);
                            if (lockStatus(&lock0909121c) != -1)
                                return;
                        }
                        {
                            CHBString s(p.m_20);
                            opStr(s);
                            if (lockStatus(&lock0909121c) != -1)
                                return;
                        }
                        {
                            CHBString s(p.m_24);
                            opStr(s);
                            if (lockStatus(&lock0909121c) != -1)
                                return;
                        }
                    }
                }
            }
        }
    }
}

extern char lock09096464 __asm__("d_09cf5e04");
extern const char file09096464[] __asm__("d_09993ca8");
struct Q09096464 {
    char c;
};
struct A09096464 {
    CHBString m_0;
    int m_4;
    int m_8;
    CHBString m_12;
    CHBString m_16;
};
struct C09096464 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A09096464 &p) __asm__("FUN_09096464");
};

void C09096464::f(const A09096464 &p)
{
    if (!this)
        hbAssertFailed(786, file09096464);
    {
        CHBString s(p.m_0);
        opStr(s);
        if (lockStatus(&lock09096464) != -1)
            return;
    }
    op0870018c_0(p.m_4);
    if (lockStatus(&lock09096464) == -1) {
        op0870018c_0(p.m_8);
        if (lockStatus(&lock09096464) == -1) {
            {
                CHBString s(p.m_12);
                opStr(s);
                if (lockStatus(&lock09096464) != -1)
                    return;
            }
            {
                CHBString s(p.m_16);
                opStr(s);
                if (lockStatus(&lock09096464) != -1)
                    return;
            }
        }
    }
}

extern char lock09096560 __asm__("d_09cf5e04");
extern const char file09096560[] __asm__("d_09993ca8");
struct Q09096560 {
    char c;
};
struct A09096560 {
    CHBString m_0;
    CHBString m_4;
    CHBString m_8;
    int m_12;
    int m_16;
    int m_20;
};
struct C09096560 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A09096560 &p) __asm__("FUN_09096560");
};

void C09096560::f(const A09096560 &p)
{
    if (!this)
        hbAssertFailed(877, file09096560);
    {
        CHBString s(p.m_0);
        opStr(s);
        if (lockStatus(&lock09096560) != -1)
            return;
    }
    {
        CHBString s(p.m_4);
        opStr(s);
        if (lockStatus(&lock09096560) != -1)
            return;
    }
    {
        CHBString s(p.m_8);
        opStr(s);
        if (lockStatus(&lock09096560) != -1)
            return;
    }
    op0870018c_0(p.m_12);
    if (lockStatus(&lock09096560) == -1) {
        op0870018c_0(p.m_16);
        if (lockStatus(&lock09096560) == -1) {
            op0870018c_0(p.m_20);
            lockStatus(&lock09096560);
        }
    }
}

extern char lock09096664 __asm__("d_09cf5e04");
extern const char file09096664[] __asm__("d_09993ca8");
struct Q09096664 {
    char c;
};
struct A09096664 {
    int m_0;
    CHBString m_4;
    CHBString m_8;
    CHBString m_12;
};
struct C09096664 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A09096664 &p) __asm__("FUN_09096664");
};

void C09096664::f(const A09096664 &p)
{
    if (!this)
        hbAssertFailed(963, file09096664);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock09096664) == -1) {
        {
            CHBString s(p.m_4);
            opStr(s);
            if (lockStatus(&lock09096664) != -1)
                return;
        }
        {
            CHBString s(p.m_8);
            opStr(s);
            if (lockStatus(&lock09096664) != -1)
                return;
        }
        {
            CHBString s(p.m_12);
            opStr(s);
            if (lockStatus(&lock09096664) != -1)
                return;
        }
    }
}

extern char lock09096750 __asm__("d_09cf5e04");
extern const char file09096750[] __asm__("d_09993ca8");
struct Q09096750 {
    char c;
};
struct A09096750 {
    int m_0;
    CHBString m_4;
    CHBString m_8;
};
struct C09096750 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A09096750 &p) __asm__("FUN_09096750");
};

void C09096750::f(const A09096750 &p)
{
    if (!this)
        hbAssertFailed(1030, file09096750);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock09096750) == -1) {
        {
            CHBString s(p.m_4);
            opStr(s);
            if (lockStatus(&lock09096750) != -1)
                return;
        }
        {
            CHBString s(p.m_8);
            opStr(s);
            if (lockStatus(&lock09096750) != -1)
                return;
        }
    }
}

extern char lock09096814 __asm__("d_09cf5e04");
extern const char file09096814[] __asm__("d_09993ca8");
struct Q09096814 {
    char c;
};
struct A09096814 {
    CHBString m_0;
    CHBString m_4;
    int m_8;
};
struct C09096814 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A09096814 &p) __asm__("FUN_09096814");
};

void C09096814::f(const A09096814 &p)
{
    if (!this)
        hbAssertFailed(1090, file09096814);
    {
        CHBString s(p.m_0);
        opStr(s);
        if (lockStatus(&lock09096814) != -1)
            return;
    }
    {
        CHBString s(p.m_4);
        opStr(s);
        if (lockStatus(&lock09096814) != -1)
            return;
    }
    op0870018c_0(p.m_8);
    lockStatus(&lock09096814);
}

extern char lock090968d0 __asm__("d_09cf5e04");
extern const char file090968d0[] __asm__("d_09993ca8");
struct Q090968d0 {
    char c;
};
struct A090968d0 {
    CHBString m_0;
    CHBString m_4;
    int m_8;
};
struct C090968d0 {
    void op08700344_0(int) __asm__("FUN_08700344");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090968d0 &p) __asm__("FUN_090968d0");
};

void C090968d0::f(const A090968d0 &p)
{
    if (!this)
        hbAssertFailed(1154, file090968d0);
    {
        CHBString s(p.m_0);
        opStr(s);
        if (lockStatus(&lock090968d0) != -1)
            return;
    }
    {
        CHBString s(p.m_4);
        opStr(s);
        if (lockStatus(&lock090968d0) != -1)
            return;
    }
    op08700344_0(p.m_8);
    lockStatus(&lock090968d0);
}

extern char lock09099f4c __asm__("d_09cf5e04");
extern const char file09099f4c[] __asm__("d_09995930");
struct Q09099f4c {
    char c;
};
struct A09099f4c {
    int m_0;
    int m_4;
    CHBString m_8;
    int m_12;
    int m_16;
};
struct C09099f4c {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void op08700344_1(int) __asm__("FUN_08700344");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A09099f4c &p) __asm__("FUN_09099f4c");
};

void C09099f4c::f(const A09099f4c &p)
{
    if (!this)
        hbAssertFailed(564, file09099f4c);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock09099f4c) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock09099f4c) == -1) {
            {
                CHBString s(p.m_8);
                opStr(s);
                if (lockStatus(&lock09099f4c) != -1)
                    return;
            }
            op08700344_1(p.m_12);
            if (lockStatus(&lock09099f4c) == -1) {
                op0870018c_0(p.m_16);
                lockStatus(&lock09099f4c);
            }
        }
    }
}

extern char lock090a03a4 __asm__("d_09cf5e04");
extern const char file090a03a4[] __asm__("d_09997aa4");
struct Q090a03a4 {
    char c;
};
struct A090a03a4 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    Q090a03a4 m_32;
    char m_pad33[31];
    Q090a03a4 m_64;
    char m_pad65[31];
    int m_96;
    int m_100;
};
struct C090a03a4 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void op090a02dc_1(const Q090a03a4 &) __asm__("FUN_090a02dc");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090a03a4 &p) __asm__("FUN_090a03a4");
};

void C090a03a4::f(const A090a03a4 &p)
{
    if (!this)
        hbAssertFailed(1221, file090a03a4);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090a03a4) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090a03a4) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090a03a4) == -1) {
                op0870018c_0(p.m_12);
                if (lockStatus(&lock090a03a4) == -1) {
                    op0870018c_0(p.m_16);
                    if (lockStatus(&lock090a03a4) == -1) {
                        op0870018c_0(p.m_20);
                        if (lockStatus(&lock090a03a4) == -1) {
                            op0870018c_0(p.m_24);
                            if (lockStatus(&lock090a03a4) == -1) {
                                op0870018c_0(p.m_28);
                                if (lockStatus(&lock090a03a4) == -1) {
                                    op090a02dc_1(p.m_32);
                                    if (lockStatus(&lock090a03a4) == -1) {
                                        op090a02dc_1(p.m_64);
                                        if (lockStatus(&lock090a03a4) == -1) {
                                            op0870018c_0(p.m_96);
                                            if (lockStatus(&lock090a03a4) == -1) {
                                                op0870018c_0(p.m_100);
                                                lockStatus(&lock090a03a4);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

extern char lock090a0534 __asm__("d_09cf5e04");
extern const char file090a0534[] __asm__("d_09997aa4");
struct Q090a0534 {
    char c;
};
struct A090a0534 {
    int m_0;
    float m_4;
    float m_8;
    int m_12;
};
struct C090a0534 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void op0870025c_1(float) __asm__("FUN_0870025c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090a0534 &p) __asm__("FUN_090a0534");
};

void C090a0534::f(const A090a0534 &p)
{
    if (!this)
        hbAssertFailed(1379, file090a0534);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090a0534) == -1) {
        op0870025c_1(p.m_4);
        if (lockStatus(&lock090a0534) == -1) {
            op0870025c_1(p.m_8);
            if (lockStatus(&lock090a0534) == -1) {
                op0870018c_0(p.m_12);
                lockStatus(&lock090a0534);
            }
        }
    }
}

extern char lock090a0700 __asm__("d_09cf5e04");
extern const char file090a0700[] __asm__("d_09997aa4");
struct Q090a0700 {
    char c;
};
struct A090a0700 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
};
struct C090a0700 {
    int op086ffbb4_0() __asm__("FUN_086ffbb4");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(A090a0700 &p) __asm__("FUN_090a0700");
};

void C090a0700::f(A090a0700 &p)
{
    if (!this)
        hbAssertFailed(1562, file090a0700);
    int r0 = op086ffbb4_0();
    if (lockStatus(&lock090a0700) == -1) {
        p.m_0 = r0;
        int r1 = op086ffbb4_0();
        if (lockStatus(&lock090a0700) == -1) {
            p.m_4 = r1;
            int r2 = op086ffbb4_0();
            if (lockStatus(&lock090a0700) == -1) {
                p.m_8 = r2;
                int r3 = op086ffbb4_0();
                if (lockStatus(&lock090a0700) == -1) {
                    p.m_12 = r3;
                    int r4 = op086ffbb4_0();
                    if (lockStatus(&lock090a0700) == -1) {
                        p.m_16 = r4;
                    }
                }
            }
        }
    }
}

extern char lock090a6954 __asm__("d_09cf5e04");
extern const char file090a6954[] __asm__("d_0999af04");
struct Q090a6954 {
    char c;
};
struct A090a6954 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    Q090a6954 m_20;
};
struct C090a6954 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void op090a68bc_1(const Q090a6954 &) __asm__("FUN_090a68bc");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090a6954 &p) __asm__("FUN_090a6954");
};

void C090a6954::f(const A090a6954 &p)
{
    if (!this)
        hbAssertFailed(1177, file090a6954);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090a6954) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090a6954) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090a6954) == -1) {
                op0870018c_0(p.m_12);
                if (lockStatus(&lock090a6954) == -1) {
                    op0870018c_0(p.m_16);
                    if (lockStatus(&lock090a6954) == -1) {
                        op090a68bc_1(p.m_20);
                        lockStatus(&lock090a6954);
                    }
                }
            }
        }
    }
}

extern char lock090a6e54 __asm__("d_09cf5e04");
extern const char file090a6e54[] __asm__("d_0999af04");
struct Q090a6e54 {
    char c;
};
struct A090a6e54 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
};
struct C090a6e54 {
    int op086ffcc0_0() __asm__("FUN_086ffcc0");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(A090a6e54 &p) __asm__("FUN_090a6e54");
};

void C090a6e54::f(A090a6e54 &p)
{
    if (!this)
        hbAssertFailed(1836, file090a6e54);
    int r0 = op086ffcc0_0();
    if (lockStatus(&lock090a6e54) == -1) {
        p.m_0 = r0;
        int r1 = op086ffcc0_0();
        if (lockStatus(&lock090a6e54) == -1) {
            p.m_4 = r1;
            int r2 = op086ffcc0_0();
            if (lockStatus(&lock090a6e54) == -1) {
                p.m_8 = r2;
                int r3 = op086ffcc0_0();
                if (lockStatus(&lock090a6e54) == -1) {
                    p.m_12 = r3;
                }
            }
        }
    }
}

extern char lock090a6f6c __asm__("d_09cf5e04");
extern const char file090a6f6c[] __asm__("d_0999af04");
struct Q090a6f6c {
    char c;
};
struct A090a6f6c {
    int m_0;
    int m_4;
};
struct C090a6f6c {
    int op086ffcc0_0() __asm__("FUN_086ffcc0");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(A090a6f6c &p) __asm__("FUN_090a6f6c");
};

void C090a6f6c::f(A090a6f6c &p)
{
    if (!this)
        hbAssertFailed(1918, file090a6f6c);
    int r0 = op086ffcc0_0();
    if (lockStatus(&lock090a6f6c) == -1) {
        p.m_0 = r0;
        int r1 = op086ffcc0_0();
        if (lockStatus(&lock090a6f6c) == -1) {
            p.m_4 = r1;
        }
    }
}

extern char lock090ae674 __asm__("d_09cf5e04");
extern const char file090ae674[] __asm__("d_0999f574");
struct Q090ae674 {
    char c;
};
struct A090ae674 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
};
struct C090ae674 {
    int op086ffcc0_0() __asm__("FUN_086ffcc0");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(A090ae674 &p) __asm__("FUN_090ae674");
};

void C090ae674::f(A090ae674 &p)
{
    if (!this)
        hbAssertFailed(771, file090ae674);
    int r0 = op086ffcc0_0();
    if (lockStatus(&lock090ae674) == -1) {
        p.m_0 = r0;
        int r1 = op086ffcc0_0();
        if (lockStatus(&lock090ae674) == -1) {
            p.m_4 = r1;
            int r2 = op086ffcc0_0();
            if (lockStatus(&lock090ae674) == -1) {
                p.m_8 = r2;
                int r3 = op086ffcc0_0();
                if (lockStatus(&lock090ae674) == -1) {
                    p.m_12 = r3;
                }
            }
        }
    }
}

extern char lock090ae704 __asm__("d_09cf5e04");
extern const char file090ae704[] __asm__("d_0999f574");
struct Q090ae704 {
    char c;
};
struct A090ae704 {
    char m_0;
    char m_1;
    char m_2;
};
struct C090ae704 {
    char op086ffc0c_0() __asm__("FUN_086ffc0c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(A090ae704 &p) __asm__("FUN_090ae704");
};

void C090ae704::f(A090ae704 &p)
{
    if (!this)
        hbAssertFailed(853, file090ae704);
    char r0 = op086ffc0c_0();
    if (lockStatus(&lock090ae704) == -1) {
        p.m_0 = r0;
        char r1 = op086ffc0c_0();
        if (lockStatus(&lock090ae704) == -1) {
            p.m_1 = r1;
            char r2 = op086ffc0c_0();
            if (lockStatus(&lock090ae704) == -1) {
                p.m_2 = r2;
            }
        }
    }
}

extern char lock090ae78c __asm__("d_09cf5e04");
extern const char file090ae78c[] __asm__("d_0999f574");
struct Q090ae78c {
    char c;
};
struct A090ae78c {
    unsigned char m_0;
    unsigned char m_1;
    unsigned char m_2;
};
struct C090ae78c {
    void op08700200_0(int) __asm__("FUN_08700200");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090ae78c &p) __asm__("FUN_090ae78c");
};

void C090ae78c::f(const A090ae78c &p)
{
    if (!this)
        hbAssertFailed(886, file090ae78c);
    op08700200_0(p.m_0);
    if (lockStatus(&lock090ae78c) == -1) {
        op08700200_0(p.m_1);
        if (lockStatus(&lock090ae78c) == -1) {
            op08700200_0(p.m_2);
            lockStatus(&lock090ae78c);
        }
    }
}

extern char lock090ae810 __asm__("d_09cf5e04");
extern const char file090ae810[] __asm__("d_0999f574");
struct Q090ae810 {
    char c;
};
struct A090ae810 {
    char m_0;
    char m_1;
    char m_2;
    char m_3;
    int m_4;
};
struct C090ae810 {
    char op086ffc0c_0() __asm__("FUN_086ffc0c");
    int op086ffcc0_1() __asm__("FUN_086ffcc0");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(A090ae810 &p) __asm__("FUN_090ae810");
};

void C090ae810::f(A090ae810 &p)
{
    if (!this)
        hbAssertFailed(920, file090ae810);
    char r0 = op086ffc0c_0();
    if (lockStatus(&lock090ae810) == -1) {
        p.m_0 = r0;
        char r1 = op086ffc0c_0();
        if (lockStatus(&lock090ae810) == -1) {
            p.m_1 = r1;
            char r2 = op086ffc0c_0();
            if (lockStatus(&lock090ae810) == -1) {
                p.m_2 = r2;
                char r3 = op086ffc0c_0();
                if (lockStatus(&lock090ae810) == -1) {
                    p.m_3 = r3;
                    int r4 = op086ffcc0_1();
                    if (lockStatus(&lock090ae810) == -1) {
                        p.m_4 = r4;
                    }
                }
            }
        }
    }
}

extern char lock090ae8c0 __asm__("d_09cf5e04");
extern const char file090ae8c0[] __asm__("d_0999f574");
struct Q090ae8c0 {
    char c;
};
struct A090ae8c0 {
    unsigned char m_0;
    unsigned char m_1;
    unsigned char m_2;
    unsigned char m_3;
    int m_4;
};
struct C090ae8c0 {
    void op08700200_0(int) __asm__("FUN_08700200");
    void op08700344_1(int) __asm__("FUN_08700344");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090ae8c0 &p) __asm__("FUN_090ae8c0");
};

void C090ae8c0::f(const A090ae8c0 &p)
{
    if (!this)
        hbAssertFailed(969, file090ae8c0);
    op08700200_0(p.m_0);
    if (lockStatus(&lock090ae8c0) == -1) {
        op08700200_0(p.m_1);
        if (lockStatus(&lock090ae8c0) == -1) {
            op08700200_0(p.m_2);
            if (lockStatus(&lock090ae8c0) == -1) {
                op08700200_0(p.m_3);
                if (lockStatus(&lock090ae8c0) == -1) {
                    op08700344_1(p.m_4);
                    lockStatus(&lock090ae8c0);
                }
            }
        }
    }
}

extern char lock090aea2c __asm__("d_09cf5e04");
extern const char file090aea2c[] __asm__("d_0999f574");
struct Q090aea2c {
    char c;
};
struct A090aea2c {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    int m_52;
    int m_56;
    int m_60;
};
struct C090aea2c {
    int op086ffcc0_0() __asm__("FUN_086ffcc0");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(A090aea2c &p) __asm__("FUN_090aea2c");
};

void C090aea2c::f(A090aea2c &p)
{
    if (!this)
        hbAssertFailed(1137, file090aea2c);
    int r0 = op086ffcc0_0();
    if (lockStatus(&lock090aea2c) == -1) {
        p.m_0 = r0;
        int r1 = op086ffcc0_0();
        if (lockStatus(&lock090aea2c) == -1) {
            p.m_4 = r1;
            int r2 = op086ffcc0_0();
            if (lockStatus(&lock090aea2c) == -1) {
                p.m_8 = r2;
                int r3 = op086ffcc0_0();
                if (lockStatus(&lock090aea2c) == -1) {
                    p.m_12 = r3;
                    int r4 = op086ffcc0_0();
                    if (lockStatus(&lock090aea2c) == -1) {
                        p.m_16 = r4;
                        int r5 = op086ffcc0_0();
                        if (lockStatus(&lock090aea2c) == -1) {
                            p.m_20 = r5;
                            int r6 = op086ffcc0_0();
                            if (lockStatus(&lock090aea2c) == -1) {
                                p.m_24 = r6;
                                int r7 = op086ffcc0_0();
                                if (lockStatus(&lock090aea2c) == -1) {
                                    p.m_28 = r7;
                                    int r8 = op086ffcc0_0();
                                    if (lockStatus(&lock090aea2c) == -1) {
                                        p.m_32 = r8;
                                        int r9 = op086ffcc0_0();
                                        if (lockStatus(&lock090aea2c) == -1) {
                                            p.m_36 = r9;
                                            int r10 = op086ffcc0_0();
                                            if (lockStatus(&lock090aea2c) == -1) {
                                                p.m_40 = r10;
                                                int r11 = op086ffcc0_0();
                                                if (lockStatus(&lock090aea2c) == -1) {
                                                    p.m_44 = r11;
                                                    int r12 = op086ffcc0_0();
                                                    if (lockStatus(&lock090aea2c) == -1) {
                                                        p.m_48 = r12;
                                                        int r13 = op086ffcc0_0();
                                                        if (lockStatus(&lock090aea2c) == -1) {
                                                            p.m_52 = r13;
                                                            int r14 = op086ffcc0_0();
                                                            if (lockStatus(&lock090aea2c) == -1) {
                                                                p.m_56 = r14;
                                                                int r15 = op086ffcc0_0();
                                                                if (lockStatus(&lock090aea2c) == -1) {
                                                                    p.m_60 = r15;
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

extern char lock090aeb80 __asm__("d_09cf5e04");
extern const char file090aeb80[] __asm__("d_0999f574");
struct Q090aeb80 {
    char c;
};
struct A090aeb80 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    int m_52;
    int m_56;
    int m_60;
};
struct C090aeb80 {
    void op08700344_0(int) __asm__("FUN_08700344");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090aeb80 &p) __asm__("FUN_090aeb80");
};

void C090aeb80::f(const A090aeb80 &p)
{
    if (!this)
        hbAssertFailed(1274, file090aeb80);
    op08700344_0(p.m_0);
    if (lockStatus(&lock090aeb80) == -1) {
        op08700344_0(p.m_4);
        if (lockStatus(&lock090aeb80) == -1) {
            op08700344_0(p.m_8);
            if (lockStatus(&lock090aeb80) == -1) {
                op08700344_0(p.m_12);
                if (lockStatus(&lock090aeb80) == -1) {
                    op08700344_0(p.m_16);
                    if (lockStatus(&lock090aeb80) == -1) {
                        op08700344_0(p.m_20);
                        if (lockStatus(&lock090aeb80) == -1) {
                            op08700344_0(p.m_24);
                            if (lockStatus(&lock090aeb80) == -1) {
                                op08700344_0(p.m_28);
                                if (lockStatus(&lock090aeb80) == -1) {
                                    op08700344_0(p.m_32);
                                    if (lockStatus(&lock090aeb80) == -1) {
                                        op08700344_0(p.m_36);
                                        if (lockStatus(&lock090aeb80) == -1) {
                                            op08700344_0(p.m_40);
                                            if (lockStatus(&lock090aeb80) == -1) {
                                                op08700344_0(p.m_44);
                                                if (lockStatus(&lock090aeb80) == -1) {
                                                    op08700344_0(p.m_48);
                                                    if (lockStatus(&lock090aeb80) == -1) {
                                                        op08700344_0(p.m_52);
                                                        if (lockStatus(&lock090aeb80) == -1) {
                                                            op08700344_0(p.m_56);
                                                            if (lockStatus(&lock090aeb80) == -1) {
                                                                op08700344_0(p.m_60);
                                                                lockStatus(&lock090aeb80);
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

extern char lock090aeccc __asm__("d_09cf5e04");
extern const char file090aeccc[] __asm__("d_0999f574");
struct Q090aeccc {
    char c;
};
struct A090aeccc {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
};
struct C090aeccc {
    int op086ffcc0_0() __asm__("FUN_086ffcc0");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(A090aeccc &p) __asm__("FUN_090aeccc");
};

void C090aeccc::f(A090aeccc &p)
{
    if (!this)
        hbAssertFailed(1399, file090aeccc);
    int r0 = op086ffcc0_0();
    if (lockStatus(&lock090aeccc) == -1) {
        p.m_0 = r0;
        int r1 = op086ffcc0_0();
        if (lockStatus(&lock090aeccc) == -1) {
            p.m_4 = r1;
            int r2 = op086ffcc0_0();
            if (lockStatus(&lock090aeccc) == -1) {
                p.m_8 = r2;
                int r3 = op086ffcc0_0();
                if (lockStatus(&lock090aeccc) == -1) {
                    p.m_12 = r3;
                    int r4 = op086ffcc0_0();
                    if (lockStatus(&lock090aeccc) == -1) {
                        p.m_16 = r4;
                        int r5 = op086ffcc0_0();
                        if (lockStatus(&lock090aeccc) == -1) {
                            p.m_20 = r5;
                            int r6 = op086ffcc0_0();
                            if (lockStatus(&lock090aeccc) == -1) {
                                p.m_24 = r6;
                                int r7 = op086ffcc0_0();
                                if (lockStatus(&lock090aeccc) == -1) {
                                    p.m_28 = r7;
                                    int r8 = op086ffcc0_0();
                                    if (lockStatus(&lock090aeccc) == -1) {
                                        p.m_32 = r8;
                                        int r9 = op086ffcc0_0();
                                        if (lockStatus(&lock090aeccc) == -1) {
                                            p.m_36 = r9;
                                            int r10 = op086ffcc0_0();
                                            if (lockStatus(&lock090aeccc) == -1) {
                                                p.m_40 = r10;
                                                int r11 = op086ffcc0_0();
                                                if (lockStatus(&lock090aeccc) == -1) {
                                                    p.m_44 = r11;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

extern char lock090aeddc __asm__("d_09cf5e04");
extern const char file090aeddc[] __asm__("d_0999f574");
struct Q090aeddc {
    char c;
};
struct A090aeddc {
    int m_0;
    int m_4;
    char m_8;
};
struct C090aeddc {
    int op086ffcc0_0() __asm__("FUN_086ffcc0");
    int op086ffbb4_1() __asm__("FUN_086ffbb4");
    char op086ffc0c_2() __asm__("FUN_086ffc0c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(A090aeddc &p) __asm__("FUN_090aeddc");
};

void C090aeddc::f(A090aeddc &p)
{
    if (!this)
        hbAssertFailed(1601, file090aeddc);
    int r0 = op086ffcc0_0();
    if (lockStatus(&lock090aeddc) == -1) {
        p.m_0 = r0;
        p.m_4 = op086ffbb4_1();
        if (lockStatus(&lock090aeddc) == -1) {
            char r2 = op086ffc0c_2();
            if (lockStatus(&lock090aeddc) == -1) {
                p.m_8 = r2;
            }
        }
    }
}

extern char lock090aee64 __asm__("d_09cf5e04");
extern const char file090aee64[] __asm__("d_0999f574");
struct Q090aee64 {
    char c;
};
struct A090aee64 {
    int m_0;
    int m_4;
    unsigned char m_8;
};
struct C090aee64 {
    void op08700344_0(int) __asm__("FUN_08700344");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void op08700200_2(int) __asm__("FUN_08700200");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090aee64 &p) __asm__("FUN_090aee64");
};

void C090aee64::f(const A090aee64 &p)
{
    if (!this)
        hbAssertFailed(1630, file090aee64);
    op08700344_0(p.m_0);
    if (lockStatus(&lock090aee64) == -1) {
        op0870018c_1(p.m_4);
        if (lockStatus(&lock090aee64) == -1) {
            op08700200_2(p.m_8);
            lockStatus(&lock090aee64);
        }
    }
}

extern char lock090af124 __asm__("d_09cf5e04");
extern const char file090af124[] __asm__("d_0999f574");
struct Q090af124 {
    char c;
};
struct A090af124 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    int m_52;
    int m_56;
    int m_60;
};
struct C090af124 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090af124 &p) __asm__("FUN_090af124");
};

void C090af124::f(const A090af124 &p)
{
    if (!this)
        hbAssertFailed(1983, file090af124);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090af124) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090af124) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090af124) == -1) {
                op0870018c_0(p.m_12);
                if (lockStatus(&lock090af124) == -1) {
                    op0870018c_0(p.m_16);
                    if (lockStatus(&lock090af124) == -1) {
                        op0870018c_0(p.m_20);
                        if (lockStatus(&lock090af124) == -1) {
                            op0870018c_0(p.m_24);
                            if (lockStatus(&lock090af124) == -1) {
                                op0870018c_0(p.m_28);
                                if (lockStatus(&lock090af124) == -1) {
                                    op0870018c_0(p.m_32);
                                    if (lockStatus(&lock090af124) == -1) {
                                        op0870018c_0(p.m_36);
                                        if (lockStatus(&lock090af124) == -1) {
                                            op0870018c_0(p.m_40);
                                            if (lockStatus(&lock090af124) == -1) {
                                                op0870018c_0(p.m_44);
                                                if (lockStatus(&lock090af124) == -1) {
                                                    op0870018c_0(p.m_48);
                                                    if (lockStatus(&lock090af124) == -1) {
                                                        op0870018c_0(p.m_52);
                                                        if (lockStatus(&lock090af124) == -1) {
                                                            op0870018c_0(p.m_56);
                                                            if (lockStatus(&lock090af124) == -1) {
                                                                op0870018c_0(p.m_60);
                                                                lockStatus(&lock090af124);
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

extern char lock090b826c __asm__("d_09cf5e04");
extern const char file090b826c[] __asm__("d_099a407c");
struct Q090b826c {
    char c;
};
struct A090b826c {
    unsigned char m_0;
    unsigned char m_1;
    char m_pad2[2];
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    int m_52;
};
struct C090b826c {
    void op08700200_0(int) __asm__("FUN_08700200");
    void op08700344_1(int) __asm__("FUN_08700344");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090b826c &p) __asm__("FUN_090b826c");
};

void C090b826c::f(const A090b826c &p)
{
    if (!this)
        hbAssertFailed(730, file090b826c);
    op08700200_0(p.m_0);
    if (lockStatus(&lock090b826c) == -1) {
        op08700200_0(p.m_1);
        if (lockStatus(&lock090b826c) == -1) {
            op08700344_1(p.m_4);
            if (lockStatus(&lock090b826c) == -1) {
                op08700344_1(p.m_8);
                if (lockStatus(&lock090b826c) == -1) {
                    op08700344_1(p.m_12);
                    if (lockStatus(&lock090b826c) == -1) {
                        op08700344_1(p.m_16);
                        if (lockStatus(&lock090b826c) == -1) {
                            op08700344_1(p.m_20);
                            if (lockStatus(&lock090b826c) == -1) {
                                op08700344_1(p.m_24);
                                if (lockStatus(&lock090b826c) == -1) {
                                    op08700344_1(p.m_28);
                                    if (lockStatus(&lock090b826c) == -1) {
                                        op08700344_1(p.m_32);
                                        if (lockStatus(&lock090b826c) == -1) {
                                            op08700344_1(p.m_36);
                                            if (lockStatus(&lock090b826c) == -1) {
                                                op08700344_1(p.m_40);
                                                if (lockStatus(&lock090b826c) == -1) {
                                                    op08700344_1(p.m_44);
                                                    if (lockStatus(&lock090b826c) == -1) {
                                                        op08700344_1(p.m_48);
                                                        if (lockStatus(&lock090b826c) == -1) {
                                                            op08700344_1(p.m_52);
                                                            lockStatus(&lock090b826c);
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

extern char lock090b8438 __asm__("d_09cf5e04");
extern const char file090b8438[] __asm__("d_099a407c");
struct Q090b8438 {
    char c;
};
struct A090b8438 {
    unsigned char m_0;
    unsigned char m_1;
};
struct C090b8438 {
    void op08700200_0(int) __asm__("FUN_08700200");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090b8438 &p) __asm__("FUN_090b8438");
};

void C090b8438::f(const A090b8438 &p)
{
    if (!this)
        hbAssertFailed(955, file090b8438);
    op08700200_0(p.m_0);
    if (lockStatus(&lock090b8438) == -1) {
        op08700200_0(p.m_1);
        lockStatus(&lock090b8438);
    }
}

extern char lock090bb24c __asm__("d_09cf5e04");
extern const char file090bb24c[] __asm__("d_099a5588");
struct Q090bb24c {
    char c;
};
struct A090bb24c {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    int m_52;
    int m_56;
};
struct C090bb24c {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090bb24c &p) __asm__("FUN_090bb24c");
};

void C090bb24c::f(const A090bb24c &p)
{
    if (!this)
        hbAssertFailed(767, file090bb24c);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090bb24c) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090bb24c) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090bb24c) == -1) {
                op0870018c_0(p.m_12);
                if (lockStatus(&lock090bb24c) == -1) {
                    op0870018c_0(p.m_16);
                    if (lockStatus(&lock090bb24c) == -1) {
                        op0870018c_0(p.m_20);
                        if (lockStatus(&lock090bb24c) == -1) {
                            op0870018c_0(p.m_24);
                            if (lockStatus(&lock090bb24c) == -1) {
                                op0870018c_0(p.m_28);
                                if (lockStatus(&lock090bb24c) == -1) {
                                    op0870018c_0(p.m_32);
                                    if (lockStatus(&lock090bb24c) == -1) {
                                        op0870018c_0(p.m_36);
                                        if (lockStatus(&lock090bb24c) == -1) {
                                            op0870018c_0(p.m_40);
                                            if (lockStatus(&lock090bb24c) == -1) {
                                                op0870018c_0(p.m_44);
                                                if (lockStatus(&lock090bb24c) == -1) {
                                                    op0870018c_0(p.m_48);
                                                    if (lockStatus(&lock090bb24c) == -1) {
                                                        op0870018c_0(p.m_52);
                                                        if (lockStatus(&lock090bb24c) == -1) {
                                                            op0870018c_0(p.m_56);
                                                            lockStatus(&lock090bb24c);
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

extern char lock090be504 __asm__("d_09cf5e04");
extern const char file090be504[] __asm__("d_099a72dc");
struct Q090be504 {
    char c;
};
struct A090be504 {
    unsigned short m_0;
    unsigned char m_2;
    char m_pad3[1];
    unsigned short m_4;
    char m_pad6[2];
    CHBString m_8;
    CHBString m_12;
};
struct C090be504 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void op08700200_1(int) __asm__("FUN_08700200");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090be504 &p) __asm__("FUN_090be504");
};

void C090be504::f(const A090be504 &p)
{
    if (!this)
        hbAssertFailed(647, file090be504);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090be504) == -1) {
        op08700200_1(p.m_2);
        if (lockStatus(&lock090be504) == -1) {
            op0870018c_0(p.m_4);
            if (lockStatus(&lock090be504) == -1) {
                {
                    CHBString s(p.m_8);
                    opStr(s);
                    if (lockStatus(&lock090be504) != -1)
                        return;
                }
                {
                    CHBString s(p.m_12);
                    opStr(s);
                    if (lockStatus(&lock090be504) != -1)
                        return;
                }
            }
        }
    }
}

extern char lock090be990 __asm__("d_09cf5e04");
extern const char file090be990[] __asm__("d_099a72dc");
struct Q090be990 {
    char c;
};
struct A090be990 {
    unsigned short m_0;
    unsigned char m_2;
    char m_pad3[1];
    int m_4;
    unsigned short m_8;
    char m_pad10[2];
    CHBString m_12;
};
struct C090be990 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void op08700200_1(int) __asm__("FUN_08700200");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090be990 &p) __asm__("FUN_090be990");
};

void C090be990::f(const A090be990 &p)
{
    if (!this)
        hbAssertFailed(1288, file090be990);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090be990) == -1) {
        op08700200_1(p.m_2);
        if (lockStatus(&lock090be990) == -1) {
            op0870018c_0(p.m_4);
            if (lockStatus(&lock090be990) == -1) {
                op0870018c_0(p.m_8);
                if (lockStatus(&lock090be990) == -1) {
                    {
                        CHBString s(p.m_12);
                        opStr(s);
                        if (lockStatus(&lock090be990) != -1)
                            return;
                    }
                }
            }
        }
    }
}

extern char lock090c1eb0 __asm__("d_09cf5e04");
extern const char file090c1eb0[] __asm__("d_099a8bb0");
struct Q090c1eb0 {
    char c;
};
struct A090c1eb0 {
    int m_0;
    char m_4;
    char m_5;
    char m_pad6[2];
    CHBString m_8;
    int m_12;
    int m_16;
    int m_20;
    char m_24;
    char m_25;
    char m_26;
    char m_27;
    int m_28;
};
struct C090c1eb0 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void op087002b8_1(int) __asm__("FUN_087002b8");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090c1eb0 &p) __asm__("FUN_090c1eb0");
};

void C090c1eb0::f(const A090c1eb0 &p)
{
    if (!this)
        hbAssertFailed(545, file090c1eb0);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090c1eb0) == -1) {
        op087002b8_1(p.m_4);
        if (lockStatus(&lock090c1eb0) == -1) {
            op087002b8_1(p.m_5);
            if (lockStatus(&lock090c1eb0) == -1) {
                {
                    CHBString s(p.m_8);
                    opStr(s);
                    if (lockStatus(&lock090c1eb0) != -1)
                        return;
                }
                op0870018c_0(p.m_12);
                if (lockStatus(&lock090c1eb0) == -1) {
                    op0870018c_0(p.m_16);
                    if (lockStatus(&lock090c1eb0) == -1) {
                        op0870018c_0(p.m_20);
                        if (lockStatus(&lock090c1eb0) == -1) {
                            op087002b8_1(p.m_24);
                            if (lockStatus(&lock090c1eb0) == -1) {
                                op087002b8_1(p.m_25);
                                if (lockStatus(&lock090c1eb0) == -1) {
                                    op087002b8_1(p.m_26);
                                    if (lockStatus(&lock090c1eb0) == -1) {
                                        op087002b8_1(p.m_27);
                                        if (lockStatus(&lock090c1eb0) == -1) {
                                            op0870018c_0(p.m_28);
                                            lockStatus(&lock090c1eb0);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

extern char lock090cb9c8 __asm__("d_09cf5e04");
extern const char file090cb9c8[] __asm__("d_099ad404");
struct Q090cb9c8 {
    char c;
};
struct A090cb9c8 {
    int m_0;
    int m_4;
    char m_8;
};
struct C090cb9c8 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void op087002b8_1(int) __asm__("FUN_087002b8");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090cb9c8 &p) __asm__("FUN_090cb9c8");
};

void C090cb9c8::f(const A090cb9c8 &p)
{
    if (!this)
        hbAssertFailed(390, file090cb9c8);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090cb9c8) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090cb9c8) == -1) {
            op087002b8_1(p.m_8);
            lockStatus(&lock090cb9c8);
        }
    }
}

extern char lock090ce4e4 __asm__("d_09cf5e04");
extern const char file090ce4e4[] __asm__("d_099adcf4");
struct Q090ce4e4 {
    char c;
};
struct A090ce4e4 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    int m_68;
};
struct C090ce4e4 {
    void op08700344_0(int) __asm__("FUN_08700344");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090ce4e4 &p) __asm__("FUN_090ce4e4");
};

void C090ce4e4::f(const A090ce4e4 &p)
{
    if (!this)
        hbAssertFailed(1116, file090ce4e4);
    op08700344_0(p.m_0);
    if (lockStatus(&lock090ce4e4) == -1) {
        op08700344_0(p.m_4);
        if (lockStatus(&lock090ce4e4) == -1) {
            op08700344_0(p.m_8);
            if (lockStatus(&lock090ce4e4) == -1) {
                op08700344_0(p.m_12);
                if (lockStatus(&lock090ce4e4) == -1) {
                    op08700344_0(p.m_16);
                    if (lockStatus(&lock090ce4e4) == -1) {
                        op08700344_0(p.m_20);
                        if (lockStatus(&lock090ce4e4) == -1) {
                            op08700344_0(p.m_24);
                            if (lockStatus(&lock090ce4e4) == -1) {
                                op08700344_0(p.m_28);
                                if (lockStatus(&lock090ce4e4) == -1) {
                                    op08700344_0(p.m_32);
                                    if (lockStatus(&lock090ce4e4) == -1) {
                                        op08700344_0(p.m_36);
                                        if (lockStatus(&lock090ce4e4) == -1) {
                                            op08700344_0(p.m_40);
                                            if (lockStatus(&lock090ce4e4) == -1) {
                                                op08700344_0(p.m_44);
                                                if (lockStatus(&lock090ce4e4) == -1) {
                                                    op08700344_0(p.m_48);
                                                    if (lockStatus(&lock090ce4e4) == -1) {
                                                        op08700344_0(p.m_52);
                                                        if (lockStatus(&lock090ce4e4) == -1) {
                                                            op08700344_0(p.m_56);
                                                            if (lockStatus(&lock090ce4e4) == -1) {
                                                                op08700344_0(p.m_60);
                                                                if (lockStatus(&lock090ce4e4) == -1) {
                                                                    op08700344_0(p.m_64);
                                                                    if (lockStatus(&lock090ce4e4) == -1) {
                                                                        op08700344_0(p.m_68);
                                                                        lockStatus(&lock090ce4e4);
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

extern char lock090ce75c __asm__("d_09cf5e04");
extern const char file090ce75c[] __asm__("d_099adcf4");
struct Q090ce75c {
    char c;
};
struct A090ce75c {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    CHBString m_20;
    CHBString m_24;
    int m_28;
};
struct C090ce75c {
    void op087000d4_0(P2) __asm__("FUN_087000d4");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090ce75c &p) __asm__("FUN_090ce75c");
};

void C090ce75c::f(const A090ce75c &p)
{
    if (!this)
        hbAssertFailed(1443, file090ce75c);
    op087000d4_0(*(const P2 *)&p.m_0);
    if (lockStatus(&lock090ce75c) == -1) {
        op087000d4_0(*(const P2 *)&p.m_8);
        if (lockStatus(&lock090ce75c) == -1) {
            op0870018c_1(p.m_16);
            if (lockStatus(&lock090ce75c) == -1) {
                {
                    CHBString s(p.m_20);
                    opStr(s);
                    if (lockStatus(&lock090ce75c) != -1)
                        return;
                }
                {
                    CHBString s(p.m_24);
                    opStr(s);
                    if (lockStatus(&lock090ce75c) != -1)
                        return;
                }
                op0870018c_1(p.m_28);
                lockStatus(&lock090ce75c);
            }
        }
    }
}

extern char lock090ce858 __asm__("d_09cf5e04");
extern const char file090ce858[] __asm__("d_099adcf4");
struct Q090ce858 {
    char c;
};
struct A090ce858 {
    int m_0;
    int m_4;
    CHBString m_8;
    int m_12;
    CHBString m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    CHBString m_36;
    CHBString m_40;
    CHBString m_44;
    char m_pad48[8];
    CHBString m_56;
    CHBString m_60;
    int m_64;
    int m_68;
    int m_72;
    int m_76;
    int m_80;
    int m_84;
    int m_88;
};
struct C090ce858 {
    void op087000d4_0(P2) __asm__("FUN_087000d4");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090ce858 &p) __asm__("FUN_090ce858");
};

void C090ce858::f(const A090ce858 &p)
{
    if (!this)
        hbAssertFailed(1620, file090ce858);
    op087000d4_0(*(const P2 *)&p.m_0);
    if (lockStatus(&lock090ce858) == -1) {
        {
            CHBString s(p.m_8);
            opStr(s);
            if (lockStatus(&lock090ce858) != -1)
                return;
        }
        op0870018c_1(p.m_12);
        if (lockStatus(&lock090ce858) == -1) {
            {
                CHBString s(p.m_16);
                opStr(s);
                if (lockStatus(&lock090ce858) != -1)
                    return;
            }
            op087000d4_0(*(const P2 *)&p.m_20);
            if (lockStatus(&lock090ce858) == -1) {
                op087000d4_0(*(const P2 *)&p.m_28);
                if (lockStatus(&lock090ce858) == -1) {
                    {
                        CHBString s(p.m_36);
                        opStr(s);
                        if (lockStatus(&lock090ce858) != -1)
                            return;
                    }
                    {
                        CHBString s(p.m_40);
                        opStr(s);
                        if (lockStatus(&lock090ce858) != -1)
                            return;
                    }
                    {
                        CHBString s(p.m_44);
                        opStr(s);
                        if (lockStatus(&lock090ce858) != -1)
                            return;
                    }
                    {
                        CHBString s(p.m_56);
                        opStr(s);
                        if (lockStatus(&lock090ce858) != -1)
                            return;
                    }
                    {
                        CHBString s(p.m_60);
                        opStr(s);
                        if (lockStatus(&lock090ce858) != -1)
                            return;
                    }
                    op087000d4_0(*(const P2 *)&p.m_64);
                    if (lockStatus(&lock090ce858) == -1) {
                        op087000d4_0(*(const P2 *)&p.m_72);
                        if (lockStatus(&lock090ce858) == -1) {
                            op087000d4_0(*(const P2 *)&p.m_80);
                            if (lockStatus(&lock090ce858) == -1) {
                                op0870018c_1(p.m_88);
                                lockStatus(&lock090ce858);
                            }
                        }
                    }
                }
            }
        }
    }
}

extern char lock090cea74 __asm__("d_09cf5e04");
extern const char file090cea74[] __asm__("d_099adcf4");
struct Q090cea74 {
    char c;
};
struct A090cea74 {
    long long m_0;
    CHBString m_8;
    CHBString m_12;
    int m_16;
    int m_20;
    int m_24;
};
struct C090cea74 {
    long long op086ffaec_0() __asm__("FUN_086ffaec");
    CHBString opG086fffa8_1() __asm__("FUN_086fffa8");
    int op086ffbb4_2() __asm__("FUN_086ffbb4");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(A090cea74 &p) __asm__("FUN_090cea74");
};

void C090cea74::f(A090cea74 &p)
{
    if (!this)
        hbAssertFailed(1735, file090cea74);
    long long r0 = op086ffaec_0();
    if (lockStatus(&lock090cea74) == -1) {
        p.m_0 = r0;
        {
            CHBString s;
            s = opG086fffa8_1();
            if (lockStatus(&lock090cea74) != -1)
                return;
            p.m_8 = s;
        }
        {
            CHBString s;
            s = opG086fffa8_1();
            if (lockStatus(&lock090cea74) != -1)
                return;
            p.m_12 = s;
        }
        p.m_16 = op086ffbb4_2();
        if (lockStatus(&lock090cea74) == -1) {
            int r4 = op086ffbb4_2();
            if (lockStatus(&lock090cea74) == -1) {
                p.m_20 = r4;
                int r5 = op086ffbb4_2();
                if (lockStatus(&lock090cea74) == -1) {
                    p.m_24 = r5;
                }
            }
        }
    }
}

extern char lock090ceb94 __asm__("d_09cf5e04");
extern const char file090ceb94[] __asm__("d_099adcf4");
struct Q090ceb94 {
    char c;
};
struct A090ceb94 {
    int m_0;
    int m_4;
    CHBString m_8;
    CHBString m_12;
    int m_16;
    int m_20;
    int m_24;
};
struct C090ceb94 {
    void op087000d4_0(P2) __asm__("FUN_087000d4");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090ceb94 &p) __asm__("FUN_090ceb94");
};

void C090ceb94::f(const A090ceb94 &p)
{
    if (!this)
        hbAssertFailed(1788, file090ceb94);
    op087000d4_0(*(const P2 *)&p.m_0);
    if (lockStatus(&lock090ceb94) == -1) {
        {
            CHBString s(p.m_8);
            opStr(s);
            if (lockStatus(&lock090ceb94) != -1)
                return;
        }
        {
            CHBString s(p.m_12);
            opStr(s);
            if (lockStatus(&lock090ceb94) != -1)
                return;
        }
        op0870018c_1(p.m_16);
        if (lockStatus(&lock090ceb94) == -1) {
            op0870018c_1(p.m_20);
            if (lockStatus(&lock090ceb94) == -1) {
                op0870018c_1(p.m_24);
                lockStatus(&lock090ceb94);
            }
        }
    }
}

extern char lock090cec8c __asm__("d_09cf5e04");
extern const char file090cec8c[] __asm__("d_099adcf4");
struct Q090cec8c {
    char c;
};
struct A090cec8c {
    int m_0;
    int m_4;
    int m_8;
};
struct C090cec8c {
    void op087000d4_0(P2) __asm__("FUN_087000d4");
    void op087000d4_1(int, int) __asm__("FUN_087000d4");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090cec8c &p) __asm__("FUN_090cec8c");
};

void C090cec8c::f(const A090cec8c &p)
{
    if (!this)
        hbAssertFailed(1865, file090cec8c);
    op087000d4_0(*(const P2 *)&p.m_0);
    if (lockStatus(&lock090cec8c) == -1) {
        op087000d4_1(p.m_8, 0);
        lockStatus(&lock090cec8c);
    }
}

extern char lock090d31f4 __asm__("d_09cf5e04");
extern const char file090d31f4[] __asm__("d_099afe88");
struct Q090d31f4 {
    char c;
};
struct A090d31f4 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    CHBString m_20;
    CHBString m_24;
    int m_28;
};
struct C090d31f4 {
    void op087000d4_0(P2) __asm__("FUN_087000d4");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090d31f4 &p) __asm__("FUN_090d31f4");
};

void C090d31f4::f(const A090d31f4 &p)
{
    if (!this)
        hbAssertFailed(730, file090d31f4);
    op087000d4_0(*(const P2 *)&p.m_0);
    if (lockStatus(&lock090d31f4) == -1) {
        op087000d4_0(*(const P2 *)&p.m_8);
        if (lockStatus(&lock090d31f4) == -1) {
            op0870018c_1(p.m_16);
            if (lockStatus(&lock090d31f4) == -1) {
                {
                    CHBString s(p.m_20);
                    opStr(s);
                    if (lockStatus(&lock090d31f4) != -1)
                        return;
                }
                {
                    CHBString s(p.m_24);
                    opStr(s);
                    if (lockStatus(&lock090d31f4) != -1)
                        return;
                }
                op0870018c_1(p.m_28);
                lockStatus(&lock090d31f4);
            }
        }
    }
}

extern char lock090d32f0 __asm__("d_09cf5e04");
extern const char file090d32f0[] __asm__("d_099afe88");
struct Q090d32f0 {
    char c;
};
struct A090d32f0 {
    long long m_0;
    CHBString m_8;
    CHBString m_12;
    int m_16;
    int m_20;
    int m_24;
};
struct C090d32f0 {
    long long op086ffaec_0() __asm__("FUN_086ffaec");
    CHBString opG086fffa8_1() __asm__("FUN_086fffa8");
    int op086ffbb4_2() __asm__("FUN_086ffbb4");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(A090d32f0 &p) __asm__("FUN_090d32f0");
};

void C090d32f0::f(A090d32f0 &p)
{
    if (!this)
        hbAssertFailed(782, file090d32f0);
    long long r0 = op086ffaec_0();
    if (lockStatus(&lock090d32f0) == -1) {
        p.m_0 = r0;
        {
            CHBString s;
            s = opG086fffa8_1();
            if (lockStatus(&lock090d32f0) != -1)
                return;
            p.m_8 = s;
        }
        {
            CHBString s;
            s = opG086fffa8_1();
            if (lockStatus(&lock090d32f0) != -1)
                return;
            p.m_12 = s;
        }
        p.m_16 = op086ffbb4_2();
        if (lockStatus(&lock090d32f0) == -1) {
            int r4 = op086ffbb4_2();
            if (lockStatus(&lock090d32f0) == -1) {
                p.m_20 = r4;
                int r5 = op086ffbb4_2();
                if (lockStatus(&lock090d32f0) == -1) {
                    p.m_24 = r5;
                }
            }
        }
    }
}

extern char lock090d3508 __asm__("d_09cf5e04");
extern const char file090d3508[] __asm__("d_099afe88");
struct Q090d3508 {
    char c;
};
struct A090d3508 {
    int m_0;
    int m_4;
    int m_8;
};
struct C090d3508 {
    void op087000d4_0(P2) __asm__("FUN_087000d4");
    void op087000d4_1(int, int) __asm__("FUN_087000d4");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090d3508 &p) __asm__("FUN_090d3508");
};

void C090d3508::f(const A090d3508 &p)
{
    if (!this)
        hbAssertFailed(912, file090d3508);
    op087000d4_0(*(const P2 *)&p.m_0);
    if (lockStatus(&lock090d3508) == -1) {
        op087000d4_1(p.m_8, 0);
        lockStatus(&lock090d3508);
    }
}

extern char lock090d63a4 __asm__("d_09cf5e04");
extern const char file090d63a4[] __asm__("d_099b1720");
struct Q090d63a4 {
    char c;
};
struct A090d63a4 {
    unsigned short m_0;
    unsigned char m_2;
    unsigned char m_3;
};
struct C090d63a4 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void op08700200_1(int) __asm__("FUN_08700200");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090d63a4 &p) __asm__("FUN_090d63a4");
};

void C090d63a4::f(const A090d63a4 &p)
{
    if (!this)
        hbAssertFailed(396, file090d63a4);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090d63a4) == -1) {
        op08700200_1(p.m_2);
        if (lockStatus(&lock090d63a4) == -1) {
            op08700200_1(p.m_3);
            lockStatus(&lock090d63a4);
        }
    }
}

extern char lock090dcb58 __asm__("d_09cf5e04");
extern const char file090dcb58[] __asm__("d_099b22c8");
struct Q090dcb58 {
    char c;
};
struct A090dcb58 {
    int m_0;
    unsigned char m_4;
    unsigned char m_5;
};
struct C090dcb58 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void op08700200_1(int) __asm__("FUN_08700200");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090dcb58 &p) __asm__("FUN_090dcb58");
};

void C090dcb58::f(const A090dcb58 &p)
{
    if (!this)
        hbAssertFailed(2427, file090dcb58);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090dcb58) == -1) {
        op08700200_1(p.m_4);
        if (lockStatus(&lock090dcb58) == -1) {
            op08700200_1(p.m_5);
            lockStatus(&lock090dcb58);
        }
    }
}

extern char lock090dcd58 __asm__("d_09cf5e04");
extern const char file090dcd58[] __asm__("d_099b22c8");
struct Q090dcd58 {
    char c;
};
struct A090dcd58 {
    unsigned char m_0;
    char m_1;
    char m_pad2[2];
    int m_4;
    char m_8;
    char m_pad9[3];
    int m_12;
    char m_16;
    char m_pad17[3];
    int m_20;
    char m_24;
    char m_pad25[3];
    int m_28;
    char m_32;
    char m_pad33[3];
    int m_36;
    char m_40;
    char m_pad41[3];
    int m_44;
    unsigned char m_48;
    unsigned char m_49;
};
struct C090dcd58 {
    void op08700200_0(int) __asm__("FUN_08700200");
    void op087002b8_1(int) __asm__("FUN_087002b8");
    void op08700344_2(int) __asm__("FUN_08700344");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090dcd58 &p) __asm__("FUN_090dcd58");
};

void C090dcd58::f(const A090dcd58 &p)
{
    if (!this)
        hbAssertFailed(2739, file090dcd58);
    op08700200_0(p.m_0);
    if (lockStatus(&lock090dcd58) == -1) {
        op087002b8_1(p.m_1);
        if (lockStatus(&lock090dcd58) == -1) {
            op08700344_2(p.m_4);
            if (lockStatus(&lock090dcd58) == -1) {
                op087002b8_1(p.m_8);
                if (lockStatus(&lock090dcd58) == -1) {
                    op08700344_2(p.m_12);
                    if (lockStatus(&lock090dcd58) == -1) {
                        op087002b8_1(p.m_16);
                        if (lockStatus(&lock090dcd58) == -1) {
                            op08700344_2(p.m_20);
                            if (lockStatus(&lock090dcd58) == -1) {
                                op087002b8_1(p.m_24);
                                if (lockStatus(&lock090dcd58) == -1) {
                                    op08700344_2(p.m_28);
                                    if (lockStatus(&lock090dcd58) == -1) {
                                        op087002b8_1(p.m_32);
                                        if (lockStatus(&lock090dcd58) == -1) {
                                            op08700344_2(p.m_36);
                                            if (lockStatus(&lock090dcd58) == -1) {
                                                op087002b8_1(p.m_40);
                                                if (lockStatus(&lock090dcd58) == -1) {
                                                    op08700344_2(p.m_44);
                                                    if (lockStatus(&lock090dcd58) == -1) {
                                                        op08700200_0(p.m_48);
                                                        if (lockStatus(&lock090dcd58) == -1) {
                                                            op08700200_0(p.m_49);
                                                            lockStatus(&lock090dcd58);
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

extern char lock090dcecc __asm__("d_09cf5e04");
extern const char file090dcecc[] __asm__("d_099b22c8");
struct Q090dcecc {
    char c;
};
struct A090dcecc {
    int m_0;
    int m_4;
    CHBString m_8;
    int m_12;
    int m_16;
};
struct C090dcecc {
    int op086ffbb4_0() __asm__("FUN_086ffbb4");
    CHBString opG086fffa8_1() __asm__("FUN_086fffa8");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(A090dcecc &p) __asm__("FUN_090dcecc");
};

void C090dcecc::f(A090dcecc &p)
{
    if (!this)
        hbAssertFailed(3131, file090dcecc);
    p.m_0 = op086ffbb4_0();
    if (lockStatus(&lock090dcecc) == -1) {
        p.m_4 = op086ffbb4_0();
        if (lockStatus(&lock090dcecc) == -1) {
            {
                CHBString s;
                s = opG086fffa8_1();
                if (lockStatus(&lock090dcecc) != -1)
                    return;
                p.m_8 = s;
            }
            int r3 = op086ffbb4_0();
            if (lockStatus(&lock090dcecc) == -1) {
                p.m_12 = r3;
                int r4 = op086ffbb4_0();
                if (lockStatus(&lock090dcecc) == -1) {
                    p.m_16 = r4;
                }
            }
        }
    }
}

extern char lock090dcfb0 __asm__("d_09cf5e04");
extern const char file090dcfb0[] __asm__("d_099b22c8");
struct Q090dcfb0 {
    char c;
};
struct A090dcfb0 {
    int m_0;
    int m_4;
    CHBString m_8;
    int m_12;
    int m_16;
};
struct C090dcfb0 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090dcfb0 &p) __asm__("FUN_090dcfb0");
};

void C090dcfb0::f(const A090dcfb0 &p)
{
    if (!this)
        hbAssertFailed(3172, file090dcfb0);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090dcfb0) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090dcfb0) == -1) {
            {
                CHBString s(p.m_8);
                opStr(s);
                if (lockStatus(&lock090dcfb0) != -1)
                    return;
            }
            op0870018c_0(p.m_12);
            if (lockStatus(&lock090dcfb0) == -1) {
                op0870018c_0(p.m_16);
                lockStatus(&lock090dcfb0);
            }
        }
    }
}

extern char lock090dd2a4 __asm__("d_09cf5e04");
extern const char file090dd2a4[] __asm__("d_099b22c8");
struct Q090dd2a4 {
    char c;
};
struct A090dd2a4 {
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
struct C090dd2a4 {
    void op08700344_0(int) __asm__("FUN_08700344");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090dd2a4 &p) __asm__("FUN_090dd2a4");
};

void C090dd2a4::f(const A090dd2a4 &p)
{
    if (!this)
        hbAssertFailed(3596, file090dd2a4);
    {
        CHBString s(p.m_0);
        opStr(s);
        if (lockStatus(&lock090dd2a4) != -1)
            return;
    }
    op08700344_0(p.m_4);
    if (lockStatus(&lock090dd2a4) == -1) {
        op08700344_0(p.m_8);
        if (lockStatus(&lock090dd2a4) == -1) {
            op0870018c_1(p.m_12);
            if (lockStatus(&lock090dd2a4) == -1) {
                op0870018c_1(p.m_16);
                if (lockStatus(&lock090dd2a4) == -1) {
                    op0870018c_1(p.m_48);
                    if (lockStatus(&lock090dd2a4) == -1) {
                        op0870018c_1(p.m_20);
                        if (lockStatus(&lock090dd2a4) == -1) {
                            op0870018c_1(p.m_24);
                            if (lockStatus(&lock090dd2a4) == -1) {
                                op0870018c_1(p.m_28);
                                if (lockStatus(&lock090dd2a4) == -1) {
                                    {
                                        CHBString s(p.m_32);
                                        opStr(s);
                                        if (lockStatus(&lock090dd2a4) != -1)
                                            return;
                                    }
                                    op08700344_0(p.m_36);
                                    if (lockStatus(&lock090dd2a4) == -1) {
                                        op0870018c_1(p.m_40);
                                        if (lockStatus(&lock090dd2a4) == -1) {
                                            op0870018c_1(p.m_44);
                                            if (lockStatus(&lock090dd2a4) == -1) {
                                                {
                                                    CHBString s(p.m_52);
                                                    opStr(s);
                                                    if (lockStatus(&lock090dd2a4) != -1)
                                                        return;
                                                }
                                                {
                                                    CHBString s(p.m_56);
                                                    opStr(s);
                                                    if (lockStatus(&lock090dd2a4) != -1)
                                                        return;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

extern char lock090dd468 __asm__("d_09cf5e04");
extern const char file090dd468[] __asm__("d_099b22c8");
struct Q090dd468 {
    char c;
};
struct A090dd468 {
    CHBString m_0;
};
struct C090dd468 {
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090dd468 &p) __asm__("FUN_090dd468");
};

void C090dd468::f(const A090dd468 &p)
{
    if (!this)
        hbAssertFailed(3731, file090dd468);
    {
        CHBString s(p.m_0);
        opStr(s);
        if (lockStatus(&lock090dd468) != -1)
            return;
    }
}

extern char lock090dd4dc __asm__("d_09cf5e04");
extern const char file090dd4dc[] __asm__("d_099b22c8");
struct Q090dd4dc {
    char c;
};
struct A090dd4dc {
    int m_0;
    int m_4;
    int m_8;
    CHBString m_12;
    int m_16;
};
struct C090dd4dc {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void op08700344_1(int) __asm__("FUN_08700344");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090dd4dc &p) __asm__("FUN_090dd4dc");
};

void C090dd4dc::f(const A090dd4dc &p)
{
    if (!this)
        hbAssertFailed(3800, file090dd4dc);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090dd4dc) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090dd4dc) == -1) {
            op0870018c_0(p.m_8);
            if (lockStatus(&lock090dd4dc) == -1) {
                {
                    CHBString s(p.m_12);
                    opStr(s);
                    if (lockStatus(&lock090dd4dc) != -1)
                        return;
                }
                op08700344_1(p.m_16);
                lockStatus(&lock090dd4dc);
            }
        }
    }
}

extern char lock090f2d38 __asm__("d_09cf5e04");
extern const char file090f2d38[] __asm__("d_099bd760");
struct Q090f2d38 {
    char c;
};
struct A090f2d38 {
    unsigned char m_0;
    unsigned char m_1;
    char m_pad2[2];
    CHBString m_4;
    CHBString m_8;
    int m_12;
    unsigned char m_16;
};
struct C090f2d38 {
    void op08700200_0(int) __asm__("FUN_08700200");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090f2d38 &p) __asm__("FUN_090f2d38");
};

void C090f2d38::f(const A090f2d38 &p)
{
    if (!this)
        hbAssertFailed(474, file090f2d38);
    op08700200_0(p.m_0);
    if (lockStatus(&lock090f2d38) == -1) {
        op08700200_0(p.m_1);
        if (lockStatus(&lock090f2d38) == -1) {
            {
                CHBString s(p.m_4);
                opStr(s);
                if (lockStatus(&lock090f2d38) != -1)
                    return;
            }
            {
                CHBString s(p.m_8);
                opStr(s);
                if (lockStatus(&lock090f2d38) != -1)
                    return;
            }
            op0870018c_1(p.m_12);
            if (lockStatus(&lock090f2d38) == -1) {
                op08700200_0(p.m_16);
                lockStatus(&lock090f2d38);
            }
        }
    }
}

extern char lock090f2e40 __asm__("d_09cf5e04");
extern const char file090f2e40[] __asm__("d_099bd760");
struct Q090f2e40 {
    char c;
};
struct A090f2e40 {
    unsigned char m_0;
    char m_pad1[3];
    CHBString m_4;
    CHBString m_8;
};
struct C090f2e40 {
    void op08700200_0(int) __asm__("FUN_08700200");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090f2e40 &p) __asm__("FUN_090f2e40");
};

void C090f2e40::f(const A090f2e40 &p)
{
    if (!this)
        hbAssertFailed(559, file090f2e40);
    op08700200_0(p.m_0);
    if (lockStatus(&lock090f2e40) == -1) {
        {
            CHBString s(p.m_4);
            opStr(s);
            if (lockStatus(&lock090f2e40) != -1)
                return;
        }
        {
            CHBString s(p.m_8);
            opStr(s);
            if (lockStatus(&lock090f2e40) != -1)
                return;
        }
    }
}

extern char lock090f2f04 __asm__("d_09cf5e04");
extern const char file090f2f04[] __asm__("d_099bd760");
struct Q090f2f04 {
    char c;
};
struct A090f2f04 {
    unsigned char m_0;
    char m_pad1[3];
    CHBString m_4;
    CHBString m_8;
    CHBString m_12;
    CHBString m_16;
    CHBString m_20;
    CHBString m_24;
    CHBString m_28;
};
struct C090f2f04 {
    void op08700200_0(int) __asm__("FUN_08700200");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090f2f04 &p) __asm__("FUN_090f2f04");
};

void C090f2f04::f(const A090f2f04 &p)
{
    if (!this)
        hbAssertFailed(666, file090f2f04);
    op08700200_0(p.m_0);
    if (lockStatus(&lock090f2f04) == -1) {
        {
            CHBString s(p.m_4);
            opStr(s);
            if (lockStatus(&lock090f2f04) != -1)
                return;
        }
        {
            CHBString s(p.m_8);
            opStr(s);
            if (lockStatus(&lock090f2f04) != -1)
                return;
        }
        {
            CHBString s(p.m_12);
            opStr(s);
            if (lockStatus(&lock090f2f04) != -1)
                return;
        }
        {
            CHBString s(p.m_16);
            opStr(s);
            if (lockStatus(&lock090f2f04) != -1)
                return;
        }
        {
            CHBString s(p.m_20);
            opStr(s);
            if (lockStatus(&lock090f2f04) != -1)
                return;
        }
        {
            CHBString s(p.m_24);
            opStr(s);
            if (lockStatus(&lock090f2f04) != -1)
                return;
        }
        {
            CHBString s(p.m_28);
            opStr(s);
            if (lockStatus(&lock090f2f04) != -1)
                return;
        }
    }
}

extern char lock090f5860 __asm__("d_09cf5e04");
extern const char file090f5860[] __asm__("d_099be644");
struct Q090f5860 {
    char c;
};
struct A090f5860 {
    int m_0;
    unsigned short m_4;
    unsigned short m_6;
};
struct C090f5860 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090f5860 &p) __asm__("FUN_090f5860");
};

void C090f5860::f(const A090f5860 &p)
{
    if (!this)
        hbAssertFailed(548, file090f5860);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090f5860) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090f5860) == -1) {
            op0870018c_0(p.m_6);
            lockStatus(&lock090f5860);
        }
    }
}

extern char lock090f58e4 __asm__("d_09cf5e04");
extern const char file090f58e4[] __asm__("d_099be644");
struct Q090f58e4 {
    char c;
};
struct A090f58e4 {
    short m_0;
    unsigned char m_2;
    unsigned char m_3;
    unsigned char m_4;
    unsigned char m_5;
    unsigned char m_6;
};
struct C090f58e4 {
    void op08700200_0(int) __asm__("FUN_08700200");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090f58e4 &p) __asm__("FUN_090f58e4");
};

void C090f58e4::f(const A090f58e4 &p)
{
    if (!this)
        hbAssertFailed(784, file090f58e4);
    op08700200_0(p.m_0);
    if (lockStatus(&lock090f58e4) == -1) {
        op08700200_0(p.m_2);
        if (lockStatus(&lock090f58e4) == -1) {
            op08700200_0(p.m_3);
            if (lockStatus(&lock090f58e4) == -1) {
                op08700200_0(p.m_4);
                if (lockStatus(&lock090f58e4) == -1) {
                    op08700200_0(p.m_5);
                    if (lockStatus(&lock090f58e4) == -1) {
                        op08700200_0(p.m_6);
                        lockStatus(&lock090f58e4);
                    }
                }
            }
        }
    }
}

extern char lock090f5b00 __asm__("d_09cf5e04");
extern const char file090f5b00[] __asm__("d_099be644");
struct Q090f5b00 {
    char c;
};
struct A090f5b00 {
    int m_0;
    CHBString m_4;
    CHBString m_8;
    int m_12;
    int m_16;
    CHBString m_20;
    Q090f5b00 m_24;
    char m_pad25[7];
    unsigned char m_32;
    unsigned char m_33;
    unsigned char m_34;
};
struct C090f5b00 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void op090f58e4_1(const Q090f5b00 &) __asm__("FUN_090f58e4");
    void op08700200_2(int) __asm__("FUN_08700200");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090f5b00 &p) __asm__("FUN_090f5b00");
};

void C090f5b00::f(const A090f5b00 &p)
{
    if (!this)
        hbAssertFailed(916, file090f5b00);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090f5b00) == -1) {
        {
            CHBString s(p.m_4);
            opStr(s);
            if (lockStatus(&lock090f5b00) != -1)
                return;
        }
        {
            CHBString s(p.m_8);
            opStr(s);
            if (lockStatus(&lock090f5b00) != -1)
                return;
        }
        op0870018c_0(p.m_12);
        if (lockStatus(&lock090f5b00) == -1) {
            op0870018c_0(p.m_16);
            if (lockStatus(&lock090f5b00) == -1) {
                {
                    CHBString s(p.m_20);
                    opStr(s);
                    if (lockStatus(&lock090f5b00) != -1)
                        return;
                }
                op090f58e4_1(p.m_24);
                if (lockStatus(&lock090f5b00) == -1) {
                    op08700200_2(p.m_32);
                    if (lockStatus(&lock090f5b00) == -1) {
                        op08700200_2(p.m_33);
                        if (lockStatus(&lock090f5b00) == -1) {
                            op08700200_2(p.m_34);
                            lockStatus(&lock090f5b00);
                        }
                    }
                }
            }
        }
    }
}

extern char lock090f5cec __asm__("d_09cf5e04");
extern const char file090f5cec[] __asm__("d_099be644");
struct Q090f5cec {
    char c;
};
struct A090f5cec {
    int m_0;
    CHBString m_4;
    CHBString m_8;
    int m_12;
    int m_16;
    Q090f5cec m_20;
    char m_pad21[7];
    Q090f5cec m_28;
};
struct C090f5cec {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void op090f58e4_1(const Q090f5cec &) __asm__("FUN_090f58e4");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090f5cec &p) __asm__("FUN_090f5cec");
};

void C090f5cec::f(const A090f5cec &p)
{
    if (!this)
        hbAssertFailed(1093, file090f5cec);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090f5cec) == -1) {
        {
            CHBString s(p.m_4);
            opStr(s);
            if (lockStatus(&lock090f5cec) != -1)
                return;
        }
        {
            CHBString s(p.m_8);
            opStr(s);
            if (lockStatus(&lock090f5cec) != -1)
                return;
        }
        op0870018c_0(p.m_12);
        if (lockStatus(&lock090f5cec) == -1) {
            op0870018c_0(p.m_16);
            if (lockStatus(&lock090f5cec) == -1) {
                op090f58e4_1(p.m_20);
                if (lockStatus(&lock090f5cec) == -1) {
                    op090f58e4_1(p.m_28);
                    lockStatus(&lock090f5cec);
                }
            }
        }
    }
}

extern char lock091062d8 __asm__("d_09cf5e04");
extern const char file091062d8[] __asm__("d_099c5adc");
struct Q091062d8 {
    char c;
};
struct A091062d8 {
    unsigned char m_0;
    unsigned char m_1;
    unsigned char m_2;
    unsigned char m_3;
    unsigned char m_4;
    unsigned char m_5;
    unsigned char m_6;
};
struct C091062d8 {
    void op08700200_0(int) __asm__("FUN_08700200");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A091062d8 &p) __asm__("FUN_091062d8");
};

void C091062d8::f(const A091062d8 &p)
{
    if (!this)
        hbAssertFailed(456, file091062d8);
    op08700200_0(p.m_0);
    if (lockStatus(&lock091062d8) == -1) {
        op08700200_0(p.m_1);
        if (lockStatus(&lock091062d8) == -1) {
            op08700200_0(p.m_2);
            if (lockStatus(&lock091062d8) == -1) {
                op08700200_0(p.m_3);
                if (lockStatus(&lock091062d8) == -1) {
                    op08700200_0(p.m_4);
                    if (lockStatus(&lock091062d8) == -1) {
                        op08700200_0(p.m_5);
                        if (lockStatus(&lock091062d8) == -1) {
                            op08700200_0(p.m_6);
                            lockStatus(&lock091062d8);
                        }
                    }
                }
            }
        }
    }
}

extern char lock091063b4 __asm__("d_09cf5e04");
extern const char file091063b4[] __asm__("d_099c5adc");
struct Q091063b4 {
    char c;
};
struct A091063b4 {
    CHBString m_0;
    char m_4;
};
struct C091063b4 {
    void op087002b8_0(int) __asm__("FUN_087002b8");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A091063b4 &p) __asm__("FUN_091063b4");
};

void C091063b4::f(const A091063b4 &p)
{
    if (!this)
        hbAssertFailed(543, file091063b4);
    {
        CHBString s(p.m_0);
        opStr(s);
        if (lockStatus(&lock091063b4) != -1)
            return;
    }
    op087002b8_0(p.m_4);
    lockStatus(&lock091063b4);
}

extern char lock09109318 __asm__("d_09cf5e04");
extern const char file09109318[] __asm__("d_099c68f8");
struct Q09109318 {
    char c;
};
struct A09109318 {
    CHBString m_0;
    unsigned short m_4;
};
struct C09109318 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A09109318 &p) __asm__("FUN_09109318");
};

void C09109318::f(const A09109318 &p)
{
    if (!this)
        hbAssertFailed(815, file09109318);
    {
        CHBString s(p.m_0);
        opStr(s);
        if (lockStatus(&lock09109318) != -1)
            return;
    }
    op0870018c_0(p.m_4);
    lockStatus(&lock09109318);
}

extern char lock0910e450 __asm__("d_09cf5e04");
extern const char file0910e450[] __asm__("d_099c8f24");
struct Q0910e450 {
    char c;
};
struct A0910e450 {
    int m_0;
    int m_4;
    unsigned char m_8;
    char m_pad9[3];
    CHBString m_12;
};
struct C0910e450 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void op08700200_1(int) __asm__("FUN_08700200");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A0910e450 &p) __asm__("FUN_0910e450");
};

void C0910e450::f(const A0910e450 &p)
{
    if (!this)
        hbAssertFailed(861, file0910e450);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock0910e450) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock0910e450) == -1) {
            op08700200_1(p.m_8);
            if (lockStatus(&lock0910e450) == -1) {
                {
                    CHBString s(p.m_12);
                    opStr(s);
                    if (lockStatus(&lock0910e450) != -1)
                        return;
                }
            }
        }
    }
}

extern char lock0910e5e0 __asm__("d_09cf5e04");
extern const char file0910e5e0[] __asm__("d_099c8f24");
struct Q0910e5e0 {
    char c;
};
struct A0910e5e0 {
    CHBString m_0;
    CHBString m_4;
    int m_8;
};
struct C0910e5e0 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A0910e5e0 &p) __asm__("FUN_0910e5e0");
};

void C0910e5e0::f(const A0910e5e0 &p)
{
    if (!this)
        hbAssertFailed(1015, file0910e5e0);
    {
        CHBString s(p.m_0);
        opStr(s);
        if (lockStatus(&lock0910e5e0) != -1)
            return;
    }
    {
        CHBString s(p.m_4);
        opStr(s);
        if (lockStatus(&lock0910e5e0) != -1)
            return;
    }
    op0870018c_0(p.m_8);
    lockStatus(&lock0910e5e0);
}

extern char lock0910e69c __asm__("d_09cf5e04");
extern const char file0910e69c[] __asm__("d_099c8f24");
struct Q0910e69c {
    char c;
};
struct A0910e69c {
    CHBString m_0;
    CHBString m_4;
    CHBString m_8;
    CHBString m_12;
    CHBString m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
};
struct C0910e69c {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A0910e69c &p) __asm__("FUN_0910e69c");
};

void C0910e69c::f(const A0910e69c &p)
{
    if (!this)
        hbAssertFailed(1115, file0910e69c);
    {
        CHBString s(p.m_0);
        opStr(s);
        if (lockStatus(&lock0910e69c) != -1)
            return;
    }
    {
        CHBString s(p.m_4);
        opStr(s);
        if (lockStatus(&lock0910e69c) != -1)
            return;
    }
    {
        CHBString s(p.m_8);
        opStr(s);
        if (lockStatus(&lock0910e69c) != -1)
            return;
    }
    {
        CHBString s(p.m_12);
        opStr(s);
        if (lockStatus(&lock0910e69c) != -1)
            return;
    }
    {
        CHBString s(p.m_16);
        opStr(s);
        if (lockStatus(&lock0910e69c) != -1)
            return;
    }
    op0870018c_0(p.m_20);
    if (lockStatus(&lock0910e69c) == -1) {
        op0870018c_0(p.m_24);
        if (lockStatus(&lock0910e69c) == -1) {
            op0870018c_0(p.m_28);
            if (lockStatus(&lock0910e69c) == -1) {
                op0870018c_0(p.m_32);
                if (lockStatus(&lock0910e69c) == -1) {
                    op0870018c_0(p.m_36);
                    lockStatus(&lock0910e69c);
                }
            }
        }
    }
}

extern char lock0910e80c __asm__("d_09cf5e04");
extern const char file0910e80c[] __asm__("d_099c8f24");
struct Q0910e80c {
    char c;
};
struct A0910e80c {
    int m_0;
    unsigned char m_4;
};
struct C0910e80c {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void op08700200_1(int) __asm__("FUN_08700200");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A0910e80c &p) __asm__("FUN_0910e80c");
};

void C0910e80c::f(const A0910e80c &p)
{
    if (!this)
        hbAssertFailed(1603, file0910e80c);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock0910e80c) == -1) {
        op08700200_1(p.m_4);
        lockStatus(&lock0910e80c);
    }
}

extern char lock0910e87c __asm__("d_09cf5e04");
extern const char file0910e87c[] __asm__("d_099c8f24");
struct Q0910e87c {
    char c;
};
struct A0910e87c {
    int m_0;
    int m_4;
    CHBString m_8;
    unsigned char m_12;
    unsigned char m_13;
    unsigned char m_14;
};
struct C0910e87c {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void op08700200_1(int) __asm__("FUN_08700200");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A0910e87c &p) __asm__("FUN_0910e87c");
};

void C0910e87c::f(const A0910e87c &p)
{
    if (!this)
        hbAssertFailed(1774, file0910e87c);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock0910e87c) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock0910e87c) == -1) {
            {
                CHBString s(p.m_8);
                opStr(s);
                if (lockStatus(&lock0910e87c) != -1)
                    return;
            }
            op08700200_1(p.m_12);
            if (lockStatus(&lock0910e87c) == -1) {
                op08700200_1(p.m_13);
                if (lockStatus(&lock0910e87c) == -1) {
                    op08700200_1(p.m_14);
                    lockStatus(&lock0910e87c);
                }
            }
        }
    }
}

extern char lock0910e964 __asm__("d_09cf5e04");
extern const char file0910e964[] __asm__("d_099c8f24");
struct Q0910e964 {
    char c;
};
struct A0910e964 {
    int m_0;
    int m_4;
    unsigned char m_8;
};
struct C0910e964 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void op08700200_1(int) __asm__("FUN_08700200");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A0910e964 &p) __asm__("FUN_0910e964");
};

void C0910e964::f(const A0910e964 &p)
{
    if (!this)
        hbAssertFailed(1916, file0910e964);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock0910e964) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock0910e964) == -1) {
            op08700200_1(p.m_8);
            lockStatus(&lock0910e964);
        }
    }
}

extern char lock0910e9e8 __asm__("d_09cf5e04");
extern const char file0910e9e8[] __asm__("d_099c8f24");
struct Q0910e9e8 {
    char c;
};
struct A0910e9e8 {
    CHBString m_0;
    CHBString m_4;
    int m_8;
};
struct C0910e9e8 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A0910e9e8 &p) __asm__("FUN_0910e9e8");
};

void C0910e9e8::f(const A0910e9e8 &p)
{
    if (!this)
        hbAssertFailed(1393, file0910e9e8);
    {
        CHBString s(p.m_0);
        opStr(s);
        if (lockStatus(&lock0910e9e8) != -1)
            return;
    }
    {
        CHBString s(p.m_4);
        opStr(s);
        if (lockStatus(&lock0910e9e8) != -1)
            return;
    }
    op0870018c_0(p.m_8);
    lockStatus(&lock0910e9e8);
}

extern char lock0910eaa4 __asm__("d_09cf5e04");
extern const char file0910eaa4[] __asm__("d_099c8f24");
struct Q0910eaa4 {
    char c;
};
struct A0910eaa4 {
    unsigned char m_0;
    char m_pad1[3];
    int m_4;
    int m_8;
    CHBString m_12;
    CHBString m_16;
    unsigned char m_20;
    char m_pad21[3];
    int m_24;
};
struct C0910eaa4 {
    void op08700200_0(int) __asm__("FUN_08700200");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A0910eaa4 &p) __asm__("FUN_0910eaa4");
};

void C0910eaa4::f(const A0910eaa4 &p)
{
    if (!this)
        hbAssertFailed(1477, file0910eaa4);
    op08700200_0(p.m_0);
    if (lockStatus(&lock0910eaa4) == -1) {
        op0870018c_1(p.m_4);
        if (lockStatus(&lock0910eaa4) == -1) {
            op0870018c_1(p.m_8);
            if (lockStatus(&lock0910eaa4) == -1) {
                {
                    CHBString s(p.m_12);
                    opStr(s);
                    if (lockStatus(&lock0910eaa4) != -1)
                        return;
                }
                {
                    CHBString s(p.m_16);
                    opStr(s);
                    if (lockStatus(&lock0910eaa4) != -1)
                        return;
                }
                op08700200_0(p.m_20);
                if (lockStatus(&lock0910eaa4) == -1) {
                    op0870018c_1(p.m_24);
                    lockStatus(&lock0910eaa4);
                }
            }
        }
    }
}

extern char lock0910ec24 __asm__("d_09cf5e04");
extern const char file0910ec24[] __asm__("d_099c8f24");
struct Q0910ec24 {
    char c;
};
struct A0910ec24 {
    int m_0;
    int m_4;
    CHBString m_8;
    char m_12;
    char m_13;
    char m_14;
};
struct C0910ec24 {
    int op086ffbb4_0() __asm__("FUN_086ffbb4");
    CHBString opG086fffa8_1() __asm__("FUN_086fffa8");
    char op086ffc0c_2() __asm__("FUN_086ffc0c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(A0910ec24 &p) __asm__("FUN_0910ec24");
};

void C0910ec24::f(A0910ec24 &p)
{
    if (!this)
        hbAssertFailed(1627, file0910ec24);
    p.m_0 = op086ffbb4_0();
    if (lockStatus(&lock0910ec24) == -1) {
        p.m_4 = op086ffbb4_0();
        if (lockStatus(&lock0910ec24) == -1) {
            {
                CHBString s;
                s = opG086fffa8_1();
                if (lockStatus(&lock0910ec24) != -1)
                    return;
                p.m_8 = s;
            }
            char r3 = op086ffc0c_2();
            if (lockStatus(&lock0910ec24) == -1) {
                p.m_12 = r3;
                char r4 = op086ffc0c_2();
                if (lockStatus(&lock0910ec24) == -1) {
                    p.m_13 = r4;
                    char r5 = op086ffc0c_2();
                    if (lockStatus(&lock0910ec24) == -1) {
                        p.m_14 = r5;
                    }
                }
            }
        }
    }
}

extern char lock0910ed24 __asm__("d_09cf5e04");
extern const char file0910ed24[] __asm__("d_099c8f24");
struct Q0910ed24 {
    char c;
};
struct A0910ed24 {
    int m_0;
    int m_4;
    CHBString m_8;
    char m_12;
};
struct C0910ed24 {
    int op086ffbb4_0() __asm__("FUN_086ffbb4");
    CHBString opG086fffa8_1() __asm__("FUN_086fffa8");
    char op086ffc0c_2() __asm__("FUN_086ffc0c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(A0910ed24 &p) __asm__("FUN_0910ed24");
};

void C0910ed24::f(A0910ed24 &p)
{
    if (!this)
        hbAssertFailed(1823, file0910ed24);
    p.m_0 = op086ffbb4_0();
    if (lockStatus(&lock0910ed24) == -1) {
        p.m_4 = op086ffbb4_0();
        if (lockStatus(&lock0910ed24) == -1) {
            {
                CHBString s;
                s = opG086fffa8_1();
                if (lockStatus(&lock0910ed24) != -1)
                    return;
                p.m_8 = s;
            }
            char r3 = op086ffc0c_2();
            if (lockStatus(&lock0910ed24) == -1) {
                p.m_12 = r3;
            }
        }
    }
}

extern char lock0910edfc __asm__("d_09cf5e04");
extern const char file0910edfc[] __asm__("d_099c8f24");
struct Q0910edfc {
    char c;
};
struct A0910edfc {
    int m_0;
    CHBString m_4;
    int m_8;
};
struct C0910edfc {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A0910edfc &p) __asm__("FUN_0910edfc");
};

void C0910edfc::f(const A0910edfc &p)
{
    if (!this)
        hbAssertFailed(1969, file0910edfc);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock0910edfc) == -1) {
        {
            CHBString s(p.m_4);
            opStr(s);
            if (lockStatus(&lock0910edfc) != -1)
                return;
        }
        op0870018c_0(p.m_8);
        lockStatus(&lock0910edfc);
    }
}

extern char lock0910ee9c __asm__("d_09cf5e04");
extern const char file0910ee9c[] __asm__("d_099c8f24");
struct Q0910ee9c {
    char c;
};
struct A0910ee9c {
    int m_0;
    CHBString m_4;
    CHBString m_8;
    int m_12;
};
struct C0910ee9c {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A0910ee9c &p) __asm__("FUN_0910ee9c");
};

void C0910ee9c::f(const A0910ee9c &p)
{
    if (!this)
        hbAssertFailed(2030, file0910ee9c);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock0910ee9c) == -1) {
        {
            CHBString s(p.m_4);
            opStr(s);
            if (lockStatus(&lock0910ee9c) != -1)
                return;
        }
        {
            CHBString s(p.m_8);
            opStr(s);
            if (lockStatus(&lock0910ee9c) != -1)
                return;
        }
        op0870018c_0(p.m_12);
        lockStatus(&lock0910ee9c);
    }
}

extern char lock09112d80 __asm__("d_09cf5e04");
extern const char file09112d80[] __asm__("d_099cb4cc");
struct Q09112d80 {
    char c;
};
struct A09112d80 {
    CHBString m_0;
    unsigned char m_4;
    unsigned char m_5;
    unsigned char m_6;
    unsigned char m_7;
    unsigned char m_8;
    unsigned char m_9;
    unsigned char m_10;
    unsigned char m_11;
    unsigned short m_12;
};
struct C09112d80 {
    void op08700200_0(int) __asm__("FUN_08700200");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A09112d80 &p) __asm__("FUN_09112d80");
};

void C09112d80::f(const A09112d80 &p)
{
    if (!this)
        hbAssertFailed(463, file09112d80);
    {
        CHBString s(p.m_0);
        opStr(s);
        if (lockStatus(&lock09112d80) != -1)
            return;
    }
    op08700200_0(p.m_4);
    if (lockStatus(&lock09112d80) == -1) {
        op08700200_0(p.m_5);
        if (lockStatus(&lock09112d80) == -1) {
            op08700200_0(p.m_6);
            if (lockStatus(&lock09112d80) == -1) {
                op08700200_0(p.m_7);
                if (lockStatus(&lock09112d80) == -1) {
                    op08700200_0(p.m_8);
                    if (lockStatus(&lock09112d80) == -1) {
                        op08700200_0(p.m_9);
                        if (lockStatus(&lock09112d80) == -1) {
                            op08700200_0(p.m_10);
                            if (lockStatus(&lock09112d80) == -1) {
                                op08700200_0(p.m_11);
                                if (lockStatus(&lock09112d80) == -1) {
                                    op0870018c_1(p.m_12);
                                    lockStatus(&lock09112d80);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

extern char lock09112ecc __asm__("d_09cf5e04");
extern const char file09112ecc[] __asm__("d_099cb4cc");
struct Q09112ecc {
    char c;
};
struct A09112ecc {
    char m_0;
    char m_1;
    char m_2;
    char m_pad3[1];
    int m_4;
};
struct C09112ecc {
    char op086ffc0c_0() __asm__("FUN_086ffc0c");
    int op086ffcc0_1() __asm__("FUN_086ffcc0");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(A09112ecc &p) __asm__("FUN_09112ecc");
};

void C09112ecc::f(A09112ecc &p)
{
    if (!this)
        hbAssertFailed(546, file09112ecc);
    char r0 = op086ffc0c_0();
    if (lockStatus(&lock09112ecc) == -1) {
        p.m_0 = r0;
        char r1 = op086ffc0c_0();
        if (lockStatus(&lock09112ecc) == -1) {
            p.m_1 = r1;
            char r2 = op086ffc0c_0();
            if (lockStatus(&lock09112ecc) == -1) {
                p.m_2 = r2;
                int r3 = op086ffcc0_1();
                if (lockStatus(&lock09112ecc) == -1) {
                    p.m_4 = r3;
                }
            }
        }
    }
}

extern char lock0911a470 __asm__("d_09cf5e04");
extern const char file0911a470[] __asm__("d_099cdd18");
struct Q0911a470 {
    char c;
};
struct A0911a470 {
    CHBString m_0;
    Q0911a470 m_4;
    char m_pad5[1];
    Q0911a470 m_6;
};
struct C0911a470 {
    void op0911a144_0(const Q0911a470 &) __asm__("FUN_0911a144");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A0911a470 &p) __asm__("FUN_0911a470");
};

void C0911a470::f(const A0911a470 &p)
{
    if (!this)
        hbAssertFailed(1073, file0911a470);
    {
        CHBString s(p.m_0);
        opStr(s);
        if (lockStatus(&lock0911a470) != -1)
            return;
    }
    op0911a144_0(p.m_4);
    if (lockStatus(&lock0911a470) == -1) {
        op0911a144_0(p.m_6);
        lockStatus(&lock0911a470);
    }
}

extern char lock090ae52c __asm__("d_09cf5e04");
extern const char file090ae52c[] __asm__("d_0999f574");
struct Q090ae52c {
    char c;
};
struct A090ae52c {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
};
struct C090ae52c {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void op087000d4_1(P2) __asm__("FUN_087000d4");
    void op087000d4_2(int, int) __asm__("FUN_087000d4");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090ae52c &p) __asm__("FUN_090ae52c");
};

void C090ae52c::f(const A090ae52c &p)
{
    if (!this)
        hbAssertFailed(656, file090ae52c);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090ae52c) == -1) {
        op0870018c_0(p.m_4);
        if (lockStatus(&lock090ae52c) == -1) {
            P2 t2 = { p.m_8, 0 };
            op087000d4_1(t2);
            if (lockStatus(&lock090ae52c) == -1) {
                op0870018c_0(p.m_12);
                if (lockStatus(&lock090ae52c) == -1) {
                    op087000d4_2(p.m_16, 0);
                    lockStatus(&lock090ae52c);
                }
            }
        }
    }
}

extern char lock090be5fc __asm__("d_09cf5e04");
extern const char file090be5fc[] __asm__("d_099a72dc");
struct Q090be5fc {
    char c;
};
struct A090be5fc {
    unsigned short m_0;
    unsigned char m_2;
    char m_pad3[1];
    unsigned short m_4;
    char m_pad6[2];
    CHBString m_8;
    CHBString m_12;
    int m_16;
    unsigned short m_20;
    char m_pad22[2];
    int m_24;
};
struct C090be5fc {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void op08700200_1(int) __asm__("FUN_08700200");
    void op087000d4_2(P2) __asm__("FUN_087000d4");
    void op08700344_3(int) __asm__("FUN_08700344");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090be5fc &p) __asm__("FUN_090be5fc");
};

void C090be5fc::f(const A090be5fc &p)
{
    if (!this)
        hbAssertFailed(923, file090be5fc);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090be5fc) == -1) {
        op08700200_1(p.m_2);
        if (lockStatus(&lock090be5fc) == -1) {
            P2 t2 = { p.m_16, 0 };
            op087000d4_2(t2);
            if (lockStatus(&lock090be5fc) == -1) {
                op0870018c_0(p.m_20);
                if (lockStatus(&lock090be5fc) == -1) {
                    op0870018c_0(p.m_4);
                    if (lockStatus(&lock090be5fc) == -1) {
                        {
                            CHBString s(p.m_8);
                            opStr(s);
                            if (lockStatus(&lock090be5fc) != -1)
                                return;
                        }
                        {
                            CHBString s(p.m_12);
                            opStr(s);
                            if (lockStatus(&lock090be5fc) != -1)
                                return;
                        }
                        op08700344_3(p.m_24);
                        lockStatus(&lock090be5fc);
                    }
                }
            }
        }
    }
}

extern char lock090be734 __asm__("d_09cf5e04");
extern const char file090be734[] __asm__("d_099a72dc");
struct Q090be734 {
    char c;
};
struct A090be734 {
    unsigned short m_0;
    unsigned char m_2;
    char m_pad3[1];
    unsigned short m_4;
    char m_pad6[2];
    CHBString m_8;
    CHBString m_12;
    int m_16;
    unsigned short m_20;
    char m_pad22[2];
    int m_24;
    unsigned short m_28;
    char m_pad30[2];
    CHBString m_32;
    CHBString m_36;
    CHBString m_40;
};
struct C090be734 {
    void op0870018c_0(int) __asm__("FUN_0870018c");
    void op08700200_1(int) __asm__("FUN_08700200");
    void op087000d4_2(P2) __asm__("FUN_087000d4");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090be734 &p) __asm__("FUN_090be734");
};

void C090be734::f(const A090be734 &p)
{
    if (!this)
        hbAssertFailed(1093, file090be734);
    op0870018c_0(p.m_0);
    if (lockStatus(&lock090be734) == -1) {
        op08700200_1(p.m_2);
        if (lockStatus(&lock090be734) == -1) {
            P2 t2 = { p.m_16, 0 };
            op087000d4_2(t2);
            if (lockStatus(&lock090be734) == -1) {
                op0870018c_0(p.m_20);
                if (lockStatus(&lock090be734) == -1) {
                    op0870018c_0(p.m_24);
                    if (lockStatus(&lock090be734) == -1) {
                        op0870018c_0(p.m_4);
                        if (lockStatus(&lock090be734) == -1) {
                            {
                                CHBString s(p.m_8);
                                opStr(s);
                                if (lockStatus(&lock090be734) != -1)
                                    return;
                            }
                            {
                                CHBString s(p.m_12);
                                opStr(s);
                                if (lockStatus(&lock090be734) != -1)
                                    return;
                            }
                            op0870018c_0(p.m_28);
                            if (lockStatus(&lock090be734) == -1) {
                                {
                                    CHBString s(p.m_32);
                                    opStr(s);
                                    if (lockStatus(&lock090be734) != -1)
                                        return;
                                }
                                {
                                    CHBString s(p.m_36);
                                    opStr(s);
                                    if (lockStatus(&lock090be734) != -1)
                                        return;
                                }
                                {
                                    CHBString s(p.m_40);
                                    opStr(s);
                                    if (lockStatus(&lock090be734) != -1)
                                        return;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

extern char lock090be8fc __asm__("d_09cf5e04");
extern const char file090be8fc[] __asm__("d_099a72dc");
struct Q090be8fc {
    char c;
};
struct A090be8fc {
    int m_0;
    CHBString m_4;
};
struct C090be8fc {
    void op087000d4_0(P2) __asm__("FUN_087000d4");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090be8fc &p) __asm__("FUN_090be8fc");
};

void C090be8fc::f(const A090be8fc &p)
{
    if (!this)
        hbAssertFailed(1212, file090be8fc);
    P2 t0 = { p.m_0, 0 };
    op087000d4_0(t0);
    if (lockStatus(&lock090be8fc) == -1) {
        {
            CHBString s(p.m_4);
            opStr(s);
            if (lockStatus(&lock090be8fc) != -1)
                return;
        }
    }
}

extern char lock090dcc54 __asm__("d_09cf5e04");
extern const char file090dcc54[] __asm__("d_099b22c8");
struct Q090dcc54 {
    char c;
};
struct A090dcc54 {
    int m_0;
    int m_4;
};
struct C090dcc54 {
    void op087000d4_0(P2) __asm__("FUN_087000d4");
    void op087000d4_1(int, int) __asm__("FUN_087000d4");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090dcc54 &p) __asm__("FUN_090dcc54");
};

void C090dcc54::f(const A090dcc54 &p)
{
    if (!this)
        hbAssertFailed(2486, file090dcc54);
    P2 t0 = { p.m_0, 0 };
    op087000d4_0(t0);
    if (lockStatus(&lock090dcc54) == -1) {
        op087000d4_1(p.m_4, 0);
        lockStatus(&lock090dcc54);
    }
}

extern char lock090dd674 __asm__("d_09cf5e04");
extern const char file090dd674[] __asm__("d_099b22c8");
struct Q090dd674 {
    char c;
};
struct A090dd674 {
    int m_0;
    CHBString m_4;
};
struct C090dd674 {
    void op087000d4_0(P2) __asm__("FUN_087000d4");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090dd674 &p) __asm__("FUN_090dd674");
};

void C090dd674::f(const A090dd674 &p)
{
    if (!this)
        hbAssertFailed(4154, file090dd674);
    P2 t0 = { p.m_0, 0 };
    op087000d4_0(t0);
    if (lockStatus(&lock090dd674) == -1) {
        {
            CHBString s(p.m_4);
            opStr(s);
            if (lockStatus(&lock090dd674) != -1)
                return;
        }
    }
}

extern char lock090dd708 __asm__("d_09cf5e04");
extern const char file090dd708[] __asm__("d_099b22c8");
struct Q090dd708 {
    char c;
};
struct A090dd708 {
    int m_0;
    CHBString m_4;
};
struct C090dd708 {
    void op087000d4_0(P2) __asm__("FUN_087000d4");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090dd708 &p) __asm__("FUN_090dd708");
};

void C090dd708::f(const A090dd708 &p)
{
    if (!this)
        hbAssertFailed(4206, file090dd708);
    P2 t0 = { p.m_0, 0 };
    op087000d4_0(t0);
    if (lockStatus(&lock090dd708) == -1) {
        {
            CHBString s(p.m_4);
            opStr(s);
            if (lockStatus(&lock090dd708) != -1)
                return;
        }
    }
}

extern char lock090f59a8 __asm__("d_09cf5e04");
extern const char file090f59a8[] __asm__("d_099be644");
struct Q090f59a8 {
    char c;
};
struct A090f59a8 {
    int m_0;
    int m_4;
    CHBString m_8;
    CHBString m_12;
    int m_16;
    int m_20;
    Q090f59a8 m_24;
    char m_pad25[7];
    unsigned char m_32;
    unsigned char m_33;
    unsigned char m_34;
};
struct C090f59a8 {
    void op087000d4_0(P2) __asm__("FUN_087000d4");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void op090f58e4_2(const Q090f59a8 &) __asm__("FUN_090f58e4");
    void op08700200_3(int) __asm__("FUN_08700200");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090f59a8 &p) __asm__("FUN_090f59a8");
};

void C090f59a8::f(const A090f59a8 &p)
{
    if (!this)
        hbAssertFailed(656, file090f59a8);
    P2 t0 = { p.m_0, 0 };
    op087000d4_0(t0);
    if (lockStatus(&lock090f59a8) == -1) {
        op0870018c_1(p.m_4);
        if (lockStatus(&lock090f59a8) == -1) {
            {
                CHBString s(p.m_8);
                opStr(s);
                if (lockStatus(&lock090f59a8) != -1)
                    return;
            }
            {
                CHBString s(p.m_12);
                opStr(s);
                if (lockStatus(&lock090f59a8) != -1)
                    return;
            }
            op0870018c_1(p.m_16);
            if (lockStatus(&lock090f59a8) == -1) {
                op0870018c_1(p.m_20);
                if (lockStatus(&lock090f59a8) == -1) {
                    op090f58e4_2(p.m_24);
                    if (lockStatus(&lock090f59a8) == -1) {
                        op08700200_3(p.m_32);
                        if (lockStatus(&lock090f59a8) == -1) {
                            op08700200_3(p.m_33);
                            if (lockStatus(&lock090f59a8) == -1) {
                                op08700200_3(p.m_34);
                                lockStatus(&lock090f59a8);
                            }
                        }
                    }
                }
            }
        }
    }
}

extern char lock0911a1b4 __asm__("d_09cf5e04");
extern const char file0911a1b4[] __asm__("d_099cdd18");
struct Q0911a1b4 {
    char c;
};
struct A0911a1b4 {
    CHBString m_0;
    int m_4;
    int m_8;
    int m_12;
};
struct C0911a1b4 {
    void op087000d4_0(P2) __asm__("FUN_087000d4");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A0911a1b4 &p) __asm__("FUN_0911a1b4");
};

void C0911a1b4::f(const A0911a1b4 &p)
{
    if (!this)
        hbAssertFailed(784, file0911a1b4);
    {
        CHBString s(p.m_0);
        opStr(s);
        if (lockStatus(&lock0911a1b4) != -1)
            return;
    }
    P2 t1 = { p.m_4, 0 };
    op087000d4_0(t1);
    if (lockStatus(&lock0911a1b4) == -1) {
        op0870018c_1(p.m_8);
        if (lockStatus(&lock0911a1b4) == -1) {
            op0870018c_1(p.m_12);
            lockStatus(&lock0911a1b4);
        }
    }
}

extern char lock0911a514 __asm__("d_09cf5e04");
extern const char file0911a514[] __asm__("d_099cdd18");
struct Q0911a514 {
    char c;
};
struct A0911a514 {
    int m_0;
    int m_4;
    CHBString m_8;
    Q0911a514 m_12;
    char m_pad13[7];
    Q0911a514 m_20;
};
struct C0911a514 {
    void op087000d4_0(P2) __asm__("FUN_087000d4");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void op0911a470_2(const Q0911a514 &) __asm__("FUN_0911a470");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A0911a514 &p) __asm__("FUN_0911a514");
};

void C0911a514::f(const A0911a514 &p)
{
    if (!this)
        hbAssertFailed(1146, file0911a514);
    P2 t0 = { p.m_0, 0 };
    op087000d4_0(t0);
    if (lockStatus(&lock0911a514) == -1) {
        op0870018c_1(p.m_4);
        if (lockStatus(&lock0911a514) == -1) {
            {
                CHBString s(p.m_8);
                opStr(s);
                if (lockStatus(&lock0911a514) != -1)
                    return;
            }
            op0911a470_2(p.m_12);
            if (lockStatus(&lock0911a514) == -1) {
                op0911a470_2(p.m_20);
                lockStatus(&lock0911a514);
            }
        }
    }
}

extern char lock0911a750 __asm__("d_09cf5e04");
extern const char file0911a750[] __asm__("d_099cdd18");
struct Q0911a750 {
    char c;
};
struct A0911a750 {
    int m_0;
    int m_4;
    Q0911a750 m_8;
    char m_pad9[35];
    Q0911a750 m_44;
};
struct C0911a750 {
    void op087000d4_0(P2) __asm__("FUN_087000d4");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void op0911a5e8_2(const Q0911a750 &) __asm__("FUN_0911a5e8");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A0911a750 &p) __asm__("FUN_0911a750");
};

void C0911a750::f(const A0911a750 &p)
{
    if (!this)
        hbAssertFailed(1362, file0911a750);
    P2 t0 = { p.m_0, 0 };
    op087000d4_0(t0);
    if (lockStatus(&lock0911a750) == -1) {
        op0870018c_1(p.m_4);
        if (lockStatus(&lock0911a750) == -1) {
            op0911a5e8_2(p.m_8);
            if (lockStatus(&lock0911a750) == -1) {
                op0911a5e8_2(p.m_44);
                lockStatus(&lock0911a750);
            }
        }
    }
}

extern char lock0909c558 __asm__("d_09cf5e04");
extern const char file0909c558[] __asm__("d_09996ca4");
struct Q0909c558 {
    char c;
};
struct A0909c558 {
    int m_0;
    CHBString m_4;
    CHBString m_8;
    int m_12;
    short m_16;
    unsigned char m_18;
    unsigned char m_19;
    unsigned char m_20;
    unsigned char m_21;
    unsigned char m_22;
};
struct C0909c558 {
    void op087000d4_0(P2) __asm__("FUN_087000d4");
    void op08700200_1(int) __asm__("FUN_08700200");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A0909c558 &p) __asm__("FUN_0909c558");
};

void C0909c558::f(const A0909c558 &p)
{
    if (!this)
        hbAssertFailed(484, file0909c558);
    P2 t0 = { p.m_0, 0 };
    op087000d4_0(t0);
    if (lockStatus(&lock0909c558) == -1) {
        {
            CHBString s(p.m_4);
            opStr(s);
            if (lockStatus(&lock0909c558) != -1)
                return;
        }
        {
            CHBString s(p.m_8);
            opStr(s);
            if (lockStatus(&lock0909c558) != -1)
                return;
        }
        P2 t3 = { p.m_12, 0 };
        op087000d4_0(t3);
        if (lockStatus(&lock0909c558) == -1) {
            op08700200_1(p.m_16);
            if (lockStatus(&lock0909c558) == -1) {
                op08700200_1(p.m_18);
                if (lockStatus(&lock0909c558) == -1) {
                    op08700200_1(p.m_19);
                    if (lockStatus(&lock0909c558) == -1) {
                        op08700200_1(p.m_20);
                        if (lockStatus(&lock0909c558) == -1) {
                            op08700200_1(p.m_21);
                            if (lockStatus(&lock0909c558) == -1) {
                                op08700200_1(p.m_22);
                                lockStatus(&lock0909c558);
                            }
                        }
                    }
                }
            }
        }
    }
}

