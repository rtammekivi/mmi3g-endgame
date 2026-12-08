/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN7CHBListI9E0890e70cEC1ERKS1_=0x0890e70c _Z10hbListCopyI9E0890e70cEvPT_PKS1_i=0x0890e690 */
#include "CHBList.h"

struct E0890e70c {
    char m_d[6];
};

template CHBList<E0890e70c>::CHBList(const CHBList &other);
