#ifndef SDSAH_H
#define SDSAH_H

#pragma interface
#include "CHBTrace.h"
#include "CSGNavProxies.h"
#include "navLocationFilters.h"

class CSPHNavSDSCtrl;

class CSdsListeners {
public:
    CSGNavListener *navListener() { return (CSGNavListener *)m_navListener; }
    CSGNavAppListener *navAppListener() { return (CSGNavAppListener *)m_navAppListener; }

private:
    char m_sdsListener[16];
    char m_navListener[16];
    char m_navAppListener[16];
};

class SdsAh {
public:
    SdsAh(CSPHNavSDSCtrl *listener, CSPHNavPresCtrl *ctrl);
    virtual ~SdsAh();
    static void *operator new(unsigned size) throw() __asm__("FUN_0807e738");
    void responseSdsNaviDestinationDataTypeGetResult(const CNavLocation &location) __asm__("FUN_0859df10");
    void responseLI_CurrentState() __asm__("FUN_0859e02c");
    void requestLI_SetCurrentLD() __asm__("FUN_0859e208");
    void requestLI_GetLocationDescriptionTransform() __asm__("FUN_0859e2d4");

private:
    CSdsListeners *m_listeners;
    CSPHNavPresCtrl *m_ctrl;
    CNavLocation m_location;
};

#endif
