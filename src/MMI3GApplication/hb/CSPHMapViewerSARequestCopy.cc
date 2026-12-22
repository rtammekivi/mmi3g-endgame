/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN22CSPHMapViewerSARequestC1ERKS_=0x090587f8 _ZN14ScreenViewPortC1ERKS_=0x09052bc0 _ZN11MapPositionC1ERKS_=0x09052bde _ZN14ScreenPositionC1ERKS_=0x0856026a _ZN11MapLocationC1ERKS_=0x0856a454 _ZN21ScreenViewportSettingC1ERKS_=0x090586cc _ZN18MapViewportSettingC1ERKS_=0x090586e8 _ZN18OrientationSettingC1ERKS_=0x0905871c _ZN15ViewportCornersC1ERKS_=0x09058738 _ZN14LocationTargetC1ERKS_=0x09058768 _ZN12ViewLocationC1ERKS_=0x0905877c _ZN11VisiblePoisC1ERKS_=0x090587b4 _ZN14DistanceStringC1ERKS_=0x090587c8 _ZN12FlagSettingsC1ERKS_=0x090587dc __movstrSI12_i4=0x0804d180 */
#include "CHBString.h"

struct ScreenViewPort {
    ScreenViewPort(const ScreenViewPort &other);

    int m_left;
    int m_top;
    int m_width;
    int m_height;
};

struct MapPosition {
    MapPosition(const MapPosition &other);

    int m_longitude;
    int m_latitude;
};

struct ScreenPosition {
    ScreenPosition(const ScreenPosition &other);

    int m_x;
    int m_y;
};

struct MapLocation {
    MapLocation(const MapLocation &other);

    int m_0[26];
};

struct PoiVisibilityList {
    PoiVisibilityList(const PoiVisibilityList &other);

    int m_0[5];
};

struct FlagSettingList {
    FlagSettingList(const FlagSettingList &other);

    int m_0[7];
};

struct Header {
    short m_client;
    short m_type;
    int m_handle;
};

struct ScreenViewportSetting {
    ScreenViewportSetting(const ScreenViewportSetting &other);

    char m_visible;
    ScreenViewPort m_viewport;
};

struct VisibleSetting {
    char m_view;
    int m_visible;
};

struct FreezeSetting {
    char m_view;
    int m_frozen;
};

struct ViewSelection {
    char m_view;
};

struct MapViewportSetting {
    MapViewportSetting(const MapViewportSetting &other);

    MapPosition m_position;
    short m_rotation;
    int m_scale;
};

struct ZoomLevelSetting {
    float m_level;
    int m_mode;
};

struct OrientationSetting {
    OrientationSetting(const OrientationSetting &other);

    int m_orientation;
    ScreenPosition m_position;
};

struct ViewportCorners {
    ViewportCorners(const ViewportCorners &other);

    MapLocation m_topLeft;
    MapLocation m_bottomRight;
};

struct LocationSetting {
    int m_location;
    char m_view;
};

struct LocationTarget {
    LocationTarget(const LocationTarget &other);

    MapLocation m_location;
};

struct ViewLocation {
    ViewLocation(const ViewLocation &other);

    MapLocation m_location;
    short m_rotation;
    int m_view;
};

struct VisiblePois {
    VisiblePois(const VisiblePois &other);

    PoiVisibilityList m_categories;
};

struct ManoeuvreView {
    int m_view;
    int m_manoeuvre;
};

struct DistanceString {
    DistanceString(const DistanceString &other);

    CHBString m_text;
};

struct SegmentScales {
    int m_scale;
    int m_segment;
};

struct LandmarkSelection {
    ScreenPosition m_position;
    long long m_landmark;
};

struct FlagSettings {
    FlagSettings(const FlagSettings &other);

    int m_view;
    FlagSettingList m_flags;
};

struct ScrollDirection {
    short m_direction;
    int m_speed;
    short m_distance;
};

