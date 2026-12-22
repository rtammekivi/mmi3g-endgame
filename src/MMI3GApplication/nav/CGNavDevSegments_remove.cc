/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN7CHBListI14CGRouteSegmentE6removeEii=0x08d8d85c */
#include "CHBList.h"
#include "CGRouteSegment.h"

template void CHBList<CGRouteSegment>::remove(int first, int last);
