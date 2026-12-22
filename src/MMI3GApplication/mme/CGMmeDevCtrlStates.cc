/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 memcpy=0x08049910 _ZN9CMmeEventC1Eiy=0x083e31bc _ZN9CMmeEventD1Ev=0x083e33e8 */
#include "CHBTrace.h"
#include "CGMmeDevCtrl.h"

extern const CHBTraceInfo traceDevCtrl __asm__("d_09cda0a8");
extern const char sShutdownRequested[] __asm__("s_094f89ac");
extern const char sJoinEventWorker[] __asm__("s_094f8a14");
extern const char sDisconnect[] __asm__("s_094f8a50");
extern const char sStopReconnectTimer[] __asm__("s_094f8a90");
extern const char sDeinitialize[] __asm__("s_094f8ad0");
extern const char sConnect[] __asm__("s_094f8bc8");
extern const char sStartReconnectTimer[] __asm__("s_094f8c04");
extern const char sStartEventWorker[] __asm__("s_094f8c40");
extern const char sEventWorker[] __asm__("s_094f8c6c");
extern const int reconnectTimeout __asm__("d_09942dec");

const char *boolName(int value) __asm__("FUN_08f75d98");

static inline void subscribe(CGMmeDevCtrl *devCtrl)
{
    subscribeCopyStatus(devCtrl);
}

static inline void unsubscribe(CGMmeDevCtrl *devCtrl)
{
    unsubscribeCopyStatus(devCtrl);
}

static inline void post(CMmeEventMessage *message, CGMmeDevCtrl *devCtrl)
{
    message->setReceiver(devCtrl);
    message->post();
}

void CGMmeDevCtrl::restartDeviceDetection()
{
    CGMmeGlobalOnOffFSM &fsm = m_fsm;
    fsm.setRestartMode(CGMmeGlobalOnOffFSM::RECONNECT);
    cancelThread(m_eventWorker);
    m_eventWorker = 0x7fff;
    fsm.reanimate();
}

void CGMmeDevCtrl::shutdownAndRestart(const int &isRestart)
{
    CHBTrace trace(&traceDevCtrl);
    if (isRestart)
        m_fsm.setRestartMode(CGMmeGlobalOnOffFSM::RESTART);
    else
        m_fsm.setRestartMode(CGMmeGlobalOnOffFSM::SHUTDOWN);
    if (trace.isEnabled(64))
        trace.debug(sShutdownRequested, boolName(isRestart), m_fsm.restartMode());
}

void CGMmeDevCtrl::enterOperational()
{
    switch (m_hdd.state()) {
    case 0:
    case 2:
        m_state = READYSTATE_OPERATIONAL;
        break;
    default:
        m_state = READYSTATE_LIMITED;
        break;
    }
    m_fsm.setRestartMode(CGMmeGlobalOnOffFSM::RECONNECT);
    m_global.setReadyState(m_state);
    m_rip.resume();
}

void CGMmeDevCtrl::disconnect(int leaveEventWorker)
{
    CHBTrace trace(&traceDevCtrl);
    if (m_pollingWorker != 0x7fff) {
        cancelThread(m_pollingWorker);
        m_pollingWorker = 0x7fff;
    }
    if (!leaveEventWorker) {
        trace.info(sJoinEventWorker, readyStateName(m_state));
        cancelThread(m_eventWorker);
        m_eventWorker = 0x7fff;
    }
    if (m_api.isConnected()) {
        trace.info(sDisconnect, readyStateName(m_state));
        m_api.close();
        setConnected(0);
    } else {
        trace.info(sStopReconnectTimer, readyStateName(m_state));
        m_timer.stop();
    }
}

void CGMmeDevCtrl::deinitialize(int leaveEventWorker)
{
    CHBTrace trace(&traceDevCtrl);
    if (!m_isInitialized)
        return;
    if (m_audioSource)
        m_audioSource->deinitialize();
    m_global.deinitialize();
    m_rip.deinitialize();
    m_database.deinitialize();
    m_databaseImpl.deinitialize();
    m_hdd.deinitialize();
    unsubscribe(this);
    m_jobs.stop();
    m_abortJobs.stop();
    trace.info(sDeinitialize, leaveEventWorker);
    disconnect(leaveEventWorker);
    m_isInitialized = 0;
}

void CGMmeDevCtrl::connect()
{
    CHBTrace trace(&traceDevCtrl);
    m_database.setConnected(1);
    if (!m_api.open(0)) {
        trace.info(sConnect, readyStateName(m_state), readyStateName(READYSTATE_INITIALIZING));
        m_state = READYSTATE_INITIALIZING;
        m_global.setReadyState(m_state);
        setConnected(1);
    } else {
        trace.info(sStartReconnectTimer, readyStateName(m_state));
        m_timer.start(reconnectTimeout, 1);
    }
}

void CGMmeDevCtrl::initialize()
{
    CHBTrace trace(&traceDevCtrl);
    if (m_isInitialized)
        return;
    m_state = READYSTATE_NOT_CONNECTED;
    m_global.setReadyState(m_state);
    if (m_audioSource)
        m_audioSource->initialize();
    m_global.initialize();
    m_rip.initialize();
    m_database.initialize();
    m_databaseImpl.initialize();
    m_hdd.initialize();
    subscribe(this);
    trace.info(sStartEventWorker);
    m_eventWorker = startEventWorker(m_config->m_mmeDevice.c_str(), sEventWorker);
    m_isInitialized = 1;
}

void CGMmeDevCtrl::restart()
{
    if (m_fsm.restartMode() == CGMmeGlobalOnOffFSM::RESTART) {
        cancelThread(m_eventWorker);
        m_eventWorker = 0x7fff;
        initialize();
    } else if (m_fsm.restartMode() == CGMmeGlobalOnOffFSM::RESTART_WORKER) {
        cancelThread(m_eventWorker);
        m_eventWorker = 0x7fff;
        m_eventWorker = startEventWorker(m_config->m_mmeDevice.c_str(), sEventWorker);
    } else if (m_fsm.restartMode() == CGMmeGlobalOnOffFSM::RECONNECT) {
        disconnect(0);
        m_eventWorker = startEventWorker(m_config->m_mmeDevice.c_str(), sEventWorker);
    }
}

void CGMmeDevCtrl::enterShutdown()
{
    int error = m_api.shutdown();
    if (!error) {
        m_state = READYSTATE_SHUTDOWN;
        m_global.setReadyState(m_state);
    } else if (error == 2) {
        CMmeEventMessage *message = createMmeEventMessage(CMmeEvent(1001, 0));
        post(message, this);
    }
}

void CGMmeDevCtrl::enterDisconnect()
{
    m_fsm.setRestartMode(CGMmeGlobalOnOffFSM::SHUTDOWN);
    m_state = READYSTATE_OFF;
}

void CGMmeDevCtrl::enterNotConnected()
{
    m_fsm.setRestartMode(CGMmeGlobalOnOffFSM::INITIALIZE);
    initialize();
}
