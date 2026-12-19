/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN7CHBListI9E080d64d0EC1ERKS1_=0x080d64d0 _Z10hbListCopyI9E080d64d0EvPT_PKS1_i=0x080d6458 _ZN9E080d64d0C1Ev=0x080f7dac */
#include "CHBList.h"

struct E080d64d0 {
    E080d64d0();
    char m_d[4];
};

template CHBList<E080d64d0>::CHBList(const CHBList &other);
