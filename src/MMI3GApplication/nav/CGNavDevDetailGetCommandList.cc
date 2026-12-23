/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN7CHBListI24CGNavDevDetailGetCommandE6removeEii=0x08d69d94 */
#include "CGNavDevRTv2SM.h"

template void CHBList<CGNavDevDetailGetCommand>::remove(int first, int last);
