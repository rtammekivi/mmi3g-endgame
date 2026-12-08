/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN9S089b36a4C1ERKS_=0x089b36a4 _ZN9C089b3710C1ERKS_=0x089b3710 */
#include "CHBString.h"

struct S12 {
    int m[3];
};
struct S2 {
    char m[2];
};
struct S20 {
    int pad;
    char m[16];
};
struct S089b36a4 {
    S089b36a4(const S089b36a4 &);
    int m_0;
};

class C089b3710 {
public:
    C089b3710(const C089b3710 &o);
    int m_0;
    CHBString m_4;
    CHBString m_8;
    int m_12;
    char m_16;
    S12 m_20;
    S2 m_32;
    S20 m_36;
    int m_56;
    S089b36a4 m_60;
};

C089b3710::C089b3710(const C089b3710 &o)
    : m_0(o.m_0), m_4(o.m_4), m_8(o.m_8), m_12(o.m_12), m_16(o.m_16), m_20(o.m_20), m_32(o.m_32), m_36(o.m_36),
      m_56(o.m_56), m_60(o.m_60)
{
}
