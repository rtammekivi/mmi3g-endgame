#ifndef CGNAVDCHELPEROBJECT_H
#define CGNAVDCHELPEROBJECT_H

#pragma interface
#include "CGMap2DCtrl.h"
#include "CNavLocation.h"

class CHBEventBase;

class CGMapEventSource {
public:
    CGMapEventSource(int instance, unsigned char role);
    virtual ~CGMapEventSource();

private:
    int m_listeners;
    int m_instance;
    unsigned char m_role;
};

class CGNavMapClient {
public:
    CGNavMapClient();
    virtual ~CGNavMapClient();
    virtual void processEvent(const CHBEventBase &event) = 0;
    void registerClient() __asm__("FUN_08108c0c");

private:
    int m_4[3];
};

class CGNavMapDeviceProxy {
public:
    static CGNavMapDeviceProxy *getInstance(const char *name) __asm__("FUN_08105b50");
    void requestNotification(unsigned id, CGNavMapClient *client) __asm__("FUN_08105c50");
    int setNextWaypoint(CGNavMapClient *client, const CNavLocation &location) __asm__("FUN_0810619c");
};

class CGNavDCHelperBase {
public:
    CGNavDCHelperBase();
    virtual ~CGNavDCHelperBase();

private:
    int m_4[4];
};

class CGNavManeuverInfo {
public:
    CGNavManeuverInfo();
    ~CGNavManeuverInfo();

private:
    int m_0[6];
};

class CGNavManeuverDistance {
public:
    CGNavManeuverDistance();
    ~CGNavManeuverDistance();

private:
    int m_0[4];
};

class CGNavDCHelper : public CGNavDCHelperBase, public CGNavMapClient, public CGMapEventSource {
public:
    CGNavDCHelper();
    virtual ~CGNavDCHelper();
    virtual void processEvent(const CHBEventBase &event) __asm__("FUN_08da90c8");
    void setNextWaypoint(const CNavLocation &location) __asm__("FUN_08da8bc4");

protected:
    CGNavMapDeviceProxy *m_proxy;
    int m_56;
    CGMapPosition m_vehiclePosition;
    CNavLocation m_vehicleLocation;
    CNavLocation m_roadLocation;
    CGMapPosition m_mapPosition;
    CGNavManeuverInfo m_maneuverInfo;
    CHBString m_streetName;
    int m_distance;
    int m_guidanceState;
    CGNavManeuverDistance m_maneuverDistance;
    int m_isWaypointPending;
};

class CGMapRouteStates {
public:
    CGMapRouteStates();
    ~CGMapRouteStates();

private:
    int m_0[13];
};

class CGNavWaypointList {
public:
    CGNavWaypointList();
    ~CGNavWaypointList();

private:
    int m_0[5];
};

class CGNavConfiguration {
public:
    static CGNavConfiguration *instance() __asm__("FUN_0818228c");
    virtual CHBString name();
    virtual int isRT2Enabled();
    virtual bool isDrivenLeft();
};

class CGNavPositionSource {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
};

class CGNavDCHelperRT2Object : public CGNavDCHelper, public CGNavPositionSource {
public:
    CGNavDCHelperRT2Object();
    virtual ~CGNavDCHelperRT2Object();
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();

private:
    CGNavMapDeviceProxy *m_routeProxy;
    bool m_isDrivenLeft;
    CGMapRouteStates m_routes;
    CGNavWaypointList m_waypoints;
};

#endif
