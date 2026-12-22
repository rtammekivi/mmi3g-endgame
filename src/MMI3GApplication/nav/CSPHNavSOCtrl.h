#ifndef CSPHNAVSOCTRL_H
#define CSPHNAVSOCTRL_H

#pragma interface
#include "../profilemanager/CHBTimer.h"
#include "CSGNavEvents.h"
#include "CSPHNavSDSCtrl.h"

class CHmiLocationDetails {
public:
    void operator=(const CNavLocationDetails &details) __asm__("FUN_085d0308");

private:
    int m_data[26];
};

class CSPHNavSOCtrl : public CSGNavLiPoiEventListener, public CSGNavAppEventListener {
public:
    virtual ~CSPHNavSOCtrl();
    virtual void processEvent(const CSGNavLiPoiNotificationEvent &event);
    virtual void processEvent(const CSGNavAppNotificationEvent &event);
    void onTimer(CHBTimerEvent *event) __asm__("FUN_0859392c");
    static int updateVicinityDescriptionCommand() __asm__("FUN_085939f0");

private:
    int m_32[4];
    CSPHNavPresCtrl *m_ctrl;
    CHBString m_country;
    CHBString m_countryAbbreviation;
    CHmiLocationDetails m_locationDetails;
    CHBTimer m_timer;
    int m_positionPending;
};

#endif
