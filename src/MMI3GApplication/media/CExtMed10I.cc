/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZN7CHBListI9E085d6224EC1ERKS1_=0x085d6224 _Z10hbListCopyI9E085d6224EvPT_PKS1_i=0x085d61a8 _ZN9E085d6224C1Ev=0x085d42fc _ZN9CHBStringC1ERKS_=0x08078b38 */
#include "CHBList.h"
#include "CHBString.h"

struct E085d6224 {
    E085d6224();
    int m_0;
    int m_4;
    int m_8;
    CHBString m_12;
    int m_16;
};

template CHBList<E085d6224>::CHBList(const CHBList &other);
