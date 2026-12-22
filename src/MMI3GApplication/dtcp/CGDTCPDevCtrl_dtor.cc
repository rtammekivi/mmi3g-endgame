/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN13CGDTCPDevCtrlD1Ev=0x0843b6cc _ZN13CGDTCPDevCtrlD0Ev=0x0843b41c _ZTV13CGDTCPDevCtrl=0x09517cdc _ZN11CDTCPTimersD1Ev=0x08440b3c _ZN7CCKEMapD1Ev=0x08438bc0 _ZN12CDTCPJobListD1Ev=0x0805f374 _ZN7CAKEMapD1Ev=0x08438b80 _ZN10CLogDevMapD1Ev=0x08438af8 _ZN13CFBlockIdListD1Ev=0x0808588c _ZN19CDTCPConnectionListD1Ev=0x08437de4 _ZN20CDTCPSetupClientBaseD2Ev=0x0848c4c0 _ZN20CDTCPAudioClientBaseD2Ev=0x08f80c0c _ZN17CRegistryListenerD2Ev=0x0808addc _ZN18CDTCPAdminStubBaseD2Ev=0x0844e4c0 _ZN13CDTCPStubBaseD2Ev=0x08450324 _ZN11CDTCPObjectD2Ev=0x080753b4 */
#include "CGDTCPDevCtrl.h"

CGDTCPDevCtrl::~CGDTCPDevCtrl()
{
    while (m_logDevs.count() > 0) {
        delete m_logDevs.at(0).m_logDev;
        m_logDevs.remove(0);
    }
    while (m_authentications.count() > 0) {
        delete m_authentications.at(0).m_job;
        m_authentications.remove(0);
    }
    while (m_contentKeys.count() > 0) {
        delete m_contentKeys.at(0).m_job;
        m_contentKeys.remove(0);
    }
    while (m_jobs.count() > 0) {
        delete m_jobs[0];
        m_jobs.remove(0, 0);
    }
    if (m_config) {
        delete m_config;
        m_config = 0;
    }
}
