/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CPIPodInner3C1Ev=0x087b8a6c _ZN11CPIPodPair3C2Ev=0x087bce9c */
#include "CHBString.h"

struct CPIPodInner3 {
    CPIPodInner3();

    long long m_a;
    long long m_b;
    CHBString m_s;
    long long m_xy;
};

struct CPIPodPair3 {
    CPIPodPair3();

    long long m_a;
    CPIPodInner3 m_inner;
};

CPIPodPair3::CPIPodPair3() : m_a(0)
{
}
