/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV17CSPHTmcShmPresCtl=0x0957a9a4 _ZN17CSPHTmcShmPresCtlC1Ev=0x085ad2c8 _ZN17CSPHTmcShmPresCtlD0Ev=0x085acd88 _ZN17CSPHTmcShmPresCtlD1Ev=0x085ad094 _ZN17CSPHTmcShmPresCtl16requestEventInfoEv=0x085abeb0 _ZN17CSPHTmcShmPresCtl12processEventERK17CTmcWndProxyEvent=0x085af998 _ZN17CSPHTmcShmPresCtl12processEventERK13CHBTimerEvent=0x085aea0c _ZN17CSPHTmcShmPresCtl24requestSetTmcWindowThreeERKiS1_RK10CTmcIdList=0x085ad6bc _ZN17CSPHTmcShmPresCtl22requestSetTmcWindowTwoERKiS1_RK10CTmcIdList=0x085ad774 _ZN17CSPHTmcShmPresCtl22requestSetTmcWindowOneERKiS1_RK10CTmcIdList=0x085ad82c _ZN17CSPHTmcShmPresCtl17responseReadArrayEixRK9CByteListRKi=0x085aebc4 _ZN22CSGTmcWndCmdClientBaseC2EPv=0x08d5ead0 _ZN22CSGTmcWndCmdClientBaseD2Ev=0x08d5eb3c _ZN13CHBRefCountedC2Ev=0x08075388 _ZN13CHBRefCountedD2Ev=0x080753b4 _ZN18CTmcShmServiceBaseC2Ev=0x0906a2c4 _ZN18CTmcShmServiceBaseD2Ev=0x0906a310 _ZN22CTmcDetailsServiceBaseC2Ev=0x0906e778 _ZN22CTmcDetailsServiceBaseD2Ev=0x0906e738 _ZN20CTmcWndProxyListenerC2Ev=0x090725a4 _ZN20CTmcWndProxyListenerD2Ev=0x090725c8 _ZN16CSGNavClientBaseC2EPv=0x080fb98c _ZN16CSGNavClientBaseD2Ev=0x080fb9f8 _ZN22CTmcControlServiceBaseC2Ev=0x0906d078 _ZN22CTmcControlServiceBaseD2Ev=0x0906d0a4 _ZN25CSPHPersistenceClientBaseC2EPv=0x08718948 _ZN25CSPHPersistenceClientBaseD2Ev=0x087189b4 _ZN24CSPHSDARSTunerClientBaseC2EPv=0x0871b148 _ZN24CSPHSDARSTunerClientBaseD2Ev=0x0871b1b4 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN23CSGTmcCmdCtrlClientBaseC2EPv=0x080f1750 _ZN23CSGTmcCmdCtrlClientBaseD2Ev=0x080f17bc _ZN19CTmcDataServiceBaseC2Ev=0x080ef744 _ZN19CTmcDataServiceBaseD2Ev=0x080ef778 _ZN18CTmcEventFormatterC1Ev=0x085bbe54 _ZN18CTmcEventFormatterD1Ev=0x085b06d4 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN14CTmcMessageIdsC1Ei=0x085ad2a4 _ZN14CTmcMessageIdsD1Ev=0x085acc7c _ZN15CTmcPendingListC1Ev=0x08099b5c _ZN15CTmcPendingListD1Ev=0x080728e0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN23CTmcSharedMemoryFactoryC1Ev=0x080dfcac _ZN23CTmcSharedMemoryFactoryD1Ev=0x080dfcba _ZN10CTmcIdListC1Ev=0x08073e7c _ZN10CTmcIdListD1Ev=0x0804d504 _ZN16CTmcEventDetailsC1Ev=0x085bc28c _ZN16CTmcEventDetailsC1ERK9CTmcEventRK13CTmcEventTextiih=0x085bc2f8 _ZN16CTmcEventDetailsD1Ev=0x085bc1c8 _ZN13CTmcEventTextD1Ev=0x085b01e4 _ZN11CTmcCommandC1Eiiii=0x080f3fec _ZdlPv=0x0807e414 */
#include "CSPHTmcShmPresCtl.h"

