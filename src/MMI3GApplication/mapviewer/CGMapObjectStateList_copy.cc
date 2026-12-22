/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Z10hbListCopyI16CGMapObjectStateEvPT_PKS1_i=0x081243f0 _ZN7CHBListI16CGMapObjectStateEC1ERKS1_=0x08d2c808 */
#include "CHBList.h"
#include "CGMap2DCtrl.h"
#include "CGMapRestriction.h"

template <> void hbListCopy(CGMapObjectState *dst, const CGMapObjectState *src, int n);

template CHBList<CGMapObjectState>::CHBList(const CHBList<CGMapObjectState> &other);
