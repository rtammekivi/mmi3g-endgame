/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringaSERKS_=0x080641d0 */
#include "CHBString.h"

extern const CHBString ipodSkipEmptyName __asm__("d_09a6b4c0");

struct CPIPodSkipSource {
    int m_0;
    int m_4;
    CHBString m_name;
};

struct CPIPodSkipPair {
    int a;
    int b;
};

struct CPIPodSkipSetSub {
    char m_pad0[44];
    int m_44;
    CPIPodSkipPair m_48;
};

struct CPIPodSkipSet {
    void clear() __asm__("FUN_087b7914");
    void set(const CPIPodSkipSource &source) __asm__("FUN_087b78e8");

    char m_pad0[0x37c];
    CPIPodSkipSetSub m_sub;
    char m_pad_3b0[0x3b4 - 0x37c - sizeof(CPIPodSkipSetSub)];
    CHBString m_name;
};

void CPIPodSkipSet::clear()
{
    CPIPodSkipPair zero = {0, 0};
    m_sub.m_44 = 0;
    m_sub.m_48 = zero;
    m_name = ipodSkipEmptyName;
}

void CPIPodSkipSet::set(const CPIPodSkipSource &source)
{
    m_sub.m_44 = 1;
    m_sub.m_48 = *(const CPIPodSkipPair *)&source;
    m_name = source.m_name;
}