extern const CHBTraceInfo traceTmcControl __asm__("d_09ce15dc");
extern const CHBTraceInfo traceTmcMemory __asm__("d_09ce15f4");
extern const CHBTraceInfo traceTmcEtc __asm__("d_09ce1600");
extern const CHBTraceInfo traceTmcPersistence __asm__("d_09ce1618");
extern const CHBTraceInfo traceTmcStatus __asm__("d_09ce163c");
extern const CHBTraceInfo traceTmcDetails __asm__("d_09ce1648");
extern const CHBTraceInfo traceTmcWindow __asm__("d_09ce1660");
extern const CHBTraceInfo traceTmcDump __asm__("d_09ce166c");
extern const CHBTraceInfo traceTmcEvent __asm__("d_09ce1684");
extern const CHBTraceInfo traceTmcRequest __asm__("d_09ce1690");
extern const char sEmpty[] __asm__("s_0957b07c");
extern const char sTmcStatus[] __asm__("s_0957b080");
extern const char sDeactivated[] __asm__("s_0957b094");
extern const char sSiriusStateUpdate[] __asm__("s_0957b0ac");
extern const char sServiceStatus3Update[] __asm__("s_0957b0d8");
extern const char sTmclr[] __asm__("s_0957b108");
extern const char sRequestEtc[] __asm__("s_0957b110");
extern const char sDisabled[] __asm__("s_0957b170");
extern const char sEnabled[] __asm__("s_0957b17c");
extern const char sTmcEnabled[] __asm__("s_0957b184");
extern const char sGetState[] __asm__("s_0957b18c");
extern const char sTmcAvailable[] __asm__("s_0957b1b8");
extern const char sTmcNotAvailable[] __asm__("s_0957b1d4");
extern const char sTotalSize[] __asm__("s_0957b1f8");
extern const char sTotalOnRoute[] __asm__("s_0957b218");
extern const char sVariantUnspecified[] __asm__("s_0957b234");
extern const char sVariantEce[] __asm__("s_0957b24c");
extern const char sVariantNar[] __asm__("s_0957b25c");
extern const char sMemInit[] __asm__("s_0957b26c");
extern const char sWindowId[] __asm__("s_0957b410");
extern const char sUpdateOnRoute[] __asm__("s_0957b420");
extern const char sUpdateXUrgent[] __asm__("s_0957b434");
extern const char sResponseDetails[] __asm__("s_0957b44c");
extern const char sMessageNotFound[] __asm__("s_0957b468");
extern const char sMessageFound[] __asm__("s_0957b47c");
extern const char sTmcShmDevCtrl[] __asm__("s_0957b48c");
extern const char sNavDevCtrl[] __asm__("s_0957b49c");
extern const char sPersistencePresCtrl[] __asm__("s_0957b4a8");
extern const char sSdarsTunerPresCtrl[] __asm__("s_0957b4bc");
extern const char sTmcWndOne[] __asm__("s_0957b4d0");
extern const char sTmcWndTwo[] __asm__("s_0957b4dc");
extern const char sTmcWndThree[] __asm__("s_0957b4e8");
extern const char sTmcWndOnRoute[] __asm__("s_0957b4f4");
extern const char sTmcWndXUrgent[] __asm__("s_0957b504");
extern const char sWindowThree[] __asm__("s_0957b514");
extern const char sMsgIds[] __asm__("s_0957b560");
extern const char sWindowTwo[] __asm__("s_0957b574");
extern const char sTimerEvent[] __asm__("s_0957b754");
extern const char sEceSorting[] __asm__("s_0957b768");
extern const char sNarSorting[] __asm__("s_0957b778");
extern const char sUpdateMsg[] __asm__("s_0957b788");
extern const char sTmcDataUpdate[] __asm__("s_0957b7ac");
extern const char sProcessEvent[] __asm__("s_0957b9d4");
extern const char sInvalidWindowId[] __asm__("s_0957b9f4");
extern const char sTotalEvents[] __asm__("s_0957ba10");

extern CSPHTmcShmPresCtl *tmcPresentationController __asm__("d_09a37bb8");

inline CTmcWndProxyListener *windowListener(CSPHTmcShmPresCtl *controller)
{
    return controller;
}

