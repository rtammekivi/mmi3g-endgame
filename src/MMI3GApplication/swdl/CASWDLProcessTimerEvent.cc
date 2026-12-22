/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN19CASWDLTimerListenerD2Ev=0x080857fc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZTV23CASWDLProcessTimerEvent=0x095c0060 _ZN23CASWDLProcessTimerEventD0Ev=0x086a175c _ZN23CASWDLProcessTimerEventD1Ev=0x086a1958 _ZN11CSWTimerMapD1Ev=0x086a14a4 _ZN13CSWTimerIdMapD1Ev=0x0861dc2c _ZN20CASWDLEventProcessorD2Ev=0x086cc380 */
/* asmtree-syms: */
#include "CASWDLProcessTimerEvent.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo s_traceStopProcessing __asm__("d_09ce4a90");
extern const CHBTraceInfo s_traceStopTimers __asm__("d_09ce4b5c");
extern const CHBTraceInfo s_traceRemoveName __asm__("d_09ce4b74");
extern const CHBTraceInfo s_traceSetId __asm__("d_09ce4b80");
extern const CHBTraceInfo s_traceDeviceId __asm__("d_09ce4b8c");
extern const CHBTraceInfo s_traceStopTimer __asm__("d_09ce4ba4");
extern const CHBTraceInfo s_traceCreate __asm__("d_09ce4bb0");
extern const char s_deviceId[] __asm__("s_095c02fc");
extern const char s_name[] __asm__("s_095c0120");
extern const char s_keyFormat[] __asm__("s_095c0320");
extern const char s_file[] __asm__("s_095c0328");
extern const char s_setId[] __asm__("s_095c0344");
extern const char s_create[] __asm__("s_095c0364");
extern const char s_exists[] __asm__("s_095c0384");
extern const char s_remove[] __asm__("s_095c055c");
extern const char s_notFound[] __asm__("s_095c0574");
extern const char s_notFoundIgnored[] __asm__("s_095c059c");
extern const char s_stopTimer[] __asm__("s_095c05d8");
extern const char s_noTimer[] __asm__("s_095c05d4");
extern const char s_stopTimers[] __asm__("s_095c05f0");
extern const char s_stopProcessing[] __asm__("s_095c06ac");

CASWDLProcessTimerEvent::~CASWDLProcessTimerEvent()
{
    deleteTimers(m_deviceTimers);
    deleteTimers(m_blockTimers);
    deleteTimers(m_resetTimers);
    deleteTimers(m_checkTimers);
    deleteTimers(m_requestTimers);
    deleteTimers(m_eraseTimers);
    deleteTimers(m_versionTimers);
    deleteTimers(m_retryTimers);
    deleteTimers(m_progressTimers);
    if (m_mediaTimer) {
        delete m_mediaTimer;
        m_mediaTimer = 0;
    }
    if (m_shutdownTimer) {
        delete m_shutdownTimer;
        m_shutdownTimer = 0;
    }
    if (m_startTimer) {
        delete m_startTimer;
        m_startTimer = 0;
    }
    if (m_releaseTimer) {
        delete m_releaseTimer;
        m_releaseTimer = 0;
    }
}

void CASWDLProcessTimerEvent::onTimer(const CSWTimer *timer)
{
    int id = 0xffff;
    if (m_startTimer && m_startTimer->matches(timer))
        m_handler->onStartTimer();
    else if (isDeviceTimer(timer, id))
        m_handler->onDeviceTimer(deviceId(m_deviceName, id));
    else if (isBlockTimer(timer, id))
        m_handler->onBlockTimer(deviceId(m_blockName, id));
    else if (isRequestTimer(timer, id))
        m_handler->onRequestTimer(deviceId(m_requestName, id));
    else if (isEraseTimer(timer, id))
        m_handler->onEraseTimer(deviceId(m_eraseName, id));
    else if (isResetTimer(timer, id))
        m_handler->onResetTimer(deviceId(m_resetName, id));
    else if (isCheckTimer(timer, id))
        m_handler->onCheckTimer(deviceId(m_checkName, id));
    else if (m_mediaTimer && m_mediaTimer->matches(timer))
        m_handler->onMediaTimer();
    else if (isVersionTimer(timer, id))
        m_handler->onVersionTimer(deviceId(m_versionName, id));
    else if (m_releaseTimer && m_releaseTimer->matches(timer))
        m_handler->onReleaseTimer();
    else if (isRetryTimer(timer, id))
        m_handler->onRetryTimer(deviceId(m_retryName, id));
    else if (m_shutdownTimer && m_shutdownTimer->matches(timer))
        m_handler->onShutdownTimer();
    else if (isProgressTimer(timer, id))
        m_handler->onProgressTimer(deviceId(m_progressName, id));
}

