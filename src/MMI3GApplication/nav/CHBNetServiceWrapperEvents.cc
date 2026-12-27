/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN17CHBMostOutMessageC1Ev=0x0808cd14 _ZN17CHBMostOutMessageD1Ev=0x0808cdc0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _ZTV20CHBNetServiceWrapper=0x09855b10 _ZN20CHBNetServiceWrapperD0Ev=0x08ddf160 _ZN20CHBNetServiceWrapperD1Ev=0x08ddf270 _ZN20CHBNetServiceWrapperC1EP18CHBMOSTInformationP18CHBMOSTDiagnostics=0x08ddf450 _ZN28CHBMOSTServiceBrokerListenerC2Ev=0x08dd59b4 _ZN28CHBMOSTServiceBrokerListenerD2Ev=0x08dd5180 _ZN24CHBServiceStatusListenerC2Ev=0x0808adb8 _ZN24CHBServiceStatusListenerD2Ev=0x0808addc _ZN20CHBMostEventListenerC2Ev=0x08dd5990 _ZN20CHBMostEventListenerD2Ev=0x08dd5160 _ZN26CHBNetServiceErrorListenerC2Ev=0x08dd59d8 _ZN26CHBNetServiceErrorListenerD2Ev=0x08dd51a0 _ZN28CHBNetServiceTimeoutListenerC2Ev=0x08dd59fc _ZN28CHBNetServiceTimeoutListenerD2Ev=0x08dd51c0 _ZN13CHBSyncJobMapC1Ei=0x08ddf438 _ZN13CHBSyncJobMapD1Ev=0x0861dc2c _ZN18CHBMOSTServiceListC1Ei=0x080631a4 _ZN18CHBMOSTServiceListD1Ev=0x08063174 _ZN16CHBMessageStreamC1Ei=0x0807dc60 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN25CHBMOSTServiceAddressListC1Ev=0x080631c8 _ZN25CHBMOSTServiceAddressListD1Ev=0x0806318c _ZN21CHBMOSTServiceAddressC1Ev=0x08063a9c _ZN21CHBMOSTServiceAddressD1Ev=0x08063ade _ZN28CHBNetBlockDeviceInfoRequestC1Ev=0x08de90bc _ZN28CHBNetBlockDeviceInfoRequestD1Ev=0x08de9104 _ZN9CHBStringC1EPKc=0x08078040 */
#include "CHBNetServiceWrapperEvents.h"

int hbThreadId() __asm__("FUN_08083014");
int hbCancelThread(unsigned short id) __asm__("FUN_080836a4");
CHBMOSTServiceBrokerProxy *findServiceBroker(const char *name) __asm__("FUN_08089fc0");
int netServiceClose() __asm__("FUN_09370c64");
int netServiceShutdown(int mode) __asm__("FUN_09370c7c");
int netServiceTriggerError(int error) __asm__("FUN_09370fb4");
int netServiceReportError(int error) __asm__("FUN_09370fc4");
int netServiceSetNetworkOn(int isOn) __asm__("FUN_09371ac0");
int netServiceSetExclusiveMode(int isExclusive) __asm__("FUN_093719f8");
int netServiceChangeFBlock(unsigned short deviceId, unsigned char fblockId, unsigned char instanceId,
                           int newInstanceId) __asm__("FUN_09371384");
int netServiceGetAllocationTable(unsigned char start, unsigned char length) __asm__("FUN_093715d0");
int netServiceSetConfiguration(int state) __asm__("FUN_09371540");
int openPacketizer(unsigned short deviceId, unsigned char fblockId, unsigned char instanceId, unsigned short functionId,
                   unsigned char opType) __asm__("FUN_09371460");
int closePacketizer(unsigned short deviceId, unsigned char fblockId, unsigned char instanceId, unsigned short functionId,
                    unsigned char opType) __asm__("FUN_093714d0");

