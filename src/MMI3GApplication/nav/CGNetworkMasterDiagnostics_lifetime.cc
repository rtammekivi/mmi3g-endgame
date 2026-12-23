/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN26CGNetworkMasterDiagnosticsC1EP20CHBMOSTDeviceFactory=0x08dd62f0 _ZN26CGNetworkMasterDiagnosticsD1Ev=0x08dd6448 _ZN26CGNetworkMasterDiagnosticsD0Ev=0x08dd63e8 _ZTV26CGNetworkMasterDiagnostics=0x09852a68 _ZN30CGNetworkMasterDiagnosticsStubC2Ev=0x08dedb3c _ZN30CGNetworkMasterDiagnosticsStubD2Ev=0x08dedb78 _ZN27CGNetworkMasterDiagListenerC2Ev=0x08def224 _ZN27CGNetworkMasterDiagListenerD2Ev=0x08def248 _ZdlPv=0x0807e414 */
#include "CGNetworkMasterDiagnostics.h"

CGNetworkMasterDiagnostics::CGNetworkMasterDiagnostics(CHBMOSTDeviceFactory *factory)
    : m_factory(factory), m_networkMaster(0)
{
    updateConfiguration(0);
    updateRegistry(0);
    updateDevices(0);
    updateRescan(0);
    updateMonitoring(0);
}

CGNetworkMasterDiagnostics::~CGNetworkMasterDiagnostics()
{
    disconnect();
}

void CGNetworkMasterDiagnostics::disconnect()
{
    if (m_networkMaster) {
        m_networkMaster->removeListener(this);
        m_networkMaster->release();
        m_networkMaster = 0;
    }
}
