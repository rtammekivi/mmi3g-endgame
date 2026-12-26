#ifndef CGMAPVIEWIMPL_H
#define CGMAPVIEWIMPL_H
#pragma interface

#include "CGMapView.h"

struct CMapPerspective {
    float m_angle;
    float m_tilt;
    float m_nearPlane;
    float m_farPlane;
    float m_range;
    float m_scale;

    CMapPerspective();
    CMapPerspective(float angle, float distance, float nearPlane, float farPlane, float range);
};

struct CGMapViewServerState {
    int isConnected() const { return m_isConnected; }

    int m_isConnected;
};

class CGMapAutoScroller {
public:
    virtual void reserved0(); virtual void reserved1(); virtual void reserved2();
    virtual void start(const CGMapPosition &direction, const unsigned &interval);
    virtual void stop();
    virtual void scroll(const CGMapPosition &direction, const double &angle, const double &distance, const int &interval);
    virtual int isActive();

    void start(const CGMapPoint &direction, const int &style) __asm__("FUN_08d21c44");
};

class CGMapCurveScroller {
public:
    virtual void reserved0(); virtual void reserved1(); virtual void reserved2();
    virtual void start(const double &angle, const unsigned short &interval, const unsigned short &automaticInterval, const double &curveFactor, const double &stepSize, const int &isRestart, const unsigned short &maximumSpeed);
    virtual void run();
    virtual void setDistance(const double &distance);
    virtual void stop();
    virtual void cancel();
    virtual int isActive();
};

class CGMapAutoRotator {
public:
    virtual void reserved0(); virtual void reserved1(); virtual void reserved2();
    virtual void start(const short &angle, const unsigned &interval);
    virtual void stop();
};

class CSGNavAppProxy;
struct CHBMessageEvent;

class CGMapSubject {
public:
    void setChanged() __asm__("FUN_08d20b58");
};

class CGMapCarFollower {
public:
    void start(int isVisible, int isAnimated) __asm__("FUN_0933fa3c");
    void stop() __asm__("FUN_0933e7a8");
    void setTestMode(int mode) __asm__("FUN_0926277c");
};

class CGMapTmcLayer {
public:
    int isEnabled() const __asm__("FUN_093496e0");
    void setEnabled(int isEnabled) __asm__("FUN_0934dadc");
    void readMessages(CHBString name) __asm__("FUN_0934fa04");
    void writeMessages(CHBString name) const __asm__("FUN_0934b43c");
    void setMessages(const CHBList<int> &ids) __asm__("FUN_0934da60");
};

class CGMapPerformanceDisplay {
public:
    void setVisible(int isVisible) __asm__("FUN_08d182b0");
};

class CGMapTestParameters {
public:
    const CHBList<int> &values() const __asm__("FUN_08d31848");
};

class CGMapRouteDemo {
public:
    void start(const void *route, int start, int distance, int isPassingCar) __asm__("FUN_0935e25c");
    void show(const void *route, int start, int distance, int speed, int isNorthUp) __asm__("FUN_0935e144");
};

class CGMapViewStub {
public:
    virtual void reserved0(); virtual void reserved1(); virtual void reserved2(); virtual void reserved3();
    virtual void scaleUpdated(float scale);
    virtual void rotationUpdated(short rotation);
    virtual void reserved6();
    virtual void updateServerState(int state);
    virtual void orientationUpdated(const int &orientation);
    virtual void enabledUpdated(int isEnabled);
    virtual void positionUpdated(const CGMapPosition &position);
    virtual void reserved11(); virtual void reserved12();
    virtual void markerStyleUpdated(int id);
    virtual void reserved14(); virtual void reserved15(); virtual void reserved16(); virtual void reserved17();
    virtual void changeMapMode(const int &mode); virtual void reserved19(); virtual void reserved20();
    virtual void changeCamera(const CGMapViewCamera &camera);
    virtual void changeOrientation(const int &orientation); virtual void reserved23(); virtual void reserved24(); virtual void reserved25();
    virtual void reserved26(); virtual void reserved27(); virtual void reserved28(); virtual void reserved29();
    virtual void reserved30(); virtual void reserved31(); virtual void reserved32(); virtual void reserved33();
    virtual void reserved34(); virtual void reserved35(); virtual void reserved36(); virtual void scrollToPosition(const CGMapPosition &position, const int &isSoft, const unsigned short &speed, const unsigned short &automaticInterval, const unsigned short &interval, const double &curveFactor, const double &stepSize);
    virtual void requestScrollTo(const CGMapPosition &position, const int &isSoft, const unsigned short &speed, const unsigned short &automaticInterval, const unsigned short &interval, const double &curveFactor, const double &stepSize); virtual void reserved39(); virtual void reserved40(); virtual void reserved41();
    virtual void reserved42(); virtual void reserved43(); virtual void reserved44(); virtual void reserved45();
    virtual void reserved46(); virtual void reserved47(); virtual void reserved48(); virtual void reserved49();
    virtual void reserved50(); virtual void reserved51(); virtual void reserved52(); virtual void reserved53();
    virtual void reserved54(); virtual void reserved55(); virtual void reserved56(); virtual void reserved57();
    virtual void reserved58(); virtual void reserved59(); virtual void reserved60(); virtual void reserved61();
    virtual void reserved62(); virtual void reserved63(); virtual void reserved64(); virtual void reserved65();
    virtual void reserved66(); virtual void reserved67(); virtual void reserved68(); virtual void reserved69();
    virtual void reserved70(); virtual void reserved71(); virtual void reserved72(); virtual void reserved73();
    virtual void reserved74(); virtual void reserved75(); virtual void reserved76(); virtual void reserved77();
    virtual void reserved78(); virtual void reserved79(); virtual void reserved80(); virtual void reserved81();
    virtual void reserved82(); virtual void reserved83(); virtual void reserved84(); virtual void reserved85();
    virtual void reserved86(); virtual void reserved87(); virtual void reserved88(); virtual void reserved89();
    virtual void reserved90(); virtual void reserved91();
    virtual void sendHidden(const CGMapViewCamera &camera);
    virtual void reserved93(); virtual void reserved94();
    virtual void sendTransition(const CGMapViewCamera &camera);
    virtual void sendCamera(const CGMapViewCamera &camera);
    virtual void reserved97(); virtual void reserved98(); virtual void reserved99();
    virtual void sendTheme(const int &theme);
    virtual void sendMapMode(const int &isSuccessful);

