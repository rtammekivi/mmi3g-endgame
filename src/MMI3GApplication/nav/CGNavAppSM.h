#ifndef CGNAVAPPSM_H
#define CGNAVAPPSM_H

#pragma interface

#include "CHBTrace.h"
#include "CSGNavProxies.h"
#include "CSGNavEvents.h"
#include "CSPHNavTraceCtrl.h"

#define TRACE_DEBUG(args) \
    do { \
        if (trace.isEnabled(64)) \
            trace.debug args; \
    } while (0)

#define NAV_CHECK_RESULT(event, nop, invalid, dataInvalid, requestError, requestBusy) \
    switch ((event).m_resultType) { \
    case RESULT_NOP: \
        trace.warning(nop); \
        break; \
    case RESULT_INVALID: \
        trace.warning(invalid); \
        break; \
    case RESULT_DATA_INVALID: \
        trace.warning(dataInvalid); \
        break; \
    case RESULT_REQUEST_ERROR: \
        trace.warning(requestError); \
        break; \
    case RESULT_REQUEST_BUSY: \
        trace.warning(requestBusy); \
        break; \
    }

#define NAV_CHECK_STATE(state, text) \
    if ((state) != NAV_STATE_VALID) \
        trace.warning(text);

enum {
    RESULT_NOP = 0,
    RESULT_INVALID = 513,
    RESULT_DATA_INVALID = 515,
    RESULT_REQUEST_ERROR = 516,
    RESULT_REQUEST_BUSY = 517
};

enum CNavBootstrapEvent { EVENT_BOOTSTRAP_WAITONDISCLAIMER = 0, EVENT_BOOTSTRAP_DONE = 1 };

class CGNavAppBase {
public:
    virtual ~CGNavAppBase();
    virtual void b1();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void b5();
    virtual void b6();
    virtual void onAdrModeChanged(const int &mode);
    CSGNavAppProxy *navDevCtrl() const __asm__("FUN_08135edc");
    void setSpeaking(const int &isSpeaking) __asm__("FUN_08129674");
};

class CGNavAppSM {
public:
    CGNavAppSM(CGNavAppBase *app);
    virtual ~CGNavAppSM();

protected:
    CGNavAppBase *m_app;
};

#endif
