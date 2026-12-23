/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CHBLogDevKeyC1ERKtRKP13CHBLogDevBase=0x08065ab0 _ZN12CHBLogDevKeyD1Ev=0x08065ac6 _ZN13CHBMOSTDeviceC1Ettti=0x08063ac0 _ZN13CHBMOSTDeviceD1Ev=0x08063ade _ZN15CHBLogFuncEventC1Eitti=0x0808e760 _ZN15CHBLogFuncEventD1Ev=0x0808e7ba */
#include "CHBLogDevAdmin.h"

template <> void CHBList<unsigned char>::resize(int n, const unsigned char &fill) __asm__("FUN_08066840");
template <> void CHBList<unsigned char>::append(const unsigned char &value) __asm__("FUN_08066ae0");

extern const char registeredTwice[] __asm__("s_093d39cc");

#define HB_CHECK(condition, line) ((condition) ? true : (hbAssertFailed(line, logDevAdminFile), false))

void CHBLogDevAdmin::disconnectLocal(const CHBMOSTDevices &devices)
{
    int i = 0;
    int j = 0;
    while (devices.count() > i && m_registry.m_localDevs.count() > j) {
        unsigned short address = devices.at(i).address();
        int current = j;
        if (address == m_registry.m_localDevs.at(j).address()) {
            if (m_registry.m_localDevs.at(j).m_device == 0) {
                hbAssertFailed(271, logDevAdminFile);
            } else {
                j++;
                m_registry.m_localDevs.at(current).m_device->disconnect();
            }
        } else if (devices.at(i).address() > m_registry.m_localDevs.at(j).address()) {
            j++;
        } else {
            i++;
        }
    }
}

void CHBLogDevAdmin::connectLocal(const CHBMOSTDevices &devices)
{
    int j = 0;
    int i = 0;
    while (devices.count() > i && m_registry.m_localDevs.count() > j) {
        unsigned short address = devices.at(i).address();
        int current = j;
        if (address == m_registry.m_localDevs.at(j).address()) {
            if (m_registry.m_localDevs.at(j).m_device == 0) {
                hbAssertFailed(245, logDevAdminFile);
            } else {
                j++;
                CHBLogDevBase *device = m_registry.m_localDevs.at(current).m_device;
                device->connect(devices.at(i).queueId(), devices.at(i).nodeId());
            }
        } else if (devices.at(i).address() > m_registry.m_localDevs.at(j).address()) {
            j++;
        } else {
            i++;
        }
    }
}

void CHBLogDevAdmin::disconnect(const CHBMOSTDevices &devices)
{
    int j = 0;
    int i = 0;
    while (devices.count() > i && m_registry.m_logDevs.count() > j) {
        if (devices.at(i).address() == m_registry.m_logDevs.constAt(j).address()) {
            if (m_registry.m_logDevs.constAt(j).m_device == 0) {
                hbAssertFailed(219, logDevAdminFile);
            } else {
                m_registry.m_logDevs.constAt(j).m_device->disconnect();
                j++;
            }
            i++;
        } else if (devices.at(i).address() > m_registry.m_logDevs.constAt(j).address()) {
            j++;
        } else {
            i++;
        }
    }
}

void CHBLogDevAdmin::connect(const CHBMOSTDevices &devices)
{
    int i = 0;
    int j = 0;
    while (devices.count() > i && m_registry.m_logDevs.count() > j) {
        if (devices.at(i).address() == m_registry.m_logDevs.constAt(j).address()) {
            if (m_registry.m_logDevs.constAt(j).m_device == 0) {
                hbAssertFailed(190, logDevAdminFile);
            } else {
                CHBLogDevBase *device = m_registry.m_logDevs.constAt(j++).m_device;
                device->connect(devices.at(i).queueId(), devices.at(i).nodeId());
                i++;
            }
        } else if (devices.at(i).address() > m_registry.m_logDevs.constAt(j).address()) {
            j++;
        } else {
            i++;
        }
    }
}

