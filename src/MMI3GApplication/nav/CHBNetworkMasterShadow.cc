/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN20CHBMostEventListenerC2Ev=0x08dd5990 _ZN22CHBNetworkMasterShadowC1EP18CHBMOSTInformationP20CHBNetServiceWrapperP18CHBMOSTDiagnostics=0x08dd8c88 _ZTV22CHBNetworkMasterShadow=0x09853f48 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN7CHBListItEC1Ei=0x0806b5d4 _ZN25CHBMOSTServiceAddressListC1Ev=0x080631c8 _ZN25CHBMOSTServiceAddressListD1Ev=0x0806318c _ZN21CHBMOSTServiceAddressC1Ev=0x08063a9c _ZN21CHBMOSTServiceAddressD1Ev=0x08063ade _ZN16CHBContextIdListC1Ei=0x08dd8d30 _ZN16CHBContextIdListD1Ev=0x08dd8d54 _ZN7CHBListItEC1Ev=0x0806244c _ZN7CHBListItED1Ev=0x080624a4 _ZN21CHBMOSTServiceAddressC1Eiiii=0x08063ac0 */
#include "CHBNetworkMasterShadow.h"

int hbThreadId() __asm__("FUN_08083014");
CHBMOSTServiceBrokerProxy *hbGetServiceBroker(const char *name) __asm__("FUN_08089fc0");

extern const CHBTraceInfo traceStateOff __asm__("d_09d0fd14");
extern const CHBTraceInfo traceConfigNew __asm__("d_09d0fd2c");
extern const CHBTraceInfo traceConfigInvalid __asm__("d_09d0fd38");
extern const CHBTraceInfo traceConfiguration __asm__("d_09d0fd44");
extern const CHBTraceInfo traceEvent __asm__("d_09d0fd5c");
extern const char s_file[] __asm__("s_09853f78");
extern const char s_stateOff[] __asm__("s_09854054");
extern const char s_alreadyOff[] __asm__("s_09854098");
extern const char s_netOn[] __asm__("s_09854108");
extern const char s_brokerName[] __asm__("s_09854164");
extern const char s_registryTimeout[] __asm__("s_09854178");
extern const char s_registryNoAnswer[] __asm__("s_098541c0");
extern const char s_stateOn[] __asm__("s_09854310");
extern const char s_configInvalid[] __asm__("s_09854350");
extern const char s_unregister[] __asm__("s_09854380");
extern const char s_configuration[] __asm__("s_098543c4");
extern const CHBTraceInfo traceCentralRegistry __asm__("d_09d0fd50");
extern const char s_centralRegistry[] __asm__("s_0985441c");
extern const char s_newEntry[] __asm__("s_0985447c");
extern const char s_knownEntry[] __asm__("s_098544fc");
extern const char s_registered[] __asm__("s_09854580");
extern const char s_contextRemoved[] __asm__("s_098545d0");

enum {
    FBLOCK_NETWORK_MASTER = 2,
    FUNCTION_CONFIGURATION = 0xa00,
    FUNCTION_CENTRAL_REGISTRY = 0xa01,
    OP_GET = 1,
    OP_STATUS = 12
};

enum {
    EVENT_NET_OFF = 5,
    EVENT_NET_ON = 23
};

enum {
    CONFIG_NOT_OK,
    CONFIG_OK,
    CONFIG_INVALID,
    CONFIG_NEW
};

enum {
    REGISTRY_TIMEOUT = 500,
    REGISTRY_RETRIES = 5
};

CHBNetworkMasterShadow::CHBNetworkMasterShadow(CHBMOSTInformation *information, CHBNetServiceWrapper *netService,
                                               CHBMOSTDiagnostics *diagnostics)
    : m_information(information), m_deviceId(0xffff), m_instanceId(1), m_state(STATE_OFF), m_netService(netService),
      m_broker(hbGetServiceBroker(s_brokerName)), m_52(0),
      m_configuration(information->transceiver()->configuration()), m_timer(this), m_retries(0),
      m_diagnostics(diagnostics), m_pendingKeys(0)
{
}

