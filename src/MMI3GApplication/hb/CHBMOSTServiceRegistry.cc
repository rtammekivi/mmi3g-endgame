/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CHBTimerListenerC2Ev=0x0808581c _ZTV22CHBMOSTServiceRegistry=0x093d669c _ZN22CHBMOSTServiceRegistryC1EP27CHBMOSTServiceConfigurationP18CHBMOSTServiceData=0x08085c30 _ZN23CHBMOSTServiceEntryListC1Ev=0x08085650 _ZN23CHBMOSTServiceEntryListD1Ev=0x080858b4 _ZN19CHBMOSTServiceEntryC1Ev=0x080967a0 _ZN19CHBMOSTServiceEntryD1Ev=0x08096800 _ZN26CHBMOSTServiceEntryRefListC1Ev=0x08085978 _ZN26CHBMOSTServiceEntryRefListD1Ev=0x0805f374 _ZN11CHBByteListC1Ev=0x08085636 _ZN11CHBByteListD1Ev=0x0808588c _ZN17CHBSortedByteListC1Ei=0x08085a00 _ZN17CHBSortedByteListC1ERKS_=0x08085a78 _ZN17CHBSortedByteListD1Ev=0x080859e8 _ZN21CHBMOSTInstanceChangeC1Ev=0x08089664 _ZN21CHBMOSTInstanceChangeD1Ev=0x08089688 _ZN21CHBMOSTServiceAddressC1Eiiii=0x08063ac0 _ZN25CHBMOSTServiceAddressListC1Ev=0x080631c8 _ZN25CHBMOSTServiceAddressCopyC1ERK25CHBMOSTServiceAddressList=0x080632f0 _ZN25CHBMOSTServiceAddressCopyD1Ev=0x08063174 _ZN25CHBMOSTServiceAddressListD1Ev=0x0806318c _ZN21CHBMOSTServiceAddressD1Ev=0x08063ade _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memset=0x0804b7cc */
#include "CHBMOSTServiceRegistry.h"
#include "CHBTrace.h"

extern "C" void *memset(void *data, int value, unsigned size);

class CHBMOSTServiceBrokerClient {
public:
    void request(int id, bool start) __asm__("FUN_08089a1c");
};

bool hbTimerHasId(int id, const CHBTimer *timer) __asm__("FUN_080949b0");
int hbKeepsFixedInstance() __asm__("FUN_08556770");
extern CHBMOSTServiceBrokerClient *g_registryClient __asm__("d_09a31878");
extern const CHBTraceInfo getRegistryTrace __asm__("d_09a6b650");
extern const CHBTraceInfo updateReadyNodesTrace __asm__("d_09a6b65c");
extern const CHBTraceInfo setNodePowerTrace __asm__("d_09a6b680");
extern const CHBTraceInfo addServicesTrace __asm__("d_09a6b668");
extern const CHBTraceInfo updateTrace __asm__("d_09a6b68c");
extern const char registryFormat[] __asm__("s_093d6790");
extern const char readyToCopyFormat[] __asm__("s_093d681c");
extern const char noRegistry[] __asm__("s_093d67d8");

enum {
    REGISTRY_CHANGED = 0xc0000000,
    SERVICES_CHANGED = 0xc0000002,
    UPDATE_FINISHED = 0xc0000003,
    VERIFICATION_CHANGED = 0xc0000004,
    PENDING_CHANGED = 0xc0000005
};

void CHBMOSTServiceEntry::setPower(const int &power)
{
    m_power = power;
    CHBMOSTServiceAddress &address = m_address;
    if (m_power == 1)
        address.m_state = 0;
    else
        address.m_state = 1;
}

void CHBMOSTServiceRegistry::stopTimer(CHBMOSTServiceEntry &entry)
{
    CHBTimer *timer = entry.timer();
    if (timer && timer->isActive() == 1)
        entry.timer()->stop();
}

