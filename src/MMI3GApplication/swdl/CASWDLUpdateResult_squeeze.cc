/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fcheck-new */
/* asmtree-syms: _Z10hbListCopyI18CASWDLUpdateResultEvPT_PKS1_i=0x0865692c _ZN18CASWDLUpdateResultC1Ev=0x08656320 _ZN18CASWDLUpdateResultD1Ev=0x08656048 _ZN7CHBListI18CASWDLUpdateResultE7squeezeEv=0x0865745c _ZdaPv=0x0807e79c _Znaj=0x0807e760 */
#include "CASWDLUpdateResult.h"

template void CHBList<CASWDLUpdateResult>::squeeze();
