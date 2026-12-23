/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CISMOIPSpyC1EiPKc=0x08df604c _ZN34CHBMostOverIPEventDeserializerBaseC1EP17IMoipServerSockettP21IMoipSpyConfiguration=0x08df3e90 _ZTV34CHBMostOverIPEventDeserializerBase=0x0985aff4 _ZN17CMoipWorkerThreadC2Ev=0x08c781e8 _ZN18CHBMostOverIPEventC1ERK17CMoipNetworkState=0x08df5a34 _ZN18CHBMostOverIPEventC1ERK18CMoipShutdownState=0x08df57e4 _ZN18CHBMostOverIPEventD1Ev=0x08df5820 _Znwj=0x0807e738 memset=0x0804b7cc getenv=0x08049494 sscanf=0x0804b4d8 _ZN18CHBMostOverIPEventC1ERK17CMoipRegistration=0x08df5ab8 _ZN18CHBMostOverIPEventC1ERK17CHBMostOutMessage=0x08df5b2c _ZN18CHBMostOverIPEventC1ERK13CMoipDeviceId=0x08df59b4 _ZN18CHBMostOverIPEventC1ERK16CMoipSyncChannelRK16CHBMessageStream=0x08df591c _ZN18CHBMostOverIPEventC1ERK12CMoipVersion=0x08df5898 _ZN17CHBMostOutMessageC1Ev=0x0808cd14 _ZN17CHBMostOutMessageD1Ev=0x0808cdc0 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1Ei=0x0807dc60 _ZN16CHBMessageStreamD1Ev=0x0807d524 */
#include "CHBMostOverIPEventDeserializerBase.h"

extern "C" {
void *memset(void *to, int value, size_t size);
char *getenv(const char *name);
int sscanf(const char *text, const char *format, ...);
}

unsigned hbStrlen(const char *text) __asm__("FUN_0804cc08");
void hbFail(int line, const char *file, const char *text, ...) __asm__("FUN_0807eebc");

