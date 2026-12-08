/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN7CHBListI9E0883e810EC1ERKS1_=0x0883e810 _Z10hbListCopyI9E0883e810EvPT_PKS1_i=0x0883e418 _ZN9E0883e810C1Ev=0x088394e4 _ZN9E0883e810C1ERKS_=0x08839c1c */
#include "CHBList.h"

struct E0883e810 {
    E0883e810();
    E0883e810(const E0883e810 &o);
    ~E0883e810();
    char m_d[12];
};

template CHBList<E0883e810>::CHBList(const CHBList &other);

