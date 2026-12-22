#ifndef CGNAVDEVREQUESTS_H
#define CGNAVDEVREQUESTS_H

#pragma interface

#include "CGNavDevTypes.h"

class CNavTripDefinition {
public:
    explicit CNavTripDefinition(int capacity);
    CNavTripDefinition(const CNavTripDefinition &other);
    ~CNavTripDefinition();
    CNavTripDefinition &operator=(const CNavTripDefinition &other) __asm__("FUN_081d3a68");

private:
    int m_0[550];
};

class CNavTripStart {
public:
    CNavTripStart();
    ~CNavTripStart();
    CNavTripStart &operator=(const CNavTripStart &other) __asm__("FUN_08e3abb0");

private:
    int m_0[14];
};

class CNavTripChange {
public:
    CNavTripChange();
    ~CNavTripChange();

private:
    int m_0[53];
};

struct CNavRouteCriteria {
    int m_criteria[32];
};

const CNavRouteCriteria &navRouteCriteria(CNavRouteCriteria &criteria, int &count, const CNavRouteOption &options) __asm__("FUN_08d8a3b8");
const CNavTripDefinition &navTripDefinition(CNavTripDefinition &definition, const CNavRoute &route) __asm__("FUN_08d8b2b0");
const CNavTripStart &navTripStart(CNavTripStart &start, const CNavLocation &location) __asm__("FUN_08d89e58");
const CGSegmentId &navSegmentId(CGSegmentId &segmentId, const CGNavDevSegmentId &source) __asm__("FUN_08d8afe4");

class CGNavDevFunction {
public:
    int send() __asm__("FUN_08c6d43a");
};

class CGNavDevKillRoute : public CGNavDevFunction {
public:
    int setRouteHandle(unsigned short routeHandle) __asm__("FUN_08d70ccc");
    int prepare() __asm__("FUN_0819012c");
};

class CGNavDevRouteHandleValue {
public:
    short get() const __asm__("FUN_0809d2a8");

private:
    int m_0[1];
};

class CGNavDevCalculateRoute : public CGNavDevFunction {
public:
    void setRouteHandle(unsigned short routeHandle) __asm__("FUN_08d70d24");
    int setOptions(unsigned short options) __asm__("FUN_08d70d7c");
    int prepare() __asm__("FUN_081906b0");
    const CGNavDevRouteHandleValue &routeHandle() const { return m_routeHandle; }

private:
    int m_0[108];
    CGNavDevRouteHandleValue m_routeHandle;
};

class CGNavDevNewTrip : public CGNavDevFunction {
public:
    const CGNavDevRouteHandleValue &routeHandle() const { return m_routeHandle; }

private:
    int m_0[131];
    CGNavDevRouteHandleValue m_routeHandle;
};

class CGNavDevStartGuidance : public CGNavDevFunction {
public:
    void setRouteHandle(unsigned short routeHandle) __asm__("FUN_08d7271c");
    int prepare() __asm__("FUN_08193974");
};

class CGNavDevStopGuidance : public CGNavDevFunction {
public:
    int clear() __asm__("FUN_08c666fc");
    int prepare() __asm__("FUN_08c66730");
};

class CGNavDevImportTours : public CGNavDevFunction {
public:
    int prepare() __asm__("FUN_081a6f80");
};

class CGNavDevFunctions {
public:
    CGNavDevNewTrip *newTrip() __asm__("FUN_081a8d08");
    CGNavDevKillRoute *killRoute() __asm__("FUN_081a8d30");
    CGNavDevCalculateRoute *calculateRoute() __asm__("FUN_081a8d58");
    CGNavDevStartGuidance *startGuidance() __asm__("FUN_081a8e14");
    CGNavDevStopGuidance *stopGuidance() __asm__("FUN_081a8e2c");
    CGNavDevImportTours *importTours() __asm__("FUN_081a95dc");
};

class CGNavDevRequests {
public:
    void newTrip(const CNavTripDefinition &definition, int options, const CNavTripStart &start) __asm__("FUN_08e2bc38");
    int unblockAll(unsigned short routeHandle) __asm__("FUN_08e2c4c4");
    int blockAhead(unsigned short routeHandle, int length) __asm__("FUN_08e2c588");
    int blockSegments(unsigned short routeHandle, int isBlocked, int flags, const CGSegmentId &from, const CGSegmentId &to) __asm__("FUN_08e2c360");
    int blockSegment(unsigned short routeHandle, int isBlocked, int flags, const CGSegmentId &segmentId) __asm__("FUN_08e2c468");
    int changeTrip(unsigned short routeHandle, unsigned char destination, const CHBString &node, const CGNavDevByteList &criteria, const CNavTripChange &change) __asm__("FUN_08e2c8bc");
    int deleteTours(const CGNavDevIntList &handles) __asm__("FUN_08e2c7d0");
    void setTourVisibility(const CGSegmentId &segmentId, const int &visibility) __asm__("FUN_08e2bd08");

private:
    int m_0[233];
};

class CGNavDevDevice {
public:
    CGNavDevFunctions *functions() const { return m_functions; }
    CGNavDevRequests &requests() { return m_requests; }

private:
    CGNavDevFunctions *m_functions;
    int m_4[140];
    CGNavDevRequests m_requests;
};

#endif