void CSPHTmcShmPresCtl::updateTmcStatus(const int &status)
{
    if (m_variant == VARIANT_NAR)
        return;
    CHBTrace trace(&traceTmcStatus);
    trace.info(sTmcStatus, status);
    if (!m_deactivated) {
        switch (status) {
        case -1:
            updateStatus(0);
            break;
        case 0:
            updateStatus(2);
            break;
        case 1:
            updateStatus(2);
            break;
        }
    } else {
        trace.info(sDeactivated);
        updateStatus(6);
    }
}

void CSPHTmcShmPresCtl::requestEventInfo()
{
    responseEventInfo(sEmpty, sEmpty, sEmpty, sEmpty, sEmpty);
}

void CSPHTmcShmPresCtl::updateSiriusState(const signed char &state)
{
    if (m_variant == VARIANT_NAR) {
        CHBTrace trace(&traceTmcStatus);
        trace.info(sSiriusStateUpdate, state, m_siriusAvailable);
        m_siriusState = state;
        if (!m_deactivated) {
            if (!m_siriusAvailable) {
                updateStatus(5);
            } else {
                switch (state) {
                case 1:
                    updateStatus(4);
                    break;
                case 2:
                    updateStatus(3);
                    break;
                default:
                    updateStatus(4);
                    break;
                }
            }
        } else {
            trace.info(sDeactivated);
            updateStatus(6);
        }
    }
}

void CSPHTmcShmPresCtl::updateServiceStatus3(const CSDARSServiceStatus &status)
{
    if (m_variant == VARIANT_NAR) {
        CHBTrace trace(&traceTmcStatus);
        trace.info(sServiceStatus3Update, m_siriusState, status.m_state);
        if (!m_deactivated) {
            if (status.m_state == 2) {
                m_siriusAvailable = 1;
                switch (m_siriusState) {
                case 1:
                    updateStatus(4);
                    break;
                case 2:
                    updateStatus(3);
                    break;
                default:
                    updateStatus(4);
                    break;
                }
            } else {
                m_siriusAvailable = 0;
                updateStatus(5);
                requestETC(this, sTmclr);
                CHBTrace etcTrace(&traceTmcEtc);
                etcTrace.info(sRequestEtc);
            }
        } else {
            trace.info(sDeactivated);
            updateStatus(6);
        }
    }
}

void CSPHTmcShmPresCtl::requestDeactivated(const int &)
{
    CHBTrace trace(&traceTmcControl);
    trace.info(sTmcEnabled, m_deactivated ? sDisabled : sEnabled);
    updateDeactivated(m_deactivated);
}

void CSPHTmcShmPresCtl::dumpState()
{
    CHBTrace trace(&traceTmcDump);
    trace.info(sGetState);
    if (status() == 2)
        trace.info(sTmcAvailable);
    else
        trace.info(sTmcNotAvailable);
    if (trace.isEnabled(64))
        trace.debug(sTotalSize, totalEvents());
    if (trace.isEnabled(64))
        trace.debug(sTotalOnRoute, totalEventsOnRoute());
    switch (m_variant) {
    case VARIANT_UNSPECIFIED:
        trace.info(sVariantUnspecified);
        break;
    case VARIANT_ECE:
        trace.info(sVariantEce);
        break;
    case VARIANT_NAR:
        trace.info(sVariantNar);
        break;
    }
}

void CSPHTmcShmPresCtl::requestTmcDataMemInit(const int &key, const int &size, const int &version, const CHBString &name, const int &flags)
{
    CHBTrace trace(&traceTmcMemory);
    trace.info(sMemInit);
    CTmcSharedMemoryFactory factory;
    m_sharedMemory = factory.attach(key, size, version, name, flags);
}

