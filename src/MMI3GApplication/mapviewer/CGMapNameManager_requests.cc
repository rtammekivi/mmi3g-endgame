/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN21SGMapSelectionRequestC1Ev=0x092866e0 _ZN7CHBListI21SGMapSelectionRequestE6insertEiiPKS0_=0x0928fa10 _ZN7CHBListI21SGMapSelectionRequestE6removeEii=0x0928c038 _Z10hbListCopyI21SGMapSelectionRequestEvPT_PKS1_i=0x0928f994 _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 */
#define CGMAPSELECTIONREQUEST_LISTS
#define MAPNAME_FILE "s_099fe000"
#include "CGMapNameManager.h"

template void CHBList<SGMapSelectionRequest>::insert(int index, int n, const SGMapSelectionRequest *values);
template void CHBList<SGMapSelectionRequest>::remove(int first, int last);
