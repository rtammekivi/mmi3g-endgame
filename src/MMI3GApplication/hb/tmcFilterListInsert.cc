/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN19CTmcSelectionFilterC1Ev=0x08e4a318 _ZN19CTmcSelectionFilterD1Ev=0x08e4a39c _Z10hbListCopyI19CTmcSelectionFilterEvPT_PKS1_i=0x081b1cc4 _ZN7CHBListI19CTmcSelectionFilterE6insertEiiPKS0_=0x081b1d70 */
#include "CHBList.h"
#include "../nav/CTMCTunerEventBroker.h"

template void CHBList<CTmcSelectionFilter>::insert(int index, int n, const CTmcSelectionFilter *values);
