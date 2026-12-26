/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN15CGMapViewCameraC1Ev=0x08d30aa4 _ZN14CNavRoutePointC1Ev=0x0833f6c0 _ZN14CNavRoutePointD1Ev=0x0833f620 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN10CNavGeoPosC1ERKiS1_=0x080c0750 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN15CNavRouteOptionC1Ei=0x0833d210 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN9CNavRouteD1Ev=0x0833edd4 atexit=0x0804bfac _ZZN13CGMapViewImpl11requestTestERKjS1_S1_E5route=0x09d0f160 _ZGVZN13CGMapViewImpl11requestTestERKjS1_S1_E5route=0x09d0f0e8 _ZZN13CGMapViewImpl11requestTestERKjS1_S1_E5start=0x09d0f1ec _ZGVZN13CGMapViewImpl11requestTestERKjS1_S1_E5start=0x09d0f0e0 _ZZN13CGMapViewImpl11requestTestERKjS1_S1_E11destination=0x09d0f1fc _ZGVZN13CGMapViewImpl11requestTestERKjS1_S1_E11destination=0x09d0f0d8 __tcf_0=0x08d3fa34 __tcf_1=0x08d3fa50 __tcf_2=0x08d3fa5e __fpscr_values=0x09a61230 */
#define CGMAPPOSITION_MEMBER_COPY
#define CNAVLOCATIONDETAILS_INLINE_DTOR
#define CNavPosition CNavCarPosition
#include "CNavRoute.h"
#include "CSGNavProxies.h"
#undef CNavPosition
#include "CGMapViewImpl.h"
#include "CGMapViewTestWrapper.h"

typedef struct File FILE;
extern "C" int fprintf(FILE *file, const char *format, ...);

#include "CGXmlWriter.h"

struct CGMapFixedPosition : public CGMapPosition {
    CGMapFixedPosition(double x, double y) : CGMapPosition(x, y) {}
    ~CGMapFixedPosition() {}
};

extern CGXmlWriter testWriter __asm__("d_09d8b7dc");
extern unsigned scrollSpeed __asm__("d_09d0f1e8");
extern unsigned scrollAcceleration __asm__("d_09a5b01c");
extern const char mapViewImplFile[] __asm__("s_098349e0");
extern const char emptyText[] __asm__("s_0983515c");
extern const char hamburg[] __asm__("s_0983539c");
extern const char freiburg[] __asm__("s_098353a4");
extern const char paris[] __asm__("s_098353b0");
extern const char munich[] __asm__("s_098353b8");
extern const char lindau[] __asm__("s_098353c8");
extern const char ingolstadt[] __asm__("s_098353d0");
extern const char milan[] __asm__("s_098353dc");
extern const char badWindsheim[] __asm__("s_098353ec");
extern const char athens[] __asm__("s_098353fc");
extern const char newYork[] __asm__("s_09835404");
extern const char rotationTitle[] __asm__("s_09835414");
extern const char rotationTest[] __asm__("s_09835424");
extern const char zoomTitle[] __asm__("s_09835434");
extern const char zoomTest[] __asm__("s_09835440");
extern const char multiRotationTitle[] __asm__("s_0983544c");
extern const char multiRotationTest[] __asm__("s_09835464");
extern const char scrollTitle[] __asm__("s_09835478");
extern const char scrollTest[] __asm__("s_09835484");
extern const char scrollDestination[] __asm__("s_09835490");
extern const char italy[] __asm__("s_098354b0");
extern const char bergamo[] __asm__("s_098354b8");
extern const char autostrada[] __asm__("s_098354c0");
extern const char routeTitle[] __asm__("s_098354d0");
extern const char routeTest[] __asm__("s_098354e4");
extern const char listBegin[] __asm__("s_098354f4");
extern const char emphasisBegin[] __asm__("s_09835504");
extern const char emphasisEnd[] __asm__("s_0983551c");
extern const char startPosition[] __asm__("s_09835528");
extern const char listEnd[] __asm__("s_09835550");

