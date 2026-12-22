/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN18CEngineeringAccessC2EP19CSPHPersistenceStub=0x08953b10 _ZN12CDabListenerC2Ev=0x0916b270 _ZN17CDabTunerListenerC2Ev=0x0916f870 _ZTV21CEngineeringAccessDab=0x096d5894 _ZN21CEngineeringAccessDabC1EP19CSPHPersistenceStub=0x0892bce0 */
#include "CEngineeringAccess.h"

extern const char *proxyName __asm__("d_09a50364");
extern const char *proxyNullText __asm__("d_09a50368");
extern const CHBTraceInfo tiDabConstructor __asm__("d_09d04570");
extern const char sProxyNull[] __asm__("s_096d5960");
extern const char sEngineeringProxyNull[] __asm__("s_096d596c");

CEngineeringAccessDab::CEngineeringAccessDab(CSPHPersistenceStub *stub)
    : CEngineeringAccess(stub), m_client(CDabClient::getProxy(proxyName)), m_tuner(CDabTuner::getProxy(proxyName)), m_ensembleSelected(0), m_indexSelected(0),
      m_service(-1), m_serviceMask(0)
{
    CHBTrace trace(&tiDabConstructor);
    if (!m_client)
        trace.error(sProxyNull, proxyName, proxyNullText);
    if (!m_tuner)
        trace.error(sEngineeringProxyNull, proxyName, proxyNullText);
    setNotification();
}
