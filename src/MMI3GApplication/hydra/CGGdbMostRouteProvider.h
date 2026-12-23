#ifndef CGGDBMOSTROUTEPROVIDER_H
#define CGGDBMOSTROUTEPROVIDER_H

#pragma interface

#include "CBlockIterator.h"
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

class CMostRouteChange : public CGMostFunction {
public:
    int m_332[23];
    CGMostStreamParameter m_change;
};

class CMostCarPosition : public CGMostFunction {
public:
    int m_332[23];
    CGMostNumberParameter m_x;
    CGMostNumberParameter m_y;
    CGMostShortParameter m_angle;
    CGMostUnsignedParameter m_flags;
    int m_520[5];
    CGMostNumberParameter m_routeOffset;
    CGMostNumberParameter m_routeLatitude;
    CGMostNumberParameter m_routeLongitude;
    CGMostNumberParameter m_speed;
};

class CMostRouteDataStream;

class CMostTripParameter {
public:
    int setValue(const CMostRouteDataStream &stream) __asm__("FUN_0809b988");

    int m_0[17];
};

class CMostNewTrip : public CGMostFunction {
public:
    int prepare() __asm__("FUN_0818f16c");
    int send() __asm__("FUN_08c6d43a");
    int setTrip(const CMostRouteDataStream &stream)
    {
        int result = m_trip.setValue(stream);
        if (!m_set.isSet(0) && result)
            m_set.set(0);
        return result;
    }

    CGMostParameterMask m_set;
    int m_432[6];
    CMostTripParameter m_trip;
    CGMostShortParameter m_routeHandle;
};

class CMostRouteHandleParameter {
public:
    int setValue(unsigned short handle) __asm__("FUN_0809d2f4");
};

class CMostStartGuidance : public CGMostFunction {
public:
    int prepare() __asm__("FUN_08193974");
    int send() __asm__("FUN_08c6d43a");
    int setRouteHandle(unsigned short handle)
    {
        int result = m_routeHandle.setValue(handle);
        if (!m_set.isSet(0) && result)
            m_set.set(0);
        return result;
    }

    CGMostParameterMask m_set;
    int m_432[6];
    CMostRouteHandleParameter m_routeHandle;
};

class CMostRouteData : public CGMostFunction {
public:
    unsigned char getError(unsigned handle) __asm__("FUN_08c677b8");
    void removeSession(unsigned handle) __asm__("FUN_08c68c40");
};

class CMostDebug : public CGMostFunction {
public:
    unsigned createSession() __asm__("FUN_08c68b04");
    int setCommand(unsigned session, const CHBString &command) __asm__("FUN_081a0f34");
    int sendAck(unsigned session) __asm__("FUN_08c68130");
};

class CMostRouteDataStream {
public:
    CMostRouteDataStream(int capacity);
    ~CMostRouteDataStream();
    const void *data() const __asm__("FUN_0807d964");
    void setWritePosition(int position) __asm__("FUN_08df0938");
    void setReadPosition(int position) __asm__("FUN_08df0478");
    int size() const { return m_size; }

    int m_0[4];
    int m_size;
    int m_20[4];
};

class CMostRouteDataRequest {
public:
    CMostRouteDataRequest(unsigned char navId);
    ~CMostRouteDataRequest();
    unsigned short request(const CMostArrayPosition &position, int row, unsigned index, int columnMode,
                           const CMostColumnList &columns, int option,
                           const CMostArrayPosition &from = CMostArrayPosition()) __asm__("FUN_08e2de88");
    void getResult(unsigned handle, int &option, CMostRouteDataStream &stream) __asm__("FUN_08e2dbc4");

    int m_0[47];
};

CMostPositionUpdateInterval *getPositionUpdateInterval(CGMostNavigationProxy *proxy) __asm__("FUN_081a8c40");
CMostCarPosition *getCarPosition(CGMostNavigationProxy *proxy) __asm__("FUN_081a8c2c");
CMostRouteChange *getRouteChange(CGMostNavigationProxy *proxy) __asm__("FUN_081a94d4");
CMostNewTrip *getNewTrip(CGMostNavigationProxy *proxy) __asm__("FUN_081a8d08");
CMostStartGuidance *getStartGuidance(CGMostNavigationProxy *proxy) __asm__("FUN_081a8e14");
CGMostFunction *getDebug(CGMostNavigationProxy *proxy) __asm__("FUN_081a93fc");
CMostRouteData *getRouteData(CGMostNavigationProxy *proxy) __asm__("FUN_081a94bc");

