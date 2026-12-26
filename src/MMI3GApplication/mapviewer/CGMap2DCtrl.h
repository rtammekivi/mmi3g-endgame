#ifndef CGMAP2DCTRL_H
#define CGMAP2DCTRL_H
#pragma interface

#include "CGMapViewCtrl.h"

struct CNavPosition;

struct CGMapPosition {
    double m_x;
    double m_y;

    CGMapPosition() {}
#ifdef CGMAPPOSITION_MEMBER_COPY
    CGMapPosition(const CGMapPosition &other) : m_x(other.m_x), m_y(other.m_y) {}
#endif
    CGMapPosition &operator*=(double factor)
    {
        m_x *= factor;
        m_y *= factor;
        return *this;
    }
    void move(double x, double y)
    {
        m_x += x;
        m_y += y;
    }
    void moveX(double x) { m_x += x; }
    void moveY(double y) { m_y += y; }
    void setX(double x) { m_x = x; }
    void setY(double y) { m_y = y; }
    double x() const { return m_x; }
    double y() const { return m_y; }
    CGMapPosition(double x, double y) : m_x(x), m_y(y) {}
    CGMapPosition operator+(const CGMapPosition &other) const { return CGMapPosition(m_x + other.m_x, m_y + other.m_y); }
    CGMapPosition operator-(const CGMapPosition &other) const { return CGMapPosition(m_x - other.m_x, m_y - other.m_y); }
    int operator!=(const CGMapPosition &other) const { return m_x != other.m_x || m_y != other.m_y; }
    CGMapPosition &operator=(const CGMapPosition &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }
};

struct CNavGeoPosition;

struct CGMapGeoPosition {
    int m_longitude;
    int m_latitude;

    CGMapGeoPosition();
    CGMapGeoPosition(const CGMapPosition &position);
    CGMapGeoPosition(const CGMapGeoPosition &other);
    CGMapGeoPosition(const CNavPosition &position);
    CGMapGeoPosition &assign(const CGMapGeoPosition &other) __asm__("FUN_08d66640");
    void set(const int &longitude, const int &latitude)
    {
        m_longitude = longitude;
        m_latitude = latitude;
    }
    CGMapPosition toPosition() const __asm__("FUN_08d665e4");
    CNavGeoPosition toNavPosition() const __asm__("FUN_08d665bc");
    CGMapGeoPosition &operator=(const CGMapGeoPosition &other) __asm__("FUN_08d66378");
};

struct CGMapCamera {
    CGMapPosition m_center;
    CGMapPoint m_offset;
    short m_rotation;
    float m_scale;

    CGMapCamera();
    CGMapCamera(const CGMapCamera &other) __asm__("FUN_08d30ae8");
    ~CGMapCamera() __asm__("FUN_0810f6c2");
    CGMapCamera &operator=(const CGMapCamera &other) __asm__("FUN_08d30b2a");
};

struct CGMapSelection {
    CGMapGeoPosition m_position;
    char p8[120];

    CGMapSelection &operator=(const CGMapSelection &other) __asm__("FUN_08d32858");
};

struct CGMapPick {
    int m_highlightedId;
    CGMapSelection m_pressed;
};

struct CGMapStatus {
    char p0[52];

    CGMapStatus &operator=(const CGMapStatus &other) __asm__("FUN_08123e94");
};

struct CGMapScrollSize {
    unsigned short m_width;
    unsigned short m_height;

    CGMapScrollSize &operator=(const CGMapScrollSize &other) __asm__("FUN_08d672c2");
};

struct CGMapScrollSettings {
    unsigned short m_step;
    unsigned short m_interval;
    double m_acceleration;
    double m_speed;

    CGMapScrollSettings &operator=(const CGMapScrollSettings &other) __asm__("FUN_08d6731c");
};

struct CGMapHighlight {
    int m_id;
    int m_type;
    int m_state;

    CGMapHighlight() __asm__("FUN_08d66ab4");
    CGMapHighlight &operator=(const CGMapHighlight &other) __asm__("FUN_08d66aca");
};

struct CGMapFeature;
struct CGMapObjectFlag;
struct CGMapObjectState;
struct CGMapRestriction;
struct CGMapRestrictionInfo;
struct CGMapFeatureInfo;

struct CGMapDragArea {
    int m_type;
    int m_left;
    int m_top;
    int m_right;
    int m_bottom;

    CGMapDragArea() : m_left(0), m_top(0) {}
};

class CGMap2DClient;
struct CGMap2DRequest;
struct CGMapObjectFilter;

class CGMap2DProxy {
public:
    const float &scale() const { return m_scale; }
    const short &rotation() const { return m_rotation; }
    const int &visibility() const { return m_visibility; }
    const int &zoomState() const { return m_zoomState; }
    const int &windowZoomState() const { return m_windowZoomState; }
    const CGMapPosition &center() const { return m_center; }

