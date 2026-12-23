#ifndef CGTMCDCHELPER_H
#define CGTMCDCHELPER_H

#pragma interface
#include "CPMapAppTMCConfig.h"

class CGTmcDCHelper {
public:
    void selectMessage(const int &id) __asm__("FUN_08da5640");
    void requestChangedMessages() __asm__("FUN_08da56e0");
    void responseGetMessages() __asm__("FUN_08da5830");

private:
    int m_0[5];
    CNavPersistenceNotifier m_notifier;
    CTmcResponseListener m_responseListener;
    CTmcDevCtrl *m_devCtrl;
    CTrafficAreaList m_areas;
    CGMapTrafficArea m_selectedArea;
};

#endif
