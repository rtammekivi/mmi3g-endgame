#ifndef CNAVDEVICEROUTECTRL_H
#define CNAVDEVICEROUTECTRL_H

#pragma interface

#include "CNavDeviceCtrl.h"

class CSNCNavRouteClient {
public:
    CSNCNavRouteClient();
    virtual ~CSNCNavRouteClient();
    virtual void onUpdate(const SNCUpdateEvent &event);

private:
    int m_4[3];
};

class CTripSegments {
public:
    const int &size() const { return m_size; }

private:
    int m_size;
    int m_4[275];
};

class CTripDefinition {
public:
    CTripDefinition(int capacity);
    ~CTripDefinition();
    CTripDefinition &operator=(const CTripDefinition &other);
    const CTripSegments &segments() const { return m_segments; }

private:
    int m_0[274];
    CTripSegments m_segments;
};

class CTrip {
public:
    CTrip();
    virtual ~CTrip();
    virtual void n2();
    virtual int serialize(CHBLogdevStream &stream) const __asm__("FUN_08e34c3c");

private:
    int m_4[566];
};

class CTripWaypoint {
public:
    virtual ~CTripWaypoint();

private:
    int m_index;
    int m_kind;
};

class CTripPosition {
public:
    virtual ~CTripPosition();

private:
    int m_position;
};

struct CTripChangeData {
    CTripPosition m_position;
    CTripWaypoint m_first;
    CTripWaypoint m_waypoints[16];
};

class CTripChange : public CTripChangeData {
public:
    CTripChange();
    ~CTripChange();
    CTripChange &operator=(const CTripChange &other);
};

class CDeviationRequest {
public:
    CDeviationRequest();
    ~CDeviationRequest();
    CDeviationRequest &operator=(const CDeviationRequest &other);

private:
    int m_0[6];
};

class CNavRouteList {
public:
    virtual ~CNavRouteList();
    virtual void n2();
    virtual int serialize(CHBLogdevStream &stream) const;
    int size() const { return m_size; }

private:
    int m_size;
    int m_8[3];
};

struct CRouteEstimate {
    CRouteEstimate();
    CRouteEstimate &operator=(const CRouteEstimate &other) __asm__("FUN_081d2ba6");

    int m_length;
    int m_time;
    int m_delay;
};

struct CRouteEstimates {
    CRouteEstimates();
    CRouteEstimates &operator=(const CRouteEstimates &other) __asm__("FUN_081d2c00");

    unsigned short m_routeHandle;
    unsigned char m_state;
    unsigned short m_progress;
    CRouteEstimate m_route;
    CRouteEstimate m_avoided;
};

struct CRouteCapacity {
    bool operator==(const CRouteCapacity &other) const __asm__("FUN_081d2ada");

    unsigned char m_routes;
    int m_routeSize;
    unsigned char m_trips;
    int m_tripSize;
};

class CTripDestination {
public:
    CTripDestination(const CTripDestination &other);
    virtual ~CTripDestination();

private:
    CSelectionCriteria m_criteria;
    int m_type;
    struct {
        int m_size;
    } m_header;
    char m_data[1024];
};

struct CNavRouteStatus {
    unsigned short m_routeHandle;
    unsigned char m_state;
    unsigned short m_progress;
    int m_length;
    int m_time;
    int m_delay;
    int m_criteria;
    int m_avoided;
    int m_options;
};

struct CNavRouteSegments {
    CNavSegmentList m_segments;
    unsigned char m_last;
};

struct CSNCNavRouteMessage;

