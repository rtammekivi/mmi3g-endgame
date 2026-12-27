#ifndef CGNAVDCHELPEROBJECT_H
#define CGNAVDCHELPEROBJECT_H

#pragma interface
#include "CGMap2DCtrl.h"
#include "CNavLocation.h"
#include "CStreetInfoList.h"

class CHBEventBase;

class CGMapEventSource {
public:
    CGMapEventSource(int instance, unsigned char role);
    virtual ~CGMapEventSource();
    void notify(int id) __asm__("FUN_0811e570");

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

struct CNavSignpost {
    CNavSignpost();
    ~CNavSignpost();
    CNavSignpost &operator=(const CNavSignpost &other) __asm__("FUN_08341458");
    void getDescription(CStreetDescription &description) const __asm__("FUN_08341064");

    int m_0[6];
};

class CGNavManeuverInfo {
public:
    CGNavManeuverInfo();
    ~CGNavManeuverInfo();
    CGNavManeuverInfo &operator=(const CGNavManeuverInfo &other) __asm__("FUN_08340234");

private:
    int m_0[6];
};

class CGNavManeuverDistance {
public:
    CGNavManeuverDistance();
    ~CGNavManeuverDistance();
    CGNavManeuverDistance &operator=(const CGNavManeuverDistance &other) __asm__("FUN_08345608");

private:
    int m_0[4];
};

class CGNavRouteGuidance {
public:
    int getState() const __asm__("FUN_08da8814");

private:
    int m_0[3];
};

class CGNavMapDeviceProxy {
public:
    static CGNavMapDeviceProxy *getInstance(const char *name) __asm__("FUN_08105b50");
    void requestNotification(unsigned id, CGNavMapClient *client) __asm__("FUN_08105c50");
    int setNextWaypoint(CGNavMapClient *client, const CNavLocation &location) __asm__("FUN_0810619c");
    int requestVicinityDescription(CGNavMapClient *client, const CNavLocation &location, int requestSignpost, const int &optionFlags) __asm__("FUN_08106b40");
    const CGNavManeuverDistance &getManeuverDistance(int &state) const { state = m_maneuverDistanceState; return m_maneuverDistance; }
    const CGNavManeuverInfo &getManeuverInfo(int &state) const { state = m_maneuverInfoState; return m_maneuverInfo; }
    const CGNavRouteGuidance &getRouteGuidance(int &state) const { state = m_routeGuidanceState; return m_routeGuidance; }
    const CHBString &getCountryAbbreviation() const { return m_countryAbbreviation; }
    const CNavLocation &getLocation() const { return m_location; }
    int getError() const { return m_error; }
    const CNavSignpost &getSignpost(int &state) const { state = m_signpostState; return m_signpost; }

private:
    char m_pad0[428];
    CGNavManeuverDistance m_maneuverDistance;
    char m_pad444[172];
    CGNavManeuverInfo m_maneuverInfo;
    char m_pad640[3604];
    CGNavRouteGuidance m_routeGuidance;
    char m_pad4256[556];
    int m_maneuverDistanceState;
    int m_maneuverInfoState;
    char m_pad4820[152];
    int m_routeGuidanceState;
    char m_pad4976[212];
    int m_signpostState;
    char m_pad5192[92];
    int m_error;
    int m_countryAbbreviationState;
    CHBString m_countryAbbreviation;
    char m_pad5296[144];
    CNavLocation m_location;
    char m_pad5472[1256];
    CNavSignpost m_signpost;
};

class CGNavDCHelperBase {
public:
    CGNavDCHelperBase();
    virtual ~CGNavDCHelperBase();

private:
    int m_4[4];
};

class CGNavDCHelper : public CGNavDCHelperBase, public CGNavMapClient, public CGMapEventSource {
public:
    CGNavDCHelper();
    virtual ~CGNavDCHelper();
    virtual void processEvent(const CHBEventBase &event) __asm__("FUN_08da90c8");
    void setNextWaypoint(const CNavLocation &location) __asm__("FUN_08da8bc4");

protected:
    void updateGuidanceState() __asm__("FUN_08da8824");
    void updateVehiclePosition() __asm__("FUN_08da8864");
    void updatePosition() __asm__("FUN_08da887c");
    void updateCountryAbbreviation() __asm__("FUN_08da8894");
    void updateManeuverInfo() __asm__("FUN_08da88ec");
    void updateManeuverDistance() __asm__("FUN_08da8924");
    void requestVicinityDescription() __asm__("FUN_08da89e0");
    void updateRoadLocation() __asm__("FUN_08da8a44");
    void updateVehicleLocation() __asm__("FUN_08da8b58");
    void updateRoadClass() __asm__("FUN_08da9028");

    CGNavMapDeviceProxy *m_proxy;
    int m_56;
    CGMapPosition m_vehiclePosition;
    CNavLocation m_vehicleLocation;
    CNavLocation m_roadLocation;
    CGMapPosition m_mapPosition;
    CGNavManeuverInfo m_maneuverInfo;
    CHBString m_countryAbbreviation;
    int m_roadClass;
    int m_guidanceState;
    CGNavManeuverDistance m_maneuverDistance;
    int m_isVicinityPending;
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