    int newRequest() __asm__("FUN_0806fb00");
    void resumeRequest(int handle) __asm__("FUN_0806f7f0");
    void stateChanged() __asm__("FUN_08d2916c");
    void sendScale(float scale) __asm__("FUN_08d2a6cc");
    void sendMapAvailable(int isAvailable) __asm__("FUN_08d2a618");
    void sendViewport(const CGMapPosition &position) __asm__("FUN_08d2a52c");

private:
    char m_reserved[116];

protected:
    CGMapViewServerState m_server;
    char m_reservedAttributes[536];
};

struct CGMapShape {
    int m_type;
    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
};

class CGMapViewImpl : public CGMapViewStub {
public:
    void requestSetPosition(const CGMapPosition &position) __asm__("FUN_08d3e29c");
    void requestSetMarkerPriority(int id, const int &priority) __asm__("FUN_08d3e56c");
    void requestClearRoutes() __asm__("FUN_08d3e5bc");
    void requestClearFlags() __asm__("FUN_08d3e5fc");
    void requestShowArea(const int &left, const int &top, const int &size, const int &margin) __asm__("FUN_08d3e6a4");
    void requestSetViewport(const CGMapArea &area) __asm__("FUN_08d3e83c");
    void requestShow() __asm__("FUN_08d3eb4c");
    void requestShowAnimated() __asm__("FUN_08d3ebd4");
    void requestCancelDrawing() __asm__("FUN_08d3ec74");
    void requestCamera() __asm__("FUN_08d3ecc0");
    void requestSetTheme(const int &theme) __asm__("FUN_08d3ed94");
    void requestSetMarkerPosition(int position) __asm__("FUN_08d3ef94");
    void requestSetPerspective(const CMapPerspective &perspective) __asm__("FUN_08d3f0b8");
    void requestTransition() __asm__("FUN_08d3f130");
    void requestSetStyle(const int &style) __asm__("FUN_08d3f228");
    void requestSetMarkerVisible(int id, const int &isVisible) __asm__("FUN_08d3f270");
    void requestHidePois(const int &id) __asm__("FUN_08d3f324");
    void requestHighlightMarker(int id, const int &state) __asm__("FUN_08d3f36c");
    int serverState() const __asm__("FUN_08d3f4bc");
    void checkServerState() __asm__("FUN_08d3f574");
    void scaleChanged(float scale) __asm__("FUN_08d3f6bc");
    void mapAvailable(int isAvailable) __asm__("FUN_08d3f7c4");
    void viewportChanged(const CGMapPosition &position) __asm__("FUN_08d3f8d8");
    void requestSetMarkerMode(int mode) __asm__("FUN_08d3fbf4");
    void requestTheme() __asm__("FUN_08d3fd90");
    void mapModeChanged(int handle, int isSuccessful, const int &mode) __asm__("FUN_08d3fdd0");
    void requestInsertMarker(int type) __asm__("FUN_08d3fe80");
    void requestRemoveMarker() __asm__("FUN_08d3fefc");
    void requestSetInterval(const int &interval) __asm__("FUN_08d3ffe4");

