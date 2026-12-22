#ifndef MAPPRESCTRLCONV_H
#define MAPPRESCTRLCONV_H

#pragma interface

#include "CHBString.h"

class CGeoPosition {
public:
    CGeoPosition();
    CGeoPosition(const int &longitude, const int &latitude);
    ~CGeoPosition();
    CGeoPosition &operator=(const CGeoPosition &other) __asm__("FUN_08340678");
    CHBString toString() const __asm__("FUN_08340560");

private:
    int m_longitude;
    int m_latitude;
};

struct CDestinationFlag {
    CDestinationFlag();

    int m_type;
    CGeoPosition m_position;
    int m_index;
    int m_handle;
};

class CDestinationFlagList {
public:
    CDestinationFlagList();
    ~CDestinationFlagList();
    CDestinationFlagList &operator=(const CDestinationFlagList &other) __asm__("FUN_0855d10c");
    int count() const { return m_count; }
    const CDestinationFlag &at(int i) const __asm__("FUN_08114288");
    CDestinationFlag &item(int i) __asm__("FUN_08112060");
    void append(const CDestinationFlag &flag) __asm__("FUN_08119860");
    void clear() __asm__("FUN_081196b4");

private:
    int m_count;
    int m_capacity;
    CDestinationFlag *m_data;
    CDestinationFlag m_default;
};

class CIntList {
public:
    CIntList();
    ~CIntList();
    int count() const { return m_count; }
    const int &at(int i) const __asm__("FUN_080d3950");

private:
    int m_count;
    int m_capacity;
    int *m_data;
    int m_growth;
};

struct CMapViewEntry {
    int m_type;
    int m_view;
};

class CMapViewEntryList {
public:
    int count() const { return m_count; }
    const CMapViewEntry &at(int i) const __asm__("FUN_0855e744");

private:
    int m_count;
    int m_capacity;
    CMapViewEntry *m_data;
};

struct CMapViewSet {
    unsigned char m_id;
    int m_data[16];
    CMapViewEntryList m_views;
};

struct CSegmentId {
    CSegmentId();
    CHBString toString() const __asm__("FUN_085cc484");

    int m_id[4];
};

struct CNavSegment {
    CSegmentId m_segment;
    int m_changeIndicator;
    int m_isComplete;
};

class CNavSegmentList {
public:
    CNavSegmentList();
    void append(const CNavSegment &segment) __asm__("FUN_0855eaa4");

private:
    int m_count;
    int m_capacity;
    CNavSegment *m_data;
    CNavSegment m_default;
};

class CSegmentReference {
public:
    void get(int &a, int &b, int &c, int &d) const __asm__("FUN_081b045c");

private:
    int m_data[5];
};

struct CRouteSegment {
    int m_reserved[2];
    CSegmentReference m_reference;
    int m_changeIndicator;
    int m_direction;
    int m_isComplete;
};

class CRouteSegmentList {
public:
    int count() const { return m_count; }
    const CRouteSegment &at(int i) const __asm__("FUN_0855e87c");

private:
    int m_count;
    int m_capacity;
    CRouteSegment *m_data;
};

struct CTopDestination {
    int m_longitude;
    int m_latitude;
    int m_index;
    int m_handle;
};

class CTopDestinationList {
public:
    int count() const { return m_count; }
    const CTopDestination &at(int i) const __asm__("FUN_0855e8b4");

private:
    int m_count;
    int m_capacity;
    CTopDestination *m_data;
};

struct CMapRectangle {
    CMapRectangle();

    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
};

class CMapRectangleList {
public:
    CMapRectangleList();
    int count() const { return m_count; }
    CMapRectangle &at(int i) __asm__("FUN_081139a8");
    void append(const CMapRectangle &rectangle) __asm__("FUN_0855ede8");

private:
    int m_count;
    int m_capacity;
    CMapRectangle *m_data;
    CMapRectangle m_default;
};

class CLocationFields {
public:
    CHBString toString() const __asm__("FUN_083431e0");
};

class CLocation {
public:
    CHBString poiName() const __asm__("FUN_08344b70");
    CHBString name() const __asm__("FUN_08127100");
    const CLocationFields &location() const __asm__("FUN_0855e064");
    const CLocationFields &detail() const __asm__("FUN_0811e53c");
    const CLocationFields &guidable() const __asm__("FUN_081270ee");

private:
    int m_data[31];
};

class CPLocation {
public:
    void set(const CLocation &location) __asm__("FUN_085d0308");

private:
    int m_data[26];
};

