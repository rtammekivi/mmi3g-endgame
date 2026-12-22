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

class SGPoint {
public:
    SGPoint();
    SGPoint(int x, int y);
    SGPoint(const SGPoint &other);

    int m_x;
    int m_y;
};

class SGPosition {
public:
    SGPosition();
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
    int m_longitude;
    int m_latitude;
};

class CHBTimer {
public:
    bool operator==(const CHBTimer &other) const __asm__("FUN_080949b0");
    void start(int milliseconds, int repeats) __asm__("FUN_08094afc");
    int isRunning() const { return m_id != 0; }

private:
    int m_0[3];
    int m_id;
};

class CLocation;
class SGMapViewPort;

class CManoeuvreViewKey {
public:
    CManoeuvreViewKey(const int &kind, const int &view);
    ~CManoeuvreViewKey();

private:
    int m_0;
    int m_4;
};

class CMapViewer {
public:
    virtual void onViewerEvent();
    void setScreenViewPort(unsigned char view, const SGViewPort &viewPort, const SGViewPort &current) __asm__("FUN_085602ac");
    void setVisible(unsigned char view, int visible) __asm__("FUN_085602e0");
    void setViewType(const int &viewType) __asm__("FUN_0856044c");
    void setPosition(const SGPosition &position) __asm__("FUN_08560480");
    void setViewPort(const SGMapViewPort &viewPort) __asm__("FUN_085603e4");
    void setLocations(const CLocation &first, const CLocation &second, int zoomLevel) __asm__("FUN_08560584");
    void setLocation(const CLocation &location, int zoomLevel, int view) __asm__("FUN_08560664");
    void setCenter(const SGPoint &center) __asm__("FUN_085606cc");
    void setZoomLevel(float scale, int index) __asm__("FUN_08560550");
    void setOrientation(const int &orientation, const SGPosition &target) __asm__("FUN_085605ec");
    void setCarPosition(unsigned short x, unsigned short y) __asm__("FUN_08560698");
    void scrollRoute(int direction, const int &origin, int distance, int speed) __asm__("FUN_08560768");
    void selectManoeuvreView(const CManoeuvreViewKey &key, int visible) __asm__("FUN_085608dc");
    void setMapType(const int &mapType) __asm__("FUN_08560910");

private:
    int m_4[3];
};

class CLocation {
public:
    CLocation();
    ~CLocation();
    CHBString toString() const __asm__("FUN_083431e0");

private:
    int m_0[8];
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

class CFlagList {
public:
    CFlagList();
    CFlagList(const CFlagList &other);
    ~CFlagList();

private:
    int m_0[8];
};

class CMapLocations {
public:
    void block(const void *segments) __asm__("FUN_08569b24");
    int hasDestinations() const __asm__("FUN_08569b74");
    void show(const CLocation &location) __asm__("FUN_08569e4c");
    CFlagList destinationFlags() const __asm__("FUN_0856a310");

private:
    int m_0;
};

class CSelectedSegments {
public:
    CSelectedSegments(const CSelectedSegments &other);
    ~CSelectedSegments();

    int m_length;
    CHBString m_name;
};

class CMapRouteBrowser {
public:
    CSelectedSegments selectedSegments() const __asm__("FUN_0856c72c");

private:
    int m_0;
};

class SGMapViewPort {
public:
    SGMapViewPort();
    CHBString toString() const __asm__("FUN_08560168");

    SGPosition m_position;
    unsigned short m_index;
    float m_scale;
};

struct CScaleList {
    const float &operator[](int index) const __asm__("FUN_08124e74");

    int m_count;
};

struct CMapViewerState {
    char m_0[224];
    CScaleList m_scales;
    char m_228[548];
    int m_status;
};

class CZoomLevels {
public:
    const float &operator[](int index) const __asm__("FUN_081139e0");

private:
    int m_0[4];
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

class CMapInfoListener {
public:
    virtual void onMapInfo();

private:
    int m_4[3];
};

class CMapInfoService {
public:
    int requestInfo(CMapInfoListener *listener, const SGPoint &point, unsigned char radius, const int &kind)
        __asm__("FUN_0907064c");
    int configureFlags(CMapInfoListener *listener, const int &action, const CFlagList &flags, const int &kind)
        __asm__("FUN_090708d0");
};

struct CHBTimerEvent {
    char m_0[20];
    CHBTimer *m_timer;
};

class CMapPresBase {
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
    virtual void updateSelectedSegments(const CSelectedSegments &segments);
    virtual void updateMapMode(const int &mode);
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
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

protected:
    const int &inputDevice() const { return m_inputDevice; }
    const int &orientation() const { return m_orientation; }
    CNavMapStatus *const &status() const { return m_status; }

    char m_4[104];
    CNavMapStatus *m_status;
    char m_112[4];
    int m_inputDevice;
    int m_orientation;
    char m_124[16];
    CMapFeatures m_features;
    char m_144[60];
    CZoomLevels m_zoomLevels;
    int m_zoomIndex;
    char m_224[12];
    int m_mapType;
    char m_240[288];
    int m_orientationState;
    char m_532[20];
    int m_zoomLevelsState;
    int m_zoomIndexState;
    char m_560[8];
    int m_mapTypeState;
    char m_572[64];
};

class CMapTimerListener {
public:
    virtual void onTimerEvent();

private:
    int m_4[4];
};

class CMapViewerListener {
public:
    virtual void onViewer();

protected:
    CMapViewerState *m_state;
    int m_8;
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

struct BoolList;
struct MapPOIList;

class MapPresCtrl : public CMapPresBase,
                    public CMapTimerListener,
                    public CMapViewer,
                    public CMapViewerListener,
                    public CMapInfoListener,
                    public CMapListener<0>,
                    public CMapListener<1>,
                    public CMapListener<2> {
public:
    void sendMapRotation() __asm__("FUN_08560bc8");
    void responseShowLandmark(int objectId, float aspectRatio) __asm__("FUN_08560ca8");
    CHBString toString(const BoolList &list) __asm__("FUN_085638e0");
    CHBString toString(const MapPOIList &list) __asm__("FUN_08563c64");
    CHBString toString(const ScreenViewPort &viewPort) __asm__("FUN_08560d7c");
    void requestSetScreenViewport(const unsigned char &view, const ScreenViewPort &viewPort) __asm__("FUN_08560db8");
    void requestSetViewType(const int &viewType) __asm__("FUN_08560ff0");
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
    void requestGetInfoForPosition() __asm__("FUN_08562010");
    void requestRBSetPosition(const int &origin) __asm__("FUN_08562158");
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
    void updateDestinationFlags() __asm__("FUN_08563ed8");
    void requestSetZoomArea(const ScreenViewPort &area) __asm__("FUN_0856402c");
    void updateStatus() __asm__("FUN_085643e0");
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
    int isPositionInViewPort() const { return m_mode == 2 || m_mode == 3 || m_mode == 5; }

    CMapInfoService *m_infoService;
    int m_752;
    CMapRouteBrowser m_browser;
    char m_760[16];
    CRouteBrowserState *m_routeBrowser;
    char m_780[36];
    CMapLocations m_locations;
    char m_820[586];
    unsigned short m_scrollDelay;
    char m_1408[360];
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
    short m_scrollTicks;
    int m_manoeuvreView;
    int m_activeManoeuvre;
    int m_offeredView;
    int m_offeredManoeuvre;
    char m_1892[8];
    int m_screenWidth;
    int m_screenHeight;
    int m_mode;
    char m_1912[16];
    int m_hasDestinationFlags;
};

#endif
