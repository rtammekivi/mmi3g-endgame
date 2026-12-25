#ifndef CGMAPVIEWERAPP_H
#define CGMAPVIEWERAPP_H
#pragma interface

#include "CGMapViewConfiguration.h"
#include "CGMapFeature.h"
#include "CGMapRestriction.h"
#include "CGZoomCtrl.h"

class CHBOutputStream;
class CGMapRgsCtrl;
class CGISZoomCtrl;
class CGMapJctCtrl;
class CGMapCompassCtrl;
class CGMapEventListener;

class CHBInputStream {
public:
    virtual ~CHBInputStream();
    virtual int size();
    virtual int available();
    virtual int peekBytes(void *data, int size);
    virtual int readBytes(void *data, int size);
};

class CHBOutputStream {
public:
    virtual ~CHBOutputStream();
    virtual int writeBytes(const void *data, int size);
};

class CHBMemoryStream : public CHBInputStream, public CHBOutputStream {
public:
    CHBMemoryStream();
    CHBMemoryStream(const CHBMemoryStream &other);
    virtual ~CHBMemoryStream();
    CHBMemoryStream &operator=(const CHBMemoryStream &other) __asm__("FUN_0807d6b4");
    void clear() __asm__("FUN_0807a1cc");
    int count() const { return m_count; }

private:
    int m_position;
    int m_capacity;
    int m_count;
    void *m_buffer;
};

struct CGMapScreenPoint : CGMapPoint {
    CGMapScreenPoint();
    CGMapScreenPoint(int x, int y) : CGMapPoint(x, y) {}
    CGMapScreenPoint(const CGMapScreenPoint &other);
};

class CNavLocation;

CHBOutputStream &operator<<(CHBOutputStream &stream, const unsigned char &value) __asm__("FUN_0805e97e");
CHBOutputStream &operator<<(CHBOutputStream &stream, const unsigned short &value) __asm__("FUN_0805e9ba");
CHBOutputStream &operator<<(CHBOutputStream &stream, const short &value) __asm__("FUN_0810f3ba");
CHBOutputStream &operator<<(CHBOutputStream &stream, const int &value) __asm__("FUN_0805e9f6");
CHBOutputStream &writeEnum(CHBOutputStream &stream, const int &value) __asm__("FUN_0806232e");
CHBOutputStream &operator<<(CHBOutputStream &stream, const long long &value) __asm__("FUN_0810f3f6");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CGMapPoint &point) __asm__("FUN_08d66394");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CGMapPosition &position) __asm__("FUN_08d30b74");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CGMapArea &area) __asm__("FUN_08d32080");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CGMapScreenPoint &size) __asm__("FUN_08d664b8");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CGMapGeoPosition &position) __asm__("FUN_08d6665c");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CNavPosition &position) __asm__("FUN_083406c4");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CNavLocation &location) __asm__("FUN_08344ab0");
CHBInputStream &operator>>(CHBInputStream &stream, unsigned char &value) __asm__("FUN_0805e960");
CHBInputStream &operator>>(CHBInputStream &stream, unsigned short &value) __asm__("FUN_0805e99c");
CHBInputStream &operator>>(CHBInputStream &stream, short &value) __asm__("FUN_0810f39c");
CHBInputStream &operator>>(CHBInputStream &stream, int &value) __asm__("FUN_0805e9d8");
CHBInputStream &readEnum(CHBInputStream &stream, int &value) __asm__("FUN_08062310");
CHBInputStream &operator>>(CHBInputStream &stream, long long &value) __asm__("FUN_0810f3d8");
CHBInputStream &operator>>(CHBInputStream &stream, CGMapPoint &point) __asm__("FUN_08d663c4");
CHBInputStream &operator>>(CHBInputStream &stream, CNavPosition &position) __asm__("FUN_08340694");
void readPosition(CHBInputStream &stream, CGMapGeoPosition &position) __asm__("FUN_08d6668c");
CHBInputStream &operator>>(CHBInputStream &stream, CGMapPosition &position) __asm__("FUN_08d30c00");

struct CGMapScaleInfo {
    long long m_time;
    float m_scale;

    CGMapScaleInfo();
    ~CGMapScaleInfo();
    CGMapScaleInfo &operator=(const CGMapScaleInfo &other) __asm__("FUN_08111678");
};

class CNavLocationDetails {
public:
    CNavLocationDetails();
    CNavLocationDetails(const CNavLocation &location, const CHBString &text);
    ~CNavLocationDetails();
    void setLocation(const CNavLocation &location) __asm__("FUN_08344ad4");
    void setDescription(const CNavLocation &description) __asm__("FUN_0810f570");
    void setDetails(const CNavLocation &details) __asm__("FUN_0810f558");
    const CNavLocation &location() const __asm__("FUN_0811e52c");
    const CNavLocation &details() const __asm__("FUN_0811e53c");

private:
    char m_data[100];
};

