/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN21CBrowserHttpLoginDataC1ERKiS1_S1_S1_S1_S1_RK9CHBStringS1_=0x083a4b70 _ZN9CHBStringC1ERKS_=0x08078b38 */
#include "CHBString.h"

struct CBrowserHttpLoginData {
    CBrowserHttpLoginData(const int &a, const int &b, const int &c, const int &d, const int &g, const int &h,
                          const CHBString &text, const int &f);

    int m_0;
    int m_4;
    int m_8;
    int m_12;
    CHBString m_text;
    int m_20;
    int m_24;
    int m_28;
};

CBrowserHttpLoginData::CBrowserHttpLoginData(const int &a, const int &b, const int &c, const int &d, const int &g,
                                             const int &h, const CHBString &text, const int &f)
    : m_0(a), m_4(b), m_8(c), m_12(d), m_text(text), m_20(f), m_24(g), m_28(h)
{
}
