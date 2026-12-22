/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN10CHBVersionC1Ett=0x08084d62 _ZN10CHBVersionD1Ev=0x08084da2 _ZN9CHBLoggerC1ERK9CHBStringi=0x08df1834 _ZN9CHBLoggerD1Ev=0x08df18ac _ZN12CMoipPayloadC1Ev=0x0807dd08 _ZN12CMoipPayloadC1ERKS_=0x0807d454 _ZN12CMoipPayloadD1Ev=0x0807d524 _ZN12CMoipMessageC1Ev=0x0808cd14 _ZN12CMoipMessageC1ERKS_=0x0808cd84 _ZN12CMoipMessageD1Ev=0x0808cdc0 __movstrSI12_i4=0x0804d180 _ZN12CMostAddressC1Eitii=0x08063ac0 _ZN12CMostAddressD1Ev=0x08063ade _ZN16CMostAddressListC1Ei=0x080631a4 _ZN16CMostAddressListD1Ev=0x08063174 _ZN15CMostAddressSetC1Ev=0x080631c8 _ZN15CMostAddressSetD1Ev=0x0806318c _ZN20CMoipResourceRequestC1ERKS_=0x08182eb4 _ZN16CMoipProxyDeviceC1EhhPvS0_=0x08df305c */
#include "CHBMOSTOverIPManager.h"

extern const char s_compatible[] __asm__("s_09402ba4");
extern const char s_incompatible[] __asm__("s_09402bb0");
extern const char s_version[] __asm__("s_09402bc0");
extern const char s_logDeviceConnected[] __asm__("s_09402c0c");
extern const char s_logDeviceDisconnected[] __asm__("s_09402c28");
extern const char s_logDeviceInstances[] __asm__("s_09402c44");
extern const char s_logDeviceError[] __asm__("s_09402c60");
extern const char s_deviceActivated[] __asm__("s_09402c80");
extern const char s_deviceDeactivated[] __asm__("s_09402c9c");
extern const char s_deviceInstance[] __asm__("s_09402cb8");
extern const char s_deviceError[] __asm__("s_09402cd4");
extern const char s_noReceiver[] __asm__("s_0940323c");
extern const char s_receivers[] __asm__("s_09403280");
extern const char s_devicesRemoved[] __asm__("s_09403350");
extern const char s_logDevicesRemoved[] __asm__("s_09403370");
extern const char s_navigation[] __asm__("s_094030cc");

extern const CHBVersion moipVersion __asm__("d_09a75964");

enum { LOG_DEVICE_CONNECTED = 11, LOG_DEVICE_DISCONNECTED, LOG_DEVICE_INSTANCES, LOG_DEVICE_ERROR };
enum { DEVICE_ACTIVATED = 12, DEVICE_DEACTIVATED, DEVICE_INSTANCE, DEVICE_ERROR };
enum { UPDATE_REGISTRY = 0xc0000004 };

static inline int makeKey(unsigned char low, unsigned char high)
{
    return low | high << 8;
}

void CHBMOSTOverIPManager::onVersion(const CMoipVersionEvent &event)
{
    int compatible = moipVersion.isCompatible(CHBVersion(event.m_major, event.m_minor));
    int major = event.m_major;
    int minor = event.m_minor;
    m_log.info(2, s_version, m_port, major, minor, moipVersion.major(), moipVersion.minor(),
               compatible ? s_compatible : s_incompatible);
}

void CHBMOSTOverIPManager::onState(const CMoipStateEvent &event)
{
    switch (event.m_state) {
    case 2:
        queryShutdown(event.m_parameter);
        break;
    case 6:
        executeShutdown(event.m_parameter);
        break;
    case 4:
        cancelShutdown(event.m_parameter);
        break;
    case 1:
        m_transport.sendState(1);
        break;
    case 5:
        m_transport.sendState(5);
        break;
    case 3:
        m_transport.sendState(3);
        break;
    }
}

