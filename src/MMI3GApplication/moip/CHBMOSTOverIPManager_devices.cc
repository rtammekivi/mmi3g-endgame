/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN10CHBVersionC1Ett=0x08084d62 _ZN10CHBVersionD1Ev=0x08084da2 _ZN9CHBLoggerC1ERK9CHBStringi=0x08df1834 _ZN9CHBLoggerD1Ev=0x08df18ac _ZN12CMoipPayloadC1Ev=0x0807dd08 _ZN12CMoipPayloadC1ERKS_=0x0807d454 _ZN12CMoipPayloadD1Ev=0x0807d524 _ZN12CMoipMessageC1Ev=0x0808cd14 _ZN12CMoipMessageC1ERKS_=0x0808cd84 _ZN12CMoipMessageD1Ev=0x0808cdc0 __movstrSI12_i4=0x0804d180 _ZN12CMostAddressC1Eitii=0x08063ac0 _ZN12CMostAddressD1Ev=0x08063ade _ZN16CMostAddressListC1Ei=0x080631a4 _ZN16CMostAddressListD1Ev=0x08063174 _ZN15CMostAddressSetC1Ev=0x080631c8 _ZN15CMostAddressSetD1Ev=0x0806318c _ZN20CMoipResourceRequestC1ERKS_=0x08182eb4 _ZN16CMoipProxyDeviceC1EhhPvS0_=0x08df305c _ZN17CMoipRegistryLockD1Ev=0x08075598 */
#include "CHBMOSTOverIPManager.h"

extern const char s_removed[] __asm__("s_094032a4");
extern const char s_unknownLogDevice[] __asm__("s_094032b8");
extern const char s_logDeviceAdded[] __asm__("s_094032dc");
extern const char s_logDeviceExists[] __asm__("s_094032f0");
extern const char s_unknownDevice[] __asm__("s_09403304");
extern const char s_deviceAdded[] __asm__("s_09403328");
extern const char s_deviceExists[] __asm__("s_0940333c");
extern const char s_publicRegistry[] __asm__("s_09402d2c");
extern const char s_invalidDevices[] __asm__("s_09402d64");
extern const char s_newDevices[] __asm__("s_09402da8");

extern CHBMutex deviceMutex __asm__("d_09a7596c");
extern CHBMutex logDeviceMutex __asm__("d_09a75974");

enum { REGISTRY_UPDATED = 0x202 };
enum { UPDATE_REGISTRY = 0xc0000004, RESPONSE_REGISTRY_DELTA = 0x80000000 };
enum { CONFIG_NOT_OK, CONFIG_OK, CONFIG_INVALID, CONFIG_NEW };
enum { FBLOCK_NETWORK_MASTER = 2, FUNCTION_CONFIGURATION = 10, OPTYPE_STATUS = 12 };

class CMoipFblockRegistry {
public:
    CMoipProxyDevice *find(unsigned key) __asm__("FUN_08068f70");
    void add(unsigned key, CMoipProxyDevice *device) __asm__("FUN_080692e8");
};

CMoipFblockRegistry *fblockRegistry() __asm__("FUN_08182a58");
void *mostBus() __asm__("FUN_08182aa8");

class CMoipRegistryLock {
public:
    CMoipRegistryLock() : m_lock(current()) { enter(); }
    ~CMoipRegistryLock();

private:
    static int current() __asm__("FUN_0807543c");
    static void enter() __asm__("FUN_08182a78");

    int m_lock;
};

CMoipProxyDevice *CHBMOSTOverIPManager::createProxyDevice(unsigned char fblock, unsigned char instance, void *client, int options)
{
    if (options)
        hbAssertFailed(796, moipManagerFile);
    int key = fblock << 8 | instance;
    CMoipFblockRegistry *registry = fblockRegistry();
    CMoipProxyDevice *existing = registry->find(key);
    CMoipProxyDevice *device = existing;
    if (!existing) {
        CMoipRegistryLock lock;
        void *bus = mostBus();
        device = new CMoipProxyDevice(fblock, instance, client, bus);
        registry->add(key, device);
    } else {
        device->addClient(client);
    }
    return device;
}