void CHBNetworkMasterShadow::changeToStateOff()
{
    CHBTrace trace(&traceStateOff);
    if (m_state != STATE_OFF) {
        trace.info(s_stateOff);
        m_state = STATE_OFF;
        m_broker->changePowerState(hbThreadId(), 2);
        m_information->dispatcher()->removeAll();
        m_timer.stop();
        m_retries = 0;
    } else {
        trace.error(s_alreadyOff);
    }
}

void CHBNetworkMasterShadow::processEvent(const CHBMostChipEvent &event)
{
    CHBTrace trace(&traceEvent);
    switch (event.type) {
    case EVENT_NET_OFF:
        changeToStateOff();
        break;
    case EVENT_NET_ON:
        trace.info(s_netOn);
        m_52 = 0;
        break;
    }
}

void CHBNetworkMasterShadow::requestCentralRegistry()
{
    if (m_pendingKeys.count() != 0 && !m_timer.isActive()) {
        unsigned char key[2];
        key[0] = m_pendingKeys[0] >> 8;
        key[1] = m_pendingKeys[0];
        if (key[0] == 0xff && key[1] == 0xff)
            m_netService->sendMessage(m_deviceId, FBLOCK_NETWORK_MASTER, m_instanceId, FUNCTION_CENTRAL_REGISTRY,
                                      OP_GET, 0, 0);
        else
            m_netService->sendMessage(m_deviceId, FBLOCK_NETWORK_MASTER, m_instanceId, FUNCTION_CENTRAL_REGISTRY,
                                      OP_GET, sizeof(key), key);
        m_retries++;
        m_timer.start(REGISTRY_TIMEOUT, 1);
    }
}

void CHBNetworkMasterShadow::processEvent(CHBTimerEvent &event)
{
    CHBTrace trace(&traceEvent);
    if (m_timer.matches(event.m_timerId)) {
        trace.info(s_registryTimeout);
        if (m_retries < REGISTRY_RETRIES) {
            requestCentralRegistry();
        } else {
            trace.info(s_registryNoAnswer);
            m_diagnostics->reportDeviceNoAnswer(m_deviceId, FBLOCK_NETWORK_MASTER, m_instanceId,
                                                FUNCTION_CENTRAL_REGISTRY, OP_GET);
            m_retries = 0;
        }
    }
}

int lowerBound(const unsigned short *first, int count, const unsigned short &value, const CHBContextIdOrder &order)
{
    int position = 0;
    while (count > 0) {
        int half = count / 2;
        int step = half;
        int result = order.compare(value, first[position + half]);
        if (result > 0) {
            step++;
            position += step;
            step = count - step;
        }
        count = step;
    }
    return position;
}

void CHBNetworkMasterShadow::readFBlockKeys(const CHBMessageStream &data, CHBList<unsigned short> &keys)
{
    const unsigned char *bytes = streamBytes(&data);
    for (unsigned char i = 1; i < static_cast<unsigned>(data.m_size); i += 2) {
        const unsigned char *key = bytes + i;
        keys.append(key[1] | key[0] << 8);
    }
}

void CHBNetworkMasterShadow::onConfigNewMsg(const CHBMessageStream &data)
{
    CHBTrace trace(&traceConfigNew);
    trace.info(s_stateOn);
    if (m_state == STATE_OFF) {
        changeToStateOn();
    } else {
        for (unsigned char i = 1; i <= static_cast<unsigned>(data.m_size) - 1; i += 2) {
            unsigned short key = streamBytes(&data)[i + 1] | streamBytes(&data)[i] << 8;
            if (indexOf(m_pendingKeys, key) == -1)
                m_pendingKeys.append(key);
        }
    }
    requestCentralRegistry();
}

