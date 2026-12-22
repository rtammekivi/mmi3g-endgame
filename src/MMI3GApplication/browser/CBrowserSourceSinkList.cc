/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Z10hbListCopyI16CSourceSinkEntryEvPT_PKS1_i=0x0838bd24 _ZN7CHBListI16CSourceSinkEntryE7reserveEi=0x0839220c _ZdaPv=0x0807e79c _Znaj=0x0807e760 */
#include "CHBList.h"

struct CSourceSinkEntry {
    int m_values[4];
};

template void CHBList<CSourceSinkEntry>::reserve(int n);
