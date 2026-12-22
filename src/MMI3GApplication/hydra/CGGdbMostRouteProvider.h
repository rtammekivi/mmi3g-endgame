#ifndef CGGDBMOSTROUTEPROVIDER_H
#define CGGDBMOSTROUTEPROVIDER_H

#pragma interface

#include "CGGdbRouteController.h"
#include "CGMostFileResourceLocator.h"

class CMostArrayPosition {
public:
    CMostArrayPosition();
    ~CMostArrayPosition();
    void setObject(unsigned a, unsigned b, unsigned c, unsigned d) __asm__("FUN_081b047c");

    int m_0[5];
};

template <> void CHBList<unsigned char>::insert(int index, int n, const unsigned char *values);

class CMostColumnList : public CHBList<unsigned char> {
public:
    CMostColumnList(int capacity);
    ~CMostColumnList();
    void add(const unsigned char &column) { insert(m_count, 1, &column); }
};

class CMostUInt32Parameter {
public:
    int setValue(unsigned value) __asm__("FUN_0809d674");

    int m_0[12];
};

class CMostParameterSet {
public:
    void set(int index) __asm__("FUN_0809b566");

    int m_0[12];
};

class CMostPositionUpdateInterval : public CGMostFunction {
public:
    int prepare() __asm__("FUN_0818bc10");
    int send(int operation) __asm__("FUN_08c5ae20");
    int setInterval(unsigned interval)
    {
        int result = m_interval.setValue(interval);
        if (result)
            m_set.set(0);
        return result;
    }

    int m_332[11];
    CMostParameterSet m_set;
    CMostUInt32Parameter m_interval;
};

class CMostRouteData {
public:
    unsigned char getError(unsigned handle) __asm__("FUN_08c677b8");
    void removeSession(unsigned handle) __asm__("FUN_08c68c40");
};

class CMostRouteDataRequest {
public:
    CMostRouteDataRequest(unsigned char navId);
    ~CMostRouteDataRequest();
    unsigned short request(const CMostArrayPosition &position, int row, unsigned index, int columnMode,
                           const CMostColumnList &columns, int option,
                           const CMostArrayPosition &from = CMostArrayPosition()) __asm__("FUN_08e2de88");

    int m_0[47];
};

CMostPositionUpdateInterval *getPositionUpdateInterval(CGMostNavigationProxy *proxy) __asm__("FUN_081a8c40");
CMostRouteData *getRouteData(CGMostNavigationProxy *proxy) __asm__("FUN_081a94bc");

struct SGRouteChangeState {
    unsigned char m_change;
    int m_offset;
};

struct SGRouteChange {
    ~SGRouteChange() {}

    SGRouteKey m_key;
    SGRouteChangeState m_state;
};

struct SGMrdState {
    SGMrdState();

    CHBList<SGRouteChange> m_changes;
    SGRouteKey m_key;
    int m_option;
    int m_isProcessing;
    int m_isRequestPending;
    int m_index;
    int m_76;
    unsigned short m_handle;
    unsigned m_timeouts;
    unsigned m_retries;
};

class CGGdbRouteAdministration : public CHeapObject {
public:
    CGGdbRouteAdministration();
    bool addCallback(CGGdbRouteReceiver *receiver) __asm__("FUN_08cbb404");
    bool removeCallback(CGGdbRouteReceiver *receiver) __asm__("FUN_08cbb684");
    void notify() __asm__("FUN_08cbb848");
    bool abort(const SGRouteKey &key) __asm__("FUN_08cbbb40");
    void reset() __asm__("FUN_08cbbc40");
    static bool create(const CGGdbDatabaseReference &gdb, unsigned char navId, CHeapReference &administration)
        __asm__("FUN_08cbb908");
};

class CGGdbRouteAdministrationReference : public CHeapReference {
public:
    int isValid() const { return m_object != 0; }
    bool isNull() const { return m_object == 0; }
    CGGdbRouteAdministration *operator->() const { return static_cast<CGGdbRouteAdministration *>(m_object); }
};

class CGGdbRoutePositionProvider {
public:
    CGGdbRoutePositionProvider() {}
    virtual ~CGGdbRoutePositionProvider();
    virtual void destroy();
    virtual bool requestSetPositionUpdateFrequency(unsigned interval);
};

class CGGdbMostRouteProvider : public CMostEventReceiver, public CGGdbRoutePositionProvider, public CHBTimerListener {
public:
    CGGdbMostRouteProvider(CGGdbRouteController *controller, unsigned char navId);
    virtual ~CGGdbMostRouteProvider();
    virtual void processEvent(CGMostEvent *event) __asm__("FUN_08c9b974");
    virtual void processEvent(CHBTimerEvent *event) __asm__("FUN_08c9b06c");
    virtual bool requestSetPositionUpdateFrequency(unsigned interval) __asm__("FUN_08c98f68");

    static bool create(CGGdbMostRouteProvider *&provider, CGGdbRouteController *controller, unsigned char navId)
        __asm__("FUN_08c9943c");
    static void destroy(CGGdbMostRouteProvider *&provider) __asm__("FUN_08c983c4");
    CGGdbRouteAdministratorReference getRouteAdministrator(int create) __asm__("FUN_08c9a610");
    CGGdbRouteAdministrationReference getRouteAdministration(int create) __asm__("FUN_08c9a610");
    void updateGdbState() __asm__("FUN_08c9a48c");
    void requestVectors(const SGRouteKey &key, unsigned index) __asm__("FUN_08c99780");
    void requestWays(const SGRouteKey &key, unsigned index) __asm__("FUN_08c99958");
    void requestWay(const SGRouteKey &key) __asm__("FUN_08c99b10");
    void requestTrips(unsigned index) __asm__("FUN_08c99cc0");
    void requestTrip(const SGRouteKey &key) __asm__("FUN_08c99de4");
    void requestRoot() __asm__("FUN_08c99f34");
    void request() __asm__("FUN_08c9a050");
    void abort() __asm__("FUN_08c9a970");
    void reset() __asm__("FUN_08c9aa24");
    void processSegmentErrorEvent(unsigned handle) __asm__("FUN_08c9aaec");
    void processMrdTimerEvent() __asm__("FUN_08c9afa0");

    CGGdbRouteController *m_controller;
    unsigned char m_navId;
    CGMostNavigationProxy *m_proxy;
    CMostRouteDataRequest m_routeDataRequest;
    CGGdbRouteAdministrationReference m_routeAdministration;
    CGGdbDatabaseReference m_gdb;
    int m_isConnected;
    int m_isOperable;
    int m_isStatusOperable;
    int m_256;
    CHBTimer m_timer;
    unsigned m_positionUpdateInterval;
    int m_isLocal;
    SGMrdState m_mrd;
    int m_376;
    CHBString m_tripText;
    CHBString m_debugText;
    CHBString m_guidanceText;
};

#endif