CMoipMessage CHBMOSTOverIPManager::createRegistry(unsigned char kind, const CMostAddressList &devices)
{
    CMoipMessage message;
    if (kind > CONFIG_NEW) {
        hbAssertFailed(866, moipManagerFile);
        return message;
    }
    setByte(message.m_sourceHigh, 0);
    setByte(message.m_sourceLow, 0);
    setByte(message.m_fblock, FBLOCK_NETWORK_MASTER);
    setByte(message.m_instance, 1);
    setByte(message.m_functionHigh, FUNCTION_CONFIGURATION);
    setByte(message.m_functionLow, 0);
    setByte(message.m_opType, OPTYPE_STATUS);
    *static_cast<CMoipOutputStream *>(message.payload()) << kind;
    if (kind == CONFIG_INVALID || kind == CONFIG_NEW) {
        for (int i = 0; i < devices.count(); i++) {
            CMoipOutputStream *stream = message.payload();
            *stream << (unsigned short)devices.at(i).m_deviceId << (unsigned char)(devices.at(i).m_key >> 8)
                    << (unsigned char)devices.at(i).m_key;
        }
    }
    unsigned short length = message.m_payload.size();
    message.m_lengthHigh = length >> 8;
    message.m_lengthLow = length;
    return message;
}

CMoipMessage CHBMOSTOverIPManager::createRegistry(const CMostAddressList &devices)
{
    CMoipMessage message;
    setByte(message.m_sourceHigh, 0);
    setByte(message.m_sourceLow, 0);
    setByte(message.m_fblock, FBLOCK_NETWORK_MASTER);
    setByte(message.m_instance, 1);
    setByte(message.m_functionHigh, FUNCTION_CONFIGURATION);
    setByte(message.m_functionLow, 1);
    setByte(message.m_opType, OPTYPE_STATUS);
    for (int i = 0; i < devices.count(); i++) {
        unsigned short device = devices.at(i).m_deviceId;
        unsigned char fblock = devices.at(i).m_key >> 8;
        unsigned char instance = devices.at(i).m_key;
        CMoipOutputStream *stream = message.payload();
        *stream << device << fblock << instance;
        if (devices.at(i).m_key >> 8 == FBLOCK_NETWORK_MASTER)
            message.m_instance = devices.at(i).m_key;
    }
    unsigned short length = message.m_payload.size();
    message.m_lengthHigh = length >> 8;
    message.m_lengthLow = length;
    return message;
}

void CHBMOSTOverIPManager::onBrokerEvent(const CMostBrokerEvent &event)
{
    if (event.m_type == REGISTRY_UPDATED) {
        if (event.m_id == UPDATE_REGISTRY) {
            m_log.info(2, s_publicRegistry, m_port);
            m_transport.send(createRegistry(CONFIG_OK, CMostAddressList(0)));
            m_transport.send(createRegistry(m_broker->m_localDevices));
        } else if (event.m_id == RESPONSE_REGISTRY_DELTA) {
            if (m_broker->invalidDevices().count() > 0) {
                m_log.info(2, s_invalidDevices, m_port);
                CMoipMessage message = createRegistry(CONFIG_INVALID, m_broker->invalidDevices());
                m_transport.send(message);
            }
            if (m_broker->newDevices().count() > 0) {
                m_log.info(2, s_newDevices, m_port);
                CMoipMessage message = createRegistry(CONFIG_NEW, m_broker->newDevices());
                m_transport.send(message);
            }
        }
    }
}

void CHBMOSTOverIPManager::addProxyDevice(const CMoipDeviceEvent &event)
{
    unsigned short key = event.m_instance | event.m_fblock << 8;
    CMostAddress address(currentProcess(), key, 0, 1);
    m_pendingDevices.insert(address);
}

void CHBMOSTOverIPManager::addProxyLogDevice(const CMoipDeviceEvent &event)
{
    if (!findProxyLogDevice(event.m_fblock, event.m_instance)) {
        logDeviceMutex.lock();
        CMoipProxyLogDevice *device = createProxyLogDevice(event.m_fblock, event.m_instance, static_cast<CMoipLogDeviceListener *>(this), 0);
        if (!device)
            hbAssertFailed(247, moipManagerFile);
        else {
            device->setTransport(&m_transport);
            m_proxyLogDevices.insert(device->key(), device);
        }
        logDeviceMutex.unlock();
        m_log.info(3, s_logDeviceAdded, m_port, device->fblock(), device->instance());
    } else
        m_log.info(3, s_logDeviceExists, m_port, event.m_fblock, event.m_instance);
}

