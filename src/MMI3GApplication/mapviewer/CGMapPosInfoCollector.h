#ifndef CGMAPPOSINFOCOLLECTOR_H
#define CGMAPPOSINFOCOLLECTOR_H
#pragma interface

#include "CGMapViewerApp.h"

struct CGMapPoiInfo {
    CGMapPoiInfo();
    ~CGMapPoiInfo();
    CGMapPoiInfo &operator=(const CGMapPoiInfo &other) __asm__("FUN_08114380");
    CHBString toString() const __asm__("FUN_08d67448");
    bool operator==(const CGMapPoiInfo &other) const __asm__("FUN_08d3140c");
    int isUnnamed() const { return m_type == 0 || m_type == 7; }
    int isListed() const { return m_type == 3 || m_type == 4 || m_type == 5 || m_type == 8; }

    int m_type;
    CHBString m_name;
    CHBString m_street;
    CHBString m_town;
    CHBString m_country;
    CHBString m_brand;
    CHBString m_description;
    int m_category;
    short m_iconId;
    long long m_objectId;
    int m_44;
    int m_longitude;
    int m_latitude;
    int m_56;
    int m_60;
    int m_routeIndex;
    CGMapArea m_area;
    int m_isSelected;
};

template <> CGMapPoiInfo &CHBList<CGMapPoiInfo>::operator[](int index);
template <> const CGMapPoiInfo &CHBList<CGMapPoiInfo>::operator[](int index) const;
template <> void CHBList<CGMapPoiInfo>::append(const CGMapPoiInfo &value);
template <> CHBList<CGMapPoiInfo>::~CHBList();
int indexOf(const CHBList<CGMapPoiInfo> &list, const CGMapPoiInfo &value) __asm__("FUN_0811e90c");

struct CGMapObjectSelection {
    CGMapObjectSelection();
    CGMapObjectSelection &operator=(const CGMapObjectSelection &other) __asm__("FUN_08d32858");
    CHBString toString() const __asm__("FUN_08d675d4");

    CGMapPoint m_position;
    int m_8;
    CHBList<CGMapPoiInfo> m_objects;
    int m_112[4];
};

inline const CGMapObjectSelection &selectedObjects(const CGMapPickedObjects &picked)
{
    return *(const CGMapObjectSelection *)picked.m_selected;
}

inline const CGMapObjectSelection &listedObjects(const CGMapPickedObjects &picked)
{
    return *(const CGMapObjectSelection *)(picked.m_nearby + 128);
}

struct CNavSignpost {
    CNavSignpost();
    ~CNavSignpost();
    CNavSignpost &operator=(const CNavSignpost &other) __asm__("FUN_08341458");

    char p0[24];
};

struct CGMapTransformedObject {
    CGMapTransformedObject();
    CGMapTransformedObject(const CNavLocationDetails &details);
    ~CGMapTransformedObject();
    CGMapTransformedObject &operator=(const CGMapTransformedObject &other) __asm__("FUN_08d67c24");
    CGMapTransformedObject &operator=(const CGMapPoiInfo &info) __asm__("FUN_08d6790c");

    unsigned long long &id() { return *(unsigned long long *)&m_idLow; }

    int m_type;
    int m_4;
    unsigned m_idLow;
    unsigned m_idHigh;
    CHBString m_name;
    CNavLocationDetails m_details;
    CNavSignpost m_signpost;
    CGMapArea m_area;
    int m_distance;
    int m_isSelected;
};

template <> CGMapTransformedObject &CHBList<CGMapTransformedObject>::operator[](int index);
template <> void CHBList<CGMapTransformedObject>::append(const CGMapTransformedObject &value);
template <> void CHBList<CGMapTransformedObject>::insert(int index, int count, const CGMapTransformedObject *values);
extern template void CHBList<CGMapTransformedObject>::remove(int first, int last);
template <> void CHBList<CGMapTransformedObject>::reserve(int count);
template <> void CHBList<CGMapTransformedObject>::clear();
CGMapTransformedObject &lastOf(CHBList<CGMapTransformedObject> &list) __asm__("FUN_0811e780");
void removeLast(CHBList<CGMapTransformedObject> &list) __asm__("FUN_0811e5bc");

