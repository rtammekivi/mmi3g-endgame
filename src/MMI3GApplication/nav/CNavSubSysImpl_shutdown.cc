/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
#include "CNavSubSysImpl.h"

extern const char shutdownInit[] __asm__("s_09486050");
extern const char shutdownNotOk[] __asm__("s_09486068");
extern const char shutdownTimeout[] __asm__("s_09486084");
extern const char shutdownOk[] __asm__("s_094860a0");
extern const char shutdownActive[] __asm__("s_094860bc");
extern const char startDelayed[] __asm__("s_09486118");
extern const char startShutDown[] __asm__("s_09486140");
extern const char powerDownStatusChanged[] __asm__("s_09486158");
extern const char unexpectedUpdate[] __asm__("s_09486170");
extern const char unhandledEvent[] __asm__("s_0948619c");
extern const char statusTimeout[] __asm__("s_09486264");
extern const char cancelTimeout[] __asm__("s_0948629c");
extern const char delayedStart[] __asm__("s_094862b4");
extern const char delayedCancel[] __asm__("s_094862d8");

extern const int shutdownDelay __asm__("d_09a334cc");

void CNavSubSysImpl::traceShutdownStatus()
{
    switch (shutdownStatus()) {
    case NAV_SHUTDOWN_INIT:
        m_logger.info(2, shutdownInit, m_powerDownStatus);
        break;
    case NAV_SHUTDOWN_NOT_OK:
        m_logger.info(2, shutdownNotOk, m_powerDownStatus);
        break;
    case NAV_SHUTDOWN_TIMEOUT:
        m_logger.info(2, shutdownTimeout, m_powerDownStatus);
        break;
    case NAV_SHUTDOWN_OK:
        m_logger.info(2, shutdownOk, m_powerDownStatus);
        break;
    case NAV_SHUTDOWN_ACTIVE:
        m_logger.info(2, shutdownActive, m_powerDownStatus);
        break;
    }
}

void CNavSubSysImpl::requestStartShutDown()
{
    m_cancelTimer.stop();
    if (m_isDelaying) {
        m_delayedRequest = 1;
        traceText(2, startDelayed);
        return;
    }
    traceText(2, startShutDown);
    m_shutdownTimer.start(10000, 1);
    traceShutdownStatus();
    m_delayTimer.start(shutdownDelay, 1);
    m_isDelaying = 1;
    m_powerOnOff->requestPowerDown();
}

void CNavSubSysImpl::processEvent(const SNCUpdateEvent &event)
{
    unsigned id = event.m_update.m_id;
    switch (id) {
    case 0xc0000000: {
        int state = m_powerOnOff->m_updateState;
        unsigned status = m_powerOnOff->powerDownStatus();
        if (state == 2) {
            switch (status) {
            case 1:
            case 3:
                m_shutdownTimer.stop();
                setShutdownStatus(NAV_SHUTDOWN_OK);
                break;
            case 0:
                m_cancelTimer.stop();
                setShutdownStatus(NAV_SHUTDOWN_NOT_OK);
                break;
            case 2:
                setShutdownStatus(NAV_SHUTDOWN_ACTIVE);
                break;
            }
            if (status != m_powerDownStatus) {
                m_logger.info(2, powerDownStatusChanged, m_powerDownStatus, status);
                m_powerDownStatus = status;
                traceShutdownStatus();
            }
        }
        break;
    }
    case 0xc0000001:
    case 0xfffffffe:
        break;
    default:
        traceText(2, unexpectedUpdate);
        m_logger.warning(2, unhandledEvent, id);
        break;
    }
}

void CNavSubSysImpl::onTimer(const CHBTimerEvent &event)
{
    if (hbTimerEquals(event.m_timer, &m_startTimer))
        traceShutdownStatus();
    if (hbTimerEquals(event.m_timer, &m_shutdownTimer)) {
        traceText(2, statusTimeout);
        m_shutdownTimer.stop();
        setShutdownStatus(NAV_SHUTDOWN_TIMEOUT);
    }
    if (hbTimerEquals(event.m_timer, &m_cancelTimer) && m_powerDownStatus) {
        m_logger.error(2, cancelTimeout);
        m_cancelTimer.stop();
        requestCancelShutDown();
    }
    if (hbTimerEquals(event.m_timer, &m_delayTimer)) {
        m_isDelaying = 0;
        if (m_delayedRequest) {
            if (m_delayedRequest == 1) {
                m_delayedRequest = 0;
                traceText(2, delayedStart);
                requestStartShutDown();
            } else if (m_delayedRequest == 2) {
                m_delayedRequest = 0;
                traceText(2, delayedCancel);
                requestCancelShutDown();
            }
        }
    }
}