extern CHBNetServiceWrapper *netServiceWrapper __asm__("d_09a5b09c");
extern const CHBTraceInfo traceExclusiveMode __asm__("d_09d0fe30");
extern const CHBTraceInfo traceSync __asm__("d_09d0fe54");
extern const CHBTraceInfo traceFBlock __asm__("d_09d0fe60");
extern const CHBTraceInfo traceAllocation __asm__("d_09d0fe6c");
extern const CHBTraceInfo traceNetEvent __asm__("d_09d0fe78");
extern const char s_allocTable[] __asm__("s_09855b84");
extern const char s_success[] __asm__("s_09855bc8");
extern const char s_failure[] __asm__("s_09855bd0");
extern const char s_initialized[] __asm__("s_09855bd8");
extern const char s_syncAvailable[] __asm__("s_09855c98");
extern const char s_syncUnavailable[] __asm__("s_09855ce4");
extern const char s_netOn[] __asm__("s_09855d30");
extern const char s_changeFBlock[] __asm__("s_09855e50");
extern const char s_allocFailed[] __asm__("s_09855e90");
extern const char s_netOff[] __asm__("s_09855fe8");
extern const char s_unknownMode[] __asm__("s_0985618c");
extern const char s_brokerName[] __asm__("s_09856204");
extern const char s_initCompleted[] __asm__("s_098562c4");
extern const char s_initNoJob[] __asm__("s_0985631c");
CHBString &toString(const CHBMessageStream &stream, CHBString &text) __asm__("FUN_0807d6fc");
extern const char s_deinitCompleted[] __asm__("s_09856218");
extern const char s_deinitNoJob[] __asm__("s_09856264");

enum {
    NETWORK_ON = 3,
    NETWORK_OFF = 4,
    INVALID_THREAD = 0x7fff
};

void CHBNetServiceWrapper::onAllocTableResult(unsigned char start, const CHBMessageStream &table)
{
    CHBTrace trace(&traceNetEvent);
    trace.info(s_allocTable, start, table.m_size);
    m_information->sync().updateAllocationTable(start, table);
}

void CHBNetServiceWrapper::onInitialized(int isInitialized)
{
    CHBTrace trace(&traceNetEvent);
    trace.info(s_initialized, isInitialized == 1 ? s_success : s_failure);
    m_information->netService().responseInitialized(isInitialized);
}

void CHBNetServiceWrapper::shutdown(int mode)
{
    int result = 1;
    if (netServiceShutdown((mode == 1) * 2) != 0)
        result = 0;
    m_information->netService().responseShutdown(result);
}

void CHBNetServiceWrapper::triggerInternalError(int error)
{
    int result = 1;
    if (netServiceTriggerError(error) != 0)
        result = 0;
    m_information->netService().responseInternalError(result);
}

void CHBNetServiceWrapper::reportInternalError(int error)
{
    int result = 1;
    if (netServiceReportError(error) != 0)
        result = 0;
    m_information->netService().responseInternalError(result);
}

void CHBNetServiceWrapper::setRegistryValid(int isValid)
{
    CHBTrace trace(&traceSync);
    if (isValid == 1) {
        if (m_isSyncAvailable == 0) {
            trace.info(s_syncAvailable, m_boundary << 2);
            m_isSyncAvailable = isValid;
            m_information->sync().updateAvailableChannels(m_boundary << 2);
        }
    } else if (m_isSyncAvailable == 1) {
        trace.info(s_syncUnavailable);
        m_isSyncAvailable = 0;
        m_information->sync().updateAvailableChannels(0);
    }
}

void CHBNetServiceWrapper::onNetOn(unsigned mpr, unsigned sbc)
{
    CHBTrace trace(&traceNetEvent);
    trace.info(s_netOn, mpr, sbc);
    m_boundary = sbc;
    if (mpr > 1)
        netServiceSetNetworkOn(1);
    setRegistryValid(1);
    m_information->networkState().updateNetworkState(NETWORK_ON);
    m_diagnostics->onNetOn();
}

void CHBNetServiceWrapper::changeFBlockRequest(const CHBMOSTServiceAddress &address, int instanceId)
{
    CHBTrace trace(&traceFBlock);
    trace.info(s_changeFBlock, address.fblock(), address.instance(), instanceId);
    netServiceChangeFBlock(address.deviceId(), address.fblock(), address.instance(), instanceId);
}

void CHBNetServiceWrapper::getAllocationTable(const unsigned char &start, const unsigned char &length)
{
    CHBTrace trace(&traceAllocation);
    if (netServiceGetAllocationTable(start, length) != 0) {
        trace.error(s_allocFailed);
        m_information->sync().updateAllocationTable(0, CHBMessageStream(0));
    }
}

