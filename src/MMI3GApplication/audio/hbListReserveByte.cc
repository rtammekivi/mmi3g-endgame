/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Z10hbListCopyIhEvPT_PKS0_i=0x0832b538 _ZN7CHBListIhE7reserveEi=0x0837d6bc */
#include "CHBList.h"

template void CHBList<unsigned char>::reserve(int n);