class CSNCNavRouteProxy : public CHBRequestProxy {
public:
    void registerUpdate(unsigned id, CSNCNavRouteClient *client) __asm__("FUN_081d2f34");
    void unregister(CSNCNavRouteClient *client) __asm__("FUN_081d2f48");
    void release() __asm__("FUN_081d2eec");
    CSNCNavRouteMessage *createMessage(int id) __asm__("FUN_081d2f60");
    int routeCriteria(const void *owner, const CMostHandle &handle, unsigned short routeHandle) __asm__("FUN_081d2fb4");
    void routeDelete(const CMostHandle &handle, unsigned short routeHandle) __asm__("FUN_081d3024");
    void progressNotification(unsigned char enable) __asm__("FUN_081d30b4");
    void routeStop(const CMostHandle &handle, unsigned short routeHandle) __asm__("FUN_081d30ec");
    void deviationCancel(const CMostHandle &handle, unsigned short routeHandle) __asm__("FUN_081d31a8");
    void deviationAccept(const CMostHandle &handle, unsigned short routeHandle) __asm__("FUN_081d31f8");
    void newTrip(const CMostHandle &handle, const CTripDefinition &trip, int mode, const CSelectionCriteria &options) __asm__("FUN_081d3aa4");
    void deviationCalculate(const CMostHandle &handle, unsigned short routeHandle, const CDeviationRequest &request) __asm__("FUN_081d313c");
    void routeList(const CMostHandle &handle, unsigned short position, int size, unsigned char criteria, unsigned char direction, unsigned char mode, unsigned char filter, int options) __asm__("FUN_081d3248");
    void routeActivation(const CMostHandle &handle, unsigned short mode, unsigned short flags) __asm__("FUN_081d32ec");
    void tripList(const CMostHandle &handle, const CNavSegmentList &position, const int &count) __asm__("FUN_081d33e8");
    void routeSegments(const CMostHandle &handle, unsigned short routeHandle, unsigned short count, unsigned char mode, const CChannelList &channels, const CNavSegmentList &from, unsigned char last, const CNavSegmentList &to) __asm__("FUN_081d41ac");
    void tripChange(const CMostHandle &handle, unsigned short routeHandle, unsigned char type, const CHBString &name, const CChannelList &waypoints, const CTripChange &change) __asm__("FUN_081d40a4");
    void routeSections(const CMostHandle &handle, unsigned short routeId, const CChannelList &sections) __asm__("FUN_081d4140");
    const unsigned &errorId() const { return m_errorId; }
    const int &errorCode() const { return m_errorCode; }
    const int &errorInfo() const { return m_errorInfo; }

    int m_20[24];
    unsigned char m_capacity;
    CNavRouteStatus m_status;
    int m_152[16];
    int m_tripStored;
    int m_220[11];
    CMostHandle m_handle;
    unsigned short m_routeHandle;
    int m_canceledRoute[550];
    int m_cancelReason;
    int m_canceledSegments[14];
    unsigned char m_deviationState;
    int m_deviationSegments[6];
    CNavRouteSegments m_segments;
    int m_deviationLength;
    int m_deviationTime;
    int m_routeCount;
    CNavRouteList m_routes;
    unsigned m_errorId;
    int m_errorCode;
    int m_errorInfo;
    unsigned char m_tripType;
    int m_tripId;
    unsigned char m_tripState;
    int m_sections[6];
    unsigned short m_importResult;
    int m_exportedTripId;
    int m_exportedTrip;
    int m_trips;
};

CSNCNavRouteProxy *getCSNCNavRouteProxy(const char *name) __asm__("FUN_081d2ec0");

class CNavExDeviceRoute {
public:
    CNavExDeviceRoute(int instance);
    ~CNavExDeviceRoute();
    void responseRouteSegments(const CMostHandle &handle, unsigned short routeHandle, const CNavSegmentList &segments, unsigned char last) __asm__("FUN_08e2369c");
    int requestRoute_NewTrip(const CMostHandle &handle, CTripDefinition &trip, int &mode, CSelectionCriteria &options) __asm__("FUN_08e22f70");
    int requestDeviationCalculate(const CMostHandle &handle, int &routeHandle, int &mode, CDeviationRequest &request) __asm__("FUN_08e231d0");
    int requestTripList(const CMostHandle &handle, CNavSegmentList &position, int &count) __asm__("FUN_08e2330c");
    void responseRouteCancel(const CMostHandle &handle, unsigned short routeHandle, const int &route, int reason, const int &segments) __asm__("FUN_08e23480");
    int requestRouteSegments(const CMostHandle &handle, int &routeHandle, int &count, int &mode, CChannelList &channels, CNavSegmentList &from, int &last, CNavSegmentList &to) __asm__("FUN_08e23d64");
    int requestTripChange(const CMostHandle &handle, unsigned short &routeHandle, unsigned char &type, CHBString &name, CChannelList &waypoints, CTripChange &change) __asm__("FUN_08e23bb0");

private:
    int m_0[53];
};

