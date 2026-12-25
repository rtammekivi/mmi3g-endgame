#ifndef CGZOOMCTRL_H
#define CGZOOMCTRL_H
#pragma interface

#include "CGMap2DCtrl.h"

void traceNotice(CHBTrace *trace, const char *fmt, ...) __asm__("FUN_08079ae4");

struct CMapTypeZoom {
    int m_mapType;
    int m_zoom;

    CMapTypeZoom();
    CMapTypeZoom(const int &mapType, const int &zoom);
    ~CMapTypeZoom();
    CMapTypeZoom &operator=(const CMapTypeZoom &other) __asm__("FUN_08121278");
};

struct CMapTypeZoomList {
    int m_count;
    int m_capacity;
    CMapTypeZoom *m_data;
    CMapTypeZoom m_default;

    CMapTypeZoomList();
    CMapTypeZoomList(const CMapTypeZoomList &other);
    ~CMapTypeZoomList();

    int count() const { return m_count; }
    CMapTypeZoom &operator[](int index) __asm__("FUN_081213bc");
    CMapTypeZoomList &operator=(const CMapTypeZoomList &other) __asm__("FUN_08121778");
    void clear() __asm__("FUN_08121908");
};

struct CScaleList {
    int m_count;
    int m_capacity;
    float *m_data;
    float m_default;

    ~CScaleList();
    int count() const { return m_count; }
    float &operator[](int index) __asm__("FUN_081139e0");
    void insert(int index, int count, const float *values) __asm__("FUN_08120f3c");
};

struct CMapTypeScales {
    int m_mapType;
    CScaleList m_scales;
    int m_distance;
    unsigned short m_steps;

    CMapTypeScales();
    CMapTypeScales &operator=(const CMapTypeScales &other) __asm__("FUN_08d67fa4");
};

struct CMapTypeScalesList {
    int m_count;
    int m_capacity;
    CMapTypeScales *m_data;
    CMapTypeScales m_default;

    CMapTypeScalesList();
    CMapTypeScalesList(const CMapTypeScalesList &other);
    ~CMapTypeScalesList();

    int count() const { return m_count; }
    CMapTypeScales &operator[](int index) __asm__("FUN_08120954");
    CMapTypeScalesList &operator=(const CMapTypeScalesList &other) __asm__("FUN_08120d70");
    void clear() __asm__("FUN_08120f00");
};

struct CNavGeoPosition;

class CNavLocationEntry {
public:
    CNavLocationEntry();
    ~CNavLocationEntry();
    CNavLocationEntry &operator=(const CNavLocationEntry &other) __asm__("FUN_08340a24");
    int criterion() const __asm__("FUN_0811e4a8");
    int format() const __asm__("FUN_0811e4b8");
    CHBString text() const __asm__("FUN_0811e4c8");
    CNavGeoPosition position() const __asm__("FUN_0811e4ec");

private:
    int m_data[5];
};

class CNavLocationEntryList {
public:
    CNavLocationEntry &operator[](int index) __asm__("FUN_0811e798");
};

class CNavLocation {
public:
    CNavLocation();
    CNavLocation(const CNavLocation &other);
    CNavLocation &operator=(const CNavLocation &other) __asm__("FUN_0834498c");
    ~CNavLocation();