struct CGMapObjectInfo {
    CGMapObjectInfo();
    CGMapObjectInfo(const CNavLocationDetails &details);
    ~CGMapObjectInfo();

    int m_type;
    int m_reserved[4];
    CNavLocationDetails m_details;
    char p120[48];
};

struct CGMapScreenArea {
    int m_x;
    int m_y;
    int m_width;
    int m_height;

    CGMapScreenArea();
    CGMapScreenArea(const CGMapScreenArea &other);
    CGMapScreenArea &operator=(const CGMapScreenArea &other) __asm__("FUN_08d66448");
    CGMapScreenArea &operator=(const CGMapArea &other) __asm__("FUN_08d66448");
};

template <> CHBList<CGMapScreenArea>::CHBList();
template <> CHBList<CGMapScreenArea>::~CHBList();
template <> CHBList<CGMapScreenArea> &CHBList<CGMapScreenArea>::operator=(const CHBList<CGMapScreenArea> &other);
template <> CGMapScreenArea &CHBList<CGMapScreenArea>::operator[](int index);

inline int hasOption(unsigned options, int index)
{
    return options >> index & 1;
}

struct CGMapRouteVisibility {
    CGMapRouteVisibility();
    CGMapRouteVisibility(int type, int isVisible, int isZoomable);
    CGMapRouteVisibility &operator=(const CGMapRouteVisibility &other) __asm__("FUN_08d66a12");

    int m_type;
    int m_isVisible;
    int m_isZoomable;
};

struct CGMapViewEvent {
    const CGMapUpdateEvent &update() const { return m_update; }

    int m_reserved[5];
    CGMapUpdateEvent m_update;
};

struct CGMapRect : CGMapArea {
    CGMapRect();
};

int operator!=(const CGMapRect &rect, const CGMapArea &area) __asm__("FUN_080bc200");
CHBInputStream &operator>>(CHBInputStream &stream, CGMapArea &area) __asm__("FUN_08d664f8");
CHBInputStream &operator>>(CHBInputStream &stream, CGMapRect &rect) __asm__("FUN_08d322cc");

struct CGMapViewInfo {
    CGMapViewInfo(const int &language, const CHBString &name);
    ~CGMapViewInfo();
    CGMapViewInfo &operator=(const CGMapViewInfo &other) __asm__("FUN_0810fa80");

    const CHBString &name() const { return m_name; }

    int m_language;
    CHBString m_name;
};

struct CGMapRouteDescriptor {
    CGMapRouteDescriptor();
    CGMapRouteDescriptor(const CGMapRouteDescriptor &other);
    ~CGMapRouteDescriptor();
    CGMapRouteDescriptor &operator=(const CGMapRouteDescriptor &other) __asm__("FUN_08d66140");
    int isZoomable() const __asm__("FUN_08d66130");

    char p0[44];
};

struct CGMapSelectedView {
    int m_type;
    int m_view;
};

struct CGMapViewCamera {
    CGMapViewCamera();
    CGMapCamera toCamera() const __asm__("FUN_08d66760");

    CNavGeoPosition m_position;
    short m_rotation;
    float m_scale;
};

struct CGMapTrafficArea {
    CGMapTrafficArea();
    ~CGMapTrafficArea();
    CGMapTrafficArea &operator=(const CGMapTrafficArea &other) __asm__("FUN_08d65c50");

    int m_isAvailable;
    int m_id;
    CNavGeoPosition m_first;
    CNavGeoPosition m_last;
    int m_type;
};

class CGMapTrafficCtrl {
public:
    virtual void slot0();
    virtual CGMapTrafficArea area();
    virtual void setListener(CGMapEventListener *listener);
};

int indexOf(const CHBList<CGMapObjectFlag> &flags, const CGMapObjectFlag &flag) __asm__("FUN_0811421c");

struct CGMapRouteStyle {
    const int &type() const { return m_type; }
    const int &dayStyle() const { return m_dayStyle; }
    const int &nightStyle() const { return m_nightStyle; }

    int m_type;
    int m_dayStyle;
    int m_nightStyle;

    CGMapRouteStyle &operator=(const CGMapRouteStyle &other) __asm__("FUN_08d66f84");
};