class CNavDeviceRouteCtrl : public CHBObject, public CMostNotificationClient, public CMostEventClient, public CSNCNavRouteClient {
public:
    CNavDeviceRouteCtrl(int instance);
    virtual ~CNavDeviceRouteCtrl();
    virtual void onUpdate(const SNCUpdateEvent &event);
    virtual void processEvent(const CMostEvent &event);
    void onCommand(const CMostEvent &event) __asm__("FUN_081c022c");
    void onConnected() __asm__("FUN_081be554");
    void setRouteCriteria() __asm__("FUN_081be578");
    void setActiveTrip() __asm__("FUN_081bf414");
    void sendRoute_NewTrip(const CMostHandle &handle) __asm__("FUN_081be5ac");
    void requestRouteDelete(const CMostHandle &handle) __asm__("FUN_081be6f4");
    void requestRouteStop(const CMostHandle &handle) __asm__("FUN_081be740");
    void requestRouteCancel(const CMostHandle &handle) __asm__("FUN_081be77c");
    void requestRouteSwitch(const CMostHandle &handle) __asm__("FUN_081be794");
    void sendRP_DeviationCalculate(const CMostHandle &handle) __asm__("FUN_081be7cc");
    void requestDeviationInfo(const CMostHandle &handle) __asm__("FUN_081be874");
    void requestSegmentsCancel(const CMostHandle &handle) __asm__("FUN_081be8b0");
    void requestRouteList(const CMostHandle &handle) __asm__("FUN_081be8ec");
    void requestRouteActivation(const CMostHandle &handle) __asm__("FUN_081be994");
    void requestTripStore(const CMostHandle &handle) __asm__("FUN_081be9e8");
    void requestTripImport(const CMostHandle &handle) __asm__("FUN_081bea38");
    void requestTripList(const CMostHandle &handle) __asm__("FUN_081bea80");
    void requestTripExport(const CMostHandle &handle) __asm__("FUN_081beae8");
    void requestRouteSegments(const CMostHandle &handle) __asm__("FUN_081bfa94");
    void requestTripChange(const CMostHandle &handle) __asm__("FUN_081bfb74");
    void requestRI_GetRouteSections(const CMostHandle &handle) __asm__("FUN_081c00fc");
    void updateRouteCapacity(const SNCUpdate &update) __asm__("FUN_081be30c");
    void handleRouteSegments(const SNCUpdate &update) __asm__("FUN_081be34c");
    void handleDeviationInfo(const SNCUpdate &update) __asm__("FUN_081be3b4");
    void updateActiveRoute(const SNCUpdate &update) __asm__("FUN_081beb24");
    void handleRouteStop(const SNCUpdate &update) __asm__("FUN_081bebb4");
    void handleResponseRoute_NewTrip(const SNCUpdate &update) __asm__("FUN_081bec08");
    void handleTripChange(const SNCUpdate &update) __asm__("FUN_081bed80");
    void handleRouteDelete(const SNCUpdate &update) __asm__("FUN_081bedf0");
    void updateRouteStatus() __asm__("FUN_081beeb4");
    void handleRouteCancel(const SNCUpdate &update) __asm__("FUN_081bef6c");
    void handleRouteSwitch(const SNCUpdate &update) __asm__("FUN_081befd8");
    void handleDeviationCalculate(const SNCUpdate &update) __asm__("FUN_081bf048");
    void handleRouteList(const SNCUpdate &update) __asm__("FUN_081bf100");
    void handleRouteActivation(const SNCUpdate &update) __asm__("FUN_081bf1b4");
    void handleTripStore(const SNCUpdate &update) __asm__("FUN_081bf23c");
    void handleRouteSections(const SNCUpdate &update) __asm__("FUN_081bf2c8");
    void handleTripImport() __asm__("FUN_081bf350");
    void handleTripExport() __asm__("FUN_081bf478");
    void handleTripDelete() __asm__("FUN_081bf500");
    void handleTripList() __asm__("FUN_081bf530");
    void handleSendMOSTError(const SNCUpdate &update) __asm__("FUN_081bf59c");

private:
    int m_160;
    CNavigationMostFblock *m_fblock;
    CSNCNavRouteProxy *m_proxy;
    CNavExDeviceRoute m_device;
    CHBLogger m_log;
};

#endif