void CHBNetServiceWrapper::setConfigurationState(unsigned char state)
{
    m_diagnostics->onConfigurationState(state);
    switch (state) {
    case 0:
        m_information->setFallbackMode(0);
        netServiceSetConfiguration(0);
        break;
    case 1:
        m_information->setFallbackMode(1);
        netServiceSetConfiguration(1);
        break;
    case 2:
        netServiceSetConfiguration(2);
        break;
    case 3:
        netServiceSetConfiguration(3);
        break;
    }
}

void CHBNetServiceWrapper::onNetOff()
{
    CHBTrace trace(&traceNetEvent);
    trace.info(s_netOff);
    netServiceSetNetworkOn(0);
    setConfigurationState(0);
    setRegistryValid(0);
    m_information->networkState().updateNetworkState(NETWORK_OFF);
    m_diagnostics->onNetOff();
}

int CHBNetServiceWrapper::connectPacketizer(unsigned short deviceId, unsigned char fblockId, unsigned char instanceId,
                                            unsigned short functionId, unsigned char opType)
{
    return openPacketizer(deviceId, fblockId, instanceId, functionId, opType) == 0;
}

int CHBNetServiceWrapper::disconnectPacketizer(unsigned short deviceId, unsigned char fblockId,
                                               unsigned char instanceId, unsigned short functionId,
                                               unsigned char opType)
{
    return closePacketizer(deviceId, fblockId, instanceId, functionId, opType) == 0;
}

void CHBNetServiceWrapper::setExclusiveMessageTransmissionMode(const int &mode)
{
    CHBTrace trace(&traceExclusiveMode);
    switch (mode) {
    case 1:
        netServiceSetExclusiveMode(0);
        break;
    case 0:
        netServiceSetExclusiveMode(1);
        break;
    default:
        trace.warning(s_unknownMode);
        break;
    }
}

CHBNetServiceWrapper::~CHBNetServiceWrapper()
{
    if (m_threadId != INVALID_THREAD)
        hbCancelThread(m_threadId);
    netServiceClose();
}

CHBNetServiceWrapper::CHBNetServiceWrapper(CHBMOSTInformation *information, CHBMOSTDiagnostics *diagnostics)
    : m_deviceId(0xffff), m_isSlave(1), m_information(information), m_threadId(INVALID_THREAD),
      m_broker(findServiceBroker(s_brokerName)), m_services(0), m_isSyncAvailable(0), m_boundary(0), m_200(0),
      m_204(0), m_diagnostics(diagnostics), m_syncJobs(0)
{
    netServiceWrapper = this;
}

void CHBNetServiceWrapper::processEvent(const CHBMOSTServiceEvent &event)
{
    const unsigned char &type = event.type;
    CHBMOSTServiceAddressList services;
    CHBMOSTServiceAddress address;
    switch (type) {
    case CHBMOSTServiceEvent::REGISTER:
        address.setDeviceId(0);
        address.setFBlockKey(event.fblockKey);
        address.setContextId(hbThreadId());
        services.insert(address);
        m_broker->registerServices(services, 0);
        break;
    case CHBMOSTServiceEvent::DEREGISTER:
        address.setDeviceId(0);
        address.setFBlockKey(event.fblockKey);
        address.setContextId(hbThreadId());
        services.insert(address);
        m_broker->deregisterServices(services, 0);
        break;
    case CHBMOSTServiceEvent::INSTANCE_CHANGED: {
        address.setFBlockKey(event.fblockKey);
        const unsigned char instanceId = event.instanceId;
        m_broker->changeInstance(address, instanceId);
        break;
    }
    }
}

enum {
    EVENT_REGISTRY = 0x202,
    REGISTRY_ANNOUNCED = 0xc0000005,
    SERVICES_VALID = 2,
    FBLOCK_NETWORK_MASTER = 2
};

