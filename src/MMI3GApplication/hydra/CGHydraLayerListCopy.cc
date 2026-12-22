/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN13CHBStringListC1Ev=0x080642b0 _ZN13CHBStringListC1ERKS_=0x0806c508 _ZN13CHBStringListD1Ev=0x0804d4b0 _Z10hbListCopyI11CGLayerInfoEvPT_PKS1_i=0x080b1240 _ZN7CHBListI11CGLayerInfoEC1ERKS1_=0x08c88c90 _ZN7CHBListI11CGLayerInfoED1Ev=0x08c87b54 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGHydraInterface.h"

template <> void hbListCopy(CGLayerInfo *to, const CGLayerInfo *from, int n);
template CHBList<CGLayerInfo>::CHBList(const CHBList<CGLayerInfo> &other);
