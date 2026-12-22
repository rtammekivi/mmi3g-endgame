/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN11CMmeRipFileC1Ev=0x0845c8b4 _Z10hbListCopyI11CMmeRipFileEvPT_PKS1_i=0x083e0b38 _ZN7CHBListI11CMmeRipFileEC1ERKS1_=0x0845c954 */
#include "CHBList.h"
#include "CHBString.h"

struct CMmeRipFile {
    CMmeRipFile();
    CMmeRipFile &operator=(const CMmeRipFile &other) __asm__("FUN_083e0b04");

    int m_index;
    CHBString m_name;
    long long m_medium;
};

template CHBList<CMmeRipFile>::CHBList(const CHBList &other);

CMmeRipFile &CMmeRipFile::operator=(const CMmeRipFile &other)
{
    m_index = other.m_index;
    m_name = other.m_name;
    m_medium = other.m_medium;
    return *this;
}
