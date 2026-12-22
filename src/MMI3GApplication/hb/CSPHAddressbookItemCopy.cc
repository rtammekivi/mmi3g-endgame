/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9E09125240C1ERKS_=0x09123f4c _ZN9CHBStringC1ERKS_=0x08078b38 */
#include "CHBString.h"

struct E09125240 {
    E09125240(const E09125240 &other);
    long long m_0;
    int m_8;
    CHBString m_12;
    int m_16;
    CHBString m_20;
    int m_24;
};

E09125240::E09125240(const E09125240 &other)
    : m_0(other.m_0), m_8(other.m_8), m_12(other.m_12), m_16(other.m_16), m_20(other.m_20),
      m_24(other.m_24)
{
}