CHBMOSTServiceRegistry::CHBMOSTServiceRegistry(CHBMOSTServiceConfiguration *configuration, CHBMOSTServiceData *data)
    : m_changed(0), m_available(&data->m_108), m_registered(&data->m_340), m_pendingFBlocks(&data->m_404),
      m_added(data->changes()->added()), m_removed(data->changes()->removed()), m_readyNodes(data->verification()->readyNodes()),
      m_nodesReady(&data->verification()->m_nodesReady),
      m_verified(data->verification()->verified()), m_dropped(data->verification()->dropped()), m_pending(&data->m_372), m_nodes(&data->m_428),
      m_data(data), m_configuration(configuration)
{
    m_entries.reserve(60);
}

void CHBMOSTServiceRegistry::printRegistry(CHBMOSTServiceAddressList &registry, const int &state)
{
    CHBTrace trace(&getRegistryTrace);
    if (state == 2) {
        int count = registry.count();
        for (int i = 0; i < count; i++) {
            unsigned short deviceId = registry.at(i).m_deviceId;
            unsigned short fblockKey = registry.at(i).m_fblockKey;
            unsigned short contextId = registry.at(i).m_contextId;
            trace.info(registryFormat, i + 1, count, deviceId, fblockKey, contextId);
        }
        if (g_registryClient)
            g_registryClient->request(REGISTRY_CHANGED, false);
    } else {
        trace.info(noRegistry);
    }
}

int CHBMOSTNodeStateOrder::compare(const CHBMOSTNodeState &a, const CHBMOSTNodeState &b) const
{
    if (a.m_nodeId > b.m_nodeId)
        return -1;
    return a.m_nodeId < b.m_nodeId;
}

bool CHBMOSTServiceRegistry::isReassigning(int deviceId)
{
    for (int i = 0; i < m_entries.count(); i++) {
        CHBMOSTServiceEntry &entry = m_entries.at(i);
        if (deviceId == entry.m_address.m_deviceId && entry.state() == CHBMOSTServiceEntry::Reassigning)
            return true;
    }
    return false;
}

int CHBMOSTServiceRegistry::findTimer(int id) const
{
    for (int i = 0; i < m_entries.count(); i++)
        if (hbTimerHasId(id, m_entries.at(i).timer()))
            return i;
    return -1;
}

unsigned char CHBMOSTServiceRegistry::countInstance(unsigned char instance, CHBMOSTServiceEntryRefList &entries)
{
    int count = 0;
    for (int i = 0; i < entries.count(); i++)
        if (entries.at(i)->state() != CHBMOSTServiceEntry::Removed)
            count += entries.at(i)->m_address.instance() == instance;
    return count;
}

unsigned char CHBMOSTServiceRegistry::freeInstance(CHBMOSTServiceEntryRefList &entries)
{
    int used[256];
    memset(used, 0, sizeof used);
    used[0] = 1;
    used[255] = 1;
    int i;
    for (i = 0; i < entries.count(); i++)
        used[entries.at(i)->m_address.instance()] = 1;
    for (i = 0; i < 256; i++)
        if (!used[i])
            return i;
    return 0;
}

void CHBMOSTServiceRegistry::unassignedFBlocks(CHBByteList &fblocks)
{
    CHBSortedByteList found(0);
    for (int i = 0; i < m_entries.count(); i++) {
        CHBMOSTServiceEntry &entry = m_entries.at(i);
        if (entry.state() == CHBMOSTServiceEntry::Unverified || entry.state() == CHBMOSTServiceEntry::Reassigning)
            found.insert(entry.m_address.fblock());
    }
    fblocks = found;
}

void CHBMOSTServiceRegistry::entriesOfKey(unsigned short key, CHBMOSTServiceEntryList &entries)
{
    for (int i = 0; i < m_entries.count(); i++) {
        CHBMOSTServiceEntry &entry = m_entries.at(i);
        if (entry.m_address.m_fblockKey == key) {
            if (entry.m_address.m_deviceId == 0)
                entries.insert(0, 1, &entry);
            else
                entries.append(entry);
        }
    }
}