void CHBNetServiceWrapper::processEvent(const CHBServiceStatusEvent &event)
{
    int isRemoved = 0;
    int isAdded = 0;
    if (event.type == EVENT_REGISTRY && event.status == REGISTRY_ANNOUNCED) {
        int state = m_broker->announcedState();
        CHBMOSTServiceAddressList &announced = m_broker->announced();
        int i = 0;
        if (state == SERVICES_VALID) {
            for (; i < m_services.count(); i++) {
                CHBMOSTServiceAddress &address = m_services.at(i);
                if (announced.find(address) == -1) {
                    if (hbThreadId() != address.contextId()) {
                        if (removeFBlock(address.fblock(), address.instance()) == 1)
                            isRemoved = 1;
                    } else {
                        isRemoved = 1;
                    }
                    if (isRemoved == 1) {
                        m_services.remove(address);
                        i--;
                    }
                }
            }
            for (int i = 0; i < announced.count(); i++) {
                CHBMOSTServiceAddress &address = announced.at(i);
                if (m_services.find(address) == -1) {
                    if (hbThreadId() != address.contextId() || address.fblock() == FBLOCK_NETWORK_MASTER) {
                        if (addFBlock(address.fblock(), address.instance()) == 1)
                            isAdded = 1;
                    } else {
                        isAdded = 1;
                    }
                    if (isAdded == 1)
                        m_services.insert(address);
                }
            }
        }
    }
}

void CHBNetServiceWrapper::onSyncDeinitResourceCompleted(const CHBString &handle, int result, const CHBMessageStream &details)
{
    CHBTrace trace(&traceSync);
    trace.info(s_deinitCompleted, handle.c_str(), result);
    int index = m_syncJobs.find(handle);
    if (index != -1) {
        m_information->selectSyncToken(m_syncJobs.at(index).token);
        m_syncJobs.removeAt(index);
        m_information->sync().responseDeinitResource(handle, result, details);
    } else {
        trace.error(s_deinitNoJob, handle.c_str());
    }
}

void CHBNetServiceWrapper::onSyncInitResourceCompleted(const CHBString &handle, const CHBString &connection, int result,
                                                       const CHBMessageStream &details,
                                                       const CHBMessageStream &channels)
{
    CHBTrace trace(&traceSync);
    CHBString text;
    toString(channels, text);
    trace.info(s_initCompleted, handle.c_str(), result, text.c_str());
    int index = m_syncJobs.find(handle);
    if (index != -1) {
        m_information->selectSyncToken(m_syncJobs.at(index).token);
        m_syncJobs.removeAt(index);
        m_information->responseInitResource(handle, connection, result, channels, details);
    } else {
        trace.error(s_initNoJob, handle.c_str());
    }
}

extern const CHBTraceInfo traceTransmit __asm__("d_09d0fe24");
extern const char s_transmitted[] __asm__("s_09855d68");
extern const char s_retriesOver[] __asm__("s_09855d9c");
int netServiceSend(const CHBMostOutMessage *message) __asm__("FUN_09370fd4");
void hbSleep(int ms) __asm__("FUN_08080784");

enum {
    TRACE_MESSAGES = 0x40,
    MAX_RETRIES = 10,
    NO_RETRY = 16
};

int CHBNetServiceWrapper::transmit(const CHBMostOutMessage &message)
{
    CHBTrace trace(&traceTransmit);
    unsigned char retries = 0;
    int result;
    do {
        result = netServiceSend(&message);
        if (result == 0) {
            if (trace.isEnabled(TRACE_MESSAGES))
                trace.debug(s_transmitted, message.deviceId(), message.fblock(), message.instance(),
                            message.functionId(), message.operation(), message.dataLength(), retries);
            break;
        }
        if (message.m_status == NO_RETRY)
            break;
        hbSleep(10);
        retries++;
    } while (retries < MAX_RETRIES);
    if (retries == MAX_RETRIES)
        trace.error(s_retriesOver, message.deviceId(), message.fblock(), message.instance(), message.functionId(),
                    message.operation(), message.dataLength());
    if (result == 0)
        return 1;
    return 0;
}

extern const char s_deinitStarted[] __asm__("s_09856514");
extern const char s_deinitFailed[] __asm__("s_0985655c");
extern const char s_deinitPending[] __asm__("s_098565ac");
extern const char s_initStarted[] __asm__("s_098565fc");
extern const char s_initFailed[] __asm__("s_09856640");
extern const char s_initPending[] __asm__("s_0985668c");
int netServiceSyncDeinit(const char *handle) __asm__("FUN_09372050");
int netServiceSyncInit(const char *handle, int channelCount, int blockWidth) __asm__("FUN_09371fe8");

