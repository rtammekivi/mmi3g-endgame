/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN12CChannelListC1Ev=0x08085636 _ZN12CChannelListD1Ev=0x0808588c */
#include "CGGenLogDevCtrl.h"

extern const char deallocateNetText[] __asm__("d_09981010");
extern const char allocateNetText[] __asm__("d_09981054");

int CGGenLogDevCtrl::deallocateNetType(int net)
{
    CHBTrace trace(&generalCtrlInfo);
    int type = 2;
    switch (net) {
    case 1:
        type = 1;
        break;
    case 2:
        break;
    case 3:
        type = 3;
        break;
    default:
        trace.error(deallocateNetText, net, m_address);
        break;
    }
    return type;
}

int CGGenLogDevCtrl::allocateNetType(int net)
{
    CHBTrace trace(&generalCtrlInfo);
    int type = 2;
    switch (net) {
    case 1:
        type = 1;
        break;
    case 2:
        break;
    case 3:
        type = 3;
        break;
    default:
        trace.error(allocateNetText, net, m_address);
        break;
    }
    return type;
}
