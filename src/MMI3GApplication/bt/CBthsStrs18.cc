/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI4PIntED1Ev=0x0804d504 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN9CHBStringD1Ev=0x08077774 _ZN11CBthsStrs18D1Ev=0x08831444 */
#include "CHBString.h"
#include "CHBList.h"

struct PInt {
    int m_d;
};

template <> CHBList<PInt>::~CHBList();
template <> CHBList<CHBString>::~CHBList();

struct CBthsStrs18 {
    ~CBthsStrs18();
    int m_0;
    CHBString m_4;
    CHBString m_8;
    CHBString m_c;
    CHBString m_10;
    CHBString m_14;
    CHBString m_18;
    CHBString m_1c;
    CHBString m_20;
    CHBList<PInt> m_24;
    CHBList<CHBString> m_34;
    CHBList<PInt> m_44;
};

CBthsStrs18::~CBthsStrs18()
{
}
