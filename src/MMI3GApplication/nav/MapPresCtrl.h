#ifndef MAPPRESCTRL_H
#define MAPPRESCTRL_H

#pragma interface
#include "CHBString.h"
#include "CHBTrace.h"
#include "CHBTimer.h"
#include "CLocation.h"

struct ScreenPoint {
    ScreenPoint();
    ScreenPoint(const ScreenPoint &other) : m_x(other.m_x), m_y(other.m_y) {}
    const int &x() const { return m_x; }
    const int &y() const { return m_y; }

    int m_x;
    int m_y;
};

struct ScreenViewPort {
    int m_x;
    int m_y;
    int m_width;
    int m_height;
};

class SGViewPort {
public:
    SGViewPort();

    int m_x;
    int m_y;
    int m_width;
    int m_height;
};

class SGPoint {
public:
    SGPoint();
    SGPoint(int x, int y);
    SGPoint(const SGPoint &other);

    int m_x;
    int m_y;
};

struct CMapCoordinate;

class SGPosition {
public:
    SGPosition();
    SGPosition(const SGPosition &other);
    CMapCoordinate toCoordinate() const __asm__("FUN_08d67040");
    SGPosition(const int &longitude, const int &latitude);
    ~SGPosition();
    void setLongitude(const int &longitude) __asm__("FUN_08560078");
    void setLatitude(const int &latitude) __asm__("FUN_0856008a");
    CHBString toString() const __asm__("FUN_08340560");
    SGPosition &operator=(const SGPosition &other) __asm__("FUN_08340678");
    int longitude() const __asm__("FUN_080c0766");
    int latitude() const __asm__("FUN_080c0776");

private:
    int m_0;
    int m_4;
};

struct MapPosition {
    MapPosition();
    MapPosition(const MapPosition &other);

    int m_longitude;
    int m_latitude;
};

class CPOIFilter;
struct CMapViewerApp;
class SGMapViewPort;

class CRouteStyle {
public:
    CRouteStyle();
    CRouteStyle(int type, int visible, int zoomable);
    CRouteStyle(const CRouteStyle &other);

    int m_type;
    int m_visible;
    int m_zoomable;
};

class CRouteStyleList {
public:
    CRouteStyleList();
    ~CRouteStyleList();
    void append(const CRouteStyle &style) __asm__("FUN_081191b8");

private:
    int m_0[6];
};

struct CViewFreeze {
    CViewFreeze(int isFrozen, int isRequested);

    int m_isFrozen;
    int m_isRequested;
};

class CViewFreezeList {
public:
    const int &count() const { return m_count; }
    CViewFreeze &operator[](int index) __asm__("FUN_08563948");
    void append(const CViewFreeze &other) __asm__("FUN_0856699c");
    void remove(int first, int last) __asm__("FUN_08564834");

private:
    int m_count;
    int m_4[4];
};

struct BoolList {
    BoolList(const BoolList &other);
    ~BoolList();
    int &operator[](int index) __asm__("FUN_08113974");
    const int &operator[](int index) const __asm__("FUN_081c8ddc");

    int m_count;
    int m_4[3];
};

struct LocationListEntry {
    CHBString toString() const __asm__("FUN_0856009c");
};

struct LocationList {
    LocationList(const LocationList &other);
    ~LocationList();
    const LocationListEntry &operator[](int index) const __asm__("FUN_085646f0");

    int m_count;
    int m_4[6];
};

struct CConfiguredView {
    unsigned int m_type;
    CHBString m_name;
};

class CConfiguredViewList {
public:
    CConfiguredViewList(const CConfiguredViewList &other);
    ~CConfiguredViewList();
    int count() const { return m_count; }
    CConfiguredView &operator[](int index) __asm__("FUN_08113d6c");

private:
    int m_count;
    int m_4[4];
};

class CManoeuvreViewKey {
public:
    CManoeuvreViewKey(const int &kind, const int &view);
    ~CManoeuvreViewKey();

private:
    int m_0;
    int m_4;
};


class CLocationData {
public:
    void read(CLocation &location) const __asm__("FUN_085d06c8");
};

class CLocationDescription {
public:
    CHBString toString() const __asm__("FUN_085cfb5c");

    int m_0[2];
    CLocationData m_data;
};

struct CDestinationFlag {
    CDestinationFlag();

    int m_type;
    SGPosition m_position;
    int m_index;
    int m_16;
};

class CFlagList {
public:
    int count() const { return m_count; }
    const CDestinationFlag &first() const __asm__("FUN_0856413c");
    const CDestinationFlag &operator[](int index) const __asm__("FUN_08112060");
    void append(const CDestinationFlag &flag) __asm__("FUN_08119860");
    void clear() __asm__("FUN_081196b4");

    CFlagList();
    CFlagList(const CFlagList &other);
    ~CFlagList();

private:
    int m_count;
    int m_4[7];
};

class CPOIFilterItem {
public:
    CPOIFilterItem(const int &type, const int &visible);
    ~CPOIFilterItem();

    int m_type;
    int m_visible;
};