    char p0[16];
    int m_sequence;
    char p20[80];
    float m_scale;
    short m_rotation;
    int m_viewMode;
    int m_visibility;
    int m_zoomState;
    int m_windowZoomState;
    CGMapPosition m_center;
    char p140[36];
    CGMapSelection m_selection;
    char p304[36];
    CGMapStatus m_status;
    char p392[280];
    CGMapSelection m_pressed;
    CGMapSelection m_released;
    CGMapPosition m_dragPosition;
    CGMapCamera m_camera;
    char p976[4];
    int m_language;

    void registerListener(unsigned id, CGMap2DClient *client) __asm__("FUN_08d2ae64");
    void setViewMode(const int &mode) __asm__("FUN_08d2aef8");
    void setScale(float scale) __asm__("FUN_08d2af2c");
    void setZoomState(const int &state) __asm__("FUN_08d2afe0");
    void setEnabled(int isEnabled) __asm__("FUN_08d2b158");
    int showLayers(CGMap2DClient *client) __asm__("FUN_08d2b190");
    void zoom(unsigned short direction, unsigned short interval, unsigned short width, unsigned short step, double speed, double acceleration) __asm__("FUN_08d2b200");
    void scroll(const CGMapPosition &target, int angle, unsigned short height, unsigned short width, unsigned short interval, double speed, double acceleration) __asm__("FUN_08d2b3c8");
    void transform(const CGMapPosition &from, const CGMapPosition &to, int mode, int scale) __asm__("FUN_08d2b7c0");
    void setHotPoint(unsigned short x, unsigned short y) __asm__("FUN_08d2b5cc");
    void setLanguage(const int &language) __asm__("FUN_08d2b668");
    void setCenter(const CGMapPosition &position) __asm__("FUN_08d2b774");
    void highlight(const CGMapHighlight &highlight, int type, int state) __asm__("FUN_08d2b84c");
    void dragArea(const CGMapDragArea &area, int isActive) __asm__("FUN_08d2ba74");
    int selectAt(CGMap2DClient *client, int x, int y, int radius, int layers, int isExtended) __asm__("FUN_08d2bb60");
    void showObjectStates(const CHBList<CGMapObjectState> &states) __asm__("FUN_08d2c8e0");
    void showRestrictions(const CHBList<CGMapRestriction> &restrictions) __asm__("FUN_08d2c9fc");
    void setTilt(unsigned short tilt) __asm__("FUN_08d2bbd8");
    void setInsets(const CGMapPoint &first, const CGMapPoint &last) __asm__("FUN_08d2bc94");
    int moveCamera(CGMap2DClient *client, const CGMapCamera &camera) __asm__("FUN_08d2bda0");
    void scrollByDistance(const CGMapFeature &route, const int &start, int distance, int speed) __asm__("FUN_08d2b920");
    void scrollByDirection(const CGMapFeature &route, const int &start, int distance, int speed) __asm__("FUN_08d2b98c");
    void drag(int x, int y, int type, int state) __asm__("FUN_08d2be04");
    void showFeatures(const CHBList<CGMapFeature> &features, int id, int group, int priority) __asm__("FUN_08d2c924");
    void addFeatures(const CHBList<CGMapFeature> &features, int id, int group, int priority) __asm__("FUN_08d2c990");
    int hideLayers(CGMap2DClient *client) __asm__("FUN_08d2becc");
    void setScales(const CHBList<double> &scales) __asm__("FUN_08d2c66c");
    void scrollBy(const CGMapPoint &step, unsigned short interval) __asm__("FUN_08d2b018");
    void setCameraCenter(const CGMapPosition &center) __asm__("FUN_08d2b088");
    void scrollFrom(const CGMapPosition &start, int angle, unsigned short height, unsigned short width, unsigned short interval, double speed, double acceleration) __asm__("FUN_08d2b30c");
    void showPosition(const CGMapPosition &position, int isAnimated) __asm__("FUN_08d2b4cc");
    void rotate(short rotation, int interval) __asm__("FUN_08d2b524");
    void setObjectFilter(const int &mode, const CGMapObjectFilter &filter) __asm__("FUN_08d2c7b0");
    void setStyle(const int &style, int state) __asm__("FUN_08d2b6e8");
    void setRouteStyle(int type, int dayStyle, int nightStyle) __asm__("FUN_08d2b72c");
    void selectArea(int x, int y, int width, int height, int state) __asm__("FUN_08d2b8d0");
    int setViewport(CGMap2DClient *client, const CGMapArea &viewport) __asm__("FUN_08d2c0dc");
    void showLayer(const int &layer, int isActive) __asm__("FUN_08d2bad4");
    int setTime(CGMap2DClient *client, const long long &time) __asm__("FUN_08d2bc10");
    void showScreen(int id, int mode, const long long &range, int width, int height, int format, int colors, unsigned short quality) __asm__("FUN_08d2bd24");
    void scrollInDirection(unsigned short ticks, const CGMapPoint &step) __asm__("FUN_08d2bf14");
    void moveDragArea(const CGMapDragArea &area, int isActive) __asm__("FUN_08d2bf64");

private:
    CGMap2DRequest *newRequest(int code) __asm__("FUN_08d2aea4");
    void attach(unsigned responseId, int sequence, CGMap2DClient *client) __asm__("FUN_08094130");
    void post(CGMap2DRequest *request) __asm__("FUN_08093164");
};

