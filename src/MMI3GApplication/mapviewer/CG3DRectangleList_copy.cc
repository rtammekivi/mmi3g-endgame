/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZN13CG3DRectangleC1Ev=0x08d0b728 _Z10hbListCopyI13CG3DRectangleEvPT_PKS1_i=0x08d0c10c _ZN7CHBListI13CG3DRectangleEC1ERKS1_=0x09313e28 */
#include "CG3DRectangleSet.h"

template <> void hbListCopy(CG3DRectangle *dst, const CG3DRectangle *src, int n);
template CG3DRectangleList::CHBList(const CG3DRectangleList &other);