template <> CGMapRouteStyle &CHBList<CGMapRouteStyle>::operator[](int index);
template <> const CGMapRouteStyle &CHBList<CGMapRouteStyle>::operator[](int index) const;
template <> CGMapViewInfo &CHBList<CGMapViewInfo>::operator[](int index);
template <> const float &CHBList<float>::operator[](int index) const;
template <> CGMapRouteVisibility &CHBList<CGMapRouteVisibility>::operator[](int index);
template <> const CGMapRouteVisibility &CHBList<CGMapRouteVisibility>::operator[](int index) const;
template <> void CHBList<CGMapRouteVisibility>::remove(int first, int last);
template <> void CHBList<CGMapRouteVisibility>::insert(int index, int count, const CGMapRouteVisibility *values);
template <> CHBList<CGMapViewInfo>::CHBList();
template <> CHBList<CGMapRestrictionInfo>::CHBList();
template <> void CHBList<CGMapViewInfo>::append(const CGMapViewInfo &value);
template <> void CHBList<int>::append(const int &value);
template <> void CHBList<CGMapScreenArea>::append(const CGMapScreenArea &value);
template <> CHBList<CGMapRouteVisibility>::CHBList(int capacity);
template <> CHBList<CGMapObjectInfo>::CHBList();
template <> CHBList<CGMapObjectInfo>::~CHBList();
template <> void CHBList<CGMapObjectInfo>::append(const CGMapObjectInfo &value);
template <> CHBList<CGMapRouteVisibility>::CHBList();
template <> CHBList<CGMapRouteVisibility>::~CHBList();
template <> void CHBList<CGMapRouteVisibility>::append(const CGMapRouteVisibility &value);
template <> const CGMapRouteDescriptor &CHBList<CGMapRouteDescriptor>::operator[](int index) const;
template <> CHBList<int>::CHBList();
template <> void CHBList<CGMapRouteRange>::clear();
template <> CHBList<int>::~CHBList();
template <> CHBList<int> &CHBList<int>::operator=(const CHBList<int> &other);
template <> int &CHBList<int>::operator[](int index);
template <> CGMapViewConfiguration *&CHBList<CGMapViewConfiguration *>::operator[](int index);
template <> float &CHBList<float>::operator[](int index);

class CGMapScaleProxy {
public:
    void setEnabled(int isEnabled) __asm__("FUN_08d223dc");
    int requestDistance(const char *client, const CGMapPoint &position, long long time) __asm__("FUN_08d22414");
};

class CGMapScaleSource {
public:
    void setListener(int isEnabled) __asm__("FUN_08121aac");
    void requestDistance(const long long &time, const CNavPosition &position) __asm__("FUN_08121b0c");
    CGMapWindowInfo windowInfo() const { return ((const CGMap2DWindow *)((const char *)this + 16))->info(); }
    CGMapScaleInfo scaleInfo() const __asm__("FUN_0810f68c");

private:
    char p0[56];
    int m_isEnabled;
    char p60[48];
    char m_client[16];
    CGMapScaleProxy *m_proxy;
};

class CGMapViewObserver {
public:
    virtual void setMapViewCount(signed char count);
    virtual void viewChanged(int instance, const CGMapWindowInfo &window, const CGMapCameraState &camera);
    virtual void objectFlagsChanged(const CHBList<CGMapObjectFlag> &flags);
    virtual void selectedViewChanged(const int &view);
    virtual void restoreView(int instance, CGMapWindowInfo &window, CGMapCameraState &camera);
    virtual void restoreObjectFlags(CHBList<CGMapObjectFlag> &flags);
    virtual void restoreSelectedView(int &view);
    virtual void update();
    virtual void setListener(CGMapEventListener *listener);
};

class CGMapPosInfoCollector;
struct CGMapObjectSelection;

void collectObjects(CGMapPosInfoCollector *collector, const CGMapObjectSelection &selected, const CGMapObjectSelection &nearby) __asm__("FUN_08120608");

struct CHBTimerEvent {
    int m_data[5];
    int m_timerId;
};

class CHBTimer;

int timerOwns(int id, const CHBTimer *timer) __asm__("FUN_080949b0");

class CHBTimerListener;

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    int isRunning() const { return m_id != 0; }
    void start(int interval, int count) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");

    char m_data[12];
    int m_id;
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void processTimerEvent(const CHBTimerEvent &event) = 0;

private:
    int m_data[3];
};

struct CGMapManeuverView {
    CGMapManeuverView(const int &type, const int &view);
    ~CGMapManeuverView();

    int m_type;
    int m_view;
};

template <> void CHBList<CGMapManeuverView>::append(const CGMapManeuverView &value);

struct CGMapManeuverViews {
    CGMapManeuverViews();
    ~CGMapManeuverViews();

