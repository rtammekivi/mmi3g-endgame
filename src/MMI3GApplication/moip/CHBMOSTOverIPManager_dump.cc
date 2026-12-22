/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN10CHBVersionC1Ett=0x08084d62 _ZN10CHBVersionD1Ev=0x08084da2 _ZN9CHBLoggerC1ERK9CHBStringi=0x08df1834 _ZN9CHBLoggerD1Ev=0x08df18ac _ZN12CMoipPayloadC1Ev=0x0807dd08 _ZN12CMoipPayloadC1ERKS_=0x0807d454 _ZN12CMoipPayloadD1Ev=0x0807d524 _ZN12CMoipMessageC1Ev=0x0808cd14 _ZN12CMoipMessageC1ERKS_=0x0808cd84 _ZN12CMoipMessageD1Ev=0x0808cdc0 __movstrSI12_i4=0x0804d180 _ZN12CMostAddressC1Eitii=0x08063ac0 _ZN12CMostAddressD1Ev=0x08063ade _ZN16CMostAddressListC1Ei=0x080631a4 _ZN16CMostAddressListD1Ev=0x08063174 _ZN15CMostAddressSetC1Ev=0x080631c8 _ZN15CMostAddressSetD1Ev=0x0806318c _ZN20CMoipResourceRequestC1ERKS_=0x08182eb4 _ZN16CMoipProxyDeviceC1EhhPvS0_=0x08df305c */
#include "CHBMOSTOverIPManager.h"

extern const char s_localDevice[] __asm__("s_09402d10");
extern const char s_proxyDevice[] __asm__("s_09402de8");
extern const char s_proxyLogDevice[] __asm__("s_09402e08");
extern const char s_localLogDevice[] __asm__("s_0940300c");

struct CHBDebugFunction;
struct CHBDebugValue;
void setDebugValue(CHBDebugFunction *function, CHBDebugValue *value, int count) __asm__("FUN_0807c330");

extern CHBDebugFunction dumpLogDevicesFunction __asm__("d_09a759b4");
extern CHBDebugValue logDeviceCount __asm__("d_09a759ac");
extern CHBDebugFunction dumpDevicesFunction __asm__("d_09a759d8");
extern CHBDebugValue deviceCount __asm__("d_09a759d0");
extern CHBDebugFunction dumpProxyDevicesFunction __asm__("d_09a759fc");
extern CHBDebugValue proxyDeviceCount __asm__("d_09a759f4");
extern CHBDebugFunction dumpProxyLogDevicesFunction __asm__("d_09a75a20");
extern CHBDebugValue proxyLogDeviceCount __asm__("d_09a75a18");

enum { REGISTRY_VALID = 2 };

CHBMOSTOverIPManager *CHBMOSTOverIPManager::find(unsigned short port)
{
    int count = moipManagerList.count();
    for (int i = 0; i < count; i++)
        if (moipManagerList.at(i).m_port == port)
            return moipManagerList.at(i).m_manager;
    return 0;
}

int CHBMOSTOverIPManager::dumpDevices(int port)
{
    int result = 0;
    CHBTrace trace(&moipTrace);
    CHBMOSTOverIPManager *manager = find(port);
    if (manager) {
        int count = 0;
        CMostServiceBroker *broker = manager->m_broker;
        CMostAddressList &devices = broker->m_devices;
        if (broker->m_devicesState == REGISTRY_VALID) {
            for (unsigned short i = 0; i < devices.count(); i++) {
                const CMostAddress &device = devices.at(i);
                trace.info(s_localDevice, device.m_key, device.m_tid);
            }
            count = devices.count();
        } else
            result = -1;
        setDebugValue(&dumpDevicesFunction, &deviceCount, count);
    }
    return result;
}

int CHBMOSTOverIPManager::dumpLogDevices(int port)
{
    int result = 0;
    CHBTrace trace(&moipTrace);
    CHBMOSTOverIPManager *manager = find(port);
    if (manager) {
        int count = 0;
        CMostServiceBroker *broker = manager->m_broker;
        CMostLogDeviceList &devices = broker->m_logDevices;
        if (broker->m_logDevicesState == REGISTRY_VALID) {
            for (unsigned short i = 0; i < devices.count(); i++) {
                const CMostLogDevice &device = devices.at(i);
                trace.info(s_localLogDevice, device.m_key, device.m_tid);
            }
            count = devices.count();
        } else
            result = -1;
        setDebugValue(&dumpLogDevicesFunction, &logDeviceCount, count);
    }
    return result;
}

int CHBMOSTOverIPManager::dumpProxyDevices(int port)
{
    CHBTrace trace(&moipTrace);
    CHBMOSTOverIPManager *manager = find(port);
    if (manager) {
        for (unsigned short i = 0; i < manager->m_proxyDevices.count(); i++)
            trace.info(s_proxyDevice, port, manager->m_proxyDevices.at(i).m_device->key());
        setDebugValue(&dumpProxyDevicesFunction, &proxyDeviceCount, manager->m_proxyDevices.count());
    }
    return 0;
}

int CHBMOSTOverIPManager::dumpProxyLogDevices(int port)
{
    CHBTrace trace(&moipTrace);
    CHBMOSTOverIPManager *manager = find(port);
    if (manager) {
        for (unsigned short i = 0; i < manager->m_proxyLogDevices.count(); i++) {
            const CMoipProxyLogDevice *device = manager->m_proxyLogDevices.at(i).m_device;
            trace.info(s_proxyLogDevice, port, device->key(), device->tid());
        }
        setDebugValue(&dumpProxyLogDevicesFunction, &proxyLogDeviceCount, manager->m_proxyLogDevices.count());
    }
    return 0;
}

int CHBMOSTOverIPManager::dumpAll()
{
    CHBTrace trace(&moipTrace);
    CMoipManagerList *managers = moipManagers();
    int count = managers->count();
    if (count > 0) {
        dumpDevices(managers->at(0).m_port);
        dumpLogDevices(managers->at(0).m_port);
    }
    int i;
    for (i = 0; i < count; i++)
        dumpProxyDevices(managers->at(i).m_port);
    for (i = 0; i < count; i++)
        dumpProxyLogDevices(managers->at(i).m_port);
    return count;
}
