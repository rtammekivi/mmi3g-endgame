/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fcheck-new */
/* asmtree-syms: _Z10hbListCopyI20CASWDLDeviceVersionsEvPT_PKS1_i=0x086155b8 _ZN20CASWDLDeviceVersionsC1ERK9CHBStringS2_S2_S2_S2_S2_S2_ii=0x08640f04 _ZN20CASWDLDeviceVersionsD1Ev=0x0860cca0 _ZN7CHBListI20CASWDLDeviceVersionsE5clearEv=0x08647120 _ZN7CHBListI20CASWDLDeviceVersionsE6insertEiiPKS0_=0x08647204 _ZN7CHBListI20CASWDLDeviceVersionsE6resizeEiRKS0_=0x086470a0 _ZN7CHBListI20CASWDLDeviceVersionsE7reserveEi=0x08646f3c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZdaPv=0x0807e79c _Znaj=0x0807e760 */
#include "CASWDLFileCopyManager.h"

template void CHBList<CASWDLDeviceVersions>::insert(int index, int n, const CASWDLDeviceVersions *values);
template void CHBList<CASWDLDeviceVersions>::reserve(int n);
template void CHBList<CASWDLDeviceVersions>::clear();
