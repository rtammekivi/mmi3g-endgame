/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN26CIOCPresCtrlFotTemperatureD1Ev=0x0891cb68 _ZN26CIOCPresCtrlFotTemperatureD0Ev=0x0891caa4 _ZTV26CIOCPresCtrlFotTemperature=0x096cbccc _ZThn20_N26CIOCPresCtrlFotTemperatureD1Ev=0x0891cb5c _ZThn20_N26CIOCPresCtrlFotTemperatureD0Ev=0x0891ca98 _ZThn36_N26CIOCPresCtrlFotTemperatureD1Ev=0x0891cb50 _ZThn36_N26CIOCPresCtrlFotTemperatureD0Ev=0x0891ca8c _ZN18CHBClient_0876c280D2Ev=0x0876c2a4 _ZN13CLogDevClientD2Ev=0x080b43a4 _ZN18CIOCPresCtrlDeviceD2Ev=0x080753b4 _ZdlPv=0x0807e414 */
#include "CIOCPresCtrlFotTemperature.h"

extern const char onOffDeviceName[] __asm__("s_096cc2dc");

CIOCPresCtrlFotTemperature::~CIOCPresCtrlFotTemperature()
{
    m_boloMode->detach(this);
    CSGOnOffBroker::release(onOffDeviceName);
    m_device->access()->stop();
    m_device->access()->detach(this);
    m_device->detach(this);
}
