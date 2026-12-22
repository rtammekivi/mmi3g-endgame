/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-rerun-cse-after-loop -fomit-frame-pointer -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZN7CHBListI16CHydraIdentifierEC1ERKS1_=0x080aff70 _Z10hbListCopyI16CHydraIdentifierEvPT_PKS1_i=0x080aff20 */
#include "CHBList.h"

struct CHydraIdentifier {
    int m_id;
    int m_index;
};

template CHBList<CHydraIdentifier>::CHBList(const CHBList &other);