extern const CHBTraceInfo traceStatistics __asm__("d_09d10354");
extern const CHBTraceInfo traceDeserializer __asm__("d_09d10360");
extern const char s_spy[] __asm__("s_0985b018");
extern const char s_number[] __asm__("s_0985b020");
extern const char s_spyLogName[] __asm__("s_0985b024");
extern const char s_file[] __asm__("s_0985b034");
extern const char s_readFailed[] __asm__("s_0985b05c");
extern const char s_unknownError[] __asm__("s_0985b080");
extern const char s_noClient[] __asm__("s_0985b090");
extern const char s_socketOpen[] __asm__("s_0985b0a4");
extern const char s_noServerSocket[] __asm__("s_0985b0b8");
extern const char s_socketEvent[] __asm__("s_0985b0cc");
extern const char s_mostEvent[] __asm__("s_0985b0e8");
extern const char s_logDeviceEvent[] __asm__("s_0985b104");
extern const char s_sendEvent[] __asm__("s_0985b124");
extern const char s_fatalError[] __asm__("s_0985b13c");
extern const char s_statistics[] __asm__("s_0985b22c");
extern const char s_resets[] __asm__("s_0985b25c");
extern const char s_protocol[] __asm__("s_0985b28c");
extern const char s_shutdownStartLength[] __asm__("s_0985b2b4");
extern const char s_shutdownStart[] __asm__("s_0985b2ec");
extern const char s_shutdownResultLength[] __asm__("s_0985b310");
extern const char s_shutdownResult[] __asm__("s_0985b34c");
extern const char s_headerFailed[] __asm__("s_0985b374");
extern const char s_packetFailed[] __asm__("s_0985b394");
extern const char s_maxMessage[] __asm__("s_0985b3b8");
extern const char s_registerReadyLength[] __asm__("s_0985b3d4");
extern const char s_registerReady[] __asm__("s_0985b40c");
extern const char s_newInstanceLength[] __asm__("s_0985b448");
extern const char s_device[] __asm__("s_0985b47c");
extern const char s_model[] __asm__("s_0985b488");
extern const char s_newInstance[] __asm__("s_0985b494");
extern const char s_removeInstanceLength[] __asm__("s_0985b4e0");
extern const char s_removeInstance[] __asm__("s_0985b518");
extern const char s_unknownConfiguration[] __asm__("s_0985b568");
extern const char s_messageLength[] __asm__("s_0985b5b4");
extern const char s_badFunctionId[] __asm__("s_0985b5e4");
extern const char s_badOpcode[] __asm__("s_0985b644");
extern const char s_unknownState[] __asm__("s_0985b6a0");
extern const char s_query[] __asm__("s_0985b6a8");
extern const char s_suspend[] __asm__("s_0985b6b0");
extern const char s_execute[] __asm__("s_0985b6b8");
extern const char s_shutdownMessage[] __asm__("s_0985b6c0");
extern const char s_notOk[] __asm__("s_0985b720");
extern const char s_ok[] __asm__("s_0985b728");
extern const char s_invalid[] __asm__("s_0985b72c");
extern const char s_new[] __asm__("s_0985b734");
extern const char s_configurationMessage[] __asm__("s_0985b738");
extern const char s_message[] __asm__("s_0985b798");
extern const char s_networkStatusLength[] __asm__("s_0985b7e4");
extern const char s_netOn[] __asm__("s_0985b818");
extern const char s_netOff[] __asm__("s_0985b844");
extern const char s_virtualZero[] __asm__("s_0985b870");
extern const char s_unknownNetworkStatus[] __asm__("s_0985b8a0");
extern const char s_deviceIdLength[] __asm__("s_0985b8c4");
extern const char s_deviceId[] __asm__("s_0985b8f0");
extern const char s_allocateLength[] __asm__("s_0985b908");
extern const char s_allocateChannels[] __asm__("s_0985b93c");
extern const char s_allocatedLength[] __asm__("s_0985b978");
extern const char s_allocatedChannels[] __asm__("s_0985b9ac");
extern const char s_allocateFailedLength[] __asm__("s_0985b9e8");
extern const char s_deallocateLength[] __asm__("s_0985ba1c");
extern const char s_deallocateChannels[] __asm__("s_0985ba54");
extern const char s_deallocatedLength[] __asm__("s_0985ba90");
extern const char s_deallocateFailedLength[] __asm__("s_0985bac8");
extern const char s_unexpectedChannel[] __asm__("s_0985bafc");
extern const char s_allocate[] __asm__("s_0985bb24");
extern const char s_allocated[] __asm__("s_0985bb48");
extern const char s_allocateFailed[] __asm__("s_0985bb6c");
extern const char s_deallocate[] __asm__("s_0985bb8c");
extern const char s_deallocated[] __asm__("s_0985bbb0");
extern const char s_deallocateFailed[] __asm__("s_0985bbd4");
extern const char s_invalidChannel[] __asm__("s_0985bbf4");
extern const char s_versionLength[] __asm__("s_0985bc30");
extern const char s_version[] __asm__("s_0985bc64");
extern const char s_unexpectedData[] __asm__("s_0985bc84");

enum {
    KIND_DEVICE = 2,
    KIND_MODEL = 5,
    COUNTER_IGNORED = 6,
    MAX_OP_TYPE = 15,
    MAX_FUNCTION_ID = 0xffe
};

enum { NEW_INSTANCE = 0, REMOVE_INSTANCE = 1, REGISTER_READY = 9 };
enum { FBLOCK_NET_BLOCK = 1, FBLOCK_NETWORK_MASTER = 2 };
enum { FUNCTION_SHUTDOWN = 6, FUNCTION_CONFIGURATION = 0xa00 };

struct CMoipPacket {
    CMoipHeader header;
    unsigned char data[MOIP_MAX_MESSAGE_SIZE - sizeof(CMoipHeader)];
};