CNavGeoPosition toGeoPosition(const CGMapPosition &position) __asm__("FUN_08d670b8");
void toLowerCase(CHBString &text) __asm__("FUN_08c79a3c");

struct CGMapCoordinates {
    CGMapCoordinates() : m_longitude(0), m_latitude(0) {}
    CGMapCoordinates(const CGMapCoordinates &other);
    int longitude() const { return m_longitude; }
    int latitude() const { return m_latitude; }

    int m_longitude;
    int m_latitude;
};

class CSGNavAppEventListener {
public:
    char m_data[16];
};

class CSGNavAppProxy {
public:
    int requestETC_CountryAbbreviation(CSGNavAppEventListener *listener, const CHBString &country) __asm__("FUN_08105e70");
    int requestLI_GetDetails(CSGNavAppEventListener *listener, const CNavLocation &location) __asm__("FUN_0810619c");
    int requestLI_GetLocationDescriptionTransform(CSGNavAppEventListener *listener, const CNavLocation &location) __asm__("FUN_08106378");
    int requestLI_GetVicinityDescription(CSGNavAppEventListener *listener, const CNavLocation &location, int requestSignpost, const int &optionFlags) __asm__("FUN_08106b40");

    char p0[5188];
    int m_signpostState;
    char p5192[20];
    int m_requestState;
    char p5216[68];
    int m_error;
    char p5288[4];
    CHBString m_countryAbbreviation;
    char p5296[144];
    CNavLocation m_location;
    char p5472[1256];
    CNavSignpost m_signpost;
};

class CGMapCollectorNotifier {
public:
    void notify(int id) __asm__("FUN_0811e570");

    char m_data[16];
};

class CGMapPosInfoCollector {
public:
    void collect(const CGMapObjectSelection &selected, const CGMapObjectSelection &nearby) __asm__("FUN_08120608");
    void requestPositionInfo(const int &radius) __asm__("FUN_08120238");
    void processEvent(const CHBEventBase &event) __asm__("FUN_0811fd34");
    void appendObjects() __asm__("FUN_0811f430");
    void appendRouteObjects() __asm__("FUN_0811fe80");
    void appendNamedObjects() __asm__("FUN_0811fd9c");
    CHBList<CGMapTransformedObject> &transformedList() __asm__("FUN_0811ebc4");

private:
    void showLocation(const CNavLocation &location, const char *title) __asm__("FUN_0811e5d8");
    CNavLocation requestLocation(int longitude, int latitude, int type, CHBString name) __asm__("FUN_0811e7d0");
    int requestCountryAbbreviation() __asm__("FUN_0811eaa4");
    int requestVicinityDescription() __asm__("FUN_0811e95c");
    int requestDetails() __asm__("FUN_0811f6f0");
    int requestLocationOf(int type) __asm__("FUN_0811f92c");
    void improvePreconfiguredPoi(const CNavLocation &location) __asm__("FUN_0811f0dc");
    void improvePreconfiguredLocation(const CNavLocation &location) __asm__("FUN_0811f254");
    void handleDetails() __asm__("FUN_0811f86c");
    void handleCountryAbbreviation() __asm__("FUN_0811f4d8");
    void handleVicinityDescription() __asm__("FUN_0811f5ec");
    void handleLocation() __asm__("FUN_0811fa60");

    char p0[20];
    CGMapCollectorNotifier m_notifier;
    CSGNavAppEventListener m_listener;
    CSGNavAppProxy *m_proxy;
    CGMapObjectSelection m_selection;
    CHBList<CGMapTransformedObject> m_objects;
    int m_state;
    int m_isDestinationFound;
    int m_372;
    int m_radius;
    int m_index;
};

#endif
