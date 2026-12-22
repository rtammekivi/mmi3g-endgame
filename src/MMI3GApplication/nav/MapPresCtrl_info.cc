/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10SGPositionC1ERKiS1_=0x080c0750 _ZN10SGPositionD1Ev=0x0834043a _ZN7SGPointC1Ev=0x08d6633c _ZN7SGPointC1Eii=0x08d66366 _ZN17CManoeuvreViewKeyC1ERKiS1_=0x08110c60 _ZN17CManoeuvreViewKeyD1Ev=0x08110c76 */
#include "MapPresCtrl.h"

struct ConfigKey;

class CMapViewerApp {
public:
    static CMapViewerApp *find(const char *name) __asm__("FUN_08dca7b4");
    void setPosition(const SGPosition &position) __asm__("FUN_08dcab10");
    void startScroll(int direction, unsigned short speed) __asm__("FUN_08dcaf44");
    void stopScroll() __asm__("FUN_08dcaf98");
};

int readConfig(const ConfigKey &section, const ConfigKey &key, int &value) __asm__("FUN_0807c07c");
void sleepMilliseconds(int milliseconds) __asm__("FUN_080b5410");

extern const CHBTraceInfo traceSelectManoeuvreView __asm__("d_09ce05a8");
extern const CHBTraceInfo traceNumberOfPOIs __asm__("d_09ce0524");
extern const CHBTraceInfo traceInfoForPosition __asm__("d_09ce04dc");
extern const CHBTraceInfo traceTimer __asm__("d_09ce0710");
extern const CHBTraceInfo traceScrollTest __asm__("d_09ce0434");
extern const ConfigKey scrollTestSection __asm__("d_09ce03c0");
extern const ConfigKey scrollTestStep __asm__("d_09ce03b0");
extern const ConfigKey scrollTestStart __asm__("d_09ce03a0");
extern const ConfigKey scrollTestCount __asm__("d_09ce0390");
extern const ConfigKey scrollTestPause __asm__("d_09ce0380");
extern const ConfigKey scrollTestDuration __asm__("d_09ce0370");
extern const char sMapPresCtrlRequestSelectManoeuvreViewTypeDVisibleD[] __asm__("s_0955e52c");
extern const char sMapPresCtrlRequestSelectManoeuvreViewInvalidManoeuvreType[] __asm__("s_0955e570");
extern const char sMapPresCtrlRequestSelectManoeuvreViewHMIIsAskingForAnInvalidManoeuvre[] __asm__("s_0955e5b0");
extern const char sMapPresCtrlRequestGetNumberOfPOIs[] __asm__("s_0955e978");
extern const char sMapPresCtrlRequestGetInfoForPositionPosDDRadiusD[] __asm__("s_0955ea94");
extern const char sMapPresCtrlReceivedTimerForPositionUpdateButWeAre[] __asm__("s_0955ed68");
extern const char sMapPresCtrlUnknownTimerReceived[] __asm__("s_0955edb8");
extern const char sMapViewerApp[] __asm__("s_0955ee9c");
extern const char sMapPresCtrlScrolltestSpeedD[] __asm__("s_0955eeac");
extern const char sMapPresCtrlScrolltestFinished[] __asm__("s_0955eed0");

void MapPresCtrl::requestSelectManoeuvreView(const int &view, const int &visible)
{
    CHBTrace trace(&traceSelectManoeuvreView);
    trace.info(sMapPresCtrlRequestSelectManoeuvreViewTypeDVisibleD, view, visible);
    switch (view) {
    case MANOEUVRE_VIEW_FIRST:
        selectManoeuvreView(CManoeuvreViewKey(2, m_viewIndices[1]), visible);
        break;
    case MANOEUVRE_VIEW_SECOND:
        selectManoeuvreView(CManoeuvreViewKey(3, m_viewIndices[2]), visible);
        break;
    case MANOEUVRE_VIEW_THIRD:
        selectManoeuvreView(CManoeuvreViewKey(3, m_viewIndices[3]), visible);
        break;
    default:
        trace.warning(sMapPresCtrlRequestSelectManoeuvreViewInvalidManoeuvreType);
        break;
    }
    if (m_offeredView == view)
        m_activeManoeuvre = m_offeredManoeuvre;
    else
        trace.warning(sMapPresCtrlRequestSelectManoeuvreViewHMIIsAskingForAnInvalidManoeuvre);
    m_manoeuvreView = view;
}

void MapPresCtrl::requestGetNumberOfPOIs()
{
    CHBTrace trace(&traceNumberOfPOIs);
    trace.info(sMapPresCtrlRequestGetNumberOfPOIs);
    MapPresCtrl *self = this;
    CMapInfoListener *listener = self;
    CMapInfoService *service = m_infoService;
    service->requestInfo(listener, SGPoint(m_screenWidth / 2, m_screenHeight / 2), m_screenHeight / 2, 0);
}

void MapPresCtrl::requestGetInfoForPosition()
{
    int radius = 1;
    CHBTrace trace(&traceInfoForPosition);
    SGPoint point;
    if (inputDevice() == 2)
        radius = 3;
    if (isPositionInViewPort()) {
        point.m_x = m_viewPort.m_width / 2 + m_viewPort.m_x;
        point.m_y = m_viewPort.m_height / 2 + m_viewPort.m_y;
    } else {
        point.m_x = m_screenWidth / 2;
        point.m_y = m_screenHeight / 2;
    }
    trace.info(sMapPresCtrlRequestGetInfoForPositionPosDDRadiusD, point.m_x, point.m_y, radius);
    MapPresCtrl *self = this;
    requestInfo(self, point, radius, 1);
}

void MapPresCtrl::onTimer(const CHBTimerEvent &event)
{
    CHBTrace trace(&traceTimer);
    if (*event.m_timer == m_scrollTimer) {
        m_scrollTicks++;
        scroll();
    } else if (*event.m_timer == m_positionTimer) {
        if (m_mode == 3) {
            MapPresCtrl *self = this;
            CMapInfoListener *listener = self;
            CMapInfoService *service = m_infoService;
            service->requestInfo(listener, SGPoint(m_screenWidth / 2, m_screenHeight / 2), 1, 2);
        } else {
            trace.warning(sMapPresCtrlReceivedTimerForPositionUpdateButWeAre);
        }
    } else if (*event.m_timer == m_rotationTimer) {
        if (m_rotationState == 2)
            sendMapRotation();
        else
            m_rotationState = 0;
    } else {
        trace.warning(sMapPresCtrlUnknownTimerReceived);
    }
}

int MapPresCtrl::runScrollTest()
{
    CHBTrace trace(&traceScrollTest);
    int step = 0;
    int start = 0;
    int count = 0;
    int pause = 0;
    int duration = 0;
    SGPosition position(0x19ab7b1, 0x22c1e512);
    CMapViewerApp *app = CMapViewerApp::find(sMapViewerApp);
    readConfig(scrollTestSection, scrollTestStep, step);
    readConfig(scrollTestSection, scrollTestStart, start);
    readConfig(scrollTestSection, scrollTestCount, count);
    readConfig(scrollTestSection, scrollTestPause, pause);
    readConfig(scrollTestSection, scrollTestDuration, duration);
    for (int i = 0; i < count; i++) {
        trace.info(sMapPresCtrlScrolltestSpeedD, start + i * step);
        app->setPosition(position);
        sleepMilliseconds(duration);
        app->startScroll(90, start + i * step);
        sleepMilliseconds(pause);
        app->stopScroll();
    }
    trace.info(sMapPresCtrlScrolltestFinished);
    return 0;
}