void CHBMOSTOverIPManager::onLogDeviceEvent(const CMostStateEvent &event)
{
    switch (event.m_type) {
    case LOG_DEVICE_CONNECTED:
        m_log.info(3, s_logDeviceConnected, m_port, event.m_device);
        break;
    case LOG_DEVICE_DISCONNECTED:
        m_log.info(3, s_logDeviceDisconnected, m_port, event.m_device);
        break;
    case LOG_DEVICE_INSTANCES:
        m_log.info(3, s_logDeviceInstances, m_port, event.m_device);
        break;
    case LOG_DEVICE_ERROR:
        m_log.error(1, s_logDeviceError, m_port, event.m_device);
        break;
    }
}

void CHBMOSTOverIPManager::onDeviceEvent(const CMostStateEvent &event)
{
    switch (event.m_type) {
    case DEVICE_ACTIVATED:
        m_log.info(3, s_deviceActivated, m_port, event.m_device);
        break;
    case DEVICE_DEACTIVATED:
        m_log.info(3, s_deviceDeactivated, m_port, event.m_device);
        break;
    case DEVICE_INSTANCE:
        m_log.info(3, s_deviceInstance, m_port, event.m_device);
        break;
    case DEVICE_ERROR:
        m_log.error(1, s_deviceError, m_port, event.m_device);
        break;
    }
}

void CHBMOSTOverIPManager::onMessage(const CMoipMessageEvent &event)
{
    int processed = 0;
    const CMoipMessage &message = event.m_message;
    unsigned char fblock = message.m_fblock;
    unsigned char instance = message.m_instance;
    CMoipProxyDevice *device = findProxyDevice(fblock, instance);
    if (device)
        processed = device->processMessage(message);
    CMoipProxyLogDevice *logDevice = findProxyLogDevice(fblock, instance);
    if (logDevice)
        processed = logDevice->processMessage(message);
    if (!processed) {
        m_log.warning(2, s_noReceiver, m_port, makeKey(message.m_instance, message.m_fblock),
                      makeKey(message.m_functionLow, message.m_functionHigh));
        m_log.warning(2, s_receivers, m_port, device, logDevice);
    }
}

void CHBMOSTOverIPManager::onConnection(const CMoipConnectionEvent &event)
{
    switch (event.m_state) {
    case 2:
    case 3:
        disconnect();
        break;
    }
}

void CHBMOSTOverIPManager::onEvent(const CMoipEvent &event)
{
    switch (event.m_type) {
    case MOIP_EVENT_DEVICE:
        onDevice((const CMoipDeviceEvent &)event);
        break;
    case MOIP_EVENT_VERSION:
        onVersion((const CMoipVersionEvent &)event);
        break;
    case MOIP_EVENT_CONNECTION:
        onConnection((const CMoipConnectionEvent &)event);
        break;
    case MOIP_EVENT_MESSAGE:
        onMessage((const CMoipMessageEvent &)event);
        break;
    case MOIP_EVENT_ROUTING:
        onRouting((const CMoipRoutingEvent &)event);
        break;
    case MOIP_EVENT_STATE:
        onState((const CMoipStateEvent &)event);
        break;
    }
}

void CHBMOSTOverIPManager::disconnect()
{
    m_broker->removeNotification(UPDATE_REGISTRY, static_cast<CMoipBrokerListener *>(this));
    CMostAddressSet devices;
    int i;
    for (i = m_proxyDevices.count(); --i >= 0;)
        devices.insert(CMostAddress(currentProcess(), m_proxyDevices.at(i).m_device->key(), 0, 1));
    m_broker->unregisterDevices(devices, 0);
    for (i = m_proxyDevices.count(); --i >= 0;)
        m_proxyDevices.at(i).m_device->removeClient(static_cast<CMoipDeviceListener *>(this));
    m_proxyDevices.clear();
    m_log.info(2, s_devicesRemoved, m_port);
    for (i = m_proxyLogDevices.count(); --i >= 0;)
        m_proxyLogDevices.at(i).m_device->removeClient(static_cast<CMoipLogDeviceListener *>(this));
    m_proxyLogDevices.clear();
    m_log.info(2, s_logDevicesRemoved, m_port);
    m_pendingDevices.clear();
    m_subSystem->disconnect(static_cast<CMoipSubSystemListener *>(this), s_navigation);
}