enum { SYNC_RESULT_BUSY = 2 };

void CHBNetServiceWrapper::syncDeinitResource(const CHBString &handle)
{
    CHBTrace trace(&traceSync);
    trace.info(s_deinitStarted, handle.c_str());
    int token = m_information->sync().createToken();
    if (m_syncJobs.insert(handle, token) == 1) {
        if (netServiceSyncDeinit(handle.c_str()) != 0) {
            trace.error(s_deinitFailed);
            m_syncJobs.removeAt(token);
            m_information->selectSyncToken(token);
            m_information->sync().responseDeinitResource(handle, SYNC_RESULT_BUSY);
        }
    } else {
        trace.info(s_deinitPending, handle.c_str());
        m_information->selectSyncToken(token);
        m_information->sync().responseDeinitResource(handle, SYNC_RESULT_BUSY);
    }
}

void CHBNetServiceWrapper::syncInitResource(const CHBString &handle, int channelCount, int blockWidth)
{
    CHBTrace trace(&traceSync);
    trace.info(s_initStarted, handle.c_str());
    int token = m_information->sync().createToken();
    if (m_syncJobs.insert(handle, token) == 1) {
        if (netServiceSyncInit(handle.c_str(), channelCount, blockWidth) != 0) {
            trace.error(s_initFailed);
            CHBString connection;
            CHBMessageStream channels;
            m_information->selectSyncToken(token);
            m_information->sync().responseInitResource(handle, connection, SYNC_RESULT_BUSY, channels);
        }
    } else {
        trace.info(s_initPending, handle.c_str());
        CHBString connection;
        CHBMessageStream channels;
        m_information->selectSyncToken(token);
        m_information->sync().responseInitResource(handle, connection, SYNC_RESULT_BUSY, channels);
    }
}

extern const CHBTraceInfo traceChipEvent __asm__("d_09d0fe84");
extern const char s_mostUnlock[] __asm__("s_09856378");
extern const char s_mprChanged[] __asm__("s_098563a8");
extern const char s_mprChangedDelayed[] __asm__("s_098563d8");
extern const char s_netBlockShutdown[] __asm__("s_09856418");
extern const char s_netBlockShutdownResult[] __asm__("s_09856458");
extern const char s_netBlockGetDeviceInfo[] __asm__("s_098564a0");

enum {
    CHIP_CLOSED = 1,
    CHIP_INITIALIZED,
    CHIP_CONFIGURED,
    CHIP_NET_ON,
    CHIP_NET_OFF,
    CHIP_UNLOCK,
    CHIP_MPR_CHANGED_DELAYED = 9,
    CHIP_NET_BLOCK_GET_DEVICE_INFO,
    CHIP_NET_BLOCK_SHUTDOWN,
    CHIP_NET_BLOCK_SHUTDOWN_RESULT,
    CHIP_SYNC_INIT_COMPLETED = 15,
    CHIP_SYNC_DEINIT_COMPLETED,
    CHIP_ALLOCATION_TABLE,
    CHIP_NO_ACKNOWLEDGE,
    CHIP_MPR_CHANGED,
    CHIP_LIGHT_STATE = 21,
    CHIP_BOUNDARY = 24,
    CHIP_NET_ON_TIME = 26
};

enum {
    SHUTDOWN_EXECUTE = 2,
    SHUTDOWN_REJECTED = 3
};

