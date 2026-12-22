/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CTmcIdListC1Ev=0x08073e7c _ZN10CTmcIdListD1Ev=0x0804d504 _ZN16CTmcEventDetailsC1Ev=0x085bc28c _ZN16CTmcEventDetailsC1ERK9CTmcEventRK13CTmcEventTextiih=0x085bc2f8 _ZN16CTmcEventDetailsD1Ev=0x085bc1c8 _ZN13CTmcEventTextD1Ev=0x085b01e4 _ZN20CTmcEventDetailsListC1Ev=0x085ad950 _ZN20CTmcEventDetailsListD1Ev=0x085ad970 */
#include "CSPHTmcShmPresCtl.h"

extern const CHBTraceInfo traceTmcWindow __asm__("d_09ce1678");
extern const char sResponse[] __asm__("s_0957b7ec");
extern const char sSeparator[] __asm__("s_0957b814");
extern const char sEmptyList[] __asm__("s_0957b83c");
extern const char sMessage[] __asm__("s_0957b860");
extern const char sText[] __asm__("s_0957b8b8");
extern const char sIcon[] __asm__("s_0957b8c4");
extern const char sOnRoute[] __asm__("s_0957b8d0");
extern const char sListSize[] __asm__("s_0957b904");
extern const char sFoundMsgId[] __asm__("s_0957b91c");
extern const char sXUrgent[] __asm__("s_0957b930");
extern const char sLine[] __asm__("s_0957b964");
extern const char sTotalEvents[] __asm__("s_0957b994");
extern const char sWindowId[] __asm__("s_0957b9b0");
extern const char sMessageIndex[] __asm__("s_0957b9c0");

inline CTmcWndProxyListener *windowListener(CSPHTmcShmPresCtl *controller)
{
    return controller;
}

void CSPHTmcShmPresCtl::receiveWindow(const CTmcEventList &events, int msgIndex, const int msgId, unsigned windowId, const int &totalEvents)
{
    CHBTrace trace(&traceTmcWindow);
    trace.info(sResponse);
    trace.info(sSeparator);
    CTmcEventDetailsList details;
    if (events.size() == 0 && windowId <= 4) {
        trace.info(sEmptyList, windowId);
        switch (windowId) {
        case 1:
            responseSetTmcWindowOne(details, 0, 0);
            break;
        case 2:
            responseSetTmcWindowTwo(details, 0, 0);
            break;
        case 3:
            responseSetTmcWindowThree(details, 0, 0);
            break;
        }
    } else {
        for (int i = 0; i < events.size(); i++) {
            details.append(CTmcEventDetails(events[i], m_formatter.format(events[i]), msgIndex + i + 1,
                                            etcState() == 2, m_variant));
            if (trace.isEnabled(64))
                trace.debug(sMessage, details.at(i).m_4, details.at(i).m_80, details[i].m_84.c_str(), details.at(i).m_52,
                            details.at(i).m_76, details.at(i).m_140, details.at(i).m_116);
            if (trace.isEnabled(8)) {
                for (int j = 0; j < details[i].m_20.m_count; j++) {
                    if (trace.isEnabled(64))
                        trace.debug(sText, details[i].m_20[j].c_str());
                }
                for (int j = 0; j < details[i].m_36.m_count; j++)
                    trace.info(sIcon, details[i].m_36[j]);
            }
        }
        if (windowId == 5) {
            trace.info(sOnRoute);
            if (trace.isEnabled(64))
                trace.debug(sListSize, details.size());
            trace.info(sFoundMsgId, msgId);
            trace.info(sSeparator);
            updateEventsOnRoute(details);
            if (m_onRouteState == WINDOW_PENDING) {
                CTmcWndProxyListener *listener = windowListener(this);
                m_windowOnRoute->requestSetWindow(listener, 10, 0, CTmcIdList(), windowId);
                m_onRouteState = WINDOW_BUSY;
            } else {
                m_onRouteState = WINDOW_IDLE;
            }
        } else if (windowId == 6) {
            trace.info(sXUrgent);
            if (trace.isEnabled(64))
                trace.debug(sListSize, details.size());
            trace.info(sFoundMsgId, msgId);
            trace.info(sSeparator);
            updateEventsXUrgent(details);
            if (m_xUrgentState == WINDOW_PENDING) {
                CTmcWndProxyListener *listener = windowListener(this);
                m_windowXUrgent->requestSetWindow(listener, 10, 0, CTmcIdList(), windowId);
                m_xUrgentState = WINDOW_BUSY;
            } else {
                m_xUrgentState = WINDOW_IDLE;
            }
        } else {
            trace.info(sLine);
            if (trace.isEnabled(64))
                trace.debug(sListSize, details.size());
            trace.info(sTotalEvents, totalEvents);
            int id = msgIndex == -1 ? details[0].m_4 : msgId;
            trace.info(sFoundMsgId, id);
            trace.info(sWindowId, windowId);
            trace.info(sMessageIndex, msgIndex);
            trace.info(sSeparator);
            switch (windowId) {
            case 1:
                responseSetTmcWindowOne(details, totalEvents, int(id));
                break;
            case 2:
                responseSetTmcWindowTwo(details, totalEvents, int(id));
                break;
            case 3:
                responseSetTmcWindowThree(details, totalEvents, int(id));
                break;
            }
        }
    }
    if (windowId <= 4) {
        if (m_windowStates[windowId - 1] == WINDOW_PENDING)
            informationUpdateWindow((const int &)windowId);
        m_windowStates[windowId - 1] = WINDOW_IDLE;
    }
}