struct CPositionInfo {
    int m_type;
    int m_flagType;
    long long m_id;
    CHBString m_name;
    CLocation m_location;
    CMapRectangle m_area;
    int m_reserved;
    int m_poiIndex;
};

struct CPPosInfo {
    CPPosInfo();

    int m_type;
    long long m_id;
    CPLocation m_location;
    CMapRectangle m_area;
    CHBString m_name;
};

struct CMapViewport {
    CMapViewport();

    int m_mode;
    float m_scale;
    int m_x;
    int m_y;
    int m_active;
    int m_width;
    int m_height;
};

class CFeatureVisibility {
public:
    CFeatureVisibility(const int &feature, const int &visible);
    ~CFeatureVisibility();

private:
    int m_data[5];
};

class CFeatureVisibilityList {
public:
    CFeatureVisibilityList();
    ~CFeatureVisibilityList();
    CFeatureVisibilityList &operator=(const CFeatureVisibilityList &other) __asm__("FUN_081151f0");
    void append(const CFeatureVisibility &visibility) __asm__("FUN_08115cf8");

private:
    int m_count;
    int m_capacity;
    CFeatureVisibility *m_data;
    int m_growth;
    int m_reserved;
};

class CFlagLayout {
public:
    CFlagLayout(int type, int priority, int size);

private:
    int m_data[3];
};

class CFlagLayoutList {
public:
    CFlagLayoutList();
    void append(const CFlagLayout &layout) __asm__("FUN_0855f2c0");

private:
    int m_count;
    int m_capacity;
    CFlagLayout *m_data;
    int m_growth[3];
};

class CMapTypeZoom {
public:
    CMapTypeZoom(const int &mapType, const int &zoom);
    ~CMapTypeZoom();

private:
    int m_mapType;
    int m_zoom;
};

class CMapTypeZoomList {
public:
    CMapTypeZoomList();
    void append(const CMapTypeZoom &zoom) __asm__("FUN_0855f4ec");

private:
    int m_count;
    int m_capacity;
    CMapTypeZoom *m_data;
    int m_growth[2];
};

class CScaleList {
public:
    CScaleList();
    ~CScaleList();
    CScaleList &operator=(const CScaleList &other) __asm__("FUN_081152c8");
    void append(const float &scale) __asm__("FUN_0855f764");
    void resize(int count, const float &value = 0.0f) __asm__("FUN_0855f058");

private:
    int m_count;
    int m_capacity;
    float *m_data;
    float m_default;
};

struct CMapTypeScales {
    CMapTypeScales();

    int m_mapType;
    CScaleList m_scales;
    int m_tilt;
    int m_reserved;
};

class CMapTypeScalesList {
public:
    CMapTypeScalesList();
    void append(const CMapTypeScales &scales) __asm__("FUN_0855fbd8");

private:
    int m_count;
    int m_capacity;
    CMapTypeScales *m_data;
    CMapTypeScales m_default;
};

int convertZoomEngineState(const int &state) __asm__("FUN_0855e0b4");
CHBString destinationCommandToString(const int &command) __asm__("FUN_0855e144");
CHBString toString(const CDestinationFlagList &flags) __asm__("FUN_0855e610");
CHBString toString(const CIntList &values) __asm__("FUN_0855e6d0");
CHBString toString(const CMapViewSet &views) __asm__("FUN_0855e77c");
CNavSegmentList convertToCPNavSegmentIDList(const CRouteSegmentList &segments) __asm__("FUN_0855eac0");
CDestinationFlagList convertTopDestinations(const CTopDestinationList &destinations) __asm__("FUN_0855ebc4");
CMapRectangleList convertRectangles(CMapRectangleList &rectangles) __asm__("FUN_0855ee04");
CPPosInfo convertToCPPosInfo(const CPositionInfo &position) __asm__("FUN_0855e384");
CMapViewport defaultViewport() __asm__("FUN_0855efb8");
CFeatureVisibilityList featureVisibilities(int mapType) __asm__("FUN_0855f0c4");
CFlagLayoutList flagLayouts() __asm__("FUN_0855f2dc");
CMapTypeZoomList maximumZooms() __asm__("FUN_0855f508");
CMapTypeZoomList minimumZooms() __asm__("FUN_0855f634");
CScaleList mapScales() __asm__("FUN_0855f780");
CMapTypeScalesList tiltScales() __asm__("FUN_0855fbf4");

#endif