CHBMostOverIPEventDeserializerBase::CHBMostOverIPEventDeserializerBase(IMoipServerSocket *socket, unsigned short port,
                                                                       IMoipSpyConfiguration *configuration)
    : m_socket(socket), m_port(port), m_configuration(configuration), m_spy(0)
{
    memset(m_counters, 0, sizeof(m_counters) + sizeof(m_resets));
    int isEnabled = 0;
    const char *value = getenv(s_spy);
    if (value) {
        int number = 0;
        sscanf(value, s_number, &number);
        isEnabled = number > 0;
    } else if (m_configuration)
        isEnabled = m_configuration->isEnabled();
    const char *logName = getenv(s_spyLogName);
    const char *name = 0;
    if (logName && hbStrlen(logName) != 0)
        name = logName;
    else if (m_configuration)
        name = m_configuration->logName();
    if (isEnabled)
        m_spy = new CISMOIPSpy(CISMOIPSpy::DIRECTION_OUT, name);
}

int CHBMostOverIPEventDeserializerBase::read(unsigned char *data, unsigned size)
{
    CHBTrace trace(&traceDeserializer);
    if (!data) {
        hbAssertFailed(1053, s_file);
        return 0;
    }
    unsigned char *to = data;
    do {
        unsigned count = m_socket->stream()->read(to, size);
        int isLost = count == 0 || count == (unsigned)-1;
        if (isLost) {
            trace.warning(s_readFailed);
            return 0;
        }
        unsigned used = count;
        if (used > size)
            used = size;
        size -= used;
        to += count;
    } while (size != 0);
    return 1;
}

void CHBMostOverIPEventDeserializerBase::fatalError(int error)
{
    CHBTrace trace(&traceDeserializer);
    const char *name = s_unknownError;
    switch (error) {
    case ERROR_NO_CLIENT:
        name = s_noClient;
        break;
    case ERROR_SOCKET_OPEN:
        name = s_socketOpen;
        break;
    case ERROR_NO_SERVER_SOCKET:
        name = s_noServerSocket;
        break;
    case ERROR_SOCKET_EVENT:
        name = s_socketEvent;
        break;
    case ERROR_MOST_EVENT:
        name = s_mostEvent;
        break;
    case ERROR_LOGDEV_EVENT:
        name = s_logDeviceEvent;
        break;
    case ERROR_SEND_EVENT:
        name = s_sendEvent;
        break;
    }
    trace.error(s_fatalError, error, name);
    stop();
}

void CHBMostOverIPEventDeserializerBase::dumpStatistics()
{
    CHBTrace trace(&traceStatistics);
    trace.info(s_statistics);
    trace.info(s_resets, m_resets);
    for (unsigned i = 0; i < MESSAGE_TYPES; i++)
        trace.info(s_protocol, messageTypeName(i), m_counters[i].session, m_counters[i].total);
}

void CHBMostOverIPEventDeserializerBase::reset()
{
    CHBTrace trace(&traceDeserializer);
    CMoipNetworkState state;
    state.status = MOIP_NET_OFF;
    {
        CHBMostOverIPEvent event(state);
        event.send();
    }
    m_socket->disconnect(1);
    dumpStatistics();
    m_resets++;
    for (unsigned i = 0; i < MESSAGE_TYPES; i++)
        m_counters[i].session = 0;
}

void CHBMostOverIPEventDeserializerBase::onShutdownStart(int state, int length, const CMoipHeader *header,
                                                         const unsigned char *)
{
    CHBTrace trace(&traceDeserializer);
    if (length != sizeof(CMoipHeader)) {
        trace.error(s_shutdownStartLength);
        reset();
        return;
    }
    CMoipShutdownState shutdown;
    shutdown.state = state;
    trace.info(s_shutdownStart);
    if (m_spy)
        m_spy->log(sizeof(CMoipHeader), header, 0, 0);
    CHBMostOverIPEvent event(shutdown);
    event.send();
}