bool CHBMOSTServiceRegistry::updateReadyNodes()
{
    CHBTrace trace(&updateReadyNodesTrace);
    CHBSortedByteList previous(*m_readyNodes);
    m_readyNodes->resize(0, 0);
    for (int i = 0; i < m_nodes->count(); i++) {
        unsigned char node;
        unsigned char &nodeId = node;
        bool ready = true;
        nodeId = m_nodes->at(i).m_nodeId;
        for (int j = 0; j < m_entries.count() && ready == true; j++) {
            CHBMOSTServiceEntry &entry = m_entries.at(j);
            if (hbNodeIdOfDevice(entry.m_address.m_deviceId) == nodeId) {
                switch (entry.state()) {
                case CHBMOSTServiceEntry::Verified:
                case CHBMOSTServiceEntry::Reassigning:
                case CHBMOSTServiceEntry::Unverified:
                case CHBMOSTServiceEntry::Suspended:
                    ready = false;
                    break;
                }
            }
        }
        if (ready == true)
            m_readyNodes->insert(nodeId);
    }
    if (m_readyNodes->count() > 0)
        *m_nodesReady = 1;
    else
        *m_nodesReady = 0;
    if (previous.count() != m_readyNodes->count())
        return true;
    for (int i = 0; i < previous.count(); i++)
        if (previous[i] != (*m_readyNodes)[i])
            return true;
    return false;
}

void CHBMOSTServiceRegistry::onTimeout(CHBMOSTServiceEntry &entry)
{
    if (m_configuration->maximumRetries() <= entry.retryCount()) {
        CHBMOSTServiceEntryList entries;
        if (entry.m_address.instance() == 0 || entry.m_address.instance() == 255) {
            entry.setState(CHBMOSTServiceEntry::Invalid);
        } else {
            entriesOfKey(entry.m_address.m_fblockKey, entries);
            int i;
            for (i = 0; i < entries.count(); i++) {
                CHBMOSTServiceEntry &other = entries.at(i);
                if (other.state() == CHBMOSTServiceEntry::Verified) {
                    if (m_configuration->maximumRetries() <= other.retryCount()) {
                        m_entries.remove(entry);
                    } else {
                        other.setState(CHBMOSTServiceEntry::Unverified);
                        entry.setState(CHBMOSTServiceEntry::Verified);
                    }
                    break;
                }
            }
            if (i == entries.count())
                entry.setState(CHBMOSTServiceEntry::Invalid);
        }
    } else {
        entry.setRetryCount(entry.retryCount() + 1);
        entry.setState(CHBMOSTServiceEntry::Unverified);
    }
    unsigned short key = entry.requestedKey();
    entry.m_address.m_fblockKey = key;
}

void CHBMOSTServiceRegistry::purge()
{
    for (int i = 0; i < m_entries.count(); i++) {
        CHBMOSTServiceEntry &entry = m_entries.at(i);
        if (entry.state() == CHBMOSTServiceEntry::Removed) {
            m_entries.remove(entry);
            i--;
        }
    }
}