    unsigned char m_id;
    int m_intersectionType;
    unsigned char m_intersectionId;
    int m_intersectionDistance;
    int m_intersectionLongitude;
    int m_isJunctionValid;
    int m_isJunctionVisible;
    int m_junctionLatitude;
    int m_junctionAngle;
    int m_isJunctionEnabled;
    int m_40;
    CGMapManeuverInfo m_maneuver;
    CHBList<CGMapManeuverView> m_views;
};

class CGMapViewerApp;

typedef int (CGMapViewerApp::*CGMapCommandHandler)(CHBMemoryStream &arguments);

struct CGMapCommand {
    CGMapCommand(int type, int instance, int id, CGMapCommandHandler handler, const CHBMemoryStream &arguments);
    ~CGMapCommand();

    int m_type;
    int m_instance;
    int m_id;
    CGMapCommandHandler m_handler;
    CHBMemoryStream m_arguments;
};

template <> CGMapCommand &CHBList<CGMapCommand>::operator[](int index);
template <> void CHBList<CGMapCommand>::remove(int first, int last);

class CGMapCommandQueue : public CHBTimerListener {
public:
    CGMapCommandQueue(CGMapViewerApp *app, int timeout);
    virtual ~CGMapCommandQueue();
    virtual void processTimerEvent(const CHBTimerEvent &event) __asm__("FUN_0811e420");

    void run() __asm__("FUN_0811a7e4");
    void processEvent(int type, int instance, int id) __asm__("FUN_0811a8c4");
    void append(const CGMapCommand &command) __asm__("FUN_0811aba8");
    void clear() __asm__("FUN_081138c8");
    void startTimer(int interval) __asm__("FUN_081138e8");
    CHBMemoryStream arguments(const CGMapCommandHandler &handler, int &index) __asm__("FUN_081146ec");
    void setArguments(const int &index, const CHBMemoryStream &arguments) __asm__("FUN_08114780");

private:
    void execute();

    CGMapViewerApp *m_app;
    CHBTimer m_timer;
    CHBList<CGMapCommand> m_commands;
    int m_timeout;
    int m_isSuspended;
};

struct CGMapAllObjectFlags : CHBList<CGMapObjectFlag> {
    CGMapAllObjectFlags();
    ~CGMapAllObjectFlags();
};

struct CGMapPosInfoCollectorPart {
    CGMapPosInfoCollectorPart();
    ~CGMapPosInfoCollectorPart();
    void setListener(CGMapEventListener *listener) { m_listener = listener; }

    char m_data0[24];
    CGMapEventListener *m_listener;
    char m_data28[356];
};

struct CGMapScrollState {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
};

struct CGMapViewerSettings {
    int m_selectedView;
    float m_maximumScale;
    int m_isAutoZoomEnabled;
    int m_isManoeuverZoomEnabled;
    int m_isRouteInfoAvailable;
    int m_isMapConfigured;
    int m_updateInterval;
};

class CGMapViewerConfigurator {
public:
    virtual CHBList<CGMapViewConfiguration *> *views() = 0;
    virtual CGNavPosition *position() = 0;
    virtual CGMapTrafficCtrl *trafficCtrl() = 0;
    virtual CGMapViewObserver *observer() = 0;
    virtual CGMapViewerSettings settings() = 0;
    virtual CHBList<float> scales() = 0;
    virtual CMapTypeZoomList dayZooms() = 0;
    virtual CMapTypeZoomList nightZooms() = 0;
    virtual CMapTypeScalesList typeScales() = 0;
    virtual CHBList<CGMapRouteStyle> routeStyles() = 0;
    virtual CHBList<CGMapObjectFlag> objectFlags() = 0;
};

class CGNavMapAppStub {
public:
    CGNavMapAppStub();
    virtual ~CGNavMapAppStub();

    void setMapReady(int isReady) __asm__("FUN_08168288");
    void setMapViewInfos(const CHBList<CGMapViewInfo> &infos) __asm__("FUN_08168170");
    void setMapVisibleViews(const CHBList<int> &views) __asm__("FUN_08168110");
    void setMapFrozenViews(const CHBList<int> &views) __asm__("FUN_081680e0");
    void setMapScreenAreas(const CHBList<CGMapScreenArea> &areas) __asm__("FUN_08168140");
    void setMapCenterPoint(const CGMapPoint &center) __asm__("FUN_08167e88");
    void setMapScaleTable(const CHBList<float> &scales) __asm__("FUN_08167fc0");
    void setMapManoeuverZoomState(int isEnabled) __asm__("FUN_08167c78");
    void setMapScaleFixed(int isFixed) __asm__("FUN_08167f08");
    void setMapAutoZoomState(int isEnabled) __asm__("FUN_08167d74");
    void setMapZoomListMode(const int &mode) __asm__("FUN_08167be4");
    void setMapRotation(int isRotated) __asm__("FUN_08167e10");
    void setMapRecommendedScale(float scale) __asm__("FUN_08167b94");
    void setMapRouteState(int state) __asm__("FUN_08167a58");
    void setMapSelectionStyles(const CHBList<CGMapRouteStyle> &styles) __asm__("FUN_081679f8");
    void setMapObjectFlags(const CHBList<CGMapObjectFlag> &flags) __asm__("FUN_081682c4");

