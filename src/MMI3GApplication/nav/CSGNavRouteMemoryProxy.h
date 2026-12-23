#ifndef CSGNAVROUTEMEMORYPROXY_H
#define CSGNAVROUTEMEMORYPROXY_H

#pragma interface
#include "CNavRoute.h"

class CSGNavRouteMemoryNotificationEvent;

class CSGNavRouteMemoryListener {
public:
    CSGNavRouteMemoryListener();
    virtual ~CSGNavRouteMemoryListener();
    virtual void processEvent(const CSGNavRouteMemoryNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CNavRouteListEntry {
public:
    int m_id;
    CNavRoute m_route;
};

class CNavRouteInfo {
public:
    int m_id;
    CHBString m_name;
};

class CNavRouteInfoList {
public:
    CNavRouteInfoList(const CNavRouteInfoList &other);
    ~CNavRouteInfoList();
    const CNavRouteInfo &operator[](int index) const __asm__("FUN_08153114");
    CNavRouteInfo &operator[](int index) __asm__("FUN_081532c4");

    int count() const { return m_count; }

    int m_count;

private:
    int m_data[14];
};

class CNavSegmentId {
public:
    CNavSegmentId();
    explicit CNavSegmentId(int id);
    CNavSegmentId(const CNavSegmentId &other);
    CNavSegmentId &operator=(const CNavSegmentId &other) __asm__("FUN_08339850");
    CHBString toString() const __asm__("FUN_08339810");

private:
    int m_data[4];
};

class CNavRouteDataList;

class CNavRouteList {
public:
    const CNavRouteListEntry &operator[](int index) const __asm__("FUN_08152f70");

    int count() const { return m_count; }

    int m_count;
};

class CSGNavRouteMemoryRequest;

class CSGNavRouteMemoryProxy {
public:
    static CSGNavRouteMemoryProxy *createProxy(const char *name) __asm__("FUN_08dcc588");
    void requestNotification(unsigned id, CSGNavRouteMemoryListener *listener) __asm__("FUN_08dcc5e4");
    int requestRmRouteAdd(CSGNavRouteMemoryListener *listener, const CNavRoute &route, int index, int flags,
                          const CHBString &name, int icon, int position) __asm__("FUN_08dcc64c");
    int requestRmRouteReplace(CSGNavRouteMemoryListener *listener, int id, const CNavRoute &route, int index, int flags,
                              const CHBString &name, int icon) __asm__("FUN_08dcc7d0");
    int requestRmRouteTitleSet(CSGNavRouteMemoryListener *listener, int id, const CHBString &title) __asm__("FUN_08dcc868");
    int requestRmTrailStart(CSGNavRouteMemoryListener *listener, int index, int flags, const CHBString &name, int position)
        __asm__("FUN_08dcc8e0");
    int requestRmPersistentRouteSet(CSGNavRouteMemoryListener *listener, const CNavRouteDataList &routes) __asm__("FUN_08dcd05c");
    const int &getRmSize(int &state) const { state = m_sizeState; return m_size; }
    const int &getRM_IsOperable(int &state) const { state = m_isOperableState; return m_isOperable; }
    const CNavRouteInfoList &getRM_RouteInfoVector(int &state) const { state = m_routeInfoVectorState; return m_routeInfoVector; }
    const int &getRM_RouteID(int &state) const { state = m_routeIDState; return m_routeID; }
    const int &getRM_Result(int &state) const { state = m_resultState; return m_result; }
    const CNavSegmentId &getRM_SegmentId(int &state) const { state = m_segmentIdState; return m_segmentId; }
    const CNavRoute &getRM_Route(int &state) const { state = m_routeState; return m_route; }
    const CHBString &getRM_Title(int &state) const { state = m_titleState; return m_title; }

private:
    CSGNavRouteMemoryRequest *createRequest(int kind) __asm__("FUN_08dcc5f8");
    void track(unsigned attribute, int id, CSGNavRouteMemoryListener *listener) __asm__("FUN_08094130");
    void send(CSGNavRouteMemoryRequest *request) __asm__("FUN_08093164");

    char m_pad0[16];
    int m_requestId;
    char m_pad20[84];
    int m_isOperable;
    char m_pad108[4];
    CNavRouteInfoList m_routeInfoVector;
    int m_size;
    int m_routeInfoVectorState;
    int m_sizeState;
    char m_pad184[8];
    CNavAttributeState m_isOperableState;
    int m_routeIDState;
    int m_routeState;
    char m_pad204[32];
    int m_titleState;
    char m_pad240[4];
    int m_segmentIdState;
    char m_pad248[4];
    CNavAttributeState m_resultState;
    int m_routeID;
    char m_pad260[28];
    int m_result;
    char m_pad292[44];
    CNavSegmentId m_segmentId;
    CNavRoute m_route;
    char m_pad488[4];
    CHBString m_title;
};

#endif
