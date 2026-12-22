#ifndef CGNAVAPPONOFFSM_H
#define CGNAVAPPONOFFSM_H

#pragma interface

#include "CGNavAppSM.h"

const char *languageLoadStatusName(int status) __asm__("FUN_08339b54");

class CGNavAppOnOffInterface {
public:
    CGNavAppOnOffInterface();
    virtual void activate() = 0;
    virtual void confirmDisclaimer() = 0;
    virtual int isNavOperable() const = 0;
    virtual void setNavOperable(const int &isOperable) = 0;
    virtual void resumeGuidance(const int &isResumed) = 0;
};

class CGNavAppOnOffSM : public CGNavAppSM, public CGNavAppOnOffInterface, public CSGNavAppEventListener, public IPNavPersistenceCtrlClient {
public:
    enum { STATE_OFF, STATE_WAIT_FOR_LANGUAGE, STATE_LANGUAGE, STATE_METRIC_SYSTEM, STATE_DEMO_MODE, STATE_DISCLAIMER, STATE_MUTE_ADR, STATE_GUIDANCE, STATE_DONE };
    enum { RESUME_UNKNOWN, RESUME_GUIDANCE, RESUME_NOTHING };

    CGNavAppOnOffSM(CGNavAppBase *app, int isDisclaimerPending, int isGuidanceResumed);
    virtual ~CGNavAppOnOffSM();
    virtual void confirmDisclaimer() __asm__("FUN_081453d0");
    virtual void activate() __asm__("FUN_08144d84");
    virtual int isNavOperable() const __asm__("FUN_08146834");
    virtual void setNavOperable(const int &isOperable) __asm__("FUN_0814548c");
    virtual void resumeGuidance(const int &isResumed) __asm__("FUN_08145450");
    virtual void processEvent(const CSGNavAppNotificationEvent &event) __asm__("FUN_08145500");
    virtual void runBootstrap() __asm__("FUN_08145e5c");
    virtual void loadLanguage() __asm__("FUN_08145f6c");
    virtual void loadMetricSystem() __asm__("FUN_08146284");
    virtual void loadDemoMode() __asm__("FUN_08146460");
    virtual void restartGuidance() __asm__("FUN_08146a3c");
    virtual void bootstrapDone() __asm__("FUN_0814670c");
    virtual void muteADR() __asm__("FUN_08146608");
    virtual void setState(int state) __asm__("FUN_081467cc");
    virtual void processEvent(IPNavPersistenceCtrl *ctrl, int event) __asm__("FUN_08146850");

private:
    int m_state;
    int m_36;
    int m_isNavOperable;
    int m_isPersistenceRead;
    int m_isDisclaimerPending;
    int m_isGuidanceResumed;
    int m_hasLanguage;
    int m_hasSpeakerId;
    int m_resume;
};

#endif