struct SGRouteChangeState {
    int isDeleted() const { return m_change >> 4 & 1; }
    int isChanged() const { return m_change >> 5 & 1; }
    int hasChangedElements() const { return m_change & 0x48; }

    unsigned char m_change;
    int m_offset;
};

struct SGRouteChange {
    ~SGRouteChange() {}
    const char *format(char *text) const { return m_key.format(text); }

    SGRouteKey m_key;
    SGRouteChangeState m_state;
};

struct SGMrdInformation {
    enum { HasOffset = 0x40000, Required = 0x80001 };

    SGMrdInformation() : m_data(0, 0) {}

    int m_index;
    unsigned m_mask;
    int m_count;
    CBlockIterator m_data;
    SGRouteKey m_key;
    unsigned char m_type;
    unsigned m_state;
    unsigned short m_additionalAttributes;
    unsigned char m_routeAttributes;
    unsigned m_length;
    unsigned m_56;
    unsigned m_60;
    unsigned m_64;
    unsigned m_68[2];
    unsigned m_76[2];
    unsigned m_84[2];
    unsigned m_92[2];
    unsigned m_100[2];
    unsigned m_108[2];
    unsigned m_116;
    unsigned m_offset;
    unsigned char m_change;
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

class CGGdbRouteElement : public CHeapObject {
public:
    enum { Trips = 1, Ways = 2, Vectors = 3 };

    CGGdbRouteElement();
    virtual void slot11() = 0;
    virtual unsigned getType() = 0;

    int m_28;
    SGRouteKey m_key;
    int m_52;
    SGRouteChangeState m_change;
};

class CGGdbRouteElementReference : public CHeapReference {
public:
    CGGdbRouteElementReference() { m_object = 0; }
    int isValid() const { return m_object != 0; }
    CGGdbRouteElement *operator->() const { return static_cast<CGGdbRouteElement *>(m_object); }
};

class CGGdbRouteAdministration : public CHeapObject {
public:
    CGGdbRouteAdministration();
    bool addCallback(CGGdbRouteReceiver *receiver) __asm__("FUN_08cbb404");
    bool removeCallback(CGGdbRouteReceiver *receiver) __asm__("FUN_08cbb684");
    void notify() __asm__("FUN_08cbb848");
    bool abort(const SGRouteKey &key) __asm__("FUN_08cbbb40");
    int add(const SGRouteKey &key, const SGMrdInformation &information) __asm__("FUN_08cbb27c");
    bool getElement(const SGRouteKey &key, CGGdbRouteElementReference &element) __asm__("FUN_08cbaffc");
    int finish(const SGRouteKey &key, int &changed) __asm__("FUN_08cbba38");
    void reset() __asm__("FUN_08cbbc40");
    int setChanged(const SGRouteKey &key, const SGRouteChangeState &change) __asm__("FUN_08cbb164");
    bool getChanged(CGGdbRouteElementReference &element) __asm__("FUN_08cbb0c4");
    bool remove(const SGRouteKey &key) __asm__("FUN_08cbb114");
    bool start(const SGRouteKey &key, int isMultiple, int offset) __asm__("FUN_08cbb1f4");
    static bool create(const CGGdbDatabaseReference &gdb, unsigned char navId, CHeapReference &administration)
        __asm__("FUN_08cbb908");
};

class CGGdbRouteAdministrationReference : public CHeapReference {
public:
    int isValid() const { return m_object != 0; }
    bool isNull() const { return m_object == 0; }
    CHeapObject *get() const { return m_object; }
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
    bool processMrd(unsigned char option, CMostRouteDataStream &stream) __asm__("FUN_08c9a640");
    bool processSegment(CBlockIterator &iterator, SGMrdInformation &information) __asm__("FUN_08c98438");
    void processSegmentChangedEvent() __asm__("FUN_08c9b658");
    void processSegmentResultEvent(unsigned handle) __asm__("FUN_08c9ac54");
    void processOperable(int isOperable) __asm__("FUN_08c9ae34");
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
