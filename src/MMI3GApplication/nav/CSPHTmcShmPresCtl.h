#ifndef CSPHTMCSHMPRESCTL_H
#define CSPHTMCSHMPRESCTL_H

#pragma interface
#include "CHBTrace.h"
#include "tmcEvents.h"
#include "tmcMessageIds.h"
#include "tmcServiceBases.h"
#include "CSGTmcWndCmdClientBase.h"
#include "CSGNavClientBase.h"
#include "CSPHPersistenceClientBase.h"
#include "CSPHSDARSTunerClientBase.h"
#include "CSGTmcCmdCtrlClientBase.h"
#include "../profilemanager/CHBTimer.h"

class CByteList {
public:
    const char &operator[](int index) const __asm__("FUN_0832be04");

    int m_count;

private:
    int m_data[3];
};

class CTmcShmServiceBase {
public:
    CTmcShmServiceBase();
    virtual ~CTmcShmServiceBase();
    virtual int slot2(); virtual int slot3();
    virtual void updateTotalEventsOnRoute(int total) __asm__("FUN_0906ab6c");
    virtual void updateTotalEvents(int total) __asm__("FUN_0906ab30");
    virtual void updateTotalEventsXUrgent(int total) __asm__("FUN_0906aaf4");
    virtual int slot7();
    virtual void updateStatus(const int &status) __asm__("FUN_0906aa74");
    virtual void updateListState(int state) __asm__("FUN_0906aa40");
    virtual int slot10(); virtual int slot11();
    virtual void requestEventInfo();
    virtual void requestSetTmcWindowOne(const int &windowSize, const int &offset, const CTmcIdList &msgIds);
    virtual void requestSetTmcWindowTwo(const int &windowSize, const int &offset, const CTmcIdList &msgIds);
    virtual void requestSetTmcWindowThree(const int &windowSize, const int &offset, const CTmcIdList &msgIds);
    virtual void informationUpdateWindow(const int &windowId);
    virtual void responseEventInfo(const CHBString &a, const CHBString &b, const CHBString &c, const CHBString &d, const CHBString &e);
    virtual void responseSetTmcWindowOne(const CTmcEventDetailsList &events, const int &totalEvents, const int &msgId);
    virtual void responseSetTmcWindowTwo(const CTmcEventDetailsList &events, const int &totalEvents, const int &msgId);
    virtual void responseSetTmcWindowThree(const CTmcEventDetailsList &events, const int &totalEvents, const int &msgId);
    virtual int slot21(); virtual int slot22();

    const int &totalEventsOnRoute() const { return m_totalEventsOnRoute; }
    const int &totalEvents() const { return m_totalEvents; }
    const int &status() const { return m_status; }

private:
    int m_data[26];
    int m_totalEventsOnRoute;
    int m_totalEvents;
    int m_116;
    int m_120;
    int m_status;
    int m_128[11];
};

class CTmcDetailsServiceBase {
public:
    CTmcDetailsServiceBase();
    virtual ~CTmcDetailsServiceBase();
    virtual int slot2(); virtual int slot3();
    virtual void updateEventsOnRoute(const CTmcEventDetailsList &events);
    virtual void updateEventsXUrgent(const CTmcEventDetailsList &events);
    virtual int slot6();
    virtual void responseMessageDetails(const CTmcEventDetails &details);
    virtual int slot8(); virtual int slot9();

private:
    int m_data[126];
};

class CTmcWndProxyEvent;

class CTmcWndProxyListener {
public:
    CTmcWndProxyListener();
    virtual ~CTmcWndProxyListener();
    virtual void processEvent(const CTmcWndProxyEvent &event) = 0;

private:
    int m_data[3];
};