void CHBMOSTOverIPManager::addDevice(const CMoipDeviceEvent &event)
{
    switch (event.m_kind) {
    case MOIP_LOG_DEVICE:
        addProxyDevice(event);
        break;
    case MOIP_DEVICE:
        addProxyLogDevice(event);
        break;
    default:
        hbAssertFailed(273, moipManagerFile);
        break;
    }
}

void CHBMOSTOverIPManager::removeProxyDevice(const CMoipDeviceEvent &event)
{
    const unsigned char &fblock = event.m_fblock;
    const unsigned char &instance = event.m_instance;
    CMoipProxyDevice *device = findProxyDevice(fblock, instance);
    if (device) {
        device->removeClient(static_cast<CMoipDeviceListener *>(this));
        m_proxyDevices.remove(device->key());
        m_log.info(2, s_removed, m_port, device->fblock(), device->instance());
    } else {
        int fblockId = fblock;
        int instanceId = instance;
        m_log.info(3, s_unknownDevice, m_port, fblockId, instanceId);
    }
}

void CHBMOSTOverIPManager::removeProxyLogDevice(const CMoipDeviceEvent &event)
{
    const unsigned char &fblock = event.m_fblock;
    const unsigned char &instance = event.m_instance;
    CMoipProxyLogDevice *device = findProxyLogDevice(fblock, instance);
    if (device) {
        device->removeClient(static_cast<CMoipLogDeviceListener *>(this));
        m_proxyLogDevices.remove(device->key());
        m_log.info(2, s_removed, m_port, device->fblock(), device->instance());
    } else {
        int fblockId = fblock;
        int instanceId = instance;
        m_log.info(3, s_unknownLogDevice, m_port, fblockId, instanceId);
    }
}

void CHBMOSTOverIPManager::removeDevice(const CMoipDeviceEvent &event)
{
    switch (event.m_kind) {
    case MOIP_LOG_DEVICE:
        removeProxyDevice(event);
        break;
    case MOIP_DEVICE:
        removeProxyLogDevice(event);
        break;
    default:
        hbAssertFailed(322, moipManagerFile);
        break;
    }
}

void CHBMOSTOverIPManager::registrationComplete()
{
    m_transport.setActive(1);
    m_transport.setVersion(0);
    if (m_pendingDevices.count()) {
        m_broker->registerDevices(m_pendingDevices, 1);
        for (int i = 0; i < m_pendingDevices.count(); i++) {
            unsigned char instance = m_pendingDevices.at(i).m_key;
            unsigned char fblock = m_pendingDevices.at(i).m_key >> 8;
            if (!findProxyDevice(fblock, instance)) {
                deviceMutex.lock();
                unsigned char instance = m_pendingDevices.at(i).m_key;
                unsigned char fblock = m_pendingDevices.at(i).m_key >> 8;
                CMoipProxyDevice *device = createProxyDevice(fblock, instance, static_cast<CMoipDeviceListener *>(this), 0);
                if (!device)
                    hbAssertFailed(348, moipManagerFile);
                else {
                    device->setTransport(&m_transport);
                    m_proxyDevices.insert(device->key(), device);
                }
                deviceMutex.unlock();
                m_log.info(2, s_deviceAdded, m_port, device->fblock(), device->instance());
            } else {
                unsigned char fblock = m_pendingDevices.at(i).m_key >> 8;
                unsigned char instance = m_pendingDevices.at(i).m_key;
                m_log.info(3, s_deviceExists, m_port, fblock, instance);
            }
        }
        m_broker->requestLogDevices(static_cast<CMoipBrokerListener *>(this));
        m_pendingDevices.clear();
    }
    m_broker->setNotification(UPDATE_REGISTRY, static_cast<CMoipBrokerListener *>(this));
}

void CHBMOSTOverIPManager::onDevice(const CMoipDeviceEvent &event)
{
    switch (event.m_registration) {
    case MOIP_ADDED:
        addDevice(event);
        break;
    case MOIP_REMOVED:
        removeDevice(event);
        break;
    case MOIP_COMPLETE:
        registrationComplete();
        break;
    }
}
