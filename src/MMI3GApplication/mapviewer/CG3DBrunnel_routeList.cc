/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN19SGBrunnelNamingHintC1Ev=0x093c5544 _ZN18CGBrunnelIndexListC1Ev=0x08099b5c _ZN18CGBrunnelIndexListD1Ev=0x080728e0 _ZN19CGBrunnelHeightListC1Ev=0x081231d0 _ZN19CGBrunnelHeightListD1Ev=0x08111b1c _ZN7CHBListI14SGBrunnelRouteE6insertEiiPKS0_=0x092de7fc */
#include "CG3DBrunnelMgr.h"

template <> void hbListCopy<SGBrunnelRoute>(SGBrunnelRoute *to, const SGBrunnelRoute *from, int count) __asm__("FUN_092a7794");

template void CHBList<SGBrunnelRoute>::insert(int index, int count, const SGBrunnelRoute *values);