struct CSPHMapViewerSARequest {
    CSPHMapViewerSARequest(const CSPHMapViewerSARequest &other);

    Header m_header;
    ScreenViewportSetting m_screenViewport;
    VisibleSetting m_visible;
    FreezeSetting m_freeze;
    short m_pad;
    ViewSelection m_selectView;
    int m_viewType;
    int m_mode;
    MapPosition m_mapPosition;
    MapViewportSetting m_mapViewport;
    char m_reserved[4];
    ZoomLevelSetting m_zoomLevel;
    short m_rotation;
    OrientationSetting m_orientation;
    ViewportCorners m_viewportCorners;
    LocationSetting m_location;
    LocationTarget m_locationTarget;
    ViewLocation m_viewLocation;
    ScreenPosition m_carPosition;
    char m_reserved2[2];
    short m_startScrollDirection;
    char m_reserved3[4];
    VisiblePois m_visiblePois;
    int m_showTmcMessages;
    int m_goToTmcMessage;
    int m_autoZoomEnable;
    int m_manoeuvreZoomEnable;
    int m_type3D;
    char m_configureIsz;
    ManoeuvreView m_manoeuvreView;
    char m_reserved4[4];
    DistanceString m_distanceString;
    char m_reserved5[4];
    int m_alternativeRoute;
    SegmentScales m_segmentScales;
    char m_reserved6[4];
    LandmarkSelection m_landmark;
    char m_reserved7[4];
    long long m_poiContainer;
    char m_reserved8[4];
    FlagSettings m_flags;
    ScreenViewPort m_zoomArea;
    char m_reserved9[4];
    int m_showSpeedAndFlow;
    int m_setPosition;
    int m_citymodelVisible;
    int m_carUpdateInterval;
    ScrollDirection m_scrollToDirection;
};

CSPHMapViewerSARequest::CSPHMapViewerSARequest(const CSPHMapViewerSARequest &other)
    : m_header(other.m_header)
    , m_screenViewport(other.m_screenViewport)
    , m_visible(other.m_visible)
    , m_freeze(other.m_freeze)
    , m_selectView(other.m_selectView)
    , m_viewType(other.m_viewType)
    , m_mode(other.m_mode)
    , m_mapPosition(other.m_mapPosition)
    , m_mapViewport(other.m_mapViewport)
    , m_zoomLevel(other.m_zoomLevel)
    , m_rotation(other.m_rotation)
    , m_orientation(other.m_orientation)
    , m_viewportCorners(other.m_viewportCorners)
    , m_location(other.m_location)
    , m_locationTarget(other.m_locationTarget)
    , m_viewLocation(other.m_viewLocation)
    , m_carPosition(other.m_carPosition)
    , m_startScrollDirection(other.m_startScrollDirection)
    , m_visiblePois(other.m_visiblePois)
    , m_showTmcMessages(other.m_showTmcMessages)
    , m_goToTmcMessage(other.m_goToTmcMessage)
    , m_autoZoomEnable(other.m_autoZoomEnable)
    , m_manoeuvreZoomEnable(other.m_manoeuvreZoomEnable)
    , m_type3D(other.m_type3D)
    , m_configureIsz(other.m_configureIsz)
    , m_manoeuvreView(other.m_manoeuvreView)
    , m_distanceString(other.m_distanceString)
    , m_alternativeRoute(other.m_alternativeRoute)
    , m_segmentScales(other.m_segmentScales)
    , m_landmark(other.m_landmark)
    , m_poiContainer(other.m_poiContainer)
    , m_flags(other.m_flags)
    , m_zoomArea(other.m_zoomArea)
    , m_showSpeedAndFlow(other.m_showSpeedAndFlow)
    , m_setPosition(other.m_setPosition)
    , m_citymodelVisible(other.m_citymodelVisible)
    , m_carUpdateInterval(other.m_carUpdateInterval)
    , m_scrollToDirection(other.m_scrollToDirection)
{
}