void CHBNetworkMasterShadow::onConfigInvalidMsg(const CHBMessageStream &data)
{
    CHBTrace trace(&traceConfigInvalid);
    if (m_state == STATE_OFF) {
        changeToStateOn();
        requestCentralRegistry();
    } else {
        trace.info(s_configInvalid);
        if (static_cast<unsigned>(data.m_size) <= 2) {
            hbAssertFailed(395, s_file);
        } else {
            CHBList<unsigned short> keys;
            readFBlockKeys(data, keys);
            int state = m_broker->registryState();
            CHBMOSTServiceAddressList &registry = m_broker->registry();
            if (state == 2) {
                CHBMOSTServiceAddressList removed;
                CHBMOSTServiceAddressList &services = removed;
                for (int i = 0; i < keys.count(); i++) {
                    unsigned short key = keys[i];
                    int index = registry.find(CHBMOSTServiceAddress(hbThreadId(), key, 0, 1));
                    if (index != -1) {
                        CHBMOSTServiceAddress &address = registry.at(index);
                        trace.info(s_unregister, address.fblockKey(), address.contextId(), address.deviceId());
                        removed.insert(address);
                    }
                }
                if (services.count() > 0) {
                    m_broker->deregisterServices(services, 0);
                    m_information->dispatcher()->removeServices(services);
                }
            }
        }
    }
}

void CHBNetworkMasterShadow::onNWMConfigurationMsg(const CHBMostChipMessage &message)
{
    CHBTrace trace(&traceConfiguration);
    m_deviceId = message.deviceId();
    m_instanceId = message.instance();
    trace.info(s_configuration);
    if (message.fblockId == FBLOCK_NETWORK_MASTER && message.functionId() == FUNCTION_CONFIGURATION &&
        message.opType == OP_STATUS) {
        const CHBMessageStream &data = message.data;
        if (data.m_size == 0) {
            hbAssertFailed(93, s_file);
        } else {
            unsigned char state = *streamBytes(&data);
            m_netService->setConfigurationState(state);
            switch (state) {
            case CONFIG_NOT_OK:
                changeToStateOff();
                break;
            case CONFIG_OK:
                onConfigOk();
                break;
            case CONFIG_INVALID:
                onConfigInvalidMsg(data);
                break;
            case CONFIG_NEW:
                onConfigNewMsg(data);
                break;
            }
        }
    }
}

void CHBNetworkMasterShadow::onNWMCentralRegistryMsg(const CHBMostChipMessage &message)
{
    CHBTrace trace(&traceCentralRegistry);
    trace.info(s_centralRegistry);
    if (message.fblockId == FBLOCK_NETWORK_MASTER && message.functionId() == FUNCTION_CENTRAL_REGISTRY &&
        message.opType == OP_STATUS) {
        m_timer.stop();
        m_retries = 0;
        if (m_pendingKeys.count() != 0 && m_pendingKeys[0] == 0xffff)
            m_pendingKeys.remove(0, 0);
        CHBMOSTServiceAddressList added;
        const CHBMOSTServiceAddressList &services = added;
        CHBContextIdList contexts(0);
        const CHBMessageStream &data = message.data;
        const unsigned char *bytes = streamBytes(&data);
        if (data.m_size % 4 != 0) {
            hbAssertFailed(158, s_file);
        } else {
            const CHBMOSTServiceAddressList &registry = m_broker->registry();
            CHBMOSTServiceAddressList &pending = m_broker->pending();
            for (unsigned short i = 0; i < static_cast<unsigned>(data.m_size); i += 4) {
                CHBMOSTServiceAddress address;
                const unsigned char *entry = bytes + i;
                address.setFBlockKey(entry[3] | entry[2] << 8);
                address.setDeviceId(entry[1] | entry[0] << 8);
                if (m_pendingKeys.count() != 0) {
                    int index = indexOf(m_pendingKeys, address.fblockKey());
                    if (index != -1)
                        m_pendingKeys.remove(index, index);
                }
                int index = pending.find(address);
                if (index == -1) {
                    address.setContextId(hbThreadId());
                    added.insert(address);
                    trace.info(s_newEntry, address.deviceId(), address.fblockKey(), address.contextId());
                } else if (registry.find(address) == -1) {
                    contexts.insert(pending.at(index).contextId());
                    trace.info(s_knownEntry, address.deviceId(), address.fblockKey(), address.contextId());
                }
            }
            if (added.count() > 0) {
                m_broker->registerServices(services, 0);
                contexts.insert(hbThreadId());
                trace.info(s_registered);
            }
            if (contexts.count() > 0) {
                for (int i = 0; i < contexts.count(); i++) {
                    unsigned short contextId = contexts.at(i);
                    m_broker->removeContext(contextId, 1);
                    trace.info(s_contextRemoved, contextId);
                }
            }
        }
        requestCentralRegistry();
    }
}
