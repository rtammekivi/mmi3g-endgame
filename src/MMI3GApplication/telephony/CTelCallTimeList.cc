/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Z10hbListCopyI12CTelCallTimeEvPT_PKS1_i=0x0898ae04 _ZN7CHBListI12CTelCallTimeE7reserveEi=0x0898af94 */
#include "CHBList.h"

struct CTelCallTime {
    long long m_time;
};

template void CHBList<CTelCallTime>::reserve(int n);