void CHBMOSTServiceRegistry::updateLists()
{
    int i;
    int count = m_entries.count();
    int idle = 1;
    for (i = 0; i < count; i++) {
        CHBMOSTServiceEntry &entry = m_entries.at(i);
        if (entry.state() == CHBMOSTServiceEntry::Reassigning || entry.state() == CHBMOSTServiceEntry::Unverified)
            idle = 0;
    }
    m_available->clear();
    m_registered->clear();
    m_added->clear();
    m_verified->clear();
    m_removed->clear();
    m_dropped->clear();
    for (i = 0; i < count; i++) {
        CHBMOSTServiceEntry &entry = m_entries.at(i);
        switch (entry.state()) {
        case CHBMOSTServiceEntry::Verified:
            if (idle == 1) {
                entry.setState(CHBMOSTServiceEntry::Registered);
                const CHBMOSTServiceAddress &address = entry.m_address;
                m_verified->insert(address);
                m_registered->insert(address);
                if (entry.m_power == 0) {
                    m_added->insert(address);
                    m_available->insert(address);
                }
            }
            break;
        case CHBMOSTServiceEntry::Registered:
            if (entry.m_power == 0) {
                m_available->insert(entry.m_address);
            } else if (entry.m_power == 2) {
                entry.setPower(0);
                const CHBMOSTServiceAddress &address = entry.m_address;
                m_added->insert(address);
                m_available->insert(address);
            }
            m_registered->insert(entry.m_address);
            break;
        case CHBMOSTServiceEntry::Removed: {
            const CHBMOSTServiceAddress &address = entry.m_address;
            m_removed->insert(address);
            m_dropped->insert(address);
            break;
        }
        }
    }
    purge();
}

void CHBMOSTServiceRegistry::entriesOfFBlock(unsigned char fblock, CHBMOSTServiceEntryRefList &entries)
{
    for (int i = 0; i < m_entries.count(); i++) {
        CHBMOSTServiceEntry &entry = m_entries.at(i);
        if (entry.m_address.fblock() == fblock)
            entries.append(&entry);
    }
}

void CHBMOSTServiceRegistry::update(int force)
{
    CHBTrace trace(&updateTrace);
    CHBMOSTServiceEntryRefList entries;
    CHBByteList fblocks;
    int i = 0;
    if (m_changed == 1) {
        m_data->notify(PENDING_CHANGED);
        m_changed = 0;
    }
    fblocks.resize(0, 0);
    unassignedFBlocks(fblocks);
    for (; i < fblocks.count(); i++) {
        entries.resize(0, 0);
        entriesOfFBlock(fblocks.at(i), entries);
        for (int j = 0; j < entries.count(); j++) {
            CHBMOSTServiceEntry *entry = entries.at(j);
            bool reassign = false;
            if (entry->state() == CHBMOSTServiceEntry::Unverified) {
                if (m_configuration->isNetworkMaster() == 1) {
                    if (!hbKeepsFixedInstance() && entry->m_address.fblock() != 2 && entry->m_address.instance() == 0)
                        reassign = true;
                    if (countInstance(entry->m_address.instance(), entries) > 1 || entry->m_address.instance() == 255 || reassign) {
                        const CHBMOSTServiceAddress &place = entry->m_address;
                        if (!isReassigning(entry->m_address.m_deviceId)) {
                            stopTimer(*entry);
                            unsigned char instance = freeInstance(entries);
                            if (instance != 0) {
                                entry->createTimer(this);
                                CHBTimer *timer = entry->timer();
                                if (timer != 0) {
                                    const CHBMOSTServiceAddress &address = entry->m_address;
                                    entry->setRequestedKey(entry->m_address.m_fblockKey);
                                    { unsigned key = entry->m_address.m_fblockKey; entry->m_address.m_fblockKey = (key & ~0xff) | instance; }
                                    entry->setState(CHBMOSTServiceEntry::Reassigning);
                                    CHBMOSTInstanceChange change;
                                    change.m_address = place;
                                    change.m_address.m_fblockKey = entry->requestedKey();
                                    change.m_instance = instance;
                                    m_data->changeInstance(change);
                                    timer->start(m_configuration->retryInterval(), 1);
                                }
                            }
                        }
                    } else {
                        entry->setState(CHBMOSTServiceEntry::Verified);
                    }
                } else if (m_configuration->isNetworkMaster() == 0) {
                    entry->setState(CHBMOSTServiceEntry::Verified);
                }
            }
        }
    }
    updateLists();
    bool changed = updateReadyNodes();
    if (m_verified->count() > 0 || m_dropped->count() > 0)
        m_data->notify(VERIFICATION_CHANGED);
    int finished = changed == true || force == 1;
    if (finished || m_verified->count() > 0 || m_dropped->count() > 0)
        m_data->notify(UPDATE_FINISHED);
    if (m_added->count() > 0 || m_removed->count() > 0) {
        m_data->notify(SERVICES_CHANGED);
        m_data->notify(REGISTRY_CHANGED);
    }
    m_added->clear();
    m_removed->clear();
    m_verified->clear();
    m_dropped->clear();
}

