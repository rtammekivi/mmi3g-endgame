/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CBrowserErrorC1ERKS_=0x08f66bb8 _ZN13CBrowserErrorD1Ev=0x08f66bcc _ZN16CBrowserTimerMsgC1Eiii=0x083a6428 _ZN18CBrowserHttpStatusD1Ev=0x08f66c20 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CSGBrowserImpl.h"

extern const char s_preferencesActivated[] __asm__("s_094e862c");
extern const char s_restartNecessary[] __asm__("s_094e8644");
extern const char s_default[] __asm__("s_094e8658");
extern const char s_setPreferences[] __asm__("s_094e8660");
extern const char s_error[] __asm__("s_094e8974");
extern const char s_httpStatus[] __asm__("s_094e89b0");
extern const char s_httpStatusOk[] __asm__("s_094e89cc");
extern const char s_timerEvent[] __asm__("s_094e8b38");
extern const char s_timerDurationZero[] __asm__("s_094e8b68");

void CSGBrowserImpl::processEvent(const CBrowserPreferencesEvent &event)
{
    CHBTrace trace(&traceEvent);
    CHBString result;
    switch (event.m_result.get()) {
    case 0:
        result = CHBString(s_preferencesActivated);
        break;
    case 1:
        result = CHBString(s_restartNecessary);
        break;
    default:
        result = CHBString(s_default);
        break;
    }
    trace.info(s_setPreferences, result.c_str());
    int preferences = event.m_result.get();
    onPreferencesSet(preferences);
}

void CSGBrowserImpl::processEvent(const CBrowserErrorEvent &event)
{
    CHBTrace trace(&traceDevCtrl);
    CBrowserError error = event.m_error.get();
    CHBString name = errorName(error);
    trace.info(s_error, error.m_code, name.c_str());
    CBrowserError argument = event.m_error.get();
    onError(argument);
}

void CSGBrowserImpl::processEvent(const CBrowserHttpStatusEvent &event)
{
    if (event.m_status.get().m_code != 200) {
        CHBTrace trace(&traceDevCtrl);
        trace.info(s_httpStatus, event.m_status.get().m_code);
    } else {
        CHBTrace trace(&traceEvent);
        trace.info(s_httpStatusOk, event.m_status.get().m_code);
    }
    CBrowserHttpStatus status = event.m_status.get();
    onHttpStatus(status);
}

void CSGBrowserImpl::processEvent(const CBrowserTimerEvent &event)
{
    CHBTrace trace(&traceTimer);
    const CBrowserTimerData &data = event.data();
    if (data.m_command == CBrowserTimerData::Start) {
        int duration = data.m_duration;
        if (m_timer.isRunning())
            m_timer.stop();
        trace.info(s_timerEvent, duration);
        if (duration == 0) {
            trace.warning(s_timerDurationZero);
            if (!m_queue->hasTimerMsg()) {
                CBrowserTimerMsg *msg = new CBrowserTimerMsg(15, 0, 1);
                m_queue->post(0, msg);
            }
        } else
            m_timer.start(duration, 1);
    } else if (data.m_command == CBrowserTimerData::Stop) {
        if (m_timer.isRunning())
            m_timer.stop();
    }
}
