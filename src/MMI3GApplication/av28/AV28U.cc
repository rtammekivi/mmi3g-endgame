/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090e01b4 __asm__("d_09cf5e04");
extern const char file090e01b4[] __asm__("d_099b22c8");

struct E090e01b4 {
    int m_0;
};

struct A090e01b4 {
    int m_count;
    char m_pad[124];
    CHBString m_128;
    unsigned m_132;
    unsigned m_136;
    E090e01b4 &at(int) __asm__("FUN_08574eec");
};

struct C090e01b4 {
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void op087000d4_0(unsigned long long) __asm__("FUN_087000d4");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void opE(const E090e01b4 &) __asm__("FUN_090e0130");
    void f(A090e01b4 &p) __asm__("FUN_090e01b4");
};

void C090e01b4::f(A090e01b4 &p)
{
    if (!this)
        hbAssertFailed(3270, file090e01b4);
    int n = p.m_count;
    op0870018c_1(n);
    if (lockStatus(&lock090e01b4) != -1)
        return;
    for (int i = 0; i < n; i++) {
        opE(p.at(i));
        if (lockStatus(&lock090e01b4) != -1)
            return;
    }
    {
        CHBString s = p.m_128;
        opStr(s);
        if (lockStatus(&lock090e01b4) != -1)
            return;
    }
    op087000d4_0(p.m_132);
    if (lockStatus(&lock090e01b4) != -1)
        return;
    op087000d4_0(p.m_136);
    lockStatus(&lock090e01b4);
}