class CPOIFilter {
public:
    CPOIFilter();
    CPOIFilter(const CPOIFilter &other);
    ~CPOIFilter();
    int count() const { return m_count; }
    CPOIFilterItem &operator[](int index) __asm__("FUN_08114310");
    void append(const CPOIFilterItem &item) __asm__("FUN_08115cf8");

private:
    int m_count;
    int m_4[4];
};

struct CNavDevice {
    char m_0[5384];
    CHBString m_commandResult;
    char m_5388[52];
    char m_position[420];
    int m_isBlockAccepted;
};

struct CNavRouteData;

struct CAlternativeRouteLeg {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
};

class CAlternativeRouteLegs {
public:
    int count() const { return m_count; }
    const CAlternativeRouteLeg &operator[](int index) const __asm__("FUN_08563da4");

private:
    int m_count;
};

struct CAlternativeRoute {
    int m_0[11];
    CAlternativeRouteLegs m_legs;
};

class CAlternativeRoutes {
public:
    CAlternativeRoutes();
    CAlternativeRoutes(const CNavRouteData &data);
    CAlternativeRoutes(const CAlternativeRoutes &other);
    ~CAlternativeRoutes();
    int count() const { return m_count; }
    const CAlternativeRoute &operator[](int index) const __asm__("FUN_08563d6c");

private:
    int m_count;
    int m_4[20];
};

struct CLocationElementDescription {
    CHBString toString() const __asm__("FUN_085d0584");

    int m_criterion;
    int m_4;
    CHBString m_text;
    int m_longitude;
    int m_latitude;
};

class CLocationElementDescriptions {
public:
    const int &count() const { return m_count; }
    CLocationElementDescription &operator[](int index) __asm__("FUN_0856a250");
    const CLocationElementDescription &operator[](int index) const __asm__("FUN_0856a218");

private:
    int m_count;
    int m_4[7];
};

struct CPersistentDestination {
    CHBString toString() const __asm__("FUN_085cf844");

    int m_0[2];
    CLocationElementDescriptions m_location;
    CLocationElementDescriptions m_detail;
    CLocationElementDescriptions m_guidable;
    int m_104[3];
};

class CPersistentRoute {
public:
    CPersistentRoute &operator=(const CPersistentRoute &other) __asm__("FUN_0856acd0");
    CHBString toString() const __asm__("FUN_085ceeec");
    CPersistentDestination &operator[](int index) __asm__("FUN_0856a1e0");
    const int &count() const { return m_count; }

private:
    int m_count;
    int m_4[33];

public:
    int m_current;
};

struct CNavRouteData {
    int m_0;
};

struct CNavRoute {
    const int &isCalculating() const { return m_isCalculating; }

    char m_0[180];
    int m_isCalculating;
    char m_184[680];
    CPersistentRoute m_persistentRoute;
    char m_1004[148];
    CNavRouteData m_alternatives;
    char m_1156[628];
    int m_persistentRouteStatus;
    char m_1788[12];
    int m_alternativesStatus;
};

struct CMapCoordinate {
    CMapCoordinate &operator=(const CMapCoordinate &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    double m_x;
    double m_y;
};

class CNavPositionReader {
public:
    int read(const char *data) __asm__("FUN_0834498c");
    int position(int format, SGPosition &position) const __asm__("FUN_0834393c");

private:
    int m_0[8];
};

struct CNavEvent {
    int m_0[6];
    int m_status;
    unsigned int m_id;
};

class CManoeuvreDescriptor {
public:
    CManoeuvreDescriptor(const CManoeuvreDescriptor &other);
    ~CManoeuvreDescriptor();
    CManoeuvreDescriptor &operator=(const CManoeuvreDescriptor &other) __asm__("FUN_08340234");
    int id() const __asm__("FUN_080cf574");

private:
    int m_0[6];
};

class CManoeuvreDistance {
public:
    CManoeuvreDistance(const CManoeuvreDistance &other);
    ~CManoeuvreDistance();
    CHBString toString() const __asm__("FUN_0834558c");

    int m_0[2];
    int m_isBargraphShown;
    int m_12;
};

struct CNavAppState {
    char m_0[2360];
    CManoeuvreDistance m_manoeuvreDistance;
    CManoeuvreDescriptor m_manoeuvre;
    char m_2400[24];
    int m_reachedDestinations;
    char m_2428[1900];
    int m_manoeuvreDistanceStatus;
    int m_manoeuvreStatus;
};

class CMapInfoLocation {
public:
    int getPosition(SGPosition &position) const __asm__("FUN_08344c68");
    CHBString getDisplayText() const __asm__("FUN_08344b70");

private:
    int m_0[8];
};

struct CMapInfo {
    CMapInfo(const CMapInfo &other);
    ~CMapInfo();

    int m_type;
    int m_subType;
    unsigned long long m_id;
    int m_16;
    CMapInfoLocation m_location;
    int m_52[29];
};

class CMapInfoList {
public:
    CMapInfoList(const CMapInfoList &other);
    ~CMapInfoList();
    int count() const { return m_count; }
    const CMapInfo &operator[](int index) const __asm__("FUN_0811e744");

private:
    int m_count;
    int m_4[2];
    CMapInfo m_default;
};

class CMapInfoDescriptions {
public:
    CMapInfoDescriptions &operator=(const CMapInfoDescriptions &other) __asm__("FUN_085655c4");
    CHBString toString() const __asm__("FUN_085cfb5c");

private:
    int m_0[26];
};

struct InfoEntry {
    InfoEntry(const InfoEntry &other);
    ~InfoEntry();

