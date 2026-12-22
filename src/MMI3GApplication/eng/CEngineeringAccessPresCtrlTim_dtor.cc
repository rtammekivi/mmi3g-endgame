/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN30CEngineeringAccessPresCtrlBaseD2Ev=0x08953a78 _ZN20CSPHTIMTunerListenerD2Ev=0x091b95a0 _ZN31CSPHTIMTunerEngineeringListenerD2Ev=0x091bb264 _ZTV29CEngineeringAccessPresCtrlTim=0x096dd69c _ZN29CEngineeringAccessPresCtrlTimD1Ev=0x0893d6b4 _ZN29CEngineeringAccessPresCtrlTimD0Ev=0x0893d5fc */
#include "CEngineeringAccessPresCtrlTim.h"

extern const char *const sTimPresCtrl __asm__("d_09a503d8");

CEngineeringAccessPresCtrlTim::~CEngineeringAccessPresCtrlTim()
{
    unregisterNotifications();
    if (mSPHTIMTunerProxyPtr)
        CSPHTIMTunerProxy::releaseProxy(sTimPresCtrl);
    if (mSPHTIMTunerEngineeringProxyPtr)
        CSPHTIMTunerEngineeringProxy::releaseProxy(sTimPresCtrl);
}
