/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CISMOIPSpyC1EiPKc=0x08df604c _ZN28CHBMostOverIPEventSerializerC1EP17IMoipServerSocketP21IMoipSpyConfiguration=0x08df3420 _Znwj=0x0807e738 memset=0x0804b7cc memcpy=0x08049910 getenv=0x08049494 sscanf=0x0804b4d8 */
#include "CHBMostOverIPEventSerializer.h"

extern "C" {
void *memset(void *to, int value, size_t size);
void *memcpy(void *to, const void *from, size_t size);
char *getenv(const char *name);
int sscanf(const char *text, const char *format, ...);
}

unsigned hbStrlen(const char *text) __asm__("FUN_0804cc08");

extern const CHBTraceInfo traceSerializer __asm__("d_09d10348");
extern const char s_spy[] __asm__("s_0985ab1c");
extern const char s_number[] __asm__("s_0985ab24");
extern const char s_spyLogName[] __asm__("s_0985ab28");
extern const char s_file[] __asm__("s_0985ac4c");
extern const char s_netOn[] __asm__("s_0985ad24");
extern const char s_netOff[] __asm__("s_0985ad44");
extern const char s_virtualZero[] __asm__("s_0985ad64");
extern const char s_mostMessage[] __asm__("s_0985ad8c");
extern const char s_deviceId[] __asm__("s_0985add8");
extern const char s_shutdown[] __asm__("s_0985adec");
extern const char s_allocateNoChannels[] __asm__("s_0985ae2c");
extern const char s_allocateSuccess[] __asm__("s_0985ae58");
extern const char s_allocateFailed[] __asm__("s_0985ae7c");
extern const char s_deallocateNoChannels[] __asm__("s_0985aec8");
extern const char s_deallocateSuccess[] __asm__("s_0985aef4");
extern const char s_deallocateFailed[] __asm__("s_0985af18");

