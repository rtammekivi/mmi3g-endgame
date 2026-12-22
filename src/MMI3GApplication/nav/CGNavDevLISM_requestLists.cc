/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _Z10hbListCopyI17CGNavDevDetailGetEvPT_PKS1_i=0x08d9b92c _Z10hbListCopyI20CGNavDevTransformGetEvPT_PKS1_i=0x08d9bca0 _Z10hbListCopyI20CGNavDevValueListGetEvPT_PKS1_i=0x08d9addc _Z10hbListCopyI21CGNavDevValueCountGetEvPT_PKS1_i=0x08d9c014 _Z10hbListCopyI21CGNavDevValueSpellGetEvPT_PKS1_i=0x08d9b244 _Z10hbListCopyI28CGNavDevSelectionCriteriaGetEvPT_PKS1_i=0x08d9b5b8 _ZN17CGNavDevDetailGetC1Ev=0x08d8e76c _ZN20CGNavDevTransformGetC1Ev=0x08da47cc _ZN20CGNavDevValueListGetC1Ev=0x08da4218 _ZN21CGNavDevValueCountGetC1Ev=0x08da3694 _ZN21CGNavDevValueCountGetD1Ev=0x08da366c _ZN21CGNavDevValueSpellGetC1Ev=0x08da3c18 _ZN28CGNavDevSelectionCriteriaGetC1Ev=0x08da2f20 _ZN7CHBListI17CGNavDevDetailGetE6insertEiiPKS0_=0x08d9b9a8 _ZN7CHBListI20CGNavDevTransformGetE6insertEiiPKS0_=0x08d9bd1c _ZN7CHBListI20CGNavDevValueListGetE6insertEiiPKS0_=0x08d9ae58 _ZN7CHBListI21CGNavDevValueCountGetE6insertEiiPKS0_=0x08d9c090 _ZN7CHBListI21CGNavDevValueCountGetED1Ev=0x08d98eb8 _ZN7CHBListI21CGNavDevValueSpellGetE6insertEiiPKS0_=0x08d9b2c0 _ZN7CHBListI28CGNavDevSelectionCriteriaGetE6insertEiiPKS0_=0x08d9b634 _ZdaPv=0x0807e79c _Znaj=0x0807e760 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
#include "CGNavDevRGSM.h"
#include "CGNavDevSelectionCriteriaGet.h"
#include "CGNavDevTransformGet.h"
#include "CGNavDevValueCountGet.h"
#include "CGNavDevValueListGet.h"
#include "CGNavDevValueSpellGet.h"

template CHBList<CGNavDevValueCountGet>::~CHBList();
template void CHBList<CGNavDevDetailGet>::insert(int index, int n, const CGNavDevDetailGet *values);
template void CHBList<CGNavDevValueSpellGet>::insert(int index, int n, const CGNavDevValueSpellGet *values);
template void CHBList<CGNavDevTransformGet>::insert(int index, int n, const CGNavDevTransformGet *values);
template void CHBList<CGNavDevValueCountGet>::insert(int index, int n, const CGNavDevValueCountGet *values);
template void CHBList<CGNavDevValueListGet>::insert(int index, int n, const CGNavDevValueListGet *values);
template void CHBList<CGNavDevSelectionCriteriaGet>::insert(int index, int n, const CGNavDevSelectionCriteriaGet *values);