void CHBMOSTServiceRegistry::removeNode(const unsigned char &nodeId)
{
    for (int i = 0; i < m_entries.count(); i++) {
        CHBMOSTServiceEntry &entry = m_entries.at(i);
        CHBMOSTServiceAddress &address = entry.m_address;
        if (address.m_deviceId != 0 && nodeId == hbNodeIdOfDevice(address.m_deviceId) &&
            entry.state() != CHBMOSTServiceEntry::Removed) {
            stopTimer(entry);
            if (address.m_deviceId == 0) {
                CHBMOSTServiceAddress pending(address.m_contextId, address.m_fblockKey, 0, 1);
                m_pending->remove(pending);
                m_changed = 1;
            }
            if (entry.state() == CHBMOSTServiceEntry::Registered) {
                entry.setState(CHBMOSTServiceEntry::Removed);
            } else {
                m_entries.remove(entry);
                i--;
            }
        }
    }
    update(0);
}

void CHBMOSTServiceRegistry::removeContext(const unsigned short &contextId, const int &scope)
{
    for (int i = 0; i < m_entries.count(); i++) {
        CHBMOSTServiceEntry &entry = m_entries.at(i);
        CHBMOSTServiceAddress &address = entry.m_address;
        if (contextId == address.m_contextId &&
            ((address.m_deviceId != 0 && scope == 2) || (address.m_deviceId == 0 && scope == 1) || scope == 0) &&
            entry.state() != CHBMOSTServiceEntry::Removed) {
            stopTimer(entry);
            if (entry.m_address.m_deviceId == 0) {
                CHBMOSTServiceAddress pending(address.m_contextId, entry.m_address.m_fblockKey, 0, 1);
                m_pending->remove(pending);
                m_changed = 1;
            }
            if (entry.state() == CHBMOSTServiceEntry::Registered) {
                entry.setState(CHBMOSTServiceEntry::Removed);
            } else {
                m_entries.remove(entry);
                i--;
            }
        }
    }
    update(0);
}

void CHBMOSTServiceRegistry::setNodePower(int nodeId, int power)
{
    CHBTrace trace(&setNodePowerTrace);
    if (power == 1) {
        bool changed = false;
        for (int i = 0; i < m_entries.count(); i++) {
            CHBMOSTServiceEntry &entry = m_entries.at(i);
            if (entry.m_address.m_deviceId != 0 && nodeId == hbNodeIdOfDevice(entry.m_address.m_deviceId) &&
                entry.state() == CHBMOSTServiceEntry::Registered && entry.m_power == 1) {
                entry.setPower(2);
                changed = true;
            }
        }
        if (changed == true)
            update(0);
    }
}

void CHBMOSTServiceRegistry::setContextPower(const unsigned short &contextId, int power)
{
    if (power == 1) {
        bool changed = false;
        for (int i = 0; i < m_entries.count(); i++) {
            CHBMOSTServiceEntry &entry = m_entries.at(i);
            if (contextId == entry.m_address.m_contextId && entry.state() == CHBMOSTServiceEntry::Registered &&
                entry.m_power == 1) {
                entry.setPower(2);
                changed = true;
            }
        }
        if (changed == true)
            update(0);
    }
}

void CHBMOSTServiceRegistry::resumeNode(const unsigned char &nodeId)
{
    for (int i = 0; i < m_entries.count(); i++) {
        CHBMOSTServiceEntry &entry = m_entries.at(i);
        if (nodeId == hbNodeIdOfDevice(entry.m_address.m_deviceId) && entry.state() == CHBMOSTServiceEntry::Suspended)
            entry.setState(CHBMOSTServiceEntry::Unverified);
    }
    update(1);
}