    void requestSetMapMode(const int &mode) __asm__("FUN_08d3c79c");
    void requestSetScale(const float &scale) __asm__("FUN_08d3c920");
    void requestSetCenterOffset(const CGMapPosition &offset) __asm__("FUN_08d3c9e4");
    void requestStorePerspective() __asm__("FUN_08d3caa4");
    void requestSetRotation(const short &rotation) __asm__("FUN_08d3cb6c");
    void requestSetCamera(const CGMapViewCamera &camera) __asm__("FUN_08d3cc00");
    void requestDragCamera(const CGMapViewCamera &camera) __asm__("FUN_08d3cce4");
    void requestStartCurveScrolling(const unsigned short &angle, const unsigned short &interval, const unsigned short &automaticInterval, const double &curveFactor, const double &stepSize, const unsigned short &maximumSpeed) __asm__("FUN_08d3d840");
    void requestScrollToPixel(const CGMapPosition &position, const int &isSoft, const unsigned short &speed, const unsigned short &automaticInterval, const unsigned short &interval, const double &curveFactor, const double &stepSize) __asm__("FUN_08d3dbd8");
    void requestScrollToPosition(const CGMapPosition &position, const int &isSoft, const unsigned short &speed, const unsigned short &automaticInterval, const unsigned short &interval, const double &curveFactor, const double &stepSize) __asm__("FUN_08d3e048");
    void requestShowFlags(const int &isVisible) __asm__("FUN_08d3f3bc");
    void navInfoChanged(const CHBMessageEvent &event) __asm__("FUN_08d3fac8");
    void setVisibleNameCount(const unsigned short &count) __asm__("FUN_08d3fa6c");
    void requestSetOrientation(const int &orientation) __asm__("FUN_08d3d23c");
    void requestStartScrolling(const CGMapPoint &direction, const unsigned &interval) __asm__("FUN_08d3d2e4");
    void requestStartStyledScrolling(const int &style, const CGMapPoint &direction) __asm__("FUN_08d3d3a8");
    void requestStopScrolling() __asm__("FUN_08d3d450");
    void requestSetAttributes(const int &count, const int &resetOthers, const int &isFromCar, const int &isAutomatic) __asm__("FUN_08d3d500");
    void requestSetDescriptors(const int &count, const int &resetOthers, const int &isFromCar, const int &isAutomatic) __asm__("FUN_08d3d5ac");
    void requestStartRouteDemo(const void *route, const int &start, const int &distance, const int &isPassingCar) __asm__("FUN_08d3d658");
    void requestShowRouteDemo(const void *route, const int &start, const int &distance, const int &speed) __asm__("FUN_08d3d714");
    void requestStopCurveScrolling() __asm__("FUN_08d3d9f8");
    void requestStartRotation(const short &angle, const unsigned &interval) __asm__("FUN_08d3da98");
    void requestStopRotation() __asm__("FUN_08d3db38");
    void requestSetMarkerStyle(const CGMapShape &shape, const int &style) __asm__("FUN_08d3e338");
    void requestShowRegion(const int &left, const int &top, const int &size, const int &isLarge, const int &isAnimated) __asm__("FUN_08d3e4c0");
    void requestInsertText(const int &higherId, const int &lowerId, const CGMapPoint &position, const int &category, const int &width, const int &height, const int &style, const unsigned short &rotation) __asm__("FUN_08d3e708");
    void requestMoveViewport(const CGMapArea &area) __asm__("FUN_08d3e8c4");
    void requestSetVisibleArea(const CGMapPoint &origin, const CGMapPoint &corner) __asm__("FUN_08d3e970");
    void requestHide() __asm__("FUN_08d3eaac");
    void requestInsertCircle(const CGMapPoint &center, const int &y, const int &diameter, const int &color, const int &style) __asm__("FUN_08d3ee04");
    void requestInsertArea(const CGMapArea &area, const int &color, const int &style) __asm__("FUN_08d3eed0");
    void viewPropertyChanged(const unsigned &properties) __asm__("FUN_08d3f5c0");
    void requestTest(const unsigned &test, const unsigned &value, const unsigned &option) __asm__("FUN_08d45758");
    void requestTestFeature(const int &feature, const CGMapTestParameters &parameters) __asm__("FUN_08d4746c");

private:
    CGMapShapeListener &shapeListener() { return reinterpret_cast<CGMapShapeListener &>(m_marker); }

    int m_marker;
    char m_reservedView[8];
    CGMapView *m_view;
    CGMapTmcLayer *m_tmcLayer;
    CGMapSubject *m_carPosition;
    CGMapCarFollower *m_follower;
    CGMapPerformanceDisplay *m_performanceDisplay;
    CGMapAutoScroller *m_scroller;
    CGMapCurveScroller *m_curveScroller;
    CGMapAutoRotator *m_rotator;
    CMapPerspectiveTable *m_perspectives;
    CGMapRouteDemo *m_routeDemo;
    int m_viewMode;
    char m_reservedState[736 - 716];
    CSGNavAppProxy *m_navInfo;
    char m_reservedMode[772 - 740];
    int m_isShown;
    int m_reservedShown;
    int m_isMapAvailable;
    CGMapNameItem m_names[10];
    unsigned m_nameCount;
    unsigned short m_visibleNameCount;
    int m_nameMode;
};

#endif