void CSPHTmcShmPresCtl::updateWindow(const int windowId)
{
    CHBTrace trace(&traceTmcWindow);
    trace.info(sWindowId, windowId);
    if (windowId == 0)
        return;
    if (windowId == 5) {
        if (m_onRouteState == WINDOW_IDLE) {
            trace.info(sUpdateOnRoute);
            CTmcWndProxyListener *listener = windowListener(this);
            m_windowOnRoute->requestSetWindow(listener, 10, 0, CTmcIdList(), windowId);
        } else {
            m_onRouteState = WINDOW_PENDING;
        }
    } else if (windowId == 6) {
        if (m_xUrgentState == WINDOW_IDLE) {
            trace.info(sUpdateXUrgent);
            CTmcWndProxyListener *listener = windowListener(this);
            m_windowXUrgent->requestSetWindow(listener, 10, 0, CTmcIdList(), windowId);
        } else {
            m_xUrgentState = WINDOW_PENDING;
        }
    } else {
        if (m_windowStates[windowId - 1] == WINDOW_IDLE)
            informationUpdateWindow(windowId);
        else
            m_windowStates[windowId - 1] = WINDOW_PENDING;
    }
}

void CSPHTmcShmPresCtl::responseMessage(const CTmcEventList &events)
{
    CHBTrace trace(&traceTmcDetails);
    trace.info(sResponseDetails);
    if (events.m_count == 0) {
        trace.info(sMessageNotFound);
        responseMessageDetails(CTmcEventDetails());
    } else {
        trace.info(sMessageFound);
        responseMessageDetails(CTmcEventDetails(events[0], m_formatter.format(events[0]), 0, etcState() == 2, m_variant));
    }
}

CSPHTmcShmPresCtl::~CSPHTmcShmPresCtl()
{
    CTmcWndProxy::releaseProxy(m_windowOne);
    CTmcWndProxy::releaseProxy(m_windowTwo);
    CTmcWndProxy::releaseProxy(m_windowThree);
    CTmcWndProxy::releaseProxy(m_windowOnRoute);
    CTmcWndProxy::releaseProxy(m_windowXUrgent);
    m_windowOne = 0;
    m_windowTwo = 0;
    m_windowThree = 0;
    m_windowOnRoute = 0;
    m_windowXUrgent = 0;
}

CSPHTmcShmPresCtl::CSPHTmcShmPresCtl()
    : CSGTmcWndCmdClientBase((void *)sTmcShmDevCtrl), CSGNavClientBase((void *)sNavDevCtrl),
      CSPHPersistenceClientBase((void *)sPersistencePresCtrl), CSPHSDARSTunerClientBase((void *)sSdarsTunerPresCtrl),
      CSGTmcCmdCtrlClientBase((void *)sTmcShmDevCtrl), m_maxMessages(1000), m_minMessages(500), m_updateDelay(20000), m_1108(8), m_1112(10),
      m_windowOne(CTmcWndProxy::createProxy(sTmcWndOne)), m_windowTwo(CTmcWndProxy::createProxy(sTmcWndTwo)),
      m_windowThree(CTmcWndProxy::createProxy(sTmcWndThree)), m_windowOnRoute(CTmcWndProxy::createProxy(sTmcWndOnRoute)),
      m_windowXUrgent(CTmcWndProxy::createProxy(sTmcWndXUrgent)), m_siriusState(1), m_siriusAvailable(1), m_updateInterval(200000),
      m_updateTimer(this), m_messageIds(0), m_sharedMemory(0), m_deactivated(0), m_variant(VARIANT_UNSPECIFIED),
      m_startTimer(this)
{
    m_windowStates[0] = WINDOW_IDLE;
    m_windowStates[1] = WINDOW_IDLE;
    m_windowStates[2] = WINDOW_IDLE;
    m_onRouteState = WINDOW_IDLE;
    m_xUrgentState = WINDOW_IDLE;
    CSGTmcWndCmdClientBase::request(0xc0000004, true);
    CSGTmcWndCmdClientBase::request(0xc0000001, true);
    CSGTmcWndCmdClientBase::request(0xc0000002, true);
    CSGTmcWndCmdClientBase::request(0xc0000003, true);
    CSGTmcWndCmdClientBase::request(0xc0000005, true);
    CSGTmcWndCmdClientBase::request(0xc0000000, true);
    CSGTmcWndCmdClientBase::request(0xc0000007, true);
    CSPHSDARSTunerClientBase::request(0xc000000a, true);
    CSGNavClientBase::request(0xc0000000, true);
    updateListState(0);
    updateTotalEvents(0);
    updateTotalEventsOnRoute(0);
    updateTotalEventsXUrgent(0);
    CSPHPersistenceClientBase::request(0x80000003, true);
    CSPHPersistenceClientBase::request(0x80000001, true);
    requestReadArray(7, 0x2032d);
    m_startTimer.start(10000, -1);
    tmcPresentationController = this;
}

