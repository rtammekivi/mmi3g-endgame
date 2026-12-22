/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN20CASWDLLogDeviceEntryC1Ev=0x0865b154 _Z10hbListCopyI20CASWDLLogDeviceEntryEvPT_PKS1_i=0x08648640 _ZN7CHBListI20CASWDLLogDeviceEntryE7reserveEi=0x08682f20 _ZN7CHBListIcE7squeezeEv=0x0869f46c _Z10hbListCopyIcEvPT_PKS0_i=0x08065a68 */
/* asmtree-syms: */
#pragma interface
#include "CHBList.h"

class CASWDLLogDeviceEntry {
public:
    CASWDLLogDeviceEntry();
    virtual ~CASWDLLogDeviceEntry();

private:
    int m_4[55];
};

template void CHBList<CASWDLLogDeviceEntry>::reserve(int n);
template void CHBList<char>::squeeze();