class CTmcWndProxy {
public:
    static CTmcWndProxy *createProxy(const char *name) __asm__("FUN_09071f0c");
    static void releaseProxy(CTmcWndProxy *proxy) __asm__("FUN_09071f38");
    void requestNotification(unsigned id, CTmcWndProxyListener *listener) __asm__("FUN_09071f80");
    int requestSetWindow(CTmcWndProxyListener *listener, int windowSize, int offset, const CTmcIdList &msgIds, int windowId)
        __asm__("FUN_090721b4");
    const CTmcEventList &events(int &state) const { state = m_eventsState; return m_events; }
    int msgIndex(int &state) const { state = m_msgIndexState; return m_msgIndex; }
    int msgId(int &state) const { state = m_msgIdState; return m_msgId; }
    const int &windowId(int &state) const { state = m_windowIdState; return m_windowId; }
    const int &totalEvents(int &state) const { state = m_totalEventsState; return m_totalEvents; }

private:
    int m_data[25];
    int m_eventsState;
    int m_msgIndexState;
    int m_msgIdState;
    int m_windowIdState;
    int m_totalEventsState;
    CTmcEventList m_events;
    int m_msgIndex;
    int m_msgId;
    int m_windowId;
    int m_totalEvents;
};

class CTmcWndProxyEvent {
public:
    CTmcWndProxy *proxy() const { return m_proxy; }

    int m_data[5];
    CTmcWndProxy *m_proxy;
    int m_type;
    unsigned m_id;
};

class CTmcControlServiceBase {
public:
    CTmcControlServiceBase();
    virtual ~CTmcControlServiceBase();
    virtual int slot2(); virtual int slot3(); virtual int slot4(); virtual int slot5(); virtual int slot6();
    virtual void updateAvailable(const int &available);
    virtual void updateDeactivated(const int &deactivated);
    virtual int slot9(); virtual int slot10();

private:
    int m_data[26];
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void processEvent(const CHBTimerEvent &event) = 0;

private:
    int m_data[3];
};

class CTmcDataServiceBase {
public:
    CTmcDataServiceBase();
    virtual ~CTmcDataServiceBase();
    virtual int slot2(); virtual int slot3(); virtual int slot4(); virtual int slot5(); virtual int slot6(); virtual int slot7();
    virtual int slot8(); virtual int slot9(); virtual int slot10(); virtual int slot11();

private:
    int m_data[28];
};

class CTmcEventFormatter {
public:
    CTmcEventFormatter();
    ~CTmcEventFormatter();
    CTmcEventText format(const CTmcEvent &event) __asm__("FUN_085bbfa8");

private:
    int m_data[7];
};

class CTmcMessageIdUpdate {
public:
    enum { UPDATE_INSERT, UPDATE_DELETE, UPDATE_CHANGE };

    int type() const __asm__("FUN_080f8418");
    int count() const __asm__("FUN_080f8428");
    int id(int index) const __asm__("FUN_080f8598");
};

class CTmcSharedMemory;

class CTmcMessageIdUpdates {
public:
    int count() const __asm__("FUN_080f8448");
    const CTmcMessageIdUpdate &operator[](int index) const __asm__("FUN_080f8538");
    void dump(CTmcSharedMemory *memory, int level, const CHBString &title) const __asm__("FUN_080f85c0");
};

class CTmcCommand {
public:
    CTmcCommand(int type, int interval, int timeout, int repeat);
    static void *operator new(unsigned size) throw() __asm__("FUN_0807e738");

private:
    int m_data[4];
};

class CTmcPendingList {
public:
    CTmcPendingList();
    ~CTmcPendingList();

private:
    int m_data[4];
};

class CTmcSharedMemoryFactory {
public:
    CTmcSharedMemoryFactory();
    ~CTmcSharedMemoryFactory();
    CTmcSharedMemory *attach(int key, int size, int version, const CHBString &name, int flags) __asm__("FUN_080dfc08");

private:
    int m_data;
};

class CTmcRequestFlags {
public:
    CTmcRequestFlags();

    int m_flags;
};

class CTmcFilterTime {
public:
    signed char m_hour;
    signed char m_minute;
    signed char m_second;
};

class CTmcFilter {
public:
    CTmcFilter();

    int m_type;
    int m_mode;
    unsigned char m_mask;
    char m_9[3];
    CTmcFilterTime m_from;
    CTmcFilterTime m_to;
    CHBString m_name;
};

class CTmcFilterList {
public:
    CTmcFilterList();
    CTmcFilterList(int count);
    ~CTmcFilterList();
    void append(const CTmcFilter &filter) __asm__("FUN_080d6d84");

private:
    int m_data[9];
};

class CSDARSServiceStatus {
public:
    int m_data[6];
    int m_state;
};

int requestETC(CSGNavClientBase *client, const CHBString &command) __asm__("FUN_085abde4");

