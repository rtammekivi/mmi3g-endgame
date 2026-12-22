#ifndef CGMAPVIEWCOMMANDS_H
#define CGMAPVIEWCOMMANDS_H

#pragma interface

#include "CHBString.h"

class CMapViewerParameter;
class CMapViewerResult;

class CMapViewerRequest {
public:
    void argument(const CMapViewerParameter &parameter, int &value) const __asm__("FUN_0807c07c");
    void argument(const CMapViewerParameter &parameter, CHBString &value) const __asm__("FUN_0807c09c");
    void setResult(const CMapViewerResult &result, const CHBString &value) __asm__("FUN_0807c2c4");
};

extern const char textOk[] __asm__("s_098351c4");
extern const char textWrongRoleName[] __asm__("s_098351c8");

enum EMapViewMode { eMapViewModeRoute = 5 };
enum EMapViewOrientation {};
enum EMapViewType {};
enum EMapViewRegion {};
enum EMapViewElement {};
enum EMapViewTarget {};
enum EMapViewAntiAliasing {};
enum EMapViewRouteIndex {};
enum EMapViewDump { eDumpInfos = 12, eDumpDataManagement = 13, eDumpDebugMessages = 14, eDumpStyles = 17 };

struct CGMapViewPoint {
    CGMapViewPoint(int x, int y) : m_x(x), m_y(y) {}
    CGMapViewPoint(const CGMapViewPoint &other);

    int m_x;
    int m_y;
};

struct CGMapViewSize {
    CGMapViewSize(int width, int height) : m_width(width), m_height(height) {}
    CGMapViewSize(const CGMapViewSize &other);

    int m_width;
    int m_height;
};

struct CGMapViewScreenRect {
    CGMapViewScreenRect(const CGMapViewPoint &position, const CGMapViewSize &size);

    int m_0[4];
};

struct CGMapViewPosition {
    CGMapViewPosition(double x, double y) : m_x(x), m_y(y) {}
    CGMapViewPosition(const CGMapViewPosition &other);

    double m_x;
    double m_y;
};

struct CGMapViewTileHandle {
    CGMapViewTileHandle(long long handle) : m_handle(handle) {}

    long long m_handle;
};

struct CGMapViewCamera {
    CGMapViewCamera();

    void setPosition(const CGMapViewPoint &position) __asm__("FUN_08d30c50");

    double m_x;
    double m_y;
    int m_16[2];
    short m_rotation;
    float m_scale;
};

struct CGMapViewCameraParameters {
    CGMapViewCameraParameters();

    float m_fovy;
    float m_pitch;
    float m_8;
    float m_viewRange;
    int m_16[2];
};

struct CGMapViewSearchArea {
    CGMapViewSearchArea() {}

    int m_type;
    int m_x;
    int m_y;
    int m_radius;
    int m_16;
};

class CGMapViewValues {
public:
    CGMapViewValues();
    ~CGMapViewValues();

private:
    int m_0[4];
};

class CGMapViewParameters {
public:
    void append(int value) __asm__("FUN_08d32f58");

private:
    int m_type;
    CGMapViewValues m_values;
};

class CGMapViewRoute {
public:
    static CGMapViewRoute create(int number) __asm__("FUN_08d4029c");
    CGMapViewRoute(const CGMapViewRoute &other);
    ~CGMapViewRoute();

private:
    int m_0[28];
};

template <class T> struct CHBList;
struct CGMapObjectState;
class CGMapViewClient;
class CGMapViewFeatures;

class CGMapViewProxy {
public:
    static CGMapViewProxy *find(const char *roleName) __asm__("FUN_08d2ada8");

