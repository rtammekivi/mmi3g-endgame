/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 memcpy=0x08049910 _ZN9CMmeEventC1Eiy=0x083e31bc _ZN9CMmeEventD1Ev=0x083e33e8 */
#include "CHBTrace.h"
#include "CGMmeDevCtrl.h"

extern const CHBTraceInfo traceStatus __asm__("d_09cda0c0");
extern const CHBTraceInfo tracePolling __asm__("d_09cda0b4");
extern const CHBTraceInfo traceEvent __asm__("d_09cda0cc");
extern const char sTimeStatus[] __asm__("s_094f8814");
extern const char sByteStatus[] __asm__("s_094f8870");
extern const char sStatus[] __asm__("s_094f88c0");
extern const char sUnknownUnits[] __asm__("s_094f88f8");
extern const char sNotifyEvent[] __asm__("s_094f89dc");
extern const char sPollingWorker[] __asm__("s_094f8cbc");
extern const char sPollingStarted[] __asm__("s_094f8cd8");
extern const char sPollingFailed[] __asm__("s_094f8d08");

const char *eventTypeName(int type) __asm__("FUN_08f9c55c");
void traceNotice(CHBTrace *trace, const char *format, ...) __asm__("FUN_08079ae4");

int CGMmeDevCtrl::pollingState()
{
    int result = 4;
    if (m_pollingWorker == 0x7fff && (m_state == READYSTATE_INITIALIZING || m_state == READYSTATE_OPERATIONAL))
        result = 0;
    else if (m_pollingWorker != 0x7fff && (m_state == READYSTATE_INITIALIZING || m_state == READYSTATE_OPERATIONAL))
        result = 1;
    else if (m_state == READYSTATE_NOT_CONNECTED)
        result = 1;
    else if (m_state == READYSTATE_SHUTDOWN)
        result = 3;
    return result;
}

void CGMmeDevCtrl::onCopyStatus(const CMediaCopyStatusMessage &message)
{
    CHBTrace trace(&traceStatus);
    CMediaCopyStatus status = message.event().status();
    switch (status.m_units) {
    case 1:
        trace.info(sTimeStatus, status.m_queueId, status.m_sourceFileId, status.m_destinationFileId,
                   status.m_position, status.m_length);
        break;
    case 2:
        trace.info(sByteStatus, status.m_queueId, status.m_sourceFileId, status.m_destinationFileId,
                   status.m_position, status.m_length);
        break;
    case 0:
        trace.info(sStatus, status.m_queueId, status.m_sourceFileId, status.m_destinationFileId);
        break;
    default:
        trace.warning(sUnknownUnits, status.m_queueId, status.m_sourceFileId, status.m_destinationFileId);
        break;
    }
    m_rip.onCopyStatus(message);
}

void CGMmeDevCtrl::onEvent(const CMmeEventMessage &message)
{
    CHBTrace trace(&traceEvent);
    const CMmeEvent &event = message.event();
    trace.info(sNotifyEvent, eventTypeName(event.type()), event.type(), (unsigned)(event.data() >> 32),
               (unsigned)event.data(), event.data());
    if (event.type() == 1000) {
        if (event.data() != 0)
            m_fsm.eventWorkerConnected();
        else
            m_fsm.eventWorkerConnectionLost();
    } else if (event.type() == 18) {
        m_fsm.shutdownComplete();
    } else if (event.type() == 1001) {
        requestState(1);
    } else {
        m_global.onEvent(message);
        m_rip.onEvent(message);
        m_database.onEvent(message);
    }
}

int CGMmeDevCtrl::startPolling()
{
    CHBTrace trace(&tracePolling);
    if (m_pollingWorker == 0x7fff && (m_state == READYSTATE_INITIALIZING || m_state == READYSTATE_OPERATIONAL)) {
        m_pollingWorker = startPollingWorker(m_config->m_mmeDevice.c_str(), sPollingWorker);
        if (trace.isEnabled(64))
            trace.debug(sPollingStarted, readyStateName(m_state));
        return 1;
    }
    if (trace.isEnabled(32))
        traceNotice(&trace, sPollingFailed, readyStateName(m_state));
    return 0;
}

void CGMmeDevCtrl::onDatabaseState(int isConnected, int isRestart)
{
    if (isRestart)
        m_fsm.databaseRestarted(0);
    else
        m_fsm.dmsInitialized(isConnected);
}

void CGMmeDevCtrl::onHddState()
{
    if (m_state == READYSTATE_OPERATIONAL) {
        if (m_hdd.state() != 0 && m_hdd.state() != 2)
            m_state = READYSTATE_LIMITED;
        m_global.setReadyState(m_state);
    }
    if (m_state == READYSTATE_LIMITED) {
        if (m_hdd.state() == 0 || m_hdd.state() == 2)
            m_state = READYSTATE_OPERATIONAL;
        m_global.setReadyState(m_state);
    }
}