struct CGMapWindowInfo {
    CGMapViewport m_viewport;
    int m_visibility;
    int m_zoomState;
    int m_isShown;
    int m_isEnabled;

    CGMapWindowInfo();
    ~CGMapWindowInfo();
    CGMapArea area() const { return m_viewport.m_window; }
    CGMapWindowInfo &operator=(const CGMapWindowInfo &other) __asm__("FUN_08d678c4");
    CGMapWindowInfo &operator=(const CGMapWindowState &state) __asm__("FUN_08d67f04");
};

class CGMap2DWindow {
public:
    CGMap2DWindow(CGMap2DProxy *proxy);
    virtual CGMapWindowInfo info() const;
    virtual ~CGMap2DWindow();

    const CGMapArea &window() const { return m_viewport.m_window; }
    const CGMapArea &visibleArea() const { return m_viewport.m_visibleArea; }

    CGMapViewport m_viewport;
    int m_visibility;
    int m_zoomState;
    int m_isShown;
    int m_isEnabled;
    int m_reserved;
};

class CGMap2DViewport {
public:
    CGMap2DViewport(CGMap2DProxy *proxy, CGMap2DClient *client);
    virtual void setViewport(const CGMapViewport &viewport) __asm__("FUN_08123278");
    virtual ~CGMap2DViewport();

    CGMapArea m_window;
    char p20[8];
};

class CGMap2DZoom {
public:
    CGMap2DZoom(CGMap2DProxy *proxy, CGMap2DClient *client);
    virtual void setZoomState(const int &state) __asm__("FUN_081232a8");
    virtual ~CGMap2DZoom();

    char p4[12];
};

struct CGMapCameraSettings {
    const CGMapPoint &center() const { return *(const CGMapPoint *)&m_position; }

    CGMapPoint m_hotPoint;
    int m_reserved[2];
    CGMapGeoPosition m_position;

    CGMapCameraSettings &operator=(const CGMapCameraSettings &other) __asm__("FUN_08d68554");
};

struct CGMapCameraState {
    const CHBList<int> &routes() const { return *(const CHBList<int> *)&m_status; }

    CGMapCameraSettings m_settings;
    CGMapCamera m_camera;
    int m_viewMode;
    int m_zoomState;
    int m_isScaleFixed;
    int m_language;
    char p72[32];
    int m_scaleIndex;
    int m_tilt;
    CGMapStatus m_status;

    CGMapCameraState();
    ~CGMapCameraState();
    CGMapCameraState &operator=(const CGMapCameraState &other) __asm__("FUN_08d68554");
};

struct CGMapPickedObjects {
    CGMapPosition m_position;
    int m_isSelected;
    int m_routeId;
    char m_selected[128];
    char m_nearby[140];
    int m_count;
    char p296[112];

    CGMapPickedObjects();
    CGMapGeoPosition position() const { return m_position; }
    ~CGMapPickedObjects();
    CGMapPickedObjects &operator=(const CGMapPickedObjects &other) __asm__("FUN_08d6723c");
};

class CGMap2DCamera {
public:
    CGMap2DCamera(CGMap2DProxy *proxy);
    virtual void setScaleTable(const CHBList<float> &scales);
    virtual void setCamera(const CGMapCamera &camera) = 0;
    virtual void transform(const CGMapPosition &from, const CGMapPosition &to, const int &mode, const int &scaleIndex);
    virtual void setCenter(const CGMapPosition &center) __asm__("FUN_0812324c");
    virtual void zoomIn();
    virtual void zoomOut();
    virtual void setScale(const float &scale, const int &index);
    virtual void setRotation(const short &rotation);
    virtual void setZoomState(const int &state);
    virtual void setEnabled(const int &isEnabled);
    virtual void startScrolling();
    virtual void stopScrolling();
    virtual void startRotation();
    virtual void stopRotation();
    virtual void cancelMovement();
    virtual void setScaleIndex(int index);
    virtual void setScales(const CHBList<float> &scales);
    virtual CGMapCameraState state() const;
    virtual CGMapPickedObjects pickedObjects() const;
    virtual int findScaleIndex(float scale);
    virtual ~CGMap2DCamera();