    int m_type;
    unsigned long long m_id;
    CMapInfoDescriptions m_location;
    int m_longitude;
    int m_latitude;
    int m_124[2];
    CHBString m_text;
};

struct InfoList {
    InfoList();
    ~InfoList();
    const InfoEntry &operator[](int index) const __asm__("FUN_085645a0");
    void append(const InfoEntry &entry) __asm__("FUN_085657f0");

    int m_count;
    int m_4[2];
    int m_default[34];
};

struct CTargetPoiKey {
    CTargetPoiKey();

    unsigned m_high;
    unsigned m_low;
    int m_category;
    short m_iconId;
    int m_longitude;
    int m_latitude;
    int m_24;
    int m_28;
};

class CTargetPoiKeys {
public:
    const int &count() const { return m_count; }
    const CTargetPoiKey &operator[](int index) const __asm__("FUN_085633c8");
    void append(const CTargetPoiKey &key) __asm__("FUN_0856af28");
    void clear() __asm__("FUN_0856ad9c");

private:
    int m_count;
    int m_4[2];
    int m_default[8];
};

class CTargetPoiDescriptions {
public:
    const CMapInfoDescriptions &operator[](int index) const __asm__("FUN_08563400");
    void append(const CPersistentDestination &destination) __asm__("FUN_0856b2b8");
    void clear() __asm__("FUN_0856b110");

private:
    int m_0[29];
};

struct CTargetPois {
    CTargetPoiKeys m_keys;
    CTargetPoiDescriptions m_descriptions;
};

class MapPresCtrl_Nav {
public:
    void block(const void *segments) __asm__("FUN_08569b24");
    void requestManoeuvre() __asm__("FUN_08569bae");
    const CTargetPois &targetPois() const __asm__("FUN_08569b9a");
    int metricSystem() const __asm__("FUN_08569bee");
    int isGuidanceActive() const __asm__("FUN_08569c12");
    int hasDestinations() const __asm__("FUN_08569b74");
    int waypointCount() const __asm__("FUN_08569bc2");
    int remainingWaypoints() const __asm__("FUN_08569bd8");
    SGPosition locationPosition() const __asm__("FUN_08569c28");
    void show(const CLocation &location) __asm__("FUN_08569e4c");
    CFlagList destinationFlags() const __asm__("FUN_0856a310");
    void sendCommand(const CHBString &command) __asm__("FUN_08569b00");
    void notify(int change) __asm__("FUN_0856a594");
    void readLocationPosition() __asm__("FUN_0856a61c");
    void onNavPresEvent(const CNavEvent &event) __asm__("FUN_0856b938");
    CAlternativeRoutes alternativeRoutes() const __asm__("FUN_0856bc64");
    void onNavEvent(const CNavEvent &event) __asm__("FUN_0856a6d8");
    void onNavAppEvent(const CNavEvent &event) __asm__("FUN_0856a7d4");

private:
    void updatePersistentRoute() __asm__("FUN_0856b2d4");
    void onGuidanceActive(int status);

    int m_0[13];
    CNavAppState *m_app;
    CNavDevice *m_device;
    CNavRoute *m_route;
    int m_isDistanceAwaited;
    CPersistentRoute m_persistentRoute;
    CFlagList m_flags;
    CTargetPois m_targetPois;
    char m_400[4];
    CManoeuvreDescriptor m_manoeuvre;
    CNavPositionReader m_positionReader;
    CMapCoordinate m_locationPosition;
    int m_reachedDestinations;
};

class CSelectedSegments {
public:
    CSelectedSegments();
    CSelectedSegments(const CSelectedSegments &other);
    ~CSelectedSegments();

    int m_length;
    CHBString m_name;
};

struct CRouteSegment {
    int m_0;
    int m_type;
    CHBString m_name;
};

struct CRouteSegmentList {
    int count() const { return m_count; }
    const CRouteSegment &operator[](int index) const __asm__("FUN_0856c5d0");

    int m_count;
};

struct CRouteBrowserState {
    const int &current() const { return m_current; }
    const int &count() const { return m_count; }
    const CRouteSegmentList &segments() const { return m_segmentList; }

    char m_0[112];
    int m_current;
    int m_count;
    int m_segments;
    char m_124[732];
    int m_length;
    CRouteSegmentList m_segmentList;
    char m_864[132];
    int m_lengthStatus;
};

struct CSegmentRange;

class MapPresCtrl_RT {
public:
    CRouteBrowserState *state() const { return m_state; }
    void onSelectedRange(const CSegmentRange &range) __asm__("FUN_0856c278");
    void requestRBSelectNextSegment() __asm__("FUN_0856c428");
    void requestRBSelectPreviousSegment() __asm__("FUN_0856c4cc");
    void requestBolt() __asm__("FUN_0856c608");
    void clear() __asm__("FUN_08560a14");
    void start() __asm__("FUN_0856c56c");
    CSelectedSegments selectedSegments() const __asm__("FUN_0856c72c");

private:
    int selectNext(int a, int b, int c) __asm__("FUN_0856bfd4");
    int selectPrevious(int a, int b, int c) __asm__("FUN_0856c01c");
    int boltToIndex(int index, int a) __asm__("FUN_0856c064");
    int moveForward() __asm__("FUN_0856c0a8");
    int moveBackward() __asm__("FUN_0856c0e4");