void CSPHTmcShmPresCtl::requestSetTmcWindowThree(const int &windowSize, const int &offset, const CTmcIdList &msgIds)
{
    CHBTrace trace(&traceTmcRequest);
    trace.info(sWindowThree, windowSize, offset);
    if (msgIds.m_count)
        trace.info(sMsgIds, msgIds[0]);
    m_windowStates[2] = WINDOW_BUSY;
    CTmcWndProxyListener *listener = windowListener(this);
    m_windowThree->requestSetWindow(listener, windowSize, offset, msgIds, 3);
}

void CSPHTmcShmPresCtl::requestSetTmcWindowTwo(const int &windowSize, const int &offset, const CTmcIdList &msgIds)
{
    CHBTrace trace(&traceTmcRequest);
    trace.info(sWindowTwo, windowSize, offset);
    if (msgIds.m_count)
        trace.info(sMsgIds, msgIds[0]);
    m_windowStates[1] = WINDOW_BUSY;
    CTmcWndProxyListener *listener = windowListener(this);
    m_windowTwo->requestSetWindow(listener, windowSize, offset, msgIds, 2);
}

void CSPHTmcShmPresCtl::responseReadArray(int device, long long key, const CByteList &value, const int &)
{
    CHBTrace trace(&traceTmcPersistence);
    const bool regionRead = device == 7 && key == 0x2032d;
    if (regionRead) {
        if (value.m_count > 2) {
            if (value[0] == 'E' && value[1] == 'C' && value[2] == 'E') {
                trace.info(sEceSorting);
                m_variant = VARIANT_ECE;
            }
            if (value[0] == 'U' && value[1] == 'S' && value[2] == 'A') {
                trace.info(sNarSorting);
                m_variant = VARIANT_NAR;
            }
        }
        initializeSharedMemory();
    }
}

void CSPHTmcShmPresCtl::processEvent(const CHBTimerEvent &event)
{
    if (*event.m_timer == m_startTimer) {
        initializeSharedMemory();
    } else {
        if (m_maxMessages < m_messageIds.count() && !m_updateTimer.isRunning()) {
            m_updateInterval = m_updateInterval * 8 / 10;
            if (m_updateInterval > 200000)
                m_updateInterval = 200000;
            else if (m_updateInterval < 30000)
                m_updateInterval = 30000;
            CHBTrace trace(&traceTmcMemory);
            trace.info(sTimerEvent, m_updateInterval, m_messageIds.count());
            sendTmcCommand(new CTmcCommand(0, m_updateInterval, 1000, 1));
        }
        if (m_minMessages > m_messageIds.count() && !m_updateTimer.isRunning()) {
            m_updateInterval = m_updateInterval * 11 / 10;
            if (m_updateInterval > 200000)
                m_updateInterval = 200000;
            else if (m_updateInterval < 30000)
                m_updateInterval = 30000;
            CHBTrace trace(&traceTmcMemory);
            trace.info(sTimerEvent, m_updateInterval, m_messageIds.count());
            sendTmcCommand(new CTmcCommand(0, m_updateInterval, 1000, 1));
        }
    }
}

