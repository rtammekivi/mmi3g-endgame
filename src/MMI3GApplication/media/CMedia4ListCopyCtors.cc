/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN7CHBListI9R087acce8EC1ERKS1_=0x087acce8 _Z10hbListCopyI9R087acce8EvPT_PKS1_i=0x0878b434 memcpy=0x08049910 */
#include "CHBList.h"

struct R087acce8 {
    char m_d[16];
};

template CHBList<R087acce8>::CHBList(const CHBList &other);
