#ifndef CNAVDEVICEROUTEGUIDANCECTRL_H
#define CNAVDEVICEROUTEGUIDANCECTRL_H

#pragma interface

#include "CNavDeviceCtrl.h"

class CSNCNavRouteGuidanceClient {
public:
    CSNCNavRouteGuidanceClient();
    virtual ~CSNCNavRouteGuidanceClient();
    virtual void onUpdate(const SNCUpdateEvent &event);

private:
    int m_4[3];
};

class CTurnList {
public:
    CTurnList(const CTurnList &list);
    ~CTurnList();

    unsigned short m_routeId;
    CMostPayload m_turns;
};

struct CLaneArrows {
    CLaneArrows &operator=(const CLaneArrows &other) __asm__("FUN_081d0750");

    int m_0[4];
};

struct CLaneGuidance {
    CLaneGuidance &operator=(const CLaneGuidance &other) __asm__("FUN_081d0774");

    unsigned char m_state;
    unsigned char m_count;
    CLaneArrows m_arrows;
};

struct CManeuverDistance {
    CManeuverDistance();

    int m_distance;
    int m_length;
    unsigned short m_time;
    unsigned short m_bearing;
};

class CManeuverPoint {
public:
    virtual ~CManeuverPoint();

private:
    int m_longitude;
    int m_latitude;
    int m_distance;
};

class CManeuver {
public:
    virtual ~CManeuver();
    CManeuver &operator=(const CManeuver &other) __asm__("FUN_081d07d8");

private:
    int m_id;
    unsigned short m_type;
    CManeuverPoint m_point;
    unsigned char m_direction;
    unsigned char m_exit;
    CHBString m_street;
};

struct CLaneInfo {
    unsigned char m_state;
    int m_lanes;
};

struct CRouteDistance {
    CRouteDistance();

    short m_distance;
    short m_deviation;
    short m_time;
    unsigned char m_valid;
};

struct CRouteDistanceEx {
    CRouteDistanceEx &operator=(const CRouteDistanceEx &other) __asm__("FUN_081cfd0e");

    int m_distance;
    int m_deviation;
    int m_time;
    unsigned char m_valid;
};

struct CSNCNavRouteGuidanceMessage;

class CSNCNavRouteGuidanceProxy : public CHBRequestProxy {
public:
    CSNCNavRouteGuidanceMessage *createMessage(int id) __asm__("FUN_081d08d4");
    void registerUpdate(unsigned id, CSNCNavRouteGuidanceClient *client) __asm__("FUN_081d08a8");
    void unregister(CSNCNavRouteGuidanceClient *client) __asm__("FUN_081d08bc");
    void release() __asm__("FUN_081d0860");
    void requestTurnList(const CMostHandle &handle, unsigned short routeHandle, unsigned char count) __asm__("FUN_081d09c4");
    int routeId() const
    {
        int state = m_state;
        int value = m_routeId;
        if (state != 2)
            value = 0;
        return value;
    }
    int waypoint() const
    {
        int state = m_waypointState;
        int value = m_waypoint;
        if (state != 2)
            value = 0;
        return value;
    }
    const CLaneInfo &lanes() const { return m_lanes; }
    const unsigned &errorId() const { return m_errorId; }
    const int &errorCode() const { return m_errorCode; }
    const int &errorInfo() const { return m_errorInfo; }

    char m_20[156];
    CLaneInfo m_lanes;
    char m_184[192];
    CTurnList m_turnList;
    char m_404[128];
    int m_waypointState;
    char m_536[20];
    int m_state;
    int m_560;
    CMostHandle m_handle;
    unsigned short m_routeId;
    CRouteDistance m_distance;
    unsigned char m_waypoint;
    unsigned m_errorId;
    int m_errorCode;
    int m_errorInfo;
    CRouteDistanceEx m_distanceEx;
};

CSNCNavRouteGuidanceProxy *getCSNCNavRouteGuidanceProxy(const char *name) __asm__("FUN_081d0834");

class CNavExDeviceRouteGuidance {
public:
    CNavExDeviceRouteGuidance(int instance);
    ~CNavExDeviceRouteGuidance();

private:
    int m_0;
};

class CNavDeviceRouteGuidanceCtrl : public CHBObject, public CMostNotificationClient, public CMostEventClient, public CSNCNavRouteGuidanceClient {
public:
    CNavDeviceRouteGuidanceCtrl(int instance);
    virtual ~CNavDeviceRouteGuidanceCtrl();
    virtual void onUpdate(const SNCUpdateEvent &event);
    virtual void processEvent(const CMostEvent &event);

    void onNotification(const CMostEvent &event) __asm__("FUN_081bcc58");
    int onCommand(const CMostEvent &event) __asm__("FUN_081bcf7c");
    void onConnected() __asm__("FUN_081bcdc4");
    void registerProperties() __asm__("FUN_081bcd58");
    void getRouteInfo(const CMostHandle &handle) __asm__("FUN_081bcde8");
    void getRouteInfoEx(const CMostHandle &handle) __asm__("FUN_081bce20");
    void getDestinationInfo(const CMostHandle &handle) __asm__("FUN_081bce58");
    void getWaypointInfo(const CMostHandle &handle) __asm__("FUN_081bce90");
    void getGuidanceVersion(const CMostHandle &handle) __asm__("FUN_081bcee0");
    short encodeDistance(int distance) __asm__("FUN_081bd72c");
    void updateGuidanceState(const SNCUpdate &update) __asm__("FUN_081bd128");
    void updateCurrentRoad(const SNCUpdate &update) __asm__("FUN_081bd1b0");
    void updateTurnToRoad(const SNCUpdate &update) __asm__("FUN_081bd1ec");
    void updateDestination(const SNCUpdate &update) __asm__("FUN_081bd228");
    void updateNextTurn(const SNCUpdate &update) __asm__("FUN_081bd264");
    void updateSignpost(const SNCUpdate &update) __asm__("FUN_081bd2a0");
    void updateExitNumber(const SNCUpdate &update) __asm__("FUN_081bd2e0");
    void updateDistanceToTurn(const SNCUpdate &update) __asm__("FUN_081bd320");
    void updateGuidanceMode(const SNCUpdate &update) __asm__("FUN_081bd390");
    void updateRecommendation(const SNCUpdate &update) __asm__("FUN_081bd3b8");
    void updateRouteState(const SNCUpdate &update) __asm__("FUN_081bd410");
    void updateBargraph(const SNCUpdate &update) __asm__("FUN_081bd4b4");
    void updateTurnList() __asm__("FUN_081bd544");
    void updateTrafficOffset() __asm__("FUN_081bd5cc");
    void updateLaneInfo() __asm__("FUN_081bd628");
    void updateJunctionView(const SNCUpdate &update) __asm__("FUN_081bd684");
    void updateTollInfo() __asm__("FUN_081bd6ec");
    void handleRouteInfo(const SNCUpdate &update) __asm__("FUN_081bd784");
    void handleRouteInfoEx() __asm__("FUN_081bd854");
    void handleDestinationInfo() __asm__("FUN_081bd9dc");
    void handleWaypointInfo() __asm__("FUN_081bdaac");
    void handleSendMOSTError(const SNCUpdate &update) __asm__("FUN_081bdba4");

private:
    int m_160;
    CNavigationMostFblock *m_fblock;
    CSNCNavRouteGuidanceProxy *m_proxy;
    CNavExDeviceRouteGuidance m_device;
};

#endif