    void setScrollSettings(const CGMapScrollSettings &settings)
    {
        m_scrollSettings.m_step = settings.m_step;
        m_scrollSettings.m_interval = settings.m_interval;
        m_scrollSettings.m_acceleration = settings.m_acceleration;
        m_scrollSettings.m_speed = settings.m_speed;
    }

    CGMapCameraSettings m_settings;
    CGMapCamera m_camera;
    int m_viewMode;
    int m_zoomState;
    int m_isScaleFixed;
    int m_language;
    char p76[32];
    int m_scaleIndex;
    int m_tilt;
    CGMapStatus m_status;
    CGMapPosition m_dragPosition;
    int m_dragState;
    CGMapPick m_pick;
    CGMapSelection m_released;
    CGMapSelection m_selection;
    CGMapScrollSize m_scrollSize;
    CGMapScrollSettings m_scrollSettings;
    CHBList<float> m_scales;
    int m_isConfigured;
    CGMap2DProxy *m_proxy;
};

class CGMap2DClient {
public:
    CGMap2DClient();
    virtual ~CGMap2DClient();
    virtual void processEvent(const CHBEventBase &event) = 0;

    char p4[12];
};

struct CGMap2DSettings {
    ~CGMap2DSettings();

    CGMapViewport m_viewport;
    char p32[4];
    int m_isActive;
    char p40[4];
    int m_isDayView;
    CGMapCameraSettings m_camera;
    CGMapPosition m_center;
    char p88[16];
    int m_viewMode;
    char p108[8];
    int m_language;
    char p120[32];
    int m_scaleIndex;
    char p156[56];
    CGMapScrollSize m_scrollSize;
    CGMapScrollSettings m_scrollSettings;
};

class CGMap2DCtrl : public CGMapViewCtrl, public CGMap2DWindow, public CGMap2DViewport, public CGMap2DZoom, public CGMap2DCamera, public CGMap2DClient {
public:
    CGMap2DCtrl(CGMap2DProxy *proxy, unsigned char role, const CGMap2DSettings &settings);
    virtual ~CGMap2DCtrl();
    virtual void processEvent(const CHBEventBase &event);
    virtual void setCamera(const CGMapCamera &camera);

    CGMap2DZoom &zoomView() { return *this; }
    CGMap2DCtrl *self() __asm__("FUN_08122644");
    void setMaximumScale(const float &scale);
    using CGMap2DCamera::setCenter;
    void setCenter(const CGMapGeoPosition &position);
    void showLayers(int isShown);
    void setEnabled(int isEnabled);
    void setLanguage(const int &language);
    void scrollByDistance(const void *route, const void *start, const int &distance, const int &speed);
    void scrollByDirection(const void *route, const void *start, const int &distance, const int &speed);
    void showObjectStates(const CHBList<CGMapObjectFlag> &flags);
    void showRestrictions(const CHBList<CGMapRestrictionInfo> &infos);
    void drag(const CGMapPoint &position, const int &type, const int &state);
    void showFeatures(const CHBList<CGMapFeature> &features, const int &id, const int &group, const int &priority);
    void addFeatures(const CHBList<CGMapFeature> &features, const int &id, const int &group, const int &priority);
    void showFeatures(const CHBList<CGMapFeatureInfo> &infos, const int &id, const int &group, const int &priority, const int &index);
    void addFeatures(const CHBList<CGMapFeatureInfo> &infos, const int &type, const int &last, const int &first, const int &id, const int &group, const int &priority);
    unsigned layerFilter(unsigned layers);
    int hasLayer(unsigned layers, unsigned layer);
    void selectAt(int x, int y, int radius, unsigned layers);
    void setScrollSettings(const CGMapScrollSettings &settings);
    void showPosition(const CGMapPosition &position, int isAnimated) __asm__("FUN_08122df4");
    void setTime(const unsigned char &type, const long long &time) __asm__("FUN_081228d4");
    void zoom(unsigned short direction, int speed);
    void scroll(int angle, const CGMapPosition &target, const unsigned short &speed);
    void setHotPoint(const unsigned short &x, const unsigned short &y);
    CGMapDragArea dragArea() const;
    void setViewMode(const int &mode);
    void highlight(const CHBList<CGMapHighlight> &highlights);
    void moveCamera(const CGMapPosition &center, const int &scaleIndex, const short &rotation);
    void setVisibleArea(const CGMapArea &area);
    void applySettings(int isDeferred);
    void configure(const CGMapViewport &viewport, const CGMapCameraSettings &camera);

    CGMap2DProxy *m_proxy;
    int m_isRectPending;
    float m_maximumScale;
    int m_isDragging;
    int m_isMoving;
};

#endif