void CHBMostOverIPEventDeserializerBase::onShutdownResult(int state, int length, const CMoipHeader *header,
                                                          const unsigned char *data)
{
    CHBTrace trace(&traceDeserializer);
    if (length != sizeof(CMoipHeader) + 1) {
        trace.error(s_shutdownResultLength);
        reset();
        return;
    }
    CMoipShutdownState shutdown;
    shutdown.state = state;
    shutdown.result = data[0];
    trace.info(s_shutdownResult);
    if (m_spy)
        m_spy->log(sizeof(CMoipHeader), header, 0, 0);
    CHBMostOverIPEvent event(shutdown);
    event.send();
}

void CHBMostOverIPEventDeserializerBase::onShutdown(unsigned state, int length, const CMoipHeader *header,
                                                    const unsigned char *data)
{
    switch (state) {
    case MOIP_SHUTDOWN_QUERY:
    case MOIP_SHUTDOWN_CANCEL:
    case MOIP_SHUTDOWN_EXECUTE:
        onShutdownStart(state, length, header, data);
        break;
    case MOIP_SHUTDOWN_QUERY_RESULT:
    case MOIP_SHUTDOWN_CANCEL_RESULT:
    case MOIP_SHUTDOWN_EXECUTE_RESULT:
        onShutdownResult(state, length, header, data);
        break;
    }
}

