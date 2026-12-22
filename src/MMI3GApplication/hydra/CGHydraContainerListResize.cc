/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN7CHBListI17SGSingleContainerE7reserveEi=0x08c8a9b0 _ZN7CHBListI17SGSingleContainerE6resizeEiRKS0_=0x08c9f1d0 memcpy=0x08049910 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGHydraInterface.h"

template <> void CHBList<SGSingleContainer>::reserve(int n);
template void CHBList<SGSingleContainer>::resize(int n, const SGSingleContainer &fill);
