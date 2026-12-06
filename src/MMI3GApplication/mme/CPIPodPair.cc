/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN11CPIPodPair3C1ERKxRK12CPIPodInner3=0x087ba804 _ZN14CPIPodNamePairC1ERKS_=0x085e5b88 */
#include "CHBString.h"

struct CPIPodInner3 {
    long long m_a;
    long long m_b;
    CHBString m_s;
    long long m_xy;
};

struct CPIPodPair3 {
    CPIPodPair3(const long long &a, const CPIPodInner3 &b);

    long long m_a;
    CPIPodInner3 m_inner;
};

CPIPodPair3::CPIPodPair3(const long long &a, const CPIPodInner3 &b) : m_a(a), m_inner(b) {}

struct CPIPodNamePair {
    CPIPodNamePair(const CPIPodNamePair &o);

    int m_0;
    CHBString m_a;
    CHBString m_b;
};

CPIPodNamePair::CPIPodNamePair(const CPIPodNamePair &o) : m_0(o.m_0), m_a(o.m_a), m_b(o.m_b) {}