    char p4[104];
    int m_areViewsReady;
    char p112[32];
    CHBList<CGMapScreenArea> m_screenAreas;
    CHBList<int> m_visibilities;
    CHBList<int> m_frozenViews;
    char p204[8];
    int m_isRouteHidden;
    char p216[68];
    CHBList<CGMapObjectFlag> m_defaultObjectFlags;
    char p304[308];
    int m_zoomListMode;
    char p616[276];
};

class CGNavRTXBase {
public:
    virtual ~CGNavRTXBase();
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
    int m_data[4];
};
class CSGNavRTXStub {
public:
    virtual ~CSGNavRTXStub();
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
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    int m_data[251];
};
class CGNavAppListener {
public:
    virtual ~CGNavAppListener();
    virtual void slot2();
    int m_data[3];
};
class CGNavComponent {
public:
    virtual ~CGNavComponent();
    int m_data[3];
};

struct CGNavRTXHandler {
    void connect(void (*handler)(CGMapViewerApp *app), CGMapViewerApp *app) __asm__("FUN_0810f7a8");
    void connectCards(void (*handler)(CGMapViewerApp *app), CGMapViewerApp *app) __asm__("FUN_0810f7cc");
    void connectRanges(void (*handler)(CGMapViewerApp *app), CGMapViewerApp *app) __asm__("FUN_0810f7ba");
    void (*m_handler)(CGMapViewerApp *app);
    CGMapViewerApp *m_app;
};

class CGNavRTX : public CGNavRTXBase, public CSGNavRTXStub, public CGNavAppListener, public CGNavComponent {
public:
    CGNavRTX();
    virtual ~CGNavRTX();

    CGNavRTXHandler m_routeHandler;
    CGNavRTXHandler m_cardHandler;
    CGNavRTXHandler m_rangeHandler;
    char p1084[2300];
};

class CGMapEventListener {
public:
    CGMapEventListener();
    virtual ~CGMapEventListener();
    virtual void processEvent(const CHBEventBase &event);
    void initialize() __asm__("FUN_0810f754");
    int m_data[3];
};

class CGMapViewerApp : public CGNavMapAppStub, public CGNavRTX, public CGMapEventListener, public CHBTimerListener {
public:
    CGMapViewerApp(CGMapViewerConfigurator *configurator);
    CGMapViewerApp *self() __asm__("FUN_0810f710");
    virtual ~CGMapViewerApp();
    virtual void slot2();
    virtual void slot3();
    virtual void setReady(int isReady);
    virtual void setActiveView(unsigned char view);
    virtual void setLanguage(const int &language);
    virtual void setDayView(int isDayView);
    virtual void setViewInfos(const CHBList<CGMapViewInfo> &infos);
    virtual void setScreenAreas(const CHBList<CGMapScreenArea> &areas);
    virtual void setVisibleViews(const CHBList<int> &views);
    virtual void setFrozenViews(const CHBList<int> &views);
    virtual void setMetricSystem(const int &metricSystem);
    virtual void slot13();
    virtual void setViewMode(const int &mode);
    virtual void setCenterPosition(const CNavPosition &position);
    virtual void setScaleTable(const CHBList<float> &scales);
    virtual void setScaleIndex(int index);
    virtual void setZoomState(const int &state);
    virtual void setScaleFixed(int isFixed);
    virtual void setHotPoint(const CGMapPoint &hotPoint);
    virtual void setCenterPoint(const CGMapPoint &center);
    virtual void setTilt(unsigned short tilt);
    virtual void slot23();
    virtual void setObjectFlags(const CHBList<CGMapObjectFlag> &flags);
    virtual void setSelectedObject(const CGMapObjectInfo &object);
    virtual void setAutoZoomState(int isEnabled);
    virtual void slot27();
    virtual void slot28();
    virtual void setManoeuverZoomState(int isEnabled);
    virtual void setManeuverViews(const CGMapManeuverViews &views);
    virtual void slot31();
    virtual void setZoomListMode(const int &mode);
    virtual void setRecommendedScale(float scale);
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void setAvailableRoutes(const CHBList<int> &routes);
    virtual void setSelectionStyles(const CHBList<CGMapRouteStyle> &styles);
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void slot57();
    virtual void slot58();
    virtual void slot59();
    virtual void requestSetViewport(const CNavLocation &first, const CNavLocation &second, const int &minimumScale) __asm__("FUN_0811c0c4");
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual void slot64();
    virtual void slot65();
    virtual void slot66();
    virtual void slot67();
    virtual void slot68();
    virtual void requestSelectObject(const CGMapPoint &point, const int &diameter, const int &flags) __asm__("FUN_0811b4dc");
    virtual void slot70();
    virtual void slot71();
    virtual void slot72();
    virtual void slot73();
    virtual void slot74();
    virtual void slot75();
    virtual void slot76();
    virtual void slot77();
    virtual void slot78();
    virtual void slot79();
    virtual void slot80();
    virtual void slot81();
    virtual void slot82();
    virtual void slot83();
    virtual void slot84();
    virtual void slot85();
    virtual void slot86();
    virtual void slot87();
    virtual void slot88();
    virtual void slot89();
    virtual void slot90();
    virtual void slot91();
    virtual void slot92();
    virtual void slot93();
    virtual void requestAutoZoom(const int &isEnabled) __asm__("FUN_081108e0");
    virtual void slot95();
    virtual void requestManoeuverZoom(const int &isEnabled) __asm__("FUN_08110998");
    virtual void slot97();
    virtual void slot98();
    virtual void slot99();
    virtual void slot100();
    virtual void slot101();
    virtual void slot102();
    virtual void requestRoutes(const CHBList<CGMapRouteVisibility> &routes, const int &additionalInfo, const int &isAutoZoom);
    virtual void slot104();
    virtual void slot105();
    virtual void slot106();
    virtual void announceLocations(const CNavLocation &location, const CNavLocation &destination);
    virtual void announceObjects(const CHBList<CGMapObjectInfo> &objects);
    virtual void announceRoute(const int &routeId);
    virtual void announcePersonalDestinations(const CHBList<unsigned> &ids);
    virtual void announceScale(const CGMapScaleInfo &scale, const float &value);
    virtual void slot112();
    virtual void slot113();
    virtual void slot114();

