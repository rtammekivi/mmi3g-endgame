/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Z10hbListCopyI9R087d1cacEvPT_PKS1_i=0x087899e4 _ZN7CHBListI9R087d1cacE7reserveEi=0x087d1c38 _ZN7CHBListI9R087d1cacE6resizeEiRKS0_=0x087d1cac */
#include "CHBList.h"

struct R087d1cac {
    int m_d[2];
};

template void CHBList<R087d1cac>::reserve(int n);
template void CHBList<R087d1cac>::resize(int n, const R087d1cac &fill);
