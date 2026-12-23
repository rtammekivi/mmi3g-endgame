/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZN16CGTextureCornersC1Ev=0x092afcc8 _Z10hbListCopyI16CGTextureCornersEvPT_PKS1_i=0x092b010c _ZN7CHBListI16CGTextureCornersEC1ERKS1_=0x092b017c */
#include "CGTextureCorners.h"

template <> void hbListCopy(CGTextureCorners *to, const CGTextureCorners *from, int count);

template CHBList<CGTextureCorners>::CHBList(const CHBList &other);