static inline int keyOfInstance(const CHBMOSTServiceAddress &address, unsigned char instance)
{
    return instance | (address.m_fblockKey & 0xff00);
}

void CHBMOSTServiceRegistry::onInstanceChanged(const CHBMOSTServiceAddress &address, const unsigned char instance)
{
    CHBMOSTServiceEntry *entry = 0;
    int index = m_pending->find(address);
    if (index == -1)
        return;
    int i = 0;
    int changed = 0;
    int count = m_entries.count();
    for (; i < count; i++) {
        CHBMOSTServiceEntry &other = m_entries.at(i);
        if (other.requestedKey() == address.m_fblockKey &&
            *reinterpret_cast<const unsigned char *>(&other.m_address.m_fblockKey) == instance &&
            other.state() == CHBMOSTServiceEntry::Reassigning) {
            stopTimer(other);
            other.setState(CHBMOSTServiceEntry::Verified);
            changed = 1;
            break;
        }
    }
    if (i == count) {
        CHBMOSTServiceEntry service;
        service.assign(m_pending->at(index));
        int found = m_entries.find(service);
        if (found != -1) {
            entry = &m_entries.at(found);
            switch (entry->state()) {
            case CHBMOSTServiceEntry::Registered:
            case CHBMOSTServiceEntry::Verified:
            case CHBMOSTServiceEntry::Unverified: {
                CHBMOSTServiceAddress &place = entry->m_address;
                entry->setRequestedKey(entry->m_address.m_fblockKey);
                entry->m_address.setInstance(instance);
                entry->setState(CHBMOSTServiceEntry::Reassigning);
                CHBMOSTInstanceChange change;
                change.m_address = place;
                change.m_address.m_fblockKey = entry->requestedKey();
                change.m_instance = instance;
                m_data->changeInstance(change);
                break;
            }
            }
        }
    }
    if (changed == 1) {
        if (address.m_deviceId == 0) {
            for (i = 0; i < count; i++)
                if (m_entries.at(i).requestedKey() == address.m_fblockKey && m_entries.at(i).m_address.m_deviceId == 0)
                    break;
            if (i != count)
                m_pending->remove(address);
            m_pending->insert(CHBMOSTServiceAddress(address.contextId(), keyOfInstance(address, instance), address.m_deviceId,
                                                    1));
            m_changed = 1;
        }
        update(0);
    }
}

void CHBMOSTServiceRegistry::removeServices(const CHBMOSTServiceAddressList &addresses, const int &incomplete)
{
    int i = 0;
    CHBMOSTServiceAddressCopy services(addresses);
    for (; i < services.count(); i++) {
        CHBMOSTServiceEntry service;
        service.assign(services.at(i));
        int index = m_entries.find(service);
        if (index != -1) {
            CHBMOSTServiceEntry &entry = m_entries.at(index);
            if (entry.state() != CHBMOSTServiceEntry::Removed) {
                stopTimer(entry);
                CHBMOSTServiceAddress &address = entry.m_address;
                if (address.m_deviceId == 0) {
                    m_pending->remove(address);
                    m_changed = 1;
                }
                if (entry.state() == CHBMOSTServiceEntry::Registered)
                    entry.setState(CHBMOSTServiceEntry::Removed);
                else
                    m_entries.remove(entry);
            }
        }
    }
    if (incomplete == 0)
        update(0);
}

void CHBMOSTServiceRegistry::handleTimer(CHBTimerMessage *message)
{
    int index = findTimer(message->m_id);
    if (index != -1) {
        CHBMOSTServiceEntry &entry = m_entries.at(index);
        if (entry.state() == CHBMOSTServiceEntry::Reassigning) {
            stopTimer(entry);
            onTimeout(entry);
        }
    }
    update(0);
}