    int centerOnSelection(CHBMemoryStream &stream) __asm__("FUN_08110dbc");
    int moveCameraToPosition(CHBMemoryStream &stream) __asm__("FUN_08110e60");
    int selectNearPoint(CHBMemoryStream &stream) __asm__("FUN_08110f10");
    int selectObjectsNearPoint(CHBMemoryStream &stream) __asm__("FUN_08110f68");
    int selectAtPoint(CHBMemoryStream &stream) __asm__("FUN_08110fc0");
    int showPosition(CHBMemoryStream &stream) __asm__("FUN_0811103c");
    int setViewportToPositions(CHBMemoryStream &stream) __asm__("FUN_081110d8");
    int setScrolling(CHBMemoryStream &stream) __asm__("FUN_081112e4");
    int startTimer(CHBMemoryStream &stream) __asm__("FUN_08111370");
    int drag(CHBMemoryStream &stream) __asm__("FUN_081113e4");
    int setTime(CHBMemoryStream &stream) __asm__("FUN_08111454");
    int scrollToSelection(CHBMemoryStream &stream) __asm__("FUN_081114a8");
    int requestDistance(CHBMemoryStream &stream) __asm__("FUN_081115e8");
    int requestScale(CHBMemoryStream &stream) __asm__("FUN_0811169c");
    int requestRoute(CHBMemoryStream &stream) __asm__("FUN_0811183c");
    int collectPositionInfo(CHBMemoryStream &stream) __asm__("FUN_081118a0");
    int requestLocations(CHBMemoryStream &stream) __asm__("FUN_081123f4");
    int setWindow(CHBMemoryStream &stream) __asm__("FUN_081148cc");
    void requestDistance(const long long &time, const CNavPosition &position) __asm__("FUN_0811abc8");
    void requestShowTrafficMessage(const int &id, const int &type, const short &direction, const int &mode) __asm__("FUN_0811acf0");
    void requestObjectInfo(const CGMapPoint &point, const unsigned char &radius, const unsigned &request, const int &language) __asm__("FUN_0811b738");
    void requestSetMode(const int &mode) __asm__("FUN_0811c6a0");
    void requestSetScreenViewport(const unsigned char &view, const CGMapScreenArea &area, const CGMapScreenPoint &size) __asm__("FUN_0811c8c0");
    void requestDrag(const CGMapPoint &point, const unsigned short &distance) __asm__("FUN_0811ae68");
    void requestSelectPOIContainer(const unsigned char &command, const long long &time) __asm__("FUN_0811afcc");
    void requestPreviousPOI() __asm__("FUN_0811b144");
    void requestNextPOI() __asm__("FUN_0811b310");
    void requestLocationDescription(const CGMapPoint &point) __asm__("FUN_0811bedc");
    void requestZoomToRoute(const CNavLocation &location) __asm__("FUN_0811c4dc");
    void requestSetLocation(const CNavLocation &location, const int &scaleIndex, const short &rotation) __asm__("FUN_0811bc4c");
    void requestSelectPOI(const CGMapPoint &point, const int &diameter, const int &isContainer, const int &isExtended) __asm__("FUN_08110214");
    void updateRecommendedScale(unsigned id) __asm__("FUN_08111e60");
    void updateCameraState() __asm__("FUN_08111f20");
    void updateObserver() __asm__("FUN_081134a4");
    void requestScroll(const int &angle, const CNavGeoPosition &position) __asm__("FUN_0811033c");
    void requestSelectView(const unsigned char &view) __asm__("FUN_08112f00");
    void requestMetricSystem(const int &metricSystem) __asm__("FUN_08112ff8");
    void requestNightView() __asm__("FUN_0811316c");
    void requestDayView() __asm__("FUN_081132b0");
    void requestFreeze(const unsigned char &view, const int &isFrozen) __asm__("FUN_081133f4");
    void requestHighlight(const unsigned char &view, const unsigned char &highlight) __asm__("FUN_08113cc4");
    void requestScales(const CHBList<float> &scales) __asm__("FUN_08115308");
    void requestRouteVisibility(const CHBList<CGMapRouteVisibility> &routes, const int &additionalInfo, const int &isAutoZoom) __asm__("FUN_08118e78");
    void requestSetModeEx(const int &mode) __asm__("FUN_081191d4");
    void requestRouteDescriptors(const CHBList<CGMapRouteDescriptor> &descriptors) __asm__("FUN_08118fa8");
    void updateRouteDescriptor(CGMapRouteDescriptor descriptor) __asm__("FUN_08118f28");
    void processTimerEvent(const CHBTimerEvent &event) __asm__("FUN_0811d850");
    int isManeuverShown(const CGMapManeuverInfo &maneuver) __asm__("FUN_0810f8d0");
    void updateManeuverViews(int isHidden) __asm__("FUN_0811cdbc");
    int announceSelection(CHBMemoryStream &stream) __asm__("FUN_0811db88");
    int announceDestination(CHBMemoryStream &stream) __asm__("FUN_0811dc90");
    void assignViewControllers() __asm__("FUN_08112bcc");
    void configureViews() __asm__("FUN_08116f00");
    void requestRouteStyles(const CHBList<CGMapRouteStyle> &styles) __asm__("FUN_08113ef0");
    void requestLanguage(const int &language) __asm__("FUN_08113da4");
    int showTrafficArea(CHBMemoryStream &stream) __asm__("FUN_08113a14");
    void requestSelectManoeuverView(const CGMapSelectedView &view, const int &isShown) __asm__("FUN_08112ce4");
    void requestScrollAlongRoute(const int &distance, const signed char &start, const int &direction, const int &speed) __asm__("FUN_081105a8");
    void requestVisible(const unsigned char &view, const int &isVisible) __asm__("FUN_08115404");
    void requestObjectFlags(const CHBList<CGMapObjectFlag> &flags) __asm__("FUN_08115d14");
    void requestAllObjectFlags(const CHBList<CGMapObjectFlag> &flags) __asm__("FUN_08116000");
    int updateScreenArea(CHBMemoryStream &stream) __asm__("FUN_0811699c");
    int addViewportPosition(CHBMemoryStream &stream) __asm__("FUN_081147c4");
    int appendRange(const CGMapRouteRange &range, CHBList<CGMapFeature> *features) __asm__("FUN_0811765c");
    int appendRanges(const CHBList<CGMapRouteRange> &ranges, CHBList<CGMapFeature> *features) __asm__("FUN_081176e4");
    void appendRoutes(const CHBList<CGMapFeatureInfo> &routes, CHBList<CGMapFeature> *features, const int &type, const int &color, const int &isZoomable) __asm__("FUN_08117d58");
    int appendCards(const CHBList<CGMapRouteCard> &cards, CHBList<CGMapFeature> *features) __asm__("FUN_08117870");
    void requestRouteCards(CHBList<CGMapRouteCard> &cards) __asm__("FUN_08117974");
    void requestRouteRanges(CHBList<CGMapRouteRange> &ranges) __asm__("FUN_08118000");
    void requestRouteRange(const CGMapRouteRange &range) __asm__("FUN_08118418");
    void updateRouteZoomability(int isZoomable) __asm__("FUN_08117df4");
    int styleIndex(int style, int isNight, int state) __asm__("FUN_081120d0");
    void handleAutoZoomCtrlEvents(int id) __asm__("FUN_08113bcc");
    void handleViewCtrlEvent(int view, int instance, int id) __asm__("FUN_0811d700");
    void processViewEvent(const CGMapViewEvent &event) __asm__("FUN_0811d79c");
    void handleRouteEvents(int id) __asm__("FUN_0811d674");
    void handleTrafficEvents(int id) __asm__("FUN_0811d5ec");
    void handleTimerEvents(int id) __asm__("FUN_0810f7de");
    void handleDCNavEvents(int id) __asm__("FUN_0811d1c8");
    void handleManoeuverZoomEvents(int id) __asm__("FUN_0810f80c");
    void handleDistanceEvents(int id) __asm__("FUN_08115e48");
    void handleEventMapInterface(int view, int instance, int id) __asm__("FUN_0811879c");
    void handleEventViewInterface(int view, int instance, int id) __asm__("FUN_08116ac4");
    void updateRouteVisibilityList(const CHBList<CGMapRouteVisibility> &routes, const int &additionalInfo) __asm__("FUN_08118d4c");
    void queue(const CGMapCommand &command) { m_commands.append(command); }
    void showInView(const CGMapPosition &position, int isAnimated) { m_mapCtrl->showPosition(position, isAnimated); }
    void moveCamera(const CGMapPosition &center, const int &scaleIndex, const short &rotation) { m_mapCtrl->moveCamera(center, scaleIndex, rotation); }
    const int &areViewsReady() const { return m_areViewsReady; }
    int requestPoiPosition(CHBMemoryStream &stream) __asm__("FUN_08114a18");
    int requestPoiDetails(CHBMemoryStream &stream) __asm__("FUN_08114b44");
    int requestSelectedPosition(CHBMemoryStream &stream) __asm__("FUN_08114cfc");
    int updateSelectedPoi(CHBMemoryStream &stream) __asm__("FUN_08114468");
    CHBList<unsigned> updatePersonalDestList(const unsigned &mode, const CHBList<CGMapRestrictionInfo> &infos) __asm__("FUN_0811987c");
    void requestPersonalDestList(const unsigned &mode, const CHBList<CGMapRestrictionInfo> &infos) __asm__("FUN_08119a4c");
    void handleRouteUpdate() __asm__("FUN_0810fe18");
    void updateRoutes(int isForced) __asm__("FUN_08118530");

