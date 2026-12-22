#ifndef MAPPRESCTRL_H
#define MAPPRESCTRL_H

#pragma interface
#include "CHBString.h"
#include "CHBTrace.h"

struct ScreenPoint {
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

class SGPosition {
public:
    SGPosition();
    ~SGPosition();
    void setLongitude(const int &longitude) __asm__("FUN_08560078");
    void setLatitude(const int &latitude) __asm__("FUN_0856008a");
    CHBString toString() const __asm__("FUN_08340560");
    int longitude() const __asm__("FUN_080c0766");
    int latitude() const __asm__("FUN_080c0776");

private:
    int m_0;
    int m_4;
};

struct MapPosition {
    int m_longitude;
    int m_latitude;
};

class CHBTimer {
public:
    void start(int milliseconds, int repeats) __asm__("FUN_08094afc");
    int isRunning() const { return m_id != 0; }

private:
    int m_0[3];
    int m_id;
};

class CMapViewer {
public:
    void setScreenViewPort(unsigned char view, const SGViewPort &viewPort, const int &style) __asm__("FUN_085602ac");
    void setVisible(unsigned char view, int visible) __asm__("FUN_085602e0");
    void setViewType(const int &viewType) __asm__("FUN_0856044c");
    void setPosition(const SGPosition &position) __asm__("FUN_08560480");
    void setZoomLevel(float scale, int index) __asm__("FUN_08560550");
    void setOrientation(const int &orientation, const SGPosition &target) __asm__("FUN_085605ec");
    void setCarPosition(unsigned short x, unsigned short y) __asm__("FUN_08560698");
    void scrollRoute(int direction, const int &origin, int distance, int speed) __asm__("FUN_08560768");
    void setMapType(const int &mapType) __asm__("FUN_08560910");

private:
    int m_0;
};

class CRouteBlocker {
public:
    void block(const void *segments) __asm__("FUN_08569b24");

private:
    int m_0;
};

struct CRouteBrowserState {
    char m_0[120];
    int m_segments;
};

enum ManoeuvreView {
    MANOEUVRE_VIEW_FIRST = 2,
    MANOEUVRE_VIEW_SECOND,
    MANOEUVRE_VIEW_THIRD,
    MANOEUVRE_VIEW_NONE
};

class MapPresCtrl {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void setRotation(short rotation);
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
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
    virtual void vf104();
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
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void showLandmark(const float &aspectRatio);

    void sendMapRotation() __asm__("FUN_08560bc8");
    void responseShowLandmark(int objectId, float aspectRatio) __asm__("FUN_08560ca8");
    CHBString toString(const ScreenViewPort &viewPort) __asm__("FUN_08560d7c");
    void requestSetScreenViewport(const unsigned char &view, const ScreenViewPort &viewPort) __asm__("FUN_08560db8");
    void requestSetViewType(const int &viewType) __asm__("FUN_08560ff0");
    void requestSetMapPosition(const MapPosition &position) __asm__("FUN_0856109c");
    void requestSetZoomLevel(const float &zoomLevel, const int &zoomIndex) __asm__("FUN_0856122c");
    void requestSetOrientation(const int &orientation, const ScreenPoint &point) __asm__("FUN_0856130c");
    void requestSetCarPosition(const ScreenPoint &position) __asm__("FUN_085613ec");
    void requestSetType3D(const int &mapType) __asm__("FUN_0856170c");
    void showView(int viewType, int visible) __asm__("FUN_08561964");
    void requestHideManoeuvreView() __asm__("FUN_085619dc");
    void requestRBBlockSegments() __asm__("FUN_08561d04");
    void requestRBSetPosition(const int &origin) __asm__("FUN_08562158");
    void scroll() __asm__("FUN_08562328");
    void requestStartScrollToDirection(const unsigned short &direction) __asm__("FUN_08562680");

private:
    char m_4[652];
    CMapViewer m_viewer;
    char m_660[116];
    CRouteBrowserState *m_routeBrowser;
    char m_780[36];
    CRouteBlocker m_routeBlocker;
    char m_820[586];
    unsigned short m_scrollDelay;
    char m_1408[360];
    int m_viewIndices[6];
    int m_viewStyle;
    char m_1796[12];
    CHBTimer m_scrollTimer;
    char m_1824[16];
    int m_isRotationSent;
    CHBTimer m_rotationTimer;
    short m_rotation;
    char m_1862[10];
    unsigned short m_scrollDirection;
    char m_1874[2];
    int m_manoeuvreView;
    char m_1880[20];
    int m_screenWidth;
    int m_screenHeight;
    int m_mode;
};

#endif
