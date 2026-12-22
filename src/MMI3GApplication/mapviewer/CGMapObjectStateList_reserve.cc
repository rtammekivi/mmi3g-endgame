/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Z10hbListCopyI16CGMapObjectStateEvPT_PKS1_i=0x081243f0 _ZN7CHBListI16CGMapObjectStateE7reserveEi=0x08d32538 */
#include "CHBList.h"
#include "CGMap2DCtrl.h"
#include "CGMapRestriction.h"

template <> void hbListCopy(CGMapObjectState *dst, const CGMapObjectState *src, int n);

template void CHBList<CGMapObjectState>::reserve(int n);