void CHBLogDevAdmin::connectPending()
{
    const CHBPendingLogDevs &pendingDevs = m_registry.m_pendingDevs;
    for (int i = pendingDevs.count(); i-- > 0;) {
        CHBLogDevBase *device = pendingDevs.at(i).m_device;
        if (device == 0) {
            hbAssertFailed(296, logDevAdminFile);
            continue;
        }
        if (device->isConnected()) {
            CHBMOSTDevice key(MOST_QUEUE_NONE, device->address(), 0, 1);
            if (m_devices->indexOf(key) == -1)
                device->disconnect();
        }
        if (device->isConnected())
            continue;
        CHBInstanceSelector selector = (CHBInstanceSelector)device->m_68;
        if (selector == 0) {
            hbAssertFailed(313, logDevAdminFile);
            continue;
        }
        int instanceId = selector(device->m_fblockId, *m_devices);
        if (instanceId != 0xff) {
            CHBMOSTDevice key(MOST_QUEUE_NONE, device->m_fblockId << 8 | instanceId, 0, 1);
            int index = m_devices->indexOf(key);
            if (index == -1) {
                hbAssertFailed(322, logDevAdminFile);
            } else {
                if (instanceId != device->m_instanceId) {
                    m_broker->unregisterDevice(device->address(), hbThreadId());
                    device->m_instanceId = instanceId;
                    m_broker->registerDevice(device->address(), hbThreadId());
                }
                device->connect(m_devices->at(index).queueId(), m_devices->at(index).nodeId());
            }
        }
    }
}

void CHBLogDevAdmin::registerDevice(unsigned char fblockId, CHBLogDevBase *device, CHBInstanceSelector selector)
{
    if (selector == 0) {
        hbAssertFailed(63, logDevAdminFile);
        return;
    }
    m_registry.addPending(fblockId, device, selector);
    int instanceId = selector(fblockId, *m_devices);
    if (instanceId != 0xff) {
        int address = fblockId << 8 | instanceId;
        CHBMOSTDevice key(MOST_QUEUE_NONE, address, 0, 1);
        int index = m_devices->indexOf(key);
        if ((device == 0 || index == -1) != 0) {
            hbAssertFailed(72, logDevAdminFile);
        } else {
            device->m_instanceId = instanceId;
            const unsigned short deviceAddress = address;
            m_broker->registerDevice(deviceAddress, hbThreadId());
            device->connect(m_devices->at(index).queueId(), m_devices->at(index).nodeId());
            m_registry.update();
        }
    } else if (fblockId == 0xff) {
        m_registry.update();
    } else {
        m_broker->registerDevice(device->address(), hbThreadId());
    }
}

void CHBLogDevAdmin::getInstances(unsigned char fblockId, CHBList<unsigned char> &instances)
{
    int i = firstInstance(fblockId);
    instances.resize(0, 0);
    if (i >= 0) {
        int current;
        while (i < m_devices->count() && m_devices->at(current = i).address() >> 8 == fblockId) {
            i++;
            instances.append(m_devices->at(current).address());
        }
    }
}

void CHBLogDevAdmin::registerLocalDevice(const unsigned short address, CHBLogDevBase *device)
{
    m_registry.addLocal(address, device);
    m_broker->registerDevice(address, hbThreadId());
    CHBMOSTDevice key(MOST_QUEUE_NONE, address, 0, 1);
    int index = m_devices->indexOf(key);
    if (device == 0)
        hbAssertFailed(103, logDevAdminFile);
    else if (index != -1)
        device->connect(m_devices->at(index).queueId(), m_devices->at(index).nodeId());
    if (index != -1 || address == 0xffff || mostConfiguration()->vf64())
        m_registry.update();
}

void CHBLogDevAdmin::registerDevice(const unsigned short address, CHBLogDevBase *device)
{
    m_registry.add(address, device);
    if ((device->address() & 0xff) != 0xff || address == 0xffff)
        m_broker->registerDevice(address, hbThreadId());
    CHBMOSTDevice key(MOST_QUEUE_NONE, address, 0, 1);
    int index = m_devices->indexOf(key);
    if (device == 0)
        hbAssertFailed(49, logDevAdminFile);
    else if (index != -1)
        device->connect(m_devices->at(index).queueId(), m_devices->at(index).nodeId());
    if (index != -1 || address == 0xffff || mostConfiguration()->vf64())
        m_registry.update();
}