void CGMapViewImpl::requestTest(const unsigned &test, const unsigned &value, const unsigned &option)
{
    enum { ShowCity, Rotation, Zoom, MultiRotation, Scroll, Route, ScrollFaster, JumpingRotation, JumpingMultiRotation, Jump };
    enum { MapModePosition = 1, MapModeFree = 2 };
    enum { StartPosition = 124, ScrollInterval = 50, MaximumScrollSpeed = 50, MaximumMinutes = 600, MillisecondsPerMinute = 60000 };

    mapStatistics.setActive(1);
    CGMapPosition position(m_view->currentCamera().m_center);
    testWriter.setCityName(emptyText);
    if (!m_server.isConnected())
        hbAssertFailed(2187, mapViewImplFile);
    switch (test) {
    case ShowCity: {
        changeMapMode(MapModeFree);
        float scale = 1000000.0f;
        if (option)
            scale = option;
        switch (value) {
        case 0:
            position = CGMapPosition(719007.20184186, 5950144.1706362);
            testWriter.setCityName(hamburg);
            break;
        case 1:
            position = CGMapPosition(563496.008, 5332800.007);
            testWriter.setCityName(freiburg);
            break;
        case 2:
            position = CGMapPosition(168463.23, 5428613.2);
            testWriter.setCityName(paris);
            break;
        case 3:
            position = CGMapPosition(833447.996, 5348304.01);
            testWriter.setCityName(munich);
            break;
        case 4:
            position = CGMapPosition(697214.20345396, 5282879.4143168);
            testWriter.setCityName(lindau);
            break;
        case 5:
            position = CGMapPosition(822549.0, 5418035.0);
            testWriter.setCityName(ingolstadt);
            break;
        case 6:
            position = CGMapPosition(658000.0, 5044000.0);
            testWriter.setCityName(milan);
            break;
        case 7:
        default:
            position = CGMapPosition(750000.0, 5500000.0);
            testWriter.setCityName(badWindsheim);
            break;
        case 8:
            position = CGMapPosition(1707645.0, 4217822.0);
            testWriter.setCityName(athens);
            break;
        case 9:
            position = CGMapPosition(-5328953.0, 4522880.0);
            testWriter.setCityName(newYork);
            break;
        }
        CGMapViewCamera camera;
        camera.setCenter(position);
        camera.m_rotation = 0;
        camera.m_scale = scale;
        changeCamera(camera);
        break;
    }
    case Rotation:
        changeMapMode(MapModeFree);
        testWriter.findCity(position);
        testWriter.begin(rotationTest, rotationTitle, testWriter.cityName());
        testWriter.end(0);
        m_view->tests().doRotationStep((unsigned short)value, 1);
        break;
    case Zoom:
        changeMapMode(MapModeFree);
        testWriter.findCity(position);
        testWriter.begin(zoomTest, zoomTitle, testWriter.cityName());
        testWriter.end(0);
        m_view->tests().testZoom();
        break;
    case MultiRotation:
        changeMapMode(MapModeFree);
        testWriter.findCity(position);
        testWriter.begin(multiRotationTest, multiRotationTitle, testWriter.cityName());
        testWriter.end(0);
        m_view->tests().testMultiRotation((unsigned short)value);
        break;
    case Scroll: {
        testWriter.findCity(position);
        testWriter.begin(scrollTest, scrollTitle, testWriter.cityName());
        testWriter.writeParagraph(scrollDestination);
        testWriter.end(0);
        CGMapPosition destination(697214.20345396, 5282879.4143168);
        mapStatistics.clear();
        m_view->tests().doScrollStep(1);
        scrollToPosition(destination, 0, 15, ScrollInterval, 0, 0.0, 0.0);
        break;
    }
    case Route: {
        if (m_navInfo) {
            if (value > 0 && value <= MaximumMinutes)
                m_view->tests().setRouteDuration(value * MillisecondsPerMinute);
            if (option)
                m_view->tests().setMaximumZoom(option);
            CNavRoutePoint point;
            CNavLocation start;
            CNavLocation destination;
            start.set(StartPosition, CNavGeoPos(0x8441F5F, 0x223E1F1F));
            m_navInfo->requestLI_SetStartPosition(start);
            m_navInfo->setDemoMode(1, 0);
            CNavRouteOption routeOption(1);
            destination.setCountry(CHBString(italy));
            destination.setTown(CHBString(bergamo));
            destination.setStreet(CHBString(autostrada));
            point.m_details = CNavLocationDetails(destination, CHBString(emptyText));
            point.m_option = routeOption;
            static CNavRoute route;
            route = CNavRoute(point);
            m_navInfo->requestRG_StartRouteGuidance(route);
        }
        changeOrientation(0);
        changeMapMode(MapModePosition);
        testWriter.findCity(position);
        testWriter.begin(routeTest, routeTitle, testWriter.cityName());
        CHBString text;
        testWriter.write(listBegin);
        text.format(startPosition, emphasisBegin, emphasisEnd);
        testWriter.writeListItem(text.c_str());
        testWriter.write(listEnd);
        testWriter.end(0);
        m_view->tests().testRouteGuide();
        break;
    }
    case ScrollFaster: {
        if (value)
            scrollSpeed = value;
        if (option)
            scrollAcceleration = option;
        scrollSpeed += scrollAcceleration;
        if (scrollSpeed <= MaximumScrollSpeed) {
            mapStatistics.setView(this);
            static CGMapFixedPosition start(123756.2, 5428617.0);
            static CGMapFixedPosition destination(213208.2, 5428617.0);
            CGMapViewCamera camera;
            camera.setCenter(start);
            camera.m_rotation = 0;
            camera.m_scale = m_view->projection().camera().m_scale;
            changeCamera(camera);
            scrollToPosition(destination, 0, scrollSpeed, ScrollInterval, 0, 0.0, 0.0);
        }
        break;
    }
    case JumpingRotation:
        m_view->tests().startJumping();
        changeMapMode(MapModeFree);
        testWriter.findCity(position);
        testWriter.begin(rotationTest, rotationTitle, testWriter.cityName());
        testWriter.end(0);
        m_view->tests().doRotationStep((unsigned short)value, 1);
        break;
    case JumpingMultiRotation:
        m_view->tests().startJumping();
        changeMapMode(MapModeFree);
        testWriter.findCity(position);
        testWriter.begin(multiRotationTest, multiRotationTitle, testWriter.cityName());
        testWriter.end(0);
        m_view->tests().testMultiRotation((unsigned short)value);
        break;
    case Jump:
        changeMapMode(MapModeFree);
        m_view->tests().testJump(value);
        break;
    }
}
