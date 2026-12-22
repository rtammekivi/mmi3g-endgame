/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN25CGNavRouteMemoryContainerC1Ev=0x08158788 _ZN25CGNavRouteMemoryContainerC1ERKS_=0x08158928 _ZN25CGNavRouteMemoryContainerD1Ev=0x08153c24 _Z10hbListCopyI25CGNavRouteMemoryContainerEvPT_PKS1_i=0x08155220 _ZN7CHBListI25CGNavRouteMemoryContainerEC1ERKS1_=0x08159954 _ZN7CHBListI25CGNavRouteMemoryContainerE6removeEii=0x0815b6b4 _ZN7CHBListI25CGNavRouteMemoryContainerE6insertEiiPKS0_=0x0815c6c4 */
#include "CGNavRouteMemory.h"
#include "CHBList.h"

template CHBList<CGNavRouteMemoryContainer>::CHBList(const CHBList &other);
