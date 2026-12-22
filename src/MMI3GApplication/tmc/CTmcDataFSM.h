#ifndef CTMCDATAFSM_H
#define CTMCDATAFSM_H

#pragma interface

#include "CGTmcDataHandler.h"
#include "CHBString.h"

class CTmcSourceTable;
class CTmcStorageIdUpdates;
class CTmcDataFSM;

class CTmcDataFSMEvent;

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
    virtual void doStopAlarm();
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

class CTmcDataFSM {
public:
    enum { NEW_CLIENT = 0, INITIALIZED = 1, REFRESH_CLIENT = 2, REGISTER_CLIENT = 3 };

    static void *operator new(unsigned size) throw();
    CTmcDataFSM(ITmcDataActionHandler *handler);
    virtual ~CTmcDataFSM();
    virtual void processEvent(const CTmcDataFSMEvent &event) __asm__("FUN_080e60e0");
    void initialize() __asm__("FUN_080e5858");
    void post(int event) __asm__("FUN_080e8858");
    void onSetTmcSourceTable(const CTmcSourceTable &table) __asm__("FUN_080e67c8");
    void onRegistered() __asm__("FUN_080e81ac");
    void onDetails(const CTmcMessageRequests &requests, const CHBString &name, const int &clientId) __asm__("FUN_080e78a4");
    void onRefresh(const CHBString &name) __asm__("FUN_080e6530");
    void setMemoryValid(int isValid) { m_isMemoryValid = isValid; }

private:
    int m_4[3];
    ITmcDataActionHandler *m_handler;
    int m_20[15];
    int m_isMemoryValid;
};

#endif
