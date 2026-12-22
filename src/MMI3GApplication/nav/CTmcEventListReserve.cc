/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN12CTmcEventRowC1Ev=0x080f454c _Z10hbListCopyI12CTmcEventRowEvPT_PKS1_i=0x080ddfac _ZN7CHBListI12CTmcEventRowE7reserveEi=0x080ed000 */
#include "CHBList.h"

#pragma interface

class CTmcEventRow {
public:
    CTmcEventRow();
    virtual ~CTmcEventRow();

private:
    int m_4[45];
};

template void CHBList<CTmcEventRow>::reserve(int n);