void CSPHTmcShmPresCtl::updateMessageIds(const CTmcMessageIdUpdates &updates)
{
    int inserted = 0;
    int changed = 0;
    int deleted = 0;
    for (int i = 0; i < updates.count(); i++) {
        switch (updates[i].type()) {
        case CTmcMessageIdUpdate::UPDATE_INSERT:
            for (int j = 0; j < updates[i].count(); j++) {
                if (updates[i].id(j)) {
                    m_messageIds.insert(updates[i].id(j));
                    inserted++;
                }
            }
            break;
        case CTmcMessageIdUpdate::UPDATE_CHANGE:
            changed++;
            break;
        case CTmcMessageIdUpdate::UPDATE_DELETE:
            for (int j = 0; j < updates[i].count(); j++) {
                if (updates[i].id(j)) {
                    m_messageIds.remove(updates[i].id(j));
                    deleted++;
                }
            }
            break;
        }
    }
    CHBTrace trace(&traceTmcMemory);
    trace.info(sUpdateMsg, m_updateInterval, m_messageIds.count(), inserted, changed, deleted);
    if (m_maxMessages < m_messageIds.count() && !m_updateTimer.isRunning()) {
        m_updateTimer.start(m_updateDelay, 1);
        m_updateInterval = m_updateInterval * 8 / 10;
        if (m_updateInterval > 200000)
            m_updateInterval = 200000;
        else if (m_updateInterval < 30000)
            m_updateInterval = 30000;
        sendTmcCommand(new CTmcCommand(0, m_updateInterval, 1000, 1));
    }
    if (m_minMessages > m_messageIds.count() && !m_updateTimer.isRunning()) {
        m_updateTimer.start(m_updateDelay, 1);
        m_updateInterval = m_updateInterval * 11 / 10;
        if (m_updateInterval > 200000)
            m_updateInterval = 200000;
        else if (m_updateInterval < 30000)
            m_updateInterval = 30000;
        sendTmcCommand(new CTmcCommand(0, m_updateInterval, 1000, 1));
    }
    updates.dump(m_sharedMemory, 0, sTmcDataUpdate);
}

void CSPHTmcShmPresCtl::processEvent(const CTmcWndProxyEvent &event)
{
    CHBTrace trace(&traceTmcEvent);
    trace.info(sProcessEvent);
    const int type = event.m_type;
    switch (event.m_id) {
    case 0x80000001:
        if (type == 512) {
            int state;
            const int &windowId = event.m_proxy->windowId(state);
            if (state == 2) {
                if (windowId == 0) {
                    trace.info(sInvalidWindowId);
                    int id = 0;
                    if (m_windowOne == event.m_proxy)
                        id = 1;
                    if (m_windowTwo == event.m_proxy)
                        id = 2;
                    if (m_windowThree == event.m_proxy)
                        id = 3;
                    if (m_windowOnRoute == event.m_proxy)
                        id = 5;
                    if (m_windowXUrgent == event.m_proxy)
                        id = 6;
                    updateWindow(id);
                } else {
                    updateWindow(windowId);
                }
            }
        }
        break;
    case 0x80000000:
        if (type == 512) {
            const CTmcWndProxy *proxy = event.m_proxy;
            int state;
            bool valid = true;
            const CTmcEventList &events = proxy->events(state);
            valid = valid && state == 2;
            const int &msgIndex = proxy->msgIndex(state);
            valid = valid && state == 2;
            const int &msgId = proxy->msgId(state);
            valid = valid && state == 2;
            const int &windowId = proxy->windowId(state);
            valid = valid && state == 2;
            const int &totalEvents = proxy->totalEvents(state);
            valid = valid && state == 2;
            if (valid)
                receiveWindow(events, msgIndex, msgId, windowId, totalEvents);
        }
        break;
    case 0x80000002:
        if (type == 512) {
            int state;
            int total = m_windowOne->totalEvents(state);
            if (state == 2) {
                trace.info(sTotalEvents, total);
                if (m_windowOne == event.proxy())
                    updateTotalEvents(total);
                if (m_windowOnRoute == event.proxy()) {
                    if (m_windowOnRoute->totalEvents(state) == 0) {
                        CTmcIdList msgIds;
                        CTmcWndProxyListener *listener = windowListener(this);
                        m_windowOnRoute->requestSetWindow(listener, 10, -20, msgIds, 5);
                    }
                    updateTotalEventsOnRoute(m_windowOnRoute->totalEvents(state));
                }
                if (m_windowXUrgent == event.proxy()) {
                    if (m_windowXUrgent->totalEvents(state) == 0) {
                        CTmcIdList msgIds;
                        CTmcWndProxyListener *listener = windowListener(this);
                        m_windowXUrgent->requestSetWindow(listener, 10, -20, msgIds, 6);
                    }
                }
            }
        }
        break;
    }
}
