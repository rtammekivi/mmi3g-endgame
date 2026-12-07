/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN7CHBListI9E089c45c0EC1ERKS1_=0x089c45c0 _Z10hbListCopyI9E089c45c0EvPT_PKS1_i=0x089c4544 _ZN9E089c45c0C1Ev=0x089c39a8 _ZN9E089c45c0C1ERKS_=0x089c3cf8 */
#include "CHBList.h"

struct E089c45c0 {
    E089c45c0();
    E089c45c0(const E089c45c0 &o);
    ~E089c45c0();
    char m_d[68];
};

template CHBList<E089c45c0>::CHBList(const CHBList &other);

