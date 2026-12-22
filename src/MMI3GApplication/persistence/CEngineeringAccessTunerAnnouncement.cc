/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN18CEngineeringAccessC2EP19CSPHPersistenceStub=0x08953b10 _ZN26CTunerAnnouncementListenerC2Ev=0x091be1e0 _ZTV35CEngineeringAccessTunerAnnouncement=0x096cdfbc _ZN35CEngineeringAccessTunerAnnouncementC1EP19CSPHPersistenceStub=0x0891f3e0 */
#include "CEngineeringAccess.h"

extern const char *proxyName __asm__("d_09a5034c");
extern const CHBTraceInfo tiTunerConstructor __asm__("d_09d0421c");
extern const char sProxyNull[] __asm__("s_096ce070");

CEngineeringAccessTunerAnnouncement::CEngineeringAccessTunerAnnouncement(CSPHPersistenceStub *stub)
    : CEngineeringAccess(stub), m_tuner(CTunerAnnouncement::getProxy(proxyName)), m_mask(0)
{
    CHBTrace trace(&tiTunerConstructor);
    if (!m_tuner)
        trace.error(sProxyNull);
    setNotification();
}