CHBMostOverIPEventSerializer::CHBMostOverIPEventSerializer(IMoipServerSocket *socket,
                                                           IMoipSpyConfiguration *configuration)
    : m_socket(socket), m_configuration(configuration), m_spy(0)
{
    memset(&m_statistics, 0, sizeof(m_statistics));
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

void CHBMostOverIPEventSerializer::sendNetworkStatus(int status)
{
    CHBTrace trace(&traceSerializer);
    if (status != MOIP_NET_ON && status != MOIP_NET_OFF && status != MOIP_VIRTUAL_ZERO)
        hbAssertFailed(261, s_file);
    switch (status) {
    case MOIP_NET_ON:
        trace.info(s_netOn);
        break;
    case MOIP_NET_OFF:
        trace.info(s_netOff);
        break;
    case MOIP_VIRTUAL_ZERO:
        trace.info(s_virtualZero);
        break;
    }
    CMoipHeader packet;
    packet.setLength(sizeof(packet));
    packet.type = MOIP_NETWORK_STATUS;
    packet.subtype = status;
    send(&packet, sizeof(packet));
    m_statistics.networkStatus++;
    m_statistics.totalNetworkStatus++;
}

void CHBMostOverIPEventSerializer::sendMostMessage(const CHBMostOutMessage &message)
{
    CHBTrace trace(&traceSerializer);
    CMoipMostPacket packet;
    unsigned short size = message.data.m_size;
    unsigned short length = size + CMoipMostPacket::HEADER_SIZE;
    if (length > MOIP_MAX_MESSAGE_SIZE) {
        hbAssertFailed(310, s_file);
        return;
    }
    packet.setLength(length);
    packet.type = MOIP_MOST_MESSAGE;
    packet.subtype = MOIP_NO_SUBTYPE;
    packet.setDeviceId(message.deviceId());
    packet.fblockId = message.fblock();
    packet.instanceId = message.instance();
    packet.setFunctionId(message.functionId());
    packet.opType = message.operation();
    packet.flags = 0;
    if (message.m_status == 1)
        packet.flags = 1;
    int packetSize = CMoipMostPacket::HEADER_SIZE;
    if (size > 0 && size <= MOIP_INLINE_DATA_SIZE) {
        memcpy(packet.data, streamBytes(&message.data), size);
        packetSize = size + CMoipMostPacket::HEADER_SIZE;
    }
    int isSent = m_socket->stream()->writeAll(&packet, packetSize);
    if (isSent) {
        if (size > MOIP_INLINE_DATA_SIZE)
            isSent = m_socket->stream()->writeAll(streamBytes(&message.data), size);
    }
    if (isSent && m_spy) {
        if (size > MOIP_INLINE_DATA_SIZE) {
            const unsigned char *data = streamBytes(&message.data);
            m_spy->log(packetSize, &packet, size, data);
        } else
            m_spy->log(packetSize, &packet, 0, 0);
    }
    m_statistics.mostMessages++;
    m_statistics.totalMostMessages++;
    trace.info(s_mostMessage, m_statistics.mostMessages, message.deviceId(), message.fblock(), message.instance(),
               message.functionId(), message.operation(), size);
}

void CHBMostOverIPEventSerializer::sendDeviceId(unsigned short deviceId)
{
    CHBTrace trace(&traceSerializer);
    CMoipDeviceIdPacket packet;
    packet.setLength(sizeof(packet));
    packet.type = MOIP_DEVICE_ID;
    packet.subtype = MOIP_NO_SUBTYPE;
    packet.setDeviceId(deviceId);
    send(&packet, sizeof(packet));
    m_statistics.totalDeviceIds++;
    trace.info(s_deviceId, ++m_statistics.deviceIds, deviceId);
}

void CHBMostOverIPEventSerializer::sendShutdown(int state)
{
    CHBTrace trace(&traceSerializer);
    CMoipHeader packet;
    packet.setLength(sizeof(packet));
    packet.type = MOIP_SHUTDOWN;
    packet.subtype = state;
    send(&packet, sizeof(packet));
    m_statistics.totalShutdowns++;
    trace.info(s_shutdown, ++m_statistics.shutdowns, state);
}

void CHBMostOverIPEventSerializer::sendAllocateSuccess(unsigned char fblockId, unsigned char instanceId,
                                                       CHBMessageStream &channels)
{
    CHBTrace trace(&traceSerializer);
    CMoipChannelsPacket packet;
    packet.type = MOIP_SYNC_CHANNEL;
    packet.subtype = MOIP_ALLOCATE_SUCCESS;
    packet.fblockId = fblockId;
    packet.instanceId = instanceId;
    unsigned count = channels.m_size;
    packet.count = count;
    if (count == 0 || channels.m_size > (unsigned)MOIP_MAX_CHANNELS) {
        trace.error(s_allocateNoChannels, count);
        return;
    }
    channels.m_position = 0;
    unsigned short length = channels.read(packet.channels, MOIP_MAX_CHANNELS) + 7;
    packet.setLength(length);
    int isSent = 1;
    if (m_socket->stream()->write(&packet, length) != length)
        isSent = 0;
    if (isSent && m_spy)
        m_spy->log(length, &packet, 0, 0);
    m_statistics.totalSyncChannels++;
    trace.info(s_allocateSuccess, ++m_statistics.syncChannels, channels.m_size);
}

void CHBMostOverIPEventSerializer::sendAllocateFailed(unsigned char fblockId, unsigned char instanceId,
                                                      unsigned short error)
{
    CHBTrace trace(&traceSerializer);
    CMoipChannelErrorPacket packet;
    packet.type = MOIP_SYNC_CHANNEL;
    packet.subtype = MOIP_ALLOCATE_FAILED;
    packet.lengthLow = sizeof(packet);
    packet.lengthHigh = sizeof(packet) >> 8;
    packet.fblockId = fblockId;
    packet.instanceId = instanceId;
    packet.setError(error);
    send(&packet, sizeof(packet));
    m_statistics.totalSyncChannels++;
    trace.info(s_allocateFailed, ++m_statistics.syncChannels, error);
}

void CHBMostOverIPEventSerializer::sendDeallocateSuccess(unsigned char fblockId, unsigned char instanceId,
                                                         CHBMessageStream &channels)
{
    CHBTrace trace(&traceSerializer);
    CMoipChannelsPacket packet;
    packet.type = MOIP_SYNC_CHANNEL;
    packet.subtype = MOIP_DEALLOCATE_SUCCESS;
    packet.fblockId = fblockId;
    packet.instanceId = instanceId;
    unsigned count = channels.m_size;
    packet.count = count;
    if (count == 0 || channels.m_size > (unsigned)MOIP_MAX_CHANNELS) {
        trace.error(s_deallocateNoChannels, count);
        return;
    }
    channels.m_position = 0;
    unsigned short length = channels.read(packet.channels, MOIP_MAX_CHANNELS) + 7;
    packet.setLength(length);
    int isSent = 1;
    if (m_socket->stream()->write(&packet, length) != length)
        isSent = 0;
    if (isSent && m_spy)
        m_spy->log(length, &packet, 0, 0);
    m_statistics.totalSyncChannels++;
    trace.info(s_deallocateSuccess, ++m_statistics.syncChannels, channels.m_size);
}

void CHBMostOverIPEventSerializer::sendDeallocateFailed(unsigned char fblockId, unsigned char instanceId,
                                                        unsigned short error)
{
    CHBTrace trace(&traceSerializer);
    CMoipChannelErrorPacket packet;
    packet.type = MOIP_SYNC_CHANNEL;
    packet.subtype = MOIP_DEALLOCATE_FAILED;
    packet.lengthLow = sizeof(packet);
    packet.lengthHigh = sizeof(packet) >> 8;
    packet.fblockId = fblockId;
    packet.instanceId = instanceId;
    packet.setError(error);
    send(&packet, sizeof(packet));
    m_statistics.totalSyncChannels++;
    trace.info(s_deallocateFailed, ++m_statistics.syncChannels, error);
}
