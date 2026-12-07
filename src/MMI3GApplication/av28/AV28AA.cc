/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock09091c18 __asm__("d_09cf5e04");
extern const char file09091c18[] __asm__("d_09991830");

struct L09091c18 {
    int m_count;
    char &at(int) __asm__("FUN_08085ec0");
};

struct A09091c18 {
    unsigned char m_0;
    char m_pad1[3];
    unsigned m_4;
    CHBString m_8;
    CHBString m_12;
    CHBString m_16;
    CHBString m_20;
    CHBString m_24;
    CHBString m_28;
    CHBString m_32;
    CHBString m_36;
    CHBString m_40;
    L09091c18 m_44;
};

struct C09091c18 {
    void op087000d4_0(unsigned long long) __asm__("FUN_087000d4");
    void op08700200_1(int) __asm__("FUN_08700200");
    void op0870018c_2(int) __asm__("FUN_0870018c");
    void op087002b8_3(int) __asm__("FUN_087002b8");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(A09091c18 &p) __asm__("FUN_09091c18");
};

void C09091c18::f(A09091c18 &p)
{
    if (!this)
        hbAssertFailed(1139, file09091c18);
    {
        CHBString s = p.m_8;
        opStr(s);
        if (lockStatus(&lock09091c18) != -1)
            return;
    }
    op087000d4_0(p.m_4);
    if (lockStatus(&lock09091c18) != -1)
        return;
    {
        CHBString s = p.m_12;
        opStr(s);
        if (lockStatus(&lock09091c18) != -1)
            return;
    }
    {
        CHBString s = p.m_16;
        opStr(s);
        if (lockStatus(&lock09091c18) != -1)
            return;
    }
    {
        CHBString s = p.m_20;
        opStr(s);
        if (lockStatus(&lock09091c18) != -1)
            return;
    }
    {
        CHBString s = p.m_24;
        opStr(s);
        if (lockStatus(&lock09091c18) != -1)
            return;
    }
    {
        CHBString s = p.m_28;
        opStr(s);
        if (lockStatus(&lock09091c18) != -1)
            return;
    }
    op08700200_1(p.m_0);
    if (lockStatus(&lock09091c18) != -1)
        return;
    {
        CHBString s = p.m_32;
        opStr(s);
        if (lockStatus(&lock09091c18) != -1)
            return;
    }
    {
        CHBString s = p.m_36;
        opStr(s);
        if (lockStatus(&lock09091c18) != -1)
            return;
    }
    {
        CHBString s = p.m_40;
        opStr(s);
        if (lockStatus(&lock09091c18) != -1)
            return;
    }
    int n = p.m_44.m_count;
    op0870018c_2(n);
    if (lockStatus(&lock09091c18) != -1)
        return;
    for (int i = 0; i < n; i++) {
        const signed char &r = p.m_44.at(i);
        op087002b8_3(r);
        if (lockStatus(&lock09091c18) != -1)
            return;
    }
}
