#ifndef CGMAPVALUETYPES_H
#define CGMAPVALUETYPES_H

#pragma interface

#include "CHBList.h"
#include "CHBString.h"

enum CGCoordinateSystem { COORDINATES_MERCATOR = 3, COORDINATES_WGS84 = 5 };

int convertPosition(int from, int x, int y, int to, int *longitude, int *latitude) __asm__("FUN_08ca85c4");

struct CGMapPosition {
    double m_x;
    double m_y;

    CGMapPosition() {}
    CGMapPosition(double x, double y) : m_x(x), m_y(y) {}
    CGMapPosition(const CGMapPosition &other) : m_x(other.m_x), m_y(other.m_y) {}
    CGMapPosition &operator=(const CGMapPosition &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }
};

struct CNavGeoPosition {
    CNavGeoPosition();
    CNavGeoPosition(const int &longitude, const int &latitude);
    CNavGeoPosition(const CNavGeoPosition &other);
    CNavGeoPosition &operator=(const CNavGeoPosition &other) __asm__("FUN_08340678");
    int operator==(const CNavGeoPosition &other) const __asm__("FUN_08340448");
    CGMapPosition toPosition() const __asm__("FUN_08d67040");
    int longitude() const __asm__("FUN_080c0766");
    int latitude() const __asm__("FUN_080c0776");

    int m_longitude;
    int m_latitude;
};

CNavGeoPosition toNavPosition(const CGMapPosition &position) __asm__("FUN_08d670b8");

struct CGMapGeoPosition {
    CGMapGeoPosition(const CGMapPosition &position);
    CGMapGeoPosition(const CNavGeoPosition &position);
    ~CGMapGeoPosition() {}
    CGMapPosition toPosition() const __asm__("FUN_08d665e4");
    CNavGeoPosition toNavPosition() const __asm__("FUN_08d665bc");

    int m_longitude;
    int m_latitude;
};

struct CGMapCamera {
    CGMapCamera();
    CGMapCamera(const CGMapCamera &other);
    void setPosition(const CGMapPosition &position) __asm__("FUN_08d30bc0");

    CGMapPosition m_center;
    int m_reserved[2];
    short m_rotation;
    float m_scale;
};

struct CGMapViewCamera {
    CGMapViewCamera();
    CGMapViewCamera &operator=(const CGMapViewCamera &other) __asm__("FUN_08d667cc");
    CGMapCamera toCamera() const __asm__("FUN_08d66760");

    CNavGeoPosition m_position;
    short m_rotation;
    float m_scale;
};

struct CGMapHotspot {
    CGMapHotspot();

    int m_id;
    float m_distance;
    int m_x;
    int m_y;
    int m_width;
    int m_height;
    int m_kind;
};

struct CGMapRestrictionInfo {
    int operator==(const CGMapRestrictionInfo &other) const __asm__("FUN_08d66d38");

    int m_type;
    CNavGeoPosition m_position;
    unsigned m_state;
    unsigned m_id;
};

struct CGMapAnchor {
    CGMapAnchor();
    int operator==(const CGMapAnchor &other) const __asm__("FUN_08d6735e");

    int column() const { return m_column; }
    int row() const { return m_row; }

    unsigned short m_column;
    unsigned short m_row;
    double m_longitude;
    double m_latitude;
};

struct CGMapObjectSelection {
    CGMapObjectSelection();
    CGMapObjectSelection(const CGMapObjectSelection &other);
    CGMapObjectSelection &operator=(const CGMapObjectSelection &other) __asm__("FUN_08d32858");
    CHBString toString() const __asm__("FUN_08d675d4");

    int m_x;
    int m_y;
    int m_8;
    CHBList<int> m_objects;
    int m_data[25];
};

struct CGMapPickedObjects {
    CGMapPickedObjects();
    CGMapPickedObjects(const CGMapPickedObjects &other);
    CGMapPickedObjects &operator=(const CGMapPickedObjects &other) __asm__("FUN_08d6723c");

    CGMapPosition m_position;
    int m_isSelected;
    int m_routeId;
    CGMapObjectSelection m_selected;
    CGMapObjectSelection m_nearby;
    CGMapObjectSelection m_route;
};

struct CGMapPoint {
    CGMapPoint(int x, int y) : m_x(x), m_y(y) {}
    ~CGMapPoint() {}

    int m_x;
    int m_y;
};

struct CGMapArea {
    CGMapArea();
    CGMapArea(const CGMapPoint &size, const CGMapPoint &origin);
    CGMapArea &operator=(const CGMapArea &other) __asm__("FUN_080bbd40");

    int m_x;
    int m_y;
    int m_width;
    int m_height;
};

struct CGMapWindowState {
    CGMapPoint m_size;
    int m_zoomState;
    int m_isShown;
    int m_isEnabled;
};

struct CGMapWindowInfo {
    CGMapWindowInfo &operator=(const CGMapWindowInfo &other) __asm__("FUN_08d678c4");
    CGMapWindowInfo &operator=(const CGMapWindowState &state) __asm__("FUN_08d67f04");

    CGMapArea m_window;
    CGMapArea m_visibleArea;
    int m_visibility;
    int m_zoomState;
    int m_isShown;
    int m_isEnabled;
};

class CScaleList {
public:
    CScaleList();
    ~CScaleList();
    CScaleList &operator=(const CScaleList &other) __asm__("FUN_081152c8");

private:
    int m_data[4];
};

struct CMapTypeScales {
    CMapTypeScales &operator=(const CMapTypeScales &other) __asm__("FUN_08d67fa4");

    int m_mapType;
    CScaleList m_scales;
    int m_distance;
    unsigned short m_steps;
};

struct CGMapObjectId {
    CGMapObjectId() : m_low(0), m_high(0) {}
    int isValid() const { return m_low && m_high; }
    int operator==(const CGMapObjectId &other) const { return m_low == other.m_low && m_high == other.m_high; }

    unsigned m_low;
    unsigned m_high;
};

struct CGMapObjectKey {
    int operator==(const CGMapObjectKey &other) const __asm__("FUN_08d67eac");

    int m_type;
    int m_kind;
    CGMapObjectId m_id;
};

class CNavLocationDetails {
public:
    CNavLocationDetails();
    CNavLocationDetails(const CNavLocationDetails &other);
    int hasDisplayText() const __asm__("FUN_08344b08");

private:
    char m_data[100];
};

class CNavSignpost {
public:
    CNavSignpost();

private:
    char m_data[24];
};

struct CGMapObjectInfo {
    CGMapObjectInfo();
    CGMapObjectInfo(const CNavLocationDetails &details);

    int m_type;
    int m_kind;
    unsigned long long m_id;
    CHBString m_name;
    CNavLocationDetails m_details;
    CNavSignpost m_signpost;
    CGMapArea m_area;
    int m_distance;
    int m_isSelected;
};

class CNavRoadSegmentId {
public:
    CNavRoadSegmentId(const CNavRoadSegmentId &other);
    virtual ~CNavRoadSegmentId();

private:
    int m_data[4];
};

class CGMapRouteDescriptor {
public:
    CGMapRouteDescriptor(const CGMapRouteDescriptor &other);
    virtual ~CGMapRouteDescriptor();

private:
    int m_routeId;
    CNavRoadSegmentId m_segment;
    int m_offset;
    int m_length;
    int m_state;
    int m_style;
};

#endif