    int m_0[5];
    CRouteBrowserState *m_state;
    int m_24[7];
    int m_mode;
    int m_isEdgeBrowser;
};

class SGMapViewPort {
public:
    SGMapViewPort();
    CHBString toString() const __asm__("FUN_08560168");

    SGPosition m_position;
    const short &rotation() const { return reinterpret_cast<const short &>(m_index); }

    unsigned short m_index;
    float m_scale;
};

struct CScaleList {
    const float &operator[](int index) const __asm__("FUN_08124e74");

    int m_count;
};

struct CMapCalculatedRoute {
    int m_type;
    int m_4;
    CHBString m_name;
};

class CMapCalculatedRouteList {
public:
    const int &count() const { return m_count; }
    const CMapCalculatedRoute &operator[](int index) const __asm__("FUN_0855e87c");

private:
    int m_count;
};

struct CAvailableView {
    int m_kind;
    int m_instance;
};

class CAvailableViewList {
public:
    int count() const { return m_count; }
    const CAvailableView &operator[](int index) const __asm__("FUN_08563bf4");

private:
    int m_count;
    int m_4[4];
};

class CReceivedManoeuvres {
public:
    CReceivedManoeuvres(const CReceivedManoeuvres &other);
    ~CReceivedManoeuvres();
    CHBString toString() const __asm__("FUN_0855e77c");
    unsigned char current() const { return m_current; }
    unsigned char next() const { return m_next; }

    unsigned char m_current;
    char m_1[7];
    unsigned char m_next;
    char m_9[59];
    CAvailableViewList m_views;
};

struct COfferedManoeuvreView {
    COfferedManoeuvreView(const COfferedManoeuvreView &other);

    int m_view;
    int m_manoeuvre;
};

struct CMapViewerApp {
    static CMapViewerApp *find(const char *name) __asm__("FUN_08dca7b4");
    void setPosition(const SGPosition &position) __asm__("FUN_08dcab10");
    void setRoutePosition(const int &location, unsigned char index, int zoomLevel, int view, short scale)
        __asm__("FUN_08dcacf0");
    void startScroll(int direction, unsigned short speed) __asm__("FUN_08dcaf44");
    void stopScroll() __asm__("FUN_08dcaf98");

    char m_0[100];
    int m_isReady;
    unsigned char m_currentView;
    int m_viewType;
    int m_dayNightView;
    CConfiguredViewList m_configuredViews;
    LocationList m_screenViewPorts;
    BoolList m_visibleViews;
    BoolList m_frozenViews;
    char m_196[8];
    int m_mapMode;
    char m_208[12];
    float m_maximumZoom;
    CScaleList m_scales;
    char m_228[16];
    unsigned int m_orientation;
    char m_248[4];
    ScreenPoint m_carPosition;
    char m_260[12];
    int m_isTmcVisible;
    CPOIFilter m_visiblePOIs;
    CMapInfo m_selectedPOI;
    int m_isAutoZoomEnabled;
    char m_468[40];
    int m_isManoeuvreZoomEnabled;
    CReceivedManoeuvres m_manoeuvres;
    char m_600[4];
    int m_zoomEngineState;
    float m_recommendedZoom;
    char m_612[52];
    CMapCalculatedRouteList m_calculatedRoutes;
    char m_668[72];
    int m_isReadyStatus;
    int m_orientationStatus;
    char m_748[4];
    int m_currentViewStatus;
    int m_dayNightViewStatus;
    char m_760[4];
    int m_screenViewPortsStatus;
    int m_maximumZoomStatus;
    int m_772;
    int m_status;
    int m_isTmcVisibleStatus;
    int m_visiblePOIsStatus;
    int m_carPositionStatus;
    char m_792[4];
    int m_manoeuvresStatus;
    int m_isManoeuvreZoomEnabledStatus;
    int m_isAutoZoomEnabledStatus;
    char m_808[16];
    int m_recommendedZoomStatus;
    int m_zoomEngineStateStatus;
    char m_832[4];
    int m_selectedPOIStatus;
    char m_840[4];
    int m_mapModeStatus;
    int m_configuredViewsStatus;
};

class CZoomLevels {
public:
    const float &operator[](int index) const __asm__("FUN_081139e0");

private:
    int m_0[4];
};

class CZoomLevelList {
public:
    CZoomLevelList();
    ~CZoomLevelList();
    int count() const { return m_count; }
    float &operator[](int index) __asm__("FUN_081139e0");
    void append(const float &scale) __asm__("FUN_0855f764");

private:
    int m_count;
    int m_4[3];
};

class CManoeuvreViewList {
public:
    CManoeuvreViewList();
    ~CManoeuvreViewList();
    void append(const unsigned char &view) __asm__("FUN_08066ae0");

private:
    int m_0[4];
};

class CRouteKey {
public:
    CRouteKey();
    ~CRouteKey();
    void set(const int &a, const int &b, const int &c, const int &d)
    {
        int second = b;
        int third = c;
        assign(a, second, third, d);
    }

private:
    void assign(int a, int b, int c, int d) __asm__("FUN_081b047c");

