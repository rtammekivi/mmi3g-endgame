/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN11CDTCPObjectC2Ev=0x08075388 _ZN13CDTCPStubBaseC2Ev=0x084502e4 _ZN18CDTCPAdminStubBaseC2Ev=0x0844e494 _ZN17CRegistryListenerC2Ev=0x0808adb8 _ZN20CDTCPAudioClientBaseC2EPv=0x08f80ba0 _ZN20CDTCPSetupClientBaseC2EPv=0x0848c454 _ZN19CDTCPConnectionListC1Ev=0x08436f6c _ZN10CLogDevMapC1Ev=0x08438b50 _ZN7CAKEMapC1Ev=0x0843932c _ZN12CDTCPJobListC1Ev=0x08437e0c _ZN7CCKEMapC1Ev=0x084393c8 _ZN11CDTCPTimersC1EP11CDTCPConfig=0x084409f0 _ZTV13CGDTCPDevCtrl=0x09517cdc _ZTV19CDTCPLogDevListener=0x0951801c _ZN13CGDTCPDevCtrlC1EP13CDTCPServices=0x084393e0 */
#include "CGDTCPDevCtrl.h"

CGDTCPDevCtrl::CGDTCPDevCtrl(CDTCPServices *services)
    : CDTCPAudioClientBase(services->audioManagementService()), CDTCPSetupClientBase(services->setupService()),
      m_registryReady(1), m_registry(createRegistryProxy(services->registryService())),
      m_ignoredFBlocks(services->ignoredFBlocks()), m_nextHandle(0), m_config(services->config()), m_timers(m_config),
      m_isRestricted(services->isRestricted())
{
    m_registry->request(REGISTRY_CHANGED, this);
}
