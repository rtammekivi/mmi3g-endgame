/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _Z10hbListCopyI9E0898b008EvPT_PKS1_i=0x0898ae04 _ZN7CHBListI9E0898b008E7reserveEi=0x0898af94 _ZN7CHBListI9E0898b008E6resizeEiRKS0_=0x0898b008 */
#include "CHBList.h"

struct E0898b008 { long long v; };
template void CHBList<E0898b008>::reserve(int n);
template void CHBList<E0898b008>::resize(int n, const E0898b008 &fill);