    int m_0[5];
};

class CRouteDescriptor {
public:
    CRouteDescriptor(const int &type, const CRouteKey &key, const int &style, const int &isVisible, const int &isZoomable);
    CRouteDescriptor(const int &type, const CHBString &name, const int &style, const int &isVisible, const int &isZoomable);
    ~CRouteDescriptor();

private:
    int m_0[11];
};

class CRouteDescriptorList {
public:
    CRouteDescriptorList();
    ~CRouteDescriptorList();
    int count() const { return m_count; }
    void append(const CRouteDescriptor &route) __asm__("FUN_08564c8c");
    void insert(int index, int count, const CRouteDescriptor *routes) __asm__("FUN_08564b20");

private:
    int m_count;
    int m_4[13];
};

struct CChangedProperty {
    int m_source;
    int m_routeBrowserChange;
    int m_locationsChange;
};

struct CLocationsChange {
    const CChangedProperty &property() const { return m_property; }

    char m_0[20];
    CChangedProperty m_property;
};

class CMapFeatures {
public:
    int isEnabled(int feature) const __asm__("FUN_08563ff4");

private:
    int m_0;
};

class CNavMapStatus {
public:
    void update(int zoomLevel, int orientation, int mapType, int mode, int a, int b) __asm__("FUN_09028aa4");
};


enum ManoeuvreView {
    MANOEUVRE_VIEW_FIRST = 2,
    MANOEUVRE_VIEW_SECOND,
    MANOEUVRE_VIEW_THIRD,
    MANOEUVRE_VIEW_NONE
};

class CMapInfoListener {
public:
    virtual void onMapInfo();

private:
    int m_4[3];
};

class CConfiguredFlagList {
public:
    CConfiguredFlagList(const CConfiguredFlagList &other);
    ~CConfiguredFlagList();
    CHBString toString() const __asm__("FUN_0855e6d0");

private:
    int m_0[4];
};

class CMapInfoService {
public:
    int requestInfo(CMapInfoListener *listener, const SGPoint &point, unsigned char radius, const int &kind)
        __asm__("FUN_0907064c");
    int configureFlags(CMapInfoListener *listener, const int &action, const CFlagList &flags, const int &kind)
        __asm__("FUN_090708d0");

    int getFlagsResult(int &status) const
    {
        status = m_flagsStatus;
        return m_flagsResult;
    }

    char m_0[112];
    int m_flagsStatus;
    CMapInfoList m_infos;
    int m_infoKind;
    CConfiguredFlagList m_flags;
    int m_flagsResult;
};

struct CHBTimerEvent {
    char m_0[20];
    CHBTimer *m_timer;
};

class CRouteList;

struct CScrollSettings {
    const unsigned short &startSpeed() const { return m_startSpeed; }
    const unsigned short &middleSpeed() const { return m_middleSpeed; }
    const unsigned short &fullSpeed() const { return m_fullSpeed; }
    const int &isCustom() const { return m_isCustom; }

    char m_0[108];
    unsigned short m_interval;
    unsigned short m_delay;
    unsigned short m_startSpeed;
    unsigned short m_middleSpeed;
    unsigned short m_fullSpeed;
    int m_isCustom;
};

struct CScrollStep {
    void clear()
    {
        m_x = 0;
        m_y = 0;
    }

    int m_x;
    int m_y;
};

class CMapScroller {
public:
    void scrollBy(const CScrollStep &step, unsigned short interval) __asm__("FUN_08d2b018");
    void scrollInDirection(unsigned short ticks, const CScrollStep &step) __asm__("FUN_08d2bf14");
};

class CMapView {
public:
    CMapView();
    ~CMapView();

