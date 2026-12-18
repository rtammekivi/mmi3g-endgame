/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN9R0898a610C1Ev=0x0898887a _Z10hbListCopyI9R0898a610EvPT_PKS1_i=0x0898a594 _ZN7CHBListI9R0898a610E7reserveEi=0x0898a610 */
#include "CHBList.h"

struct R0898a610 {
    R0898a610();
    char m_d[8];
};
template void CHBList<R0898a610>::reserve(int n);