    CHBString toString() const __asm__("FUN_083431e0");
    int contains(int criterion) const __asm__("FUN_0834351c");
    int position(int criterion, CNavGeoPosition &position) const __asm__("FUN_0834393c");
    void setPosition(int criterion, const CNavGeoPosition &position) __asm__("FUN_083441a0");
    int text(int criterion, CHBString &text) const __asm__("FUN_08343a40");
    int isEmpty() const __asm__("FUN_0811e510");
    int size() const __asm__("FUN_083417e8");
    int indexOf(int criterion) const __asm__("FUN_083434e8");
    int street(CHBString &street) const __asm__("FUN_08343b10");
    int country(CHBString &country) const __asm__("FUN_08343b70");
    const CNavLocationEntry &at(int index) const __asm__("FUN_08343598");
    CNavLocationEntryList &entries() __asm__("FUN_083417d8");
    void setText(int criterion, const CHBString &text) __asm__("FUN_08344208");
    void setTown(const CHBString &town) __asm__("FUN_0834430c");
    void setStreet(const CHBString &street) __asm__("FUN_083442f4");
    void setCountryAbbreviation(const CHBString &abbreviation) __asm__("FUN_083444e8");
    void remove(int criterion) __asm__("FUN_08344664");
    void removeAt(int index) __asm__("FUN_083445a8");
    void clear() __asm__("FUN_08343ec4");

private:
    char m_data[32];
};

struct CGNavDistance {
    int m_unit;
    int m_value;
    int m_display[2];

    ~CGNavDistance();
};

struct CGMapFeature;
struct CGMapFeatureInfo;
struct CGMapRouteDescriptor;
struct CGMapManeuverInfo;

class CGMapEventListener;

class CGNavPosition {
public:
    virtual void setListener(CGMapEventListener *listener);
    virtual void requestLocation(const CNavLocation &location);
    virtual void requestPosition(const CNavGeoPosition &position, int isPoi, const CHBString &name);
    virtual void slot12();
    virtual int guidanceState();
    virtual int roadType();
    virtual CGNavDistance distanceToManeuver();
    virtual int dayMode();
    virtual void slot32();
    virtual CGMapPosition position();
    virtual CNavLocation location();
    virtual CNavLocation destination();
    virtual CGMapManeuverInfo maneuver();
    virtual void slot52();
    virtual void slot56();
    virtual void slot60();
    virtual void slot64();
    virtual CGMapFeatureInfo route(int type);
    virtual CHBList<CGMapFeature> features(CGMapRouteDescriptor descriptor);
    virtual void slot76();
    virtual int setAvailableRoutes(const CHBList<int> &routes);
};

class CGManoeuverZoomCtrl : public CGMapViewCtrl {
public:
    CGManoeuverZoomCtrl(int instance, unsigned char role);
    CGManoeuverZoomCtrl(CGNavPosition *position);
    virtual void processEvent(const CHBEventBase &event);

    int processEvent(const unsigned &id, float scale) __asm__("FUN_08120b88");
    int setEnabled(int isEnabled) __asm__("FUN_08120be8");
    void setScales(const CMapTypeScalesList &scales) __asm__("FUN_08121158");
    void selectMapType(int mapType) __asm__("FUN_0812098c");
    int updateScale(float scale) __asm__("FUN_08120a08");
    void interpolateScales() __asm__("FUN_0812103c");

    int m_isEnabled;
    int m_isInfoSent;
    float m_scale;
    CMapTypeScalesList m_scales;
    CMapTypeScales m_current;
    CGNavPosition *m_position;
};

class CGAutoZoomCtrl : public CGMapViewCtrl {
public:
    CGAutoZoomCtrl(int instance, unsigned char role);
    CGAutoZoomCtrl(CGNavPosition *position, CHBList<float> *scales);
    virtual void processEvent(const CHBEventBase &event);

    int processEvent(float scale) __asm__("FUN_081214d0");
    int setEnabled(int isEnabled) __asm__("FUN_081215f4");
    void setZooms(const CMapTypeZoomList &dayZooms, const CMapTypeZoomList &nightZooms) __asm__("FUN_08121944");
    CMapTypeZoom searchRoadTypePosition(CMapTypeZoomList *zooms, int roadType) __asm__("FUN_081213f4");

    int m_isEnabled;
    CMapTypeZoomList m_dayZooms;
    CMapTypeZoomList m_nightZooms;
    CMapTypeZoom m_current;
    CGNavPosition *m_position;
    CScaleList *m_scales;
};

#endif