void CHBLogDevAdmin::notifyListeners(const CHBMOSTDevices &added, const CHBMOSTDevices &removed)
{
    for (int i = m_listeners.count(); i-- > 0;) {
        unsigned char fblockId = m_listeners.at(i).m_fblockId;
        CHBMOSTDevice key(MOST_QUEUE_NONE, fblockId << 8, 0, 1);
        int addedIndex = added.lowerBound(key);
        int removedIndex = removed.lowerBound(key);
        if ((addedIndex >= 0 && added.count() > addedIndex && added.at(addedIndex).address() >> 8 == fblockId)
            || (removedIndex >= 0 && removed.count() > removedIndex
                && removed.at(removedIndex).address() >> 8 == fblockId)) {
            CHBLogFuncIndication *indication
                = CHBLogFuncIndication::create(CHBLogFuncEvent(13, fblockId << 8, 0, 0xffff));
            indication->m_receiver = m_listeners.at(i).m_listener;
            indication->send();
        }
    }
}

int CHBLogDevAdmin::findListener(unsigned char fblock, CHBEventHandler *listener)
{
    const unsigned char fblockId = fblock;
    int i = m_listeners.lowerBound(fblockId);
    int end = m_listeners.upperBound(fblockId);
    int found = -1;
    while ((found < 0 && end > i) != 0) {
        if (listener == m_listeners.at(i).m_listener)
            found = i;
        i++;
    }
    return found;
}

CHBMOSTNodeEntry &CHBMOSTNodeEntry::operator=(const CHBMOSTNodeEntry &other)
{
    if (this != &other) {
        m_instanceId = other.m_instanceId;
        m_nodeId = other.m_nodeId;
    }
    return *this;
}

void CHBLogDevAdmin::getNodes(unsigned char fblockId, CHBMOSTNodeMap &nodes)
{
    int i = firstInstance(fblockId);
    nodes.clear();
    if (i >= 0) {
        while (i < m_devices->count() && m_devices->at(i).address() >> 8 == fblockId) {
            unsigned char instanceId;
            unsigned short nodeId = m_devices->at(i).m_nodeId;
            instanceId = m_devices->at(i++).address();
            nodes.insert(instanceId, nodeId);
        }
    }
}

void CHBLogDevAdmin::registerListener(unsigned char fblock, CHBEventHandler *listener)
{
    unsigned char fblockId = fblock;
    if (findListener(fblock, listener) < 0) {
        m_listeners.add(fblock, listener);
        CHBLogFuncIndication *indication = CHBLogFuncIndication::create(CHBLogFuncEvent(13, fblockId << 8, 0, 0xffff));
        indication->m_receiver = listener;
        indication->send();
    } else {
        hbAssertFailed(354, logDevAdminFile, registeredTwice);
    }
}

void CHBLogDevAdmin::processMessage(CHBLogDevMessage *message)
{
    const CHBLogDevs &receivers = m_registry.m_receivers;
    int i;
    int current;
    if ((signed char)message->m_message.m_instanceId != -1) {
        int high = message->m_message.m_fblockId << 8;
        int low = message->m_message.m_instanceId;
        unsigned short address = low | high;
        CHBLogDevKey key(address, 0);
        i = receivers.lowerBound(key);
        while (receivers.count() > i
               && HB_CHECK(receivers.at(current = i).m_device != 0, 382)
               && address == receivers.at(i).m_device->address()) {
            if (mostConfiguration()->vf64() || receivers.at(i).m_device->isConnected()) {
                i++;
                receivers.at(current).m_device->processMessage(message);
            } else {
                i++;
            }
            message->m_message.m_stream.m_position = 0;
        }
    } else {
        unsigned char fblockId = message->m_message.m_fblockId;
        unsigned short address = fblockId << 8;
        CHBLogDevKey key(address, 0);
        i = receivers.lowerBound(key);
        while (receivers.count() > i
               && HB_CHECK(receivers.at(current = i).m_device != 0, 402)
               && fblockId == receivers.at(i).m_device->m_fblockId) {
            i++;
            receivers.at(current).m_device->processMessage(message);
            message->m_message.m_stream.m_position = 0;
        }
    }
    i = receivers.count() - 1;
    if (i >= 0 && receivers.at(i).address() == 0xffff) {
        while (i >= 0 && receivers.at(current = i).m_device != 0
               && receivers.at(i).m_device->address() == 0xffff) {
            i--;
            receivers.at(current).m_device->processMessage(message);
            message->m_message.m_stream.m_position = 0;
        }
    }
}
