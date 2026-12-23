/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls */
/* asmtree-syms: _Znaj=0x0807e760 _ZN13CGSurfaceAreaC1ERKS_=0x08121ba0 _ZN13CGSurfaceAreaC1Ev=0x080bbd60 _Z10hbListCopyI13CGSurfaceAreaEvPT_PKS1_i=0x09325a68 _ZN7CHBListI13CGSurfaceAreaEC1ERKS1_=0x093602b4 */
#include "CGSurfaceTexManager.h"

template <> void hbListCopy(CGSurfaceArea *dst, const CGSurfaceArea *src, int n);

template CGSurfaceAreaList::CHBList(const CGSurfaceAreaList &other);
