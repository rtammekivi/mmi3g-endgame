/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN7CHBListI24CGNavDevDetailGetCommandE6insertEiiPKS0_=0x08d6ad38 _Z10hbListCopyI24CGNavDevDetailGetCommandEvPT_PKS1_i=0x08d6acc4 _ZN24CGNavDevDetailGetCommandC1Ev=0x08d8d78c _Znaj=0x0807e760 _ZdaPv=0x0807e79c */
#include "CGNavDevRTv2SM.h"

template <> void hbListCopy(CGNavDevDetailGetCommand *destination, const CGNavDevDetailGetCommand *source, int amount);

template void CHBList<CGNavDevDetailGetCommand>::insert(int index, int amount, const CGNavDevDetailGetCommand *values);