void CHBMostOverIPEventDeserializerBase::receive()
{
    CHBTrace trace(&traceDeserializer);
    CMoipPacket packet;
    unsigned char *data = packet.data;
    if (!read(&packet.header.lengthHigh, sizeof(CMoipHeader))) {
        trace.error(s_headerFailed);
        reset();
        return;
    }
    const CMoipHeader &header = packet.header;
    unsigned short length = header.lengthLow | header.lengthHigh << 8;
    unsigned type = header.type;
    int subtype = header.subtype;
    unsigned size = length - sizeof(CMoipHeader);
    if (length > sizeof(CMoipHeader)) {
        if (length <= MOIP_MAX_MESSAGE_SIZE) {
            if (!read(data, size)) {
                trace.error(s_packetFailed);
                reset();
                return;
            }
        } else {
            trace.error(s_maxMessage, length);
            reset();
            return;
        }
    }
    switch (type) {
    case MOIP_CONFIGURATION:
        switch (subtype) {
        case REGISTER_READY: {
            if (length != sizeof(CMoipHeader)) {
                trace.error(s_registerReadyLength);
                reset();
                return;
            }
            CMoipRegistration registration;
            registration.action = subtype;
            registration.kind = KIND_DEVICE;
            registration.fblockId = 0xff;
            registration.instanceId = 0xff;
            trace.info(s_registerReady);
            if (m_spy)
                m_spy->log(sizeof(CMoipHeader), &packet.header, 0, 0);
            CHBMostOverIPEvent event(registration);
            event.send();
            break;
        }
        case NEW_INSTANCE: {
            if (length != 8) {
                trace.error(s_newInstanceLength);
                reset();
                return;
            }
            CMoipRegistration registration;
            registration.action = subtype;
            const char *kind;
            switch (data[0]) {
            case KIND_DEVICE:
                registration.kind = KIND_DEVICE;
                kind = s_device;
                break;
            case KIND_MODEL:
                registration.kind = KIND_MODEL;
                kind = s_model;
                break;
            default:
                trace.error(s_newInstanceLength);
                reset();
                return;
            }
            registration.fblockId = data[1];
            registration.instanceId = data[2];
            trace.info(s_newInstance, registration.fblockId, registration.instanceId, kind);
            if (m_spy)
                m_spy->log(sizeof(CMoipHeader), &packet.header, size, data);
            CHBMostOverIPEvent event(registration);
            event.send();
            break;
        }
        case REMOVE_INSTANCE: {
            if (length != 8) {
                trace.error(s_removeInstanceLength);
                reset();
                return;
            }
            CMoipRegistration registration;
            registration.action = subtype;
            const char *kind;
            switch (data[0]) {
            case KIND_DEVICE:
                registration.kind = KIND_DEVICE;
                kind = s_device;
                break;
            case KIND_MODEL:
                registration.kind = KIND_MODEL;
                kind = s_model;
                break;
            default:
                trace.error(s_removeInstanceLength);
                reset();
                return;
            }
            registration.fblockId = data[1];
            registration.instanceId = data[2];
            trace.info(s_removeInstance, registration.fblockId, registration.instanceId, kind);
            if (m_spy)
                m_spy->log(sizeof(CMoipHeader), &packet.header, size, data);
            CHBMostOverIPEvent event(registration);
            event.send();
            break;
        }
        default:
            trace.warning(s_unknownConfiguration, subtype);
            reset();
            return;
        }
        m_counters[MOIP_CONFIGURATION - 1].session++;
        m_counters[MOIP_CONFIGURATION - 1].total++;
        break;
    case MOIP_MOST_MESSAGE: {
        if (length < CMoipMostPacket::HEADER_SIZE) {
            trace.error(s_messageLength);
            reset();
            return;
        }
        CHBMostOutMessage message;
        unsigned short dataSize = length - CMoipMostPacket::HEADER_SIZE;
        message.setDeviceId(data[1] | data[0] << 8);
        message.setFBlock(data[2]);
        message.setInstance(data[3]);
        message.setFunctionId(data[5] | data[4] << 8);
        if ((unsigned)message.functionId() > MAX_FUNCTION_ID) {
            trace.warning(s_badFunctionId, message.deviceId(), message.fblock(), message.instance(),
                          message.functionId(), data[6], dataSize);
            m_counters[COUNTER_IGNORED].session++;
            m_counters[COUNTER_IGNORED].total++;
            break;
        }
        unsigned char value = data[6];
        unsigned char &operation = message.opType;
        operation = value;
        if (message.operation() > MAX_OP_TYPE) {
            trace.warning(s_badOpcode, message.deviceId(), message.fblock(), message.instance(), message.functionId(),
                          message.operation(), dataSize);
            m_counters[COUNTER_IGNORED].session++;
            m_counters[COUNTER_IGNORED].total++;
            break;
        }
        if (data[7] & 1)
            message.m_status = 1;
        if (dataSize != 0) {
            CHBMessageStream stream(dataSize);
            stream.write(&data[8], dataSize);
            message.data = stream;
            message.setDataLength(dataSize);
        }
        if (m_spy)
            m_spy->log(sizeof(CMoipHeader), &packet.header, size, data);
        if (message.fblock() == FBLOCK_NET_BLOCK && message.functionId() == FUNCTION_SHUTDOWN) {
            int state = data[8];
            const char *name = s_unknownState;
            switch (state) {
            case 0:
                name = s_query;
                break;
            case 1:
                name = s_suspend;
                break;
            case 2:
                name = s_execute;
                break;
            }
            trace.info(s_shutdownMessage, message.deviceId(), message.fblock(), message.instance(),
                       message.functionId(), message.operation(), dataSize, state, name);
        } else if (message.fblock() == FBLOCK_NETWORK_MASTER && message.functionId() == FUNCTION_CONFIGURATION) {
            int state = data[8];
            const char *name = s_unknownState;
            switch (state) {
            case 0:
                name = s_notOk;
                break;
            case 1:
                name = s_ok;
                break;
            case 2:
                name = s_invalid;
                break;
            case 3:
                name = s_new;
                break;
            }
            trace.info(s_configurationMessage, message.deviceId(), message.fblock(), message.instance(),
                       message.functionId(), message.operation(), dataSize, state, name);
        }
        {
            CHBMostOverIPEvent event(message);
            event.send();
        }
        m_counters[MOIP_MOST_MESSAGE - 1].session++;
        m_counters[MOIP_MOST_MESSAGE - 1].total++;
        trace.info(s_message, m_counters[MOIP_MOST_MESSAGE - 1].session, message.deviceId(), message.fblock(),
                   message.instance(), message.functionId(), message.operation(), dataSize);
        break;
    }
    case MOIP_NETWORK_STATUS: {
        if (length != sizeof(CMoipHeader)) {
            trace.error(s_networkStatusLength);
            reset();
            return;
        }
        CMoipNetworkState state;
        switch (subtype) {
        case MOIP_NET_ON:
            state.status = subtype;
            trace.info(s_netOn);
            break;
        case MOIP_NET_OFF:
            state.status = subtype;
            trace.info(s_netOff);
            break;
        case MOIP_VIRTUAL_ZERO:
            state.status = subtype;
            trace.info(s_virtualZero);
            break;
        default:
            trace.warning(s_unknownNetworkStatus, subtype);
            reset();
            return;
        }
        if (m_spy)
            m_spy->log(sizeof(CMoipHeader), &packet.header, 0, 0);
        {
            CHBMostOverIPEvent event(state);
            event.send();
        }
        m_counters[MOIP_NETWORK_STATUS - 1].session++;
        m_counters[MOIP_NETWORK_STATUS - 1].total++;
        break;
    }
    case MOIP_DEVICE_ID: {
        if (length != 6) {
            trace.error(s_deviceIdLength);
            reset();
            return;
        }
        CMoipDeviceId device;
        device.deviceId = data[1] | data[0] << 8;
        if (m_spy)
            m_spy->log(sizeof(CMoipHeader), &packet.header, size, data);
        {
            CHBMostOverIPEvent event(device);
            event.send();
        }
        m_counters[MOIP_DEVICE_ID - 1].session++;
        m_counters[MOIP_DEVICE_ID - 1].total++;
        trace.info(s_deviceId, m_counters[MOIP_DEVICE_ID - 1].session, device.deviceId);
        break;
    }
    case MOIP_SYNC_CHANNEL: {
        CMoipSyncChannel channel;
        CHBMessageStream channels;
        switch (subtype) {
        case MOIP_ALLOCATE_REQUEST:
            channel.action = MOIP_ALLOCATE_REQUEST;
            channel.count = data[2];
            if (length != channel.count * 2 + 7) {
                trace.error(s_allocateLength);
                reset();
                return;
            }
            if (channel.count < 1 || channel.count > MOIP_MAX_CHANNELS) {
                trace.error(s_allocateChannels, channel.count);
                return;
            }
            if (m_spy)
                m_spy->log(sizeof(CMoipHeader), &packet.header, size, data);
            break;
        case MOIP_ALLOCATE_SUCCESS:
            channel.action = MOIP_ALLOCATE_SUCCESS;
            channel.count = data[2];
            if (length != channel.count + 7) {
                trace.error(s_allocatedLength);
                reset();
                return;
            }
            if (channel.count < 1 || channel.count > MOIP_MAX_CHANNELS) {
                trace.error(s_allocatedChannels, channel.count);
                return;
            }
            if (m_spy)
                m_spy->log(sizeof(CMoipHeader), &packet.header, size, data);
            break;
        case MOIP_ALLOCATE_FAILED:
            channel.action = MOIP_ALLOCATE_FAILED;
            if (length != 8) {
                trace.error(s_allocateFailedLength);
                reset();
                return;
            }
            if (m_spy)
                m_spy->log(sizeof(CMoipHeader), &packet.header, size, data);
            break;
        case MOIP_DEALLOCATE_REQUEST:
            channel.action = MOIP_DEALLOCATE_REQUEST;
            channel.count = data[2];
            if (length != channel.count + 7) {
                trace.error(s_deallocateLength);
                reset();
                return;
            }
            if (channel.count < 1 || channel.count > MOIP_MAX_CHANNELS) {
                trace.error(s_deallocateChannels, channel.count);
                return;
            }
            if (m_spy)
                m_spy->log(sizeof(CMoipHeader), &packet.header, size, data);
            break;
        case MOIP_DEALLOCATE_SUCCESS:
            channel.action = MOIP_DEALLOCATE_SUCCESS;
            channel.count = data[2];
            if (length != channel.count + 7) {
                trace.error(s_deallocatedLength);
                reset();
                return;
            }
            if (m_spy)
                m_spy->log(sizeof(CMoipHeader), &packet.header, size, data);
            break;
        case MOIP_DEALLOCATE_FAILED:
            channel.action = MOIP_DEALLOCATE_FAILED;
            if (length != 8) {
                trace.error(s_deallocateFailedLength);
                reset();
                return;
            }
            if (m_spy)
                m_spy->log(sizeof(CMoipHeader), &packet.header, size, data);
            break;
        default:
            trace.warning(s_unexpectedChannel, subtype);
            reset();
            return;
        }
        switch (subtype) {
        case MOIP_ALLOCATE_REQUEST:
            channel.fblockId = data[0];
            channel.instanceId = data[1];
            for (unsigned i = 0; i < channel.count; i++) {
                channels.writeByte(data[3 + 2 * i]);
                channels.writeByte(data[4 + 2 * i]);
            }
            trace.info(s_allocate, m_counters[MOIP_SYNC_CHANNEL - 1].session, channel.count);
            break;
        case MOIP_ALLOCATE_SUCCESS:
            channel.fblockId = data[0];
            channel.instanceId = data[1];
            for (unsigned i = 0; i < channel.count; i++)
                channels.writeByte(data[3 + i]);
            trace.info(s_allocated, m_counters[MOIP_SYNC_CHANNEL - 1].session, channel.count);
            break;
        case MOIP_ALLOCATE_FAILED:
            channel.fblockId = data[0];
            channel.instanceId = data[1];
            channel.error = data[3] | data[2] << 8;
            trace.info(s_allocateFailed, m_counters[MOIP_SYNC_CHANNEL - 1].session, channel.error);
            break;
        case MOIP_DEALLOCATE_REQUEST:
            channel.fblockId = data[0];
            channel.instanceId = data[1];
            for (unsigned i = 0; i < channel.count; i++)
                channels.writeByte(data[3 + i]);
            trace.info(s_deallocate, m_counters[MOIP_SYNC_CHANNEL - 1].session, channel.count);
            break;
        case MOIP_DEALLOCATE_SUCCESS:
            channel.fblockId = data[0];
            channel.instanceId = data[1];
            for (unsigned i = 0; i < channel.count; i++)
                channels.writeByte(data[3 + i]);
            trace.info(s_deallocated, m_counters[MOIP_SYNC_CHANNEL - 1].session, channel.count);
            break;
        case MOIP_DEALLOCATE_FAILED:
            channel.fblockId = data[0];
            channel.instanceId = data[1];
            channel.error = data[3] | data[2] << 8;
            trace.info(s_deallocateFailed, m_counters[MOIP_SYNC_CHANNEL - 1].session, channel.error);
            break;
        default:
            hbFail(844, s_file, s_invalidChannel);
            break;
        }
        {
            CHBMostOverIPEvent event(channel, channels);
            event.send();
        }
        m_counters[MOIP_SYNC_CHANNEL - 1].session++;
        m_counters[MOIP_SYNC_CHANNEL - 1].total++;
        break;
    }
    case MOIP_PROTOCOL_VERSION: {
        if (length != 8) {
            trace.error(s_versionLength);
            reset();
            return;
        }
        CMoipVersion version;
        version.major = data[1] | data[0] << 8;
        version.minor = data[3] | data[2] << 8;
        {
            CHBMostOverIPEvent event(version);
            event.send();
        }
        m_counters[MOIP_PROTOCOL_VERSION - 1].session++;
        m_counters[MOIP_PROTOCOL_VERSION - 1].total++;
        trace.info(s_version, m_counters[MOIP_PROTOCOL_VERSION - 1].session, version.major, version.minor);
        break;
    }
    case MOIP_SHUTDOWN:
        onShutdown(subtype, length, &packet.header, data);
        break;
    default:
        trace.warning(s_unexpectedData);
        reset();
        break;
    }
}
