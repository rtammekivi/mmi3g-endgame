/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN18CEngineeringAccessC2EP19CSPHPersistenceStub=0x08953b10 _ZN17CMlDeviceListenerC2Ev=0x09082478 _ZTV20CEngineeringAccessSd=0x096d0b18 _ZN20CEngineeringAccessSdC1EP19CSPHPersistenceStub=0x08923ba8 */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiSdConstructor __asm__("d_09d04360");
extern const char sProxyName[] __asm__("s_096d0b68");
extern const char sProxyNull[] __asm__("s_096d0b78");
extern const char sSourceFile[] __asm__("s_096d0bcc");

CEngineeringAccessSd::CEngineeringAccessSd(CSPHPersistenceStub *stub)
    : CEngineeringAccess(stub), m_deviceInfo(CMlDeviceInfo::getProxy(sProxyName)), m_deviceId(0)
{
    CHBTrace trace(&tiSdConstructor);
    if (!m_deviceInfo) {
        trace.error(sProxyNull);
        if (!m_deviceInfo)
            hbAssertFailed(74, sSourceFile);
    }
    setNotification();
}