int CASWDLProcessTimerEvent::deviceId(const CHBString &name, int id)
{
    CHBTrace trace(&s_traceDeviceId);
    trace.info(s_deviceId, s_name, name.c_str(), id);
    CHBString key;
    key.format(s_keyFormat, name.c_str(), id);
    int index = m_ids.find(key);
    if (index == -1)
        hbAssertFailed(711, s_file);
    return m_ids.at(index);
}

void CASWDLProcessTimerEvent::setId(const CHBString &name, int id)
{
    CHBTrace trace(&s_traceSetId);
    trace.info(s_setId, s_name, name.c_str(), id);
    m_ids.insert(name, id);
}

CSWTimer *CASWDLProcessTimerEvent::createTimerOnDemand(const CHBString &name, int id, CSWTimerMap &timers)
{
    CHBTrace trace(&s_traceCreate);
    trace.info(s_create, s_name, name.c_str(), id);
    CSWTimer *timer = 0;
    CHBString key;
    key.format(s_keyFormat, name.c_str(), id);
    int index = timers.find(id);
    if (index != -1) {
        trace.info(s_exists, s_name);
        timer = timers.at(index);
    } else {
        createTimer(timer, key);
        timers.insert(id, timer);
    }
    setId(key, id);
    return timer;
}

void CASWDLProcessTimerEvent::removeName(const CHBString &name, int expected)
{
    CHBTrace trace(&s_traceRemoveName);
    int index = m_ids.find(name);
    if (index != -1) {
        trace.info(s_remove, s_name, name.c_str());
        m_ids.removeAt(index);
    } else if (expected) {
        trace.info(s_notFound, s_name, name.c_str());
    } else {
        trace.info(s_notFoundIgnored, s_name, name.c_str());
    }
}

void CASWDLProcessTimerEvent::stopTimer(CSWTimer *timer, const CHBString &name, int expected)
{
    CHBTrace trace(&s_traceStopTimer);
    trace.info(s_stopTimer, s_name, timer ? timer->name().c_str() : s_noTimer, name.c_str());
    if (timer) {
        timer->stop();
        removeName(name, expected);
    }
}

void CASWDLProcessTimerEvent::stopTimers(const CHBString &name, int id, CSWTimerMap &timers, int expected)
{
    CHBTrace trace(&s_traceStopTimers);
    trace.info(s_stopTimers, s_name, name.c_str(), id);
    if (id == 0xffff) {
        for (int i = 0; i < timers.count(); i++) {
            CSWTimer *timer = timers.at(i);
            CHBString key;
            key.format(s_keyFormat, name.c_str(), id);
            stopTimer(timer, key, expected);
        }
    } else {
        int index = timers.find(id);
        if (index != -1) {
            CSWTimer *timer = timers.at(index);
            CHBString key;
            key.format(s_keyFormat, name.c_str(), id);
            stopTimer(timer, key, expected);
        }
    }
}

void CASWDLProcessTimerEvent::stopProcessing(int id)
{
    CHBTrace trace(&s_traceStopProcessing);
    trace.info(s_stopProcessing, s_name);
    stopTimers(m_resetName, id, m_resetTimers, 0);
    stopTimers(m_checkName, id, m_checkTimers, 0);
}

void CASWDLProcessTimerEvent::removeIds(int id)
{
    if (id == 0xffff) {
        m_ids.removeAll();
    } else {
        for (int i = m_ids.count() - 1; i >= 0; i--) {
            if (m_ids.entry(i).m_id == id)
                m_ids.removeAt(i);
        }
    }
}
