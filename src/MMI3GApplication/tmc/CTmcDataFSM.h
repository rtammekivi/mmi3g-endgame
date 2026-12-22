#ifndef CTMCDATAFSM_H
#define CTMCDATAFSM_H

#pragma interface

#include "CGTmcDataHandler.h"
#include "CHBString.h"

class CTmcSourceTable;
class CTmcStorageIdUpdates;
class CTmcDataFSM;

class CTmcDataFSMEvent;
class CTmcEventPart;
class CTmcEventPhrase;
class CTmcQuantifierList;
class CTmcStretchList;

class ITmcDataActionHandler {
public:
    ITmcDataActionHandler();
    virtual ~ITmcDataActionHandler();
    virtual void doAddClient(const CHBString &name);
    virtual void doUpdate(CTmcStorageIdUpdates &updates);
    virtual void doConnectClient();
    virtual void doRefreshAll();
    virtual void doInit(const CHBString &path, const int &pid, const int &length, const int &offset, const int &address);
    virtual void doContinue();
    virtual void doPause();
    virtual void v88();
    virtual void v92();
    virtual void doAddLocationTable(const signed char &country, const signed char &table, const short &version,
                                    const CHBString &name, const int &isMoreFollowing);
    virtual void doRequestDetails(const CTmcMessageRequests &requests, const CHBString &name, const int &clientId);
    virtual void v104();
    virtual void v108();
    virtual void v112();
    virtual void v116();
    virtual void v120();
    virtual void v124();
    virtual void doReportError(const int &event);
    virtual void v132();
    virtual void v136();
    virtual void v140();
    virtual void v144();
    virtual void v148();
    virtual void doSetAvailability(const signed char &availability);
    virtual void v156();
    virtual void doRefreshClient();
    virtual void v164();
    virtual void doUnregisterClients();
    virtual void doSetSubscription(const signed char &subscription);
    void post(int event) __asm__("FUN_080e56e4");

private:
    CTmcDataFSM *m_fsm;
};

class CTmcDataFSMBase {
public:
    CTmcDataFSMBase();
    virtual ~CTmcDataFSMBase();
    virtual void processEvent(const CTmcDataFSMEvent &event) = 0;

private:
    int m_4[3];
};

class CTmcDataFSM : public CTmcDataFSMBase {
public:
    enum { NEW_CLIENT = 0, INITIALIZED = 1, REFRESH_CLIENT = 2, REGISTER_CLIENT = 3 };

    static void *operator new(unsigned size) throw();
    enum { NO_STATE = 12, STATE_COUNT = 13 };
    CTmcDataFSM(ITmcDataActionHandler *handler);
    virtual ~CTmcDataFSM();
    virtual void processEvent(const CTmcDataFSMEvent &event) __asm__("FUN_080e60e0");
    void initialize() __asm__("FUN_080e5858");
    void post(int event) __asm__("FUN_080e8858");
    void onInit(const CHBString &shmPath, const int &pid, const int &length, const int &offset, const int &shmPtr)
        __asm__("FUN_080e801c");
    void onUpdate(const CTmcStorageIdUpdates &newMsgs) __asm__("FUN_080e84bc");
    void onCurrentCountry(const CHBString &country, const short &countryCode) __asm__("FUN_080e7b74");
    void onLocationTable(const signed char &countryCode, const signed char &locationTableNumber, const short &ccalpha2,
                         const CHBString &countryName, const int &countDown) __asm__("FUN_080e7a04");
    void onStopNC() __asm__("FUN_080e830c");
    void onContinueNC() __asm__("FUN_080e7ed8");
    void onLangMetricChange() __asm__("FUN_080e62a0");
    void onMsgDetails(const int &msgId, const int &requestId, const int &detailsError) __asm__("FUN_080e759c");
    void onLocationDetails(const CTmcEventPart &locationData, const int &msgId, const int &countDown,
                           const int &requestId) __asm__("FUN_080e7434");
    void onEventDetails(const CTmcEventPhrase &eventData, const int &msgId, const int &countDown, const int &requestId)
        __asm__("FUN_080e7180");
    void onPositionInformationDetails(const CTmcStretchList &positionInformation, const int &msgId, const int &requestId)
        __asm__("FUN_080e701c");
    void onAffectedLocationDetails(const CTmcQuantifierList &affectedLocations, const int &msgId, const int &requestId)
        __asm__("FUN_080e6d6c");
    void onRouteInformationDetails(const int &routeId, const int &expectedDelay, const int &expectedVelocity,
                                   const int &startDistance, const int &endDistance, const int &lastExitPosition,
                                   const int &msgId, const int &requestId) __asm__("FUN_080e6bf0");
    void onSourceInformationDetails(const CHBString &provider, const int &source, const int &msgId, const int &requestId)
        __asm__("FUN_080e6a88");
    void onReceptionInformationDetails(const int &firstRx, const int &lastRx, const int &expire, const int &localTime,
                                       const int &msgId, const int &requestId) __asm__("FUN_080e6914");
    void onCurrentRouteId(const int &routeId) __asm__("FUN_080e63e4");
    void onAvailableTmcSources(const int &availableTmcSources) __asm__("FUN_080e7d30");
    void onSelectedTmcSources(const int &selectedTmcSources) __asm__("FUN_080e72e8");
    void onTmcSourceEvent(const signed char &tmcSourceData) __asm__("FUN_080e667c");
    void onTmcSiriusStateEvent(const signed char &selectedSiriusState) __asm__("FUN_080e6154");
    void onReceivedError(const int &orderType) __asm__("FUN_080e6ed0");
    void onSetTmcSourceTable(const CTmcSourceTable &tmcSourceTable) __asm__("FUN_080e67c8");
    void onClientConnectResult() __asm__("FUN_080e81ac");
    void onRequestMsgDetails(const CTmcMessageRequests &msgIds, const CHBString &clientName, const int &wndClientId)
        __asm__("FUN_080e78a4");
    void onNewRefreshClientRequest(const CHBString &clientName) __asm__("FUN_080e6530");
    void setMemoryValid(int isValid) { m_isMemoryValid = isValid; }

private:
    void enterInitialState() __asm__("FUN_080e5748");
    void processNewClient() __asm__("FUN_080e5fb4");
    void processInitialized() __asm__("FUN_080e5e5c");
    void processRefreshClient() __asm__("FUN_080e5d30");
    void processRegisterClient() __asm__("FUN_080e5bec");

    ITmcDataActionHandler *m_handler;
    int m_parentStates[STATE_COUNT];
    int m_state;
    int m_isProcessing;
    int m_isMemoryValid;
};

#endif