void CHBNetServiceWrapper::processEvent(const CHBMostChipEvent &event)
{
    CHBTrace trace(&traceChipEvent);
    const unsigned char &type = event.type;
    const unsigned char *bytes = streamBytes(&event.data);
    unsigned char size = event.data.m_size;
    switch (type) {
    case CHIP_CLOSED:
        m_information->networkState().updateNetworkState(0);
        setConfigurationState(0);
        onInitialized(0);
        break;
    case CHIP_INITIALIZED:
        m_information->networkState().updateNetworkState(1);
        onInitialized(1);
        break;
    case CHIP_CONFIGURED:
        m_information->networkState().updateNetworkState(2);
        break;
    case CHIP_NET_ON:
        onNetOn(bytes[0], bytes[2]);
        break;
    case CHIP_NET_OFF:
        onNetOff();
        break;
    case CHIP_ALLOCATION_TABLE: {
        CHBMessageStream table;
        if (bytes[1])
            table.write(bytes + 2, bytes[1]);
        onAllocTableResult(bytes[0], table);
        break;
    }
    case CHIP_SYNC_INIT_COMPLETED: {
        CHBString handle(reinterpret_cast<const char *>(bytes));
        unsigned char position = handle.length() + 1;
        CHBString connection(reinterpret_cast<const char *>(bytes + position));
        position = connection.length() + position + 1;
        CHBMessageStream channels;
        int result = bytes[position++];
        CHBMessageStream details;
        if (result == 0) {
            unsigned char count = size - position;
            if (count)
                channels.write(bytes + position, count);
        } else if (size - position == 1) {
            details.writeByte(bytes[position]);
        }
        onSyncInitResourceCompleted(handle, connection, result, details, channels);
        break;
    }
    case CHIP_SYNC_DEINIT_COMPLETED: {
        CHBString handle(reinterpret_cast<const char *>(bytes));
        unsigned char position = handle.length() + 1;
        int result = bytes[position];
        CHBMessageStream details;
        if (size - position == 1)
            details.writeByte(bytes[position + 1]);
        onSyncDeinitResourceCompleted(handle, result, details);
        break;
    }
    case CHIP_UNLOCK:
        trace.info(s_mostUnlock);
        m_diagnostics->reportShortUnlockEvent();
        break;
    case CHIP_MPR_CHANGED:
        trace.info(s_mprChanged);
        m_diagnostics->reportMPRChangedEvent();
        break;
    case CHIP_MPR_CHANGED_DELAYED:
        trace.info(s_mprChangedDelayed, bytes[1], bytes[0]);
        m_diagnostics->reportMPRChangedDelayedEvent(bytes[0], bytes[1]);
        break;
    case CHIP_NET_BLOCK_SHUTDOWN:
        trace.info(s_netBlockShutdown, bytes[0]);
        if (bytes[0] == SHUTDOWN_EXECUTE)
            m_diagnostics->reportNetBlockShutdown();
        break;
    case CHIP_NET_BLOCK_SHUTDOWN_RESULT:
        trace.info(s_netBlockShutdownResult, bytes[0]);
        if (bytes[0] == SHUTDOWN_REJECTED)
            m_diagnostics->reportNetBlockShutdown();
        break;
    case CHIP_NO_ACKNOWLEDGE:
        m_diagnostics->reportNoAcknowledge(bytes);
        break;
    case CHIP_NET_BLOCK_GET_DEVICE_INFO: {
        CHBNetBlockDeviceInfoRequest request;
        request.deviceId = bytes[0] << 8 | bytes[1];
        request.infoId = bytes[3];
        request.instanceId = bytes[2];
        trace.info(s_netBlockGetDeviceInfo, request.deviceId, request.instanceId, request.infoId);
        m_information->netBlock().updateDeviceInfoRequest(request);
        break;
    }
    case CHIP_LIGHT_STATE:
        m_diagnostics->reportLightState(bytes[0]);
        break;
    case CHIP_BOUNDARY:
        m_information->sync().updateBoundary(bytes[0]);
        break;
    case CHIP_NET_ON_TIME:
        m_diagnostics->reportNetOnTimeStatus(static_cast<signed char>(bytes[3]) << 24 | bytes[2] << 16 |
                                             bytes[1] << 8 | bytes[0]);
        break;
    }
}

void CHBNetServiceWrapper::sendMessage(unsigned short deviceId, unsigned char fblockId, unsigned char instanceId,
                                       unsigned short functionId, unsigned char opType, unsigned short size,
                                       const unsigned char *data)
{
    CHBMostOutMessage message;
    message.setDeviceId(deviceId);
    message.setFBlock(fblockId);
    message.setInstance(instanceId);
    message.setFunctionId(functionId);
    unsigned char &operation = message.opType;
    operation = opType;
    message.setDataLength(size);
    if (size)
        message.data.write(data, size);
    transmit(message);
}
