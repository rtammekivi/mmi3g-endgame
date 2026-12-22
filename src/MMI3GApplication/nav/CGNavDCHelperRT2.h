#ifndef CGNAVDCHELPERRT2_H
#define CGNAVDCHELPERRT2_H

#pragma interface
#include "CGMap2DCtrl.h"
#include "CGMapFeature.h"
#include "CGMapRestriction.h"
#include "CNavIntersections.h"

struct CNavVehiclePosition {
    CNavVehiclePosition(const CNavVehiclePosition &other);
    const CNavGeoPosition &coordinates() const __asm__("FUN_080f905e");

    CNavGeoPosition m_coordinates;
    int m_heading;
    int m_speed;
    int m_roadClass;
};

struct CNavDestination {
    char p0[140];
    CNavGeoPosition m_position;
    char p148[228];
};

struct CNavDestinations {
    CNavDestinations();
    ~CNavDestinations();
    CNavDestinations &operator=(const CNavDestinations &other) __asm__("FUN_08100aec");
    const CNavDestination &operator[](int index) const __asm__("FUN_08162d44");
    int count() const { return m_count; }

private:
    int m_count;
    char m_data[376];
};

struct CNavGeoPositions {
    void clear() __asm__("FUN_08da839c");
    void append(const CNavGeoPosition &position) __asm__("FUN_08da8540");
    const CNavGeoPosition &operator[](int index) const __asm__("FUN_08da7a3c");
    int count() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    CNavGeoPosition *m_data;
};

struct CNavRouteProxy {
    enum { ATTRIBUTE_VALID = 2 };

    char p0[696];
    int m_guidanceState;
    char p700[2764];
    CNavDestinations m_destinations;
    char p3844[380];
    CNavVehiclePosition m_vehiclePosition;
    char p4244[556];
    int m_guidanceStateValidity;
    char p4804[36];
    int m_vehiclePositionValidity;
    char p4844[164];
    int m_destinationsValidity;
};

class CGMapRouteState {
public:
    CGMapRouteState();
    CGMapRouteState &operator=(const CGMapRouteState &other) __asm__("FUN_08123d40");

    int m_type;
    bool m_isActive;
    CNavRoadSegmentId m_id;
    int m_usage;
    int m_32;
    int m_36;
};

class CGMapRouteStateList {
public:
    CGMapRouteStateList &operator=(const CGMapRouteStateList &other) __asm__("FUN_08123e94");
    const CGMapRouteState &at(int index) const __asm__("FUN_0855e87c");
    const CGMapRouteState &operator[](int index) const __asm__("FUN_08da7a04");
    int count() const { return m_count; }

private:
    int m_count;
    int m_data[12];
};

class CGMapRouteRequest {
public:
    int type() const __asm__("FUN_08d660dc");
    CNavRoadSegmentId id() const __asm__("FUN_08d660fc");
    int isVisible() const __asm__("FUN_08d660ec");
    int color() const __asm__("FUN_08d66120");
    int nightColor() const __asm__("FUN_08d66130");
};

class CGNavDCHelperRT2 {
public:
    bool isGuidanceActive() const __asm__("FUN_08da7464");
    CGMapPosition vehiclePosition() const __asm__("FUN_08da74d0");
    CGMapPosition mapPosition() const __asm__("FUN_08da7584");
    CNavGeoPosition stopoverPositionWGS84(int index) const __asm__("FUN_08da7a84");
    CNavGeoPosition destinationPositionWGS84() const __asm__("FUN_08da7b14");
    CGMapPosition stopoverPosition(int index) const __asm__("FUN_08da7ba0");
    CGMapPosition destinationPosition() const __asm__("FUN_08da7c90");
    CGMapFeatureInfo getRoutePath(int type) const __asm__("FUN_08da7e9c");
    CHBList<CGMapFeature> getRouteCards(const CGMapRouteRequest &request) const __asm__("FUN_08da8020");
    int mergeMapviewerRoutes(const CGMapRouteStateList &routes) __asm__("FUN_08da856c");
    void updateDestinations() __asm__("FUN_08da8678");

private:
    char m_0[52];
    CNavRouteProxy *m_proxy;
    char m_56[84];
    CGMapPosition m_mapPosition;
    char m_156[60];
    CNavRouteProxy *m_routeProxy;
    bool m_isDrivenLeft;
    CGMapRouteStateList m_routes;
    CNavGeoPositions m_destinations;
};

#endif
