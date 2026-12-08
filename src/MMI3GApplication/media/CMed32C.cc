/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN7CHBListI9E08777400EC1ERKS1_=0x08780498 _Z10hbListCopyI9E08777400EvPT_PKS1_i=0x087776ac _ZN9E08777400C1Ev=0x09077a40 _ZN9E08777400C1ERKS_=0x0877facc */
#include "CHBList.h"

struct E08777400 {
    E08777400();
    E08777400(const E08777400 &o);
    ~E08777400();
    char m_d[28];
};

template CHBList<E08777400>::CHBList(const CHBList &other);
