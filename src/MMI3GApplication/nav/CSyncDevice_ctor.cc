/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV11CSyncDevice=0x0940dc70 _ZN11CSyncDeviceC1ERK17CSyncDeviceConfig=0x081cb2ac _ZN11CSyncDeviceC2ERK17CSyncDeviceConfig=0x081cb43c _ZN17CSyncDeviceClientC2EiRK17CSyncDeviceConfigi=0x081cbac4 _ZN12CSyncServiceC2EPKc=0x08de6ba4 _ZN13CSyncRequestsC1Ev=0x081c83dc _ZN16CSyncConnectionsC1Ev=0x081c9044 _ZN16CSyncPriorityMapC1Ev=0x081c90d8 _ZN15CSyncPrioritiesC1Ev=0x081c8d84 _ZN15CSyncPrioritiesD1Ev=0x081c4730 _ZN17CSyncPriorityListC1Ev=0x0810f770 _ZN17CSyncPriorityListD1Ev=0x08111b6c */
#include "CNavDeviceSourceSinkCtrl.h"

CSyncDevice::CSyncDevice(const CSyncDeviceConfig &config)
    : CSyncDeviceClient(config.id(), config, 0), CSyncService(config.proxy()), m_proxy(findSyncServiceProxy(config.proxy())), m_state(0), m_sources(config.sources())
{
    subscribe(0xc0000001, 1);
    for (int source = 0; source < m_sources.size(); source++) {
        m_priorities.insert(m_sources.keyAt(source), CSyncPriorities());
        for (unsigned priority = 0; priority < 4; priority++) {
            m_priorities.valueAt(source).append(CSyncPriorityList());
            for (unsigned state = 0; state < 5; state++)
                m_priorities.valueAt(source).at(priority).append(0);
        }
    }
}