    CHBList<CGMapViewConfiguration *> *m_views;
    CGMap2DCamera *m_camera;
    int m_activeViewType;
    int m_activeView;
    CHBList<CGMapViewInfo> m_viewInfos;
    CGMap2DCtrl *m_mapCtrl;
    CGMapRgsCtrl *m_rgsCtrl;
    CGISZoomCtrl *m_zoomCtrl;
    CGMapJctCtrl *m_jctCtrl;
    CGMapCompassCtrl *m_compassCtrl;
    CGMapScaleSource *m_scaleSource;
    CGMapWindowInfo m_windowInfo;
    CGMapCameraState m_cameraState;
    CGMapPickedObjects m_pickedObjects;
    CHBList<CGMapObjectFlag> m_objectFlags;
    CGMapViewerSettings m_settings;
    CGNavPosition *m_position;
    CGMapTrafficCtrl *m_trafficCtrl;
    CGAutoZoomCtrl m_autoZoomCtrl;
    CGManoeuverZoomCtrl m_manoeuverZoomCtrl;
    CGMapViewObserver *m_observer;
    CGMapPosInfoCollector *posInfoCollector() { return (CGMapPosInfoCollector *)&m_posInfoCollector; }
    CGMapPosInfoCollectorPart m_posInfoCollector;
    CHBList<float> m_scales;
    CHBList<CGMapRestrictionInfo> m_personalDestinations;
    int m_expectedViews;
    int m_readyViews;
    int m_isScrollRequested;
    CGMapScrollState m_scrollState;
    CGMapCommandQueue m_commands;
    CHBTimer m_timer;
    CHBTimer m_routeTimer;
    CHBTimer m_updateTimer;
    int m_isRoutePending;
    int m_isUpdatePending;
    CHBList<CGMapRouteVisibility> m_routeVisibilities;
    CHBList<CGMapRouteCard> m_routeCards;
    CHBList<CGMapRouteRange> m_routeRanges;
    int m_isRouteZoomable;
    char p6024[4];
    CHBList<CGMapRouteStyle> m_routeStyles;
    int m_guidanceState;
    int m_distanceState;
    CGMapManeuverInfo m_maneuver;
    unsigned m_lastDestinationId;
};

#endif