void CHBMOSTServiceRegistry::addServices(CHBMOSTServiceAddressList &services, int suspended)
{
    CHBTrace trace(&addServicesTrace);
    for (int i = 0; i < services.count(); i++) {
        CHBMOSTServiceEntry service;
        bool isNew = true;
        service.assign(services.at(i));
        int index = m_entries.find(service);
        if (index != -1) {
            isNew = false;
            CHBMOSTServiceEntry &entry = m_entries.at(index);
            if (entry.state() == CHBMOSTServiceEntry::Reassigning) {
                stopTimer(entry);
                entry.setState(CHBMOSTServiceEntry::Verified);
                CHBMOSTServiceAddress &address = entry.m_address;
                if (address.m_deviceId == 0) {
                    {
                        CHBMOSTServiceAddress previous(address.m_contextId, entry.requestedKey(), 0, 1);
                        m_pending->remove(previous);
                    }
                    {
                        CHBMOSTServiceAddress current(address.m_contextId, address.m_fblockKey, address.m_deviceId, 1);
                        m_pending->insert(current);
                    }
                    m_changed = 1;
                }
            } else {
                isNew = true;
                if (entry.state() != CHBMOSTServiceEntry::Removed) {
                    isNew = false;
                    if (entry.state() == CHBMOSTServiceEntry::Registered && entry.m_power == 1 && service.m_power == 0) {
                        entry.setPower(2);
                        trace.info(readyToCopyFormat, service.m_address.m_fblockKey);
                    }
                }
            }
        }
        if (isNew == true) {
            if (service.m_address.fblock() >= 240)
                service.setPower(0);
            else if (!m_configuration->isNetworkMaster() && service.m_address.m_deviceId == 0)
                service.setPower(1);
            if (suspended == 1)
                service.setState(CHBMOSTServiceEntry::Suspended);
            else
                service.setState(CHBMOSTServiceEntry::Unverified);
            m_entries.append(service);
            if (service.m_address.m_deviceId == 0) {
                m_pending->insert(service.m_address);
                m_changed = 1;
            }
        }
    }
    if (!suspended)
        update(0);
}

void CHBMOSTServiceRegistry::replaceServices(const CHBMOSTFBlockKeyList &fblockKeys, int contextId, int deviceId, const int state,
                                             int suspended)
{
    int j = 0;
    for (int i = 0; i < m_entries.count(); i++) {
        CHBMOSTServiceEntry &entry = m_entries.at(i);
        if (deviceId == entry.m_address.m_deviceId) {
            for (j = 0; j < fblockKeys.count(); j++)
                if (entry.m_address.m_fblockKey == fblockKeys.at(j))
                    break;
            if (j == fblockKeys.count() && entry.state() != CHBMOSTServiceEntry::Removed) {
                stopTimer(entry);
                CHBMOSTServiceAddress &place = entry.m_address;
                if (entry.m_address.m_deviceId == 0) {
                    CHBMOSTServiceAddress address(place.m_contextId, place.m_fblockKey, 0, 1);
                    m_pending->remove(address);
                }
                if (entry.state() == CHBMOSTServiceEntry::Registered) {
                    entry.setState(CHBMOSTServiceEntry::Removed);
                } else if (entry.state() == CHBMOSTServiceEntry::Reassigning) {
                    for (j = 0; j < fblockKeys.count(); j++) {
                        if (entry.requestedKey() == fblockKeys.at(j)) {
                            stopTimer(entry);
                            onTimeout(entry);
                            break;
                        }
                    }
                    if (j >= fblockKeys.count()) {
                        m_entries.remove(entry);
                        i--;
                    }
                } else {
                    m_entries.remove(entry);
                    i--;
                }
            }
        }
    }
    CHBMOSTServiceAddressList services;
    CHBMOSTServiceAddressList &list = services;
    for (j = 0; j < fblockKeys.count(); j++) {
        unsigned short key = fblockKeys.at(j);
        CHBMOSTServiceAddress address(contextId, key, deviceId, state);
        list.insert(address);
    }
    addServices(list, suspended);
}
