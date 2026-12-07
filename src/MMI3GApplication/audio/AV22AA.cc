/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN7CHBListI9E0906b0d0EC1ERKS1_=0x0906b0d0 _Z10hbListCopyI9E0906b0d0EvPT_PKS1_i=0x085af138 _ZN9E0906b0d0C1Ev=0x085ad8d8 _ZN9E0906b0d0C1ERKS_=0x0906abd4 */
#include "CHBList.h"

struct E0906b0d0 {
    E0906b0d0();
    E0906b0d0(const E0906b0d0 &o);
    ~E0906b0d0();
    char m_d[184];
};

template CHBList<E0906b0d0>::CHBList(const CHBList &other);

