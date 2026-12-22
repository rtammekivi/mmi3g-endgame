/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _Z10hbListCopyI30CGNavDevVicinityDescriptionGetEvPT_PKS1_i=0x08d92978 _ZN30CGNavDevVicinityDescriptionGetC1Ev=0x08da2b04 _ZN30CGNavDevVicinityDescriptionGetD1Ev=0x08da2a84 _ZN7CHBListI30CGNavDevVicinityDescriptionGetE6insertEiiPKS0_=0x08d929ec _ZN7CHBListI30CGNavDevVicinityDescriptionGetE6removeEii=0x08d927ec _ZN7CHBListI30CGNavDevVicinityDescriptionGetED1Ev=0x08d92084 _ZdaPv=0x0807e79c _Znaj=0x0807e760 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
#include "CGNavDevVicinityDescriptionGet.h"

template CHBList<CGNavDevVicinityDescriptionGet>::~CHBList();
template void CHBList<CGNavDevVicinityDescriptionGet>::insert(int index, int n, const CGNavDevVicinityDescriptionGet *values);
template void CHBList<CGNavDevVicinityDescriptionGet>::remove(int first, int last);