    int m_longitude;
    int m_latitude;
    short m_rotation;
    int m_zoomIndex;
};

class ScreenViewPortList;
class VisiblePOIList;

class CMapPresBase {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void updateReady(int isReady);
    virtual void updateCurrentView(unsigned char view);
    virtual void updateCurrentViewType(const int &viewType);
    virtual void updateDayNightView(int dayNightView);
    virtual void updateConfiguredViews(const CManoeuvreViewList &views);
    virtual void updateScreenViewPorts(const ScreenViewPortList &viewPorts);
    virtual void updateVisibleViews(const BoolList &views);
    virtual void updateFrozenViews(const BoolList &views);
    virtual void updateZoom(float zoom);
    virtual void updateZoomLevels(const CZoomLevelList &levels);
    virtual void updateZoomIndex(int index);
    virtual void setRotation(short rotation);
    virtual void updatePosition(const MapPosition &position);
    virtual void updateOrientation(const int &orientation);
    virtual void updateCarPosition(const ScreenPoint &position);
    virtual void updateTmcVisible(int isVisible);
    virtual void updateVisiblePOIs(const VisiblePOIList &pois);
    virtual void updateAutoZoomEnabled(int isEnabled);
    virtual void updateManoeuvreZoomEnabled(int isEnabled);
    virtual void updateZoomEngineState(const int &state);
    virtual void updateRecommendedZoom(float zoom);
    virtual void updateManoeuvreViews(const CManoeuvreViewList &views);
    virtual void updateActiveManoeuvreView(const int &view);
    virtual void vf6c();
    virtual void updateSelectedSegments(const CSelectedSegments &segments);
    virtual void updateMapMode(const int &mode);
    virtual void updateSelectedPOI(const InfoEntry &info);
    virtual void vf7c();
    virtual void updateAvailableRoutes(const CRouteList &routes);
    virtual void updateView(const CMapView &view);
    virtual void updateZoomArea(const bool &visible, int enabled);
    virtual void vf8c();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9c();
    virtual void vfa0();
    virtual void vfa4();
    virtual void vfa8();
    virtual void vfac();
    virtual void vfb0();
    virtual void vfb4();
    virtual void vfb8();
    virtual void vfbc();
    virtual void vfc0();
    virtual void vfc4();
    virtual void vfc8();
    virtual void vfcc();
    virtual void vfd0();
    virtual void vfd4();
    virtual void vfd8();
    virtual void vfdc();
    virtual void vfe0();
    virtual void vfe4();
    virtual void vfe8();
    virtual void vfec();
    virtual void vff0();
    virtual void vff4();
    virtual void vff8();
    virtual void vffc();
    virtual void vf100();
    virtual void updateOfferedView(const COfferedManoeuvreView &view, const int &isAvailable);
    virtual void vf108();
    virtual void vf10c();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11c();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12c();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13c();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14c();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15c();
    virtual void updateNumberOfPOIs(const int &count);
    virtual void vf164();
    virtual void updateConfiguredFlags(const CConfiguredFlagList &flags);
    virtual void showLandmark(const float &aspectRatio);
    virtual void updateInfoForPosition(const InfoList &infos);

protected:
    const int &inputDevice() const { return m_inputDevice; }
    const MapPosition &position() const { return m_position; }
    const int &orientation() const { return m_orientation; }
    CNavMapStatus *const &status() const { return m_status; }

