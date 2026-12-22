/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN20CASWDLLogDeviceEntryC1Ev=0x0865b154 _Z10hbListCopyI20CASWDLLogDeviceEntryEvPT_PKS1_i=0x08648640 _ZN7CHBListI20CASWDLLogDeviceEntryE7reserveEi=0x08682f20 _ZN7CHBListIcE7squeezeEv=0x0869f46c _Z10hbListCopyIcEvPT_PKS0_i=0x08065a68 _ZN19CASWDLStartAppEntryC1Ev=0x086c9bfc _ZN19CASWDLStartAppEntryD1Ev=0x08609ae0 _Z10hbListCopyI19CASWDLStartAppEntryEvPT_PKS1_i=0x086ca7bc _ZN7CHBListI19CASWDLStartAppEntryE7reserveEi=0x086ca9dc _ZN7CHBListI19CASWDLStartAppEntryE7squeezeEv=0x086ca9dc */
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
class CASWDLStartAppEntry {
public:
    CASWDLStartAppEntry();
    ~CASWDLStartAppEntry();

private:
    int m_0[8];
};

template void CHBList<CASWDLStartAppEntry>::squeeze();
template void CHBList<char>::squeeze();
