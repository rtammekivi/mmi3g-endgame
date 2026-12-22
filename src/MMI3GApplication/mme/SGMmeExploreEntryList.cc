/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN9CHBStringD1Ev=0x08077774 _Z10hbListCopyI17SGMmeExploreEntryEvPT_PKS1_i=0x083f0fd8 _ZN7CHBListI17SGMmeExploreEntryE7reserveEi=0x08f76258 */
#include "CHBList.h"
#include "CHBString.h"

struct SGMmeExploreEntry {
    int m_0;
    int m_4;
    CHBString name;
    int m_12;
    int m_16;
};

template void CHBList<SGMmeExploreEntry>::reserve(int n);