    char m_4[104];
    CNavMapStatus *m_status;
    char m_112[4];
    int m_inputDevice;
    int m_orientation;
    char m_124[16];
    CMapFeatures m_features;
    char m_144[56];
    float m_zoom;
    CZoomLevels m_zoomLevels;
    int m_zoomIndex;
    char m_224[4];
    MapPosition m_position;
    int m_mapType;
    SGPoint m_carPosition;
    char m_248[216];
    int m_routeCount;
    char m_468[60];
    int m_orientationState;
    char m_532[20];
    int m_zoomLevelsState;
    int m_zoomIndexState;
    char m_560[8];
    int m_mapTypeState;
    int m_carPositionState;
    char m_576[60];
};

class CMapTimerListener {
public:
    virtual void onTimerEvent();

private:
    int m_4[4];
};

class CMapViewerProxy {
public:
    virtual void onProxy();

private:
    int m_4[3];
};

class CMapViewerEvents {
public:
    virtual void onViewer();
};

class CSPHMapViewerAudiNG3Impl : public CMapViewerProxy, public CMapViewerEvents {
public:
    void setScreenViewPort(unsigned char view, const SGViewPort &viewPort, const SGViewPort &current) __asm__("FUN_085602ac");
    void setFrozen(unsigned char view, int freeze) __asm__("FUN_08560314");
    void setRouteStyles(const CRouteStyleList &styles, int a, int isZoomable) __asm__("FUN_085609ac");
    void setVisible(unsigned char view, int visible) __asm__("FUN_085602e0");
    void setMapMode(const int &mapMode) __asm__("FUN_08560418");
    int getMapMode(int &status) const
    {
        status = m_app->m_mapModeStatus;
        return m_app->m_mapMode;
    }
    const int &getReady(int &status) const
    {
        status = m_app->m_isReadyStatus;
        return m_app->m_isReady;
    }
    const unsigned char &getCurrentView(int &status) const
    {
        status = m_app->m_currentViewStatus;
        return m_app->m_currentView;
    }
    const int &getDayNightView(int &status) const
    {
        status = m_app->m_dayNightViewStatus;
        return m_app->m_dayNightView;
    }
    const CConfiguredViewList &getConfiguredViews(int &status) const
    {
        status = m_app->m_configuredViewsStatus;
        return m_app->m_configuredViews;
    }
    const LocationList &getScreenViewPorts(int &status) const
    {
        status = m_app->m_screenViewPortsStatus;
        return m_app->m_screenViewPorts;
    }
    const unsigned int &getOrientation(int &status) const
    {
        status = m_app->m_orientationStatus;
        return m_app->m_orientation;
    }
    const ScreenPoint &getCarPosition(int &status) const
    {
        status = m_app->m_carPositionStatus;
        return m_app->m_carPosition;
    }
    const int &getTmcVisible(int &status) const
    {
        status = m_app->m_isTmcVisibleStatus;
        return m_app->m_isTmcVisible;
    }
    const CPOIFilter &getVisiblePOIs(int &status) const
    {
        status = m_app->m_visiblePOIsStatus;
        return m_app->m_visiblePOIs;
    }
    const CMapInfo &getSelectedPOI(int &status) const
    {
        status = m_app->m_selectedPOIStatus;
        return m_app->m_selectedPOI;
    }
    const int &getAutoZoomEnabled(int &status) const
    {
        status = m_app->m_isAutoZoomEnabledStatus;
        return m_app->m_isAutoZoomEnabled;
    }
    const int &getManoeuvreZoomEnabled(int &status) const
    {
        status = m_app->m_isManoeuvreZoomEnabledStatus;
        return m_app->m_isManoeuvreZoomEnabled;
    }
    const int &getZoomEngineState(int &status) const
    {
        status = m_app->m_zoomEngineStateStatus;
        return m_app->m_zoomEngineState;
    }
    const float &getRecommendedZoom(int &status) const
    {
        status = m_app->m_recommendedZoomStatus;
        return m_app->m_recommendedZoom;
    }
    const int &viewType() const { return m_app->m_viewType; }
    const int &dayNightView() const { return m_app->m_dayNightView; }
    const BoolList &visibleViews() const { return m_app->m_visibleViews; }
    const BoolList &frozenViews() const { return m_app->m_frozenViews; }
    void setViewType(const int &viewType) __asm__("FUN_0856044c");
    void setPosition(const SGPosition &position) __asm__("FUN_08560480");
    void setViewPort(const SGMapViewPort &viewPort) __asm__("FUN_085603e4");
    void setLocations(const CLocation &first, const CLocation &second, int zoomLevel) __asm__("FUN_08560584");
    void setRoutePosition(const int &location, unsigned char index, int zoomLevel, int view, short scale)
        __asm__("FUN_08560620");
    void showPOIs(const CPOIFilter &filter) __asm__("FUN_085607a0");
    void setLocation(const CLocation &location, int zoomLevel, int view) __asm__("FUN_08560664");
    void setCenter(const SGPoint &center) __asm__("FUN_085606cc");
    void setZoomLevel(float scale, int index) __asm__("FUN_08560550");
    void setOrientation(const int &orientation, const SGPosition &target) __asm__("FUN_085605ec");
    void setCarPosition(unsigned short x, unsigned short y) __asm__("FUN_08560698");
    void scrollRoute(int direction, const int &origin, int distance, int speed) __asm__("FUN_08560768");
    void setZoomLevels(const CZoomLevelList &levels) __asm__("FUN_085604b4");
    void setTargetPois(const CTargetPois &pois) __asm__("FUN_085607d4");
    void setRouteDescriptors(const CRouteDescriptorList &routes) __asm__("FUN_085609e0");
    void selectManoeuvreView(const CManoeuvreViewKey &key, int visible) __asm__("FUN_085608dc");
    void setMapType(const int &mapType) __asm__("FUN_08560910");
    void processEvent(const CNavEvent &event) __asm__("FUN_08dc9d20");

protected:
    CMapViewerApp *m_app;
    int m_24;
};

template <int n> class CMapListener {
public:
    virtual void onEvent();

private:
    int m_4[3];
};

enum FlagCommand {
    FLAG_COMMAND_SHOW,
    FLAG_COMMAND_REPLACE,
    FLAG_COMMAND_REMOVE,
    FLAG_COMMAND_ADD
};

struct FlagDescriptions {
    int m_count;
};

struct NavRouteList;
struct MapPOIList;

class MapPresCtrl : public CMapPresBase,
                    public CMapTimerListener,
                    public CSPHMapViewerAudiNG3Impl,
                    public CMapInfoListener,
                    public CMapListener<0>,
                    public CMapListener<1>,
                    public CMapListener<2> {
public:
    void sendMapRotation() __asm__("FUN_08560bc8");
    void responseShowLandmark(int objectId, float aspectRatio) __asm__("FUN_08560ca8");
    CHBString toString(const InfoList &list) __asm__("FUN_085645dc");
    CHBString toString(const LocationList &list) __asm__("FUN_08564728");
    CHBString toString(const BoolList &list) __asm__("FUN_085638e0");
    CHBString toString(const MapPOIList &list) __asm__("FUN_08563c64");
    CHBString toString(const ScreenViewPort &viewPort) __asm__("FUN_08560d7c");
    void requestSetScreenViewport(const unsigned char &view, const ScreenViewPort &viewPort) __asm__("FUN_08560db8");
    void requestSetViewType(const int &viewType) __asm__("FUN_08560ff0");
    void requestSetMode(const int &mode) __asm__("FUN_08566024");
    void requestSetMapPosition(const MapPosition &position) __asm__("FUN_0856109c");
    void requestSetZoomLevel(const float &zoomLevel, const int &zoomIndex) __asm__("FUN_0856122c");
    void requestSetOrientation(const int &orientation, const ScreenPoint &point) __asm__("FUN_0856130c");
    void requestSetCarPosition(const ScreenPoint &position) __asm__("FUN_085613ec");
    void requestSetType3D(const int &mapType) __asm__("FUN_0856170c");
    void requestSelectManoeuvreView(const int &view, const int &visible) __asm__("FUN_0856180c");
    void showView(int viewType, int visible) __asm__("FUN_08561964");
    void requestHideManoeuvreView() __asm__("FUN_085619dc");
    void requestRBBlockSegments() __asm__("FUN_08561d04");
    void requestGetNumberOfPOIs() __asm__("FUN_08561e4c");
    void processEvent(const CNavEvent &event) __asm__("FUN_08566bf4");
    void processEvent_MapPresCtrlHelper(const CNavEvent &event) __asm__("FUN_0856581c");
    void requestGetInfoForPosition() __asm__("FUN_08562010");
    void requestRBSetPosition(const int &origin) __asm__("FUN_08562158");
    void updateViewPort(const SGMapViewPort &viewPort, const int &status) __asm__("FUN_085635b0");
    int isRotationSendable(const int &state) __asm__("FUN_08560bac");
    void scroll() __asm__("FUN_08562328");
    void requestStartScrollToDirection(const unsigned short &direction) __asm__("FUN_08562680");
    void onRouteBrowserUpdate(int kind) __asm__("FUN_08560ac0");
    int roundToInt(double value) __asm__("FUN_085622e8");
    void requestSetMapViewPort(const MapPosition &position, const unsigned short &index, const int &zoomLevel)
        __asm__("FUN_08563438");
    void requestSetLocationByLDAndView(const CLocationDescription &description, const unsigned short &index,
                                       const int &view) __asm__("FUN_08563980");
    void requestSetLocationByLD(const CLocationDescription &description) __asm__("FUN_08563a4c");
    void requestSetMapViewportByLD(const CLocationDescription &first, const CLocationDescription &second)
        __asm__("FUN_08563b04");
    void requestConfigureFlags(const FlagCommand &command, const FlagDescriptions &descriptions)
        __asm__("FUN_08563ddc");
    void requestSetLocation(const int &location, const unsigned char &index) __asm__("FUN_08564154");
    void updateManoeuvreViewsAvailable() __asm__("FUN_085648a0");
    void requestAlternativeRouteSelect(const int &index) __asm__("FUN_08564ca8");
    void highlightRoute() __asm__("FUN_08564fc8");
    void onAvailableRoutes(const NavRouteList &routes) __asm__("FUN_085651bc");
    void requestConfigureVisiblePOIs(const MapPOIList &list) __asm__("FUN_08565334");
    void updateDestinationFlags() __asm__("FUN_08563ed8");
    void requestSetZoomArea(const ScreenViewPort &area) __asm__("FUN_0856402c");
    void updateRouteStyles() __asm__("FUN_08565ec0");
    void requestViewFreeze(const unsigned char &view, const int &freeze) __asm__("FUN_085669b8");
    void updateZoomListIndex(const int &index, const int &status) __asm__("FUN_08564484");
    void updateStatus() __asm__("FUN_085643e0");
    void onLocationsUpdate(int change) __asm__("FUN_08568020");
    void onLocationsChange(const CLocationsChange &change) __asm__("FUN_08568254");
    void updateMetricSystem(int metricSystem) __asm__("FUN_08566a6c");
    void onTimer(const CHBTimerEvent &event) __asm__("FUN_08562714");
    static int runScrollTest() __asm__("FUN_085628bc");

private:
    static int requestInfo(CMapInfoService *service, CMapInfoListener *listener, const SGPoint &point,
                           unsigned char radius, const int &kind)
    {
        return service->requestInfo(listener, point, radius, kind);
    }
    int requestInfo(CMapInfoListener *listener, const SGPoint &point, unsigned char radius, const int &kind)
    {
        return m_infoService->requestInfo(listener, point, radius, kind);
    }
    const COfferedManoeuvreView &offeredManoeuvreView() const
    {
        return reinterpret_cast<const COfferedManoeuvreView &>(m_offeredView);
    }
    int canOfferJunction() const { return m_offeredView == MANOEUVRE_VIEW_NONE || m_offeredView == MANOEUVRE_VIEW_FIRST; }
    int isMapView(unsigned int view) const { return view == m_viewIndices[0]; }
    int isViewMoving() const { return m_mode == 3 || m_mode == 5; }
    int isPositionInViewPort() const { return m_mode == 2 || m_mode == 3 || m_mode == 5; }

    CMapInfoService *m_infoService;
    CMapScroller *m_scroller;
    MapPresCtrl_RT m_browser;
    MapPresCtrl_Nav m_locations;
    CScrollSettings m_scrollSettings;
    char m_1420[348];
    unsigned int m_viewIndices[6];
    SGViewPort m_viewPort;
    CHBTimer m_scrollTimer;
    CHBTimer m_positionTimer;
    int m_rotationState;
    CHBTimer m_rotationTimer;
    short m_rotation;
    char m_1862[2];
    unsigned short m_locationIndex;
    char m_1866[2];
    int m_locationView;
    unsigned short m_scrollDirection;
    unsigned short m_scrollTicks;
    int m_manoeuvreView;
    int m_activeManoeuvre;
    int m_offeredView;
    int m_offeredManoeuvre;
    char m_1892[8];
    int m_screenWidth;
    int m_screenHeight;
    int m_mode;
    int m_demoSpeed;
    int m_1916;
    int m_scaleInMetres;
    int m_activeRoute;
    int m_hasDestinationFlags;
    CViewFreezeList m_viewFreezes;
};

#endif
