/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock0908bf74 __asm__("d_09cf5e04");
extern const char file0908bf74[] __asm__("d_0998f4a8");
extern const char file09090f6c[] __asm__("d_09991830");

struct A0908bf74 {
    int m_0;
    unsigned long long m_4;
    unsigned m_12;
    CHBString m_16;
    CHBString m_20;
    CHBString m_24;
    CHBString m_28;
    int m_32;
    CHBString m_36;
    CHBString m_40;
    CHBString m_44;
};

struct C0908bf74 {
    void op087000d4_0(unsigned long long) __asm__("FUN_087000d4");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A0908bf74 &p) __asm__("FUN_0908bf74");
};

void C0908bf74::f(const A0908bf74 &p)
{
    if (!this)
        hbAssertFailed(1404, file0908bf74);
    op087000d4_0(p.m_4);
    if (lockStatus(&lock0908bf74) != -1)
        return;
    op087000d4_0(p.m_12);
    if (lockStatus(&lock0908bf74) != -1)
        return;
    {
        CHBString s = p.m_16;
        opStr(s);
        if (lockStatus(&lock0908bf74) != -1)
            return;
    }
    {
        CHBString s = p.m_20;
        opStr(s);
        if (lockStatus(&lock0908bf74) != -1)
            return;
    }
    {
        CHBString s = p.m_24;
        opStr(s);
        if (lockStatus(&lock0908bf74) != -1)
            return;
    }
    {
        CHBString s = p.m_28;
        opStr(s);
        if (lockStatus(&lock0908bf74) != -1)
            return;
    }
    {
        CHBString s = p.m_36;
        opStr(s);
        if (lockStatus(&lock0908bf74) != -1)
            return;
    }
    {
        CHBString s = p.m_40;
        opStr(s);
        if (lockStatus(&lock0908bf74) != -1)
            return;
    }
    {
        CHBString s = p.m_44;
        opStr(s);
        if (lockStatus(&lock0908bf74) != -1)
            return;
    }
}

struct A09090f6c {
    CHBString m_0;
    unsigned m_4;
    unsigned short m_8;
    unsigned char m_flags;
    unsigned char m_11;
    int m_12;
};

struct C09090f6c {
    void op087000d4_0(unsigned long long) __asm__("FUN_087000d4");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void op08700200_2(int) __asm__("FUN_08700200");
    void op08700344_3(int) __asm__("FUN_08700344");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A09090f6c &p) __asm__("FUN_09090f6c");
};

void C09090f6c::f(const A09090f6c &p)
{
    if (!this)
        hbAssertFailed(626, file09090f6c);
    {
        CHBString s = p.m_0;
        opStr(s);
        if (lockStatus(&lock0908bf74) != -1)
            return;
    }
    op087000d4_0(p.m_4);
    if (lockStatus(&lock0908bf74) != -1)
        return;
    op0870018c_1(p.m_8);
    if (lockStatus(&lock0908bf74) != -1)
        return;
    op08700200_2(0);
    if (lockStatus(&lock0908bf74) != -1)
        return;
    op08700200_2(p.m_11);
    if (lockStatus(&lock0908bf74) != -1)
        return;
    op0870018c_1(p.m_12);
    if (lockStatus(&lock0908bf74) != -1)
        return;
    op08700344_3(p.m_flags & 1);
    if (lockStatus(&lock0908bf74) != -1)
        return;
    op08700344_3((p.m_flags & 2) > 0);
    if (lockStatus(&lock0908bf74) != -1)
        return;
    op08700344_3((p.m_flags & 4) > 0);
    if (lockStatus(&lock0908bf74) != -1)
        return;
    op08700344_3((p.m_flags & 8) > 0);
    if (lockStatus(&lock0908bf74) != -1)
        return;
    op08700344_3((p.m_flags & 16) > 0);
    if (lockStatus(&lock0908bf74) != -1)
        return;
    op08700344_3((p.m_flags & 32) > 0);
    lockStatus(&lock0908bf74);
}
