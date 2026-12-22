/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN18CEngineeringAccessC2EP19CSPHPersistenceStub=0x08953b10 _ZN18CUsbDeviceListenerC2Ev=0x09082d4c _ZN19CUsbControlListenerC2Ev=0x089be8c8 _ZTV21CEngineeringAccessUsb=0x096d16dc _ZN21CEngineeringAccessUsbC1EP19CSPHPersistenceStub=0x08924d54 _ZN10CUsbDeviceC1Ev=0x085f97b4 */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiUsbConstructor __asm__("d_09d043b4");
extern const char sDeviceInfoName[] __asm__("s_096d1764");
extern const char sDeviceControlName[] __asm__("s_096d1774");
extern const char sProxyNull[] __asm__("s_096d1784");
extern const char sSourceFile[] __asm__("s_096d1740");

CEngineeringAccessUsb::CEngineeringAccessUsb(CSPHPersistenceStub *stub)
    : CEngineeringAccess(stub), m_deviceInfo(CUsbDeviceInfo::getProxy(sDeviceInfoName)),
      m_deviceControl(CUsbDeviceControl::getProxy(sDeviceControlName))
{
    CHBTrace trace(&tiUsbConstructor);
    if (!m_deviceInfo)
        trace.error(sProxyNull);
    if (!m_deviceInfo)
        hbAssertFailed(67, sSourceFile);
    if (!m_deviceControl)
        trace.error(sProxyNull);
    if (!m_deviceControl)
        hbAssertFailed(73, sSourceFile);
    m_device.m_port = 1;
    m_device.m_number = 0;
    m_previousDevice.m_port = 0xff;
    m_previousDevice.m_number = 0xff;
    m_deviceControl->attach(0xc0000003, this);
}
