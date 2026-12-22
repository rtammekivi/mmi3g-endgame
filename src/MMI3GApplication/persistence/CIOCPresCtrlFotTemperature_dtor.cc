/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN26CIOCPresCtrlFotTemperatureD1Ev=0x0891cb68 _ZN26CIOCPresCtrlFotTemperatureD0Ev=0x0891caa4 _ZTV26CIOCPresCtrlFotTemperature=0x096cbccc _ZThn20_N26CIOCPresCtrlFotTemperatureD1Ev=0x0891cb5c _ZThn20_N26CIOCPresCtrlFotTemperatureD0Ev=0x0891ca98 _ZThn36_N26CIOCPresCtrlFotTemperatureD1Ev=0x0891cb50 _ZThn36_N26CIOCPresCtrlFotTemperatureD0Ev=0x0891ca8c _ZN18CHBClient_0876c280D2Ev=0x0876c2a4 _ZN13CLogDevClientD2Ev=0x080b43a4 _ZN18CIOCPresCtrlDeviceD2Ev=0x080753b4 _ZdlPv=0x0807e414 */
#pragma interface

#include "CIOCPresCtrlDevices.h"
#include "CSGOnOffClientBase.h"

extern const char onOffDeviceName[] __asm__("s_096cc2dc");

class CSGOnOffBroker {
public:
    static void release(const char *name) __asm__("FUN_0876b6b0");
};

class CFotTemperatureAccess {
public:
    int stop() __asm__("FUN_08c5d4d0");
    void detach(CLogDevClient *client) __asm__("FUN_08c6e32c");
};

class CFotTemperatureDevice {
public:
    CFotTemperatureAccess *access() __asm__("FUN_08754e54");
    void detach(CLogDevClient *client) __asm__("FUN_08c6f068");
};

class CIOCPresCtrlFotTemperature : public CIOCPresCtrlDevice, public CLogDevClient, public CHBClient_0876c280 {
public:
    virtual ~CIOCPresCtrlFotTemperature();
    virtual void requestReadArray(const long long &key);
    virtual void onEvent();
    virtual void onMessage(CHBMessage *message);

private:
    CSPHPersistenceStub *m_stub;
    CFotTemperatureDevice *m_device;
    CSGOnOffClientBaseBroker *m_onOff;
};

CIOCPresCtrlFotTemperature::~CIOCPresCtrlFotTemperature()
{
    m_onOff->detach(this);
    CSGOnOffBroker::release(onOffDeviceName);
    m_device->access()->stop();
    m_device->access()->detach(this);
    m_device->detach(this);
}
