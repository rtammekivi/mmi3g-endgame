/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN7CHBListI9WaveEntryE7reserveEi=0x091d2150 _Z10hbListCopyI9WaveEntryEvPT_PKS1_i=0x08896ec0 */
#include "CHBList.h"

struct WaveEntry {
    int m_0[2];
};

template void CHBList<WaveEntry>::reserve(int n);