class CSPHTmcShmPresCtl : public CSGTmcWndCmdClientBase,
                          public CHBRefCounted,
                          public CTmcShmServiceBase,
                          public CTmcDetailsServiceBase,
                          public CTmcWndProxyListener,
                          public CSGNavClientBase,
                          public CTmcControlServiceBase,
                          public CSPHPersistenceClientBase,
                          public CSPHSDARSTunerClientBase,
                          public CHBTimerListener,
                          public CSGTmcCmdCtrlClientBase,
                          public CTmcDataServiceBase {
public:
    enum { VARIANT_UNSPECIFIED, VARIANT_ECE, VARIANT_NAR };
    enum { WINDOW_IDLE, WINDOW_BUSY, WINDOW_PENDING };

    CSPHTmcShmPresCtl();
    virtual ~CSPHTmcShmPresCtl();
    void updateTmcStatus(const int &status) __asm__("FUN_085abf94");
    void updateSiriusState(const signed char &state) __asm__("FUN_085ac070");
    void responseMessage(const CTmcEventList &events) __asm__("FUN_085acb58");
    virtual void requestSetTmcWindowOne(const int &windowSize, const int &offset, const CTmcIdList &msgIds);
    virtual void requestSetTmcWindowTwo(const int &windowSize, const int &offset, const CTmcIdList &msgIds);
    virtual void requestSetTmcWindowThree(const int &windowSize, const int &offset, const CTmcIdList &msgIds);
    virtual void requestEventInfo();
    virtual void processEvent(const CTmcWndProxyEvent &event);
    virtual int primary27(); virtual int primary28(); virtual int primary29(); virtual int primary30();
    virtual void requestSetDeactivated(const int &deactivated, const int &persist) __asm__("FUN_085adbf0");
    virtual void requestDeactivated(const int &deactivated) __asm__("FUN_085ac3c4");
    virtual void responseReadArray(int device, long long key, const CByteList &value, const int &error);
    virtual void responseReadInt(int nameSpace, long long key, int value, const int &error) __asm__("FUN_085ae00c");
    virtual int primary35();
    virtual void updateServiceStatus3(const CSDARSServiceStatus &status) __asm__("FUN_085ac17c");
    virtual void requestTmcDataMemInit(const int &key, const int &size, const int &version, const CHBString &name, const int &flags)
        __asm__("FUN_085ac53c");
    virtual int primary38();
    virtual void updateMessageIds(const CTmcMessageIdUpdates &updates) __asm__("FUN_085aed00");
    virtual int primary40(); virtual int primary41(); virtual int primary42();
    virtual int primary43();
    virtual void requestUpdates(int enable);
    virtual void processEvent(const CHBTimerEvent &event);
    void dumpState() __asm__("FUN_085ac430");

private:
    void updateWindow(const int windowId) __asm__("FUN_085ac9dc");
    void receiveWindow(const CTmcEventList &events, int msgIndex, const int msgId, unsigned windowId, const int &totalEvents) __asm__("FUN_085af334");
    void sendTmcCommand(CTmcCommand *command) __asm__("FUN_085abd78");
    void initializeSharedMemory() __asm__("FUN_085ae464");
    void requestWindowFilter(const CHBString &name, int windowId, int flags) __asm__("FUN_085abcc4");
    void requestTmcData(const CTmcRequestFlags &flags) __asm__("FUN_085abc90");
    int requestFilters(const CTmcFilterList &filters) __asm__("FUN_085abcf8");

    int m_maxMessages;
    int m_minMessages;
    int m_updateDelay;
    int m_1108;
    int m_1112;
    CTmcWndProxy *m_windowOne;
    CTmcWndProxy *m_windowTwo;
    CTmcWndProxy *m_windowThree;
    CTmcWndProxy *m_windowOnRoute;
    CTmcWndProxy *m_windowXUrgent;
    CTmcEventFormatter m_formatter;
    signed char m_siriusState;
    int m_siriusAvailable;
    int m_updateInterval;
    CHBTimer m_updateTimer;
    CTmcMessageIds m_messageIds;
    int m_1212;
    CTmcSharedMemory *m_sharedMemory;
    int m_deactivated;
    int m_windowStates[3];
    int m_onRouteState;
    int m_xUrgentState;
    CTmcPendingList m_pending;
    int m_variant;
    CHBTimer m_startTimer;
};

#endif