    void setMapMode(const EMapViewMode &mode) __asm__("FUN_08d2aef8");
    void setScale(float scale) __asm__("FUN_08d2af2c");
    void setRotation(short angle) __asm__("FUN_08d2af64");
    void setCamera(const CGMapViewCamera &camera) __asm__("FUN_08d2af9c");
    void setOrientation(const EMapViewOrientation &orientation) __asm__("FUN_08d2afe0");
    void startAutomaticScroll(const CGMapViewPoint &direction, int interval) __asm__("FUN_08d2b018");
    void setPosition(const CGMapViewPosition &position) __asm__("FUN_08d2b088");
    void selectNextPoi() __asm__("FUN_08d2b0d0");
    void selectPreviousPoi() __asm__("FUN_08d2b0f8");
    void setVisible(int isVisible) __asm__("FUN_08d2b120");
    void setAppearance(int appearance) __asm__("FUN_08d2b158");
    int freeze(CGMapViewClient *client) __asm__("FUN_08d2b190");
    void startSoftScrolling(unsigned short direction, unsigned short curveInterval, unsigned short interval,
                            unsigned short maxSpeed, double start, double end) __asm__("FUN_08d2b200");
    void stopSoftScrolling() __asm__("FUN_08d2b29c");
    int requestGeoPosition(CGMapViewClient *client) __asm__("FUN_08d2b2c4");
    void scrollToGeoPosition(const CGMapViewPosition &position, int isSoft, unsigned short speed, unsigned short interval,
                             unsigned short curveInterval, double start, double end) __asm__("FUN_08d2b30c");
    void scrollToPosition(const CGMapViewPosition &direction, int isSoft, unsigned short speed, unsigned short interval,
                          unsigned short curveInterval, double start, double end) __asm__("FUN_08d2b3c8");
    int requestCamera(CGMapViewClient *client) __asm__("FUN_08d2b484");
    void setStartDestinationViewport(const CGMapViewPosition &destination, int border) __asm__("FUN_08d2b4cc");
    void startAutomaticRotation(short direction, int interval) __asm__("FUN_08d2b524");
    void setCityModelVisible(int isVisible) __asm__("FUN_08d2b594");
    void setCarPosition(unsigned short x, unsigned short y) __asm__("FUN_08d2b5cc");
    void adjustCamera(const CGMapViewCameraParameters &parameters) __asm__("FUN_08d2b620");
    void setMapViewType(const EMapViewType &type) __asm__("FUN_08d2b668");
    void selectTarget(const EMapViewTarget &type, int number) __asm__("FUN_08d2b6e8");
    void triggerTest(int number, int first, int second) __asm__("FUN_08d2b72c");
    void setCrosshair(const CGMapViewPosition &position) __asm__("FUN_08d2b774");
    void setViewportWithTwoPoints(const CGMapViewPosition &first, const CGMapViewPosition &second, int border, int minScale)
        __asm__("FUN_08d2b7c0");
    void setObjectVisible(const EMapViewElement &type, int index, int isVisible) __asm__("FUN_08d2b84c");
    void setRegion(const EMapViewRegion &region) __asm__("FUN_08d2b898");
    void selectPoi(int x, int y, int diameter, int isFirst, int isLast) __asm__("FUN_08d2b8d0");
    void scrollRoute(const CGMapViewRoute &route, const EMapViewRouteIndex &start, int distance, int isPassingCar)
        __asm__("FUN_08d2b920");
    void startScrollRoute(const CGMapViewRoute &route, const EMapViewRouteIndex &start, int isBackward, int isPassingCar)
        __asm__("FUN_08d2b98c");
    void initPoiHopping(const CGMapViewSearchArea &area, int isActive) __asm__("FUN_08d2ba74");
    void setAntiAliasing(const EMapViewAntiAliasing &setting, int isEnabled) __asm__("FUN_08d2bad4");
    int requestAntiAliasing(CGMapViewClient *client) __asm__("FUN_08d2bb18");
    int requestInfo(CGMapViewClient *client, int x, int y, int radius, int layers, int isExtended) __asm__("FUN_08d2bb60");
    void setMaxManeuverPoints(unsigned short count) __asm__("FUN_08d2bbd8");
    int unpackPoiContainer(CGMapViewClient *client, const unsigned long long &id) __asm__("FUN_08d2bc10");
    void setViewportFrame(const CGMapViewPoint &topLeft, const CGMapViewPoint &bottomRight) __asm__("FUN_08d2bc94");
    void selectPoiById(int high, int low, const CGMapViewTileHandle &tile, int element, int x, int y, int type, int option)
        __asm__("FUN_08d2bd24");
    void setScreenViewport(const CGMapViewScreenRect &viewport) __asm__("FUN_08d2c140");
    int unfreeze(CGMapViewClient *client) __asm__("FUN_08d2becc");
    void startAutomaticScroll(int index, const CGMapViewPoint &direction) __asm__("FUN_08d2bf14");
    void showTmc(const CGMapViewSearchArea &area, int isFirst) __asm__("FUN_08d2bf64");
    void selectNextTmc() __asm__("FUN_08d2bfc4");
    void selectPreviousTmc() __asm__("FUN_08d2bfec");
    void dump(const EMapViewDump &type, const CGMapViewParameters &parameters) __asm__("FUN_08d2c7b0");
    void setVisibleTmcMessages(const CHBList<unsigned> &messages) __asm__("FUN_08d2c504");
    void setScales(const CHBList<double> &scales) __asm__("FUN_08d2c66c");
    void showObjectStates(const CHBList<CGMapObjectState> &states) __asm__("FUN_08d2c8e0");
    void zoomToRoutes(const CGMapViewFeatures &features, int isReset, int isFromCar, int isUpdated) __asm__("FUN_08d2c924");
    void setRouteAttributes(const CGMapViewFeatures &features, int isReset, int isFromCar, int isUpdated)
        __asm__("FUN_08d2c990");

    int m_0[76];
    int m_isPoiHoppingActive;
};

#endif
