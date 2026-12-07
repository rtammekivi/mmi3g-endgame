/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN7CHBListI9E08985a60EC1ERKS1_=0x08985adc _Z10hbListCopyI9E08985a60EvPT_PKS1_i=0x08985a60 _ZN9E08985a60C1Ev=0x090758f8 _ZN9E08985a60C1ERKS_=0x090759b4 */
#include "CHBList.h"

struct E08985a60 {
    E08985a60();
    E08985a60(const E08985a60 &o);
    ~E08985a60();
    char m_d[24];
};

template CHBList<E08985a60>::CHBList(const CHBList &other);
