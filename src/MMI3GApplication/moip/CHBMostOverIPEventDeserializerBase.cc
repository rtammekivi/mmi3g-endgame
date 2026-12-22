/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CISMOIPSpyC1EiPKc=0x08df604c _ZN34CHBMostOverIPEventDeserializerBaseC1EP17IMoipServerSockettP21IMoipSpyConfiguration=0x08df3e90 _ZTV34CHBMostOverIPEventDeserializerBase=0x0985aff4 _ZN17CMoipWorkerThreadC2Ev=0x08c781e8 _ZN18CHBMostOverIPEventC1ERK17CMoipNetworkState=0x08df5a34 _ZN18CHBMostOverIPEventC1ERK18CMoipShutdownState=0x08df57e4 _ZN18CHBMostOverIPEventD1Ev=0x08df5820 _Znwj=0x0807e738 memset=0x0804b7cc getenv=0x08049494 sscanf=0x0804b4d8 */
#include "CHBMostOverIPEventDeserializerBase.h"

extern "C" {
void *memset(void *to, int value, size_t size);
char *getenv(const char *name);
int sscanf(const char *text, const char *format, ...);
}

unsigned hbStrlen(const char *text) __asm__("FUN_0804cc08");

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
