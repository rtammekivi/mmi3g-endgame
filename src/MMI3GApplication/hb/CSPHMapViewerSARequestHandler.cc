/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo requestTrace __asm__("d_09d7ddf8");
extern const char sourceFile[] __asm__("s_099869b8");
extern const char viewSetScreenViewportRequest[] __asm__("s_099883b4");
extern const char viewSetVisibleRequest[] __asm__("s_099883e4");
extern const char viewFreezeRequest[] __asm__("s_09988410");
extern const char setDayViewRequest[] __asm__("s_09988438");
extern const char setNightViewRequest[] __asm__("s_09988460");
extern const char selectViewRequest[] __asm__("s_09988488");
extern const char setViewTypeRequest[] __asm__("s_099884b0");
extern const char setModeRequest[] __asm__("s_099884d8");
extern const char setMapPositionRequest[] __asm__("s_099884fc");
extern const char setMapViewPortRequest[] __asm__("s_09988528");
extern const char zoomInRequest[] __asm__("s_09988554");
extern const char zoomOutRequest[] __asm__("s_09988578");
extern const char setZoomLevelRequest[] __asm__("s_0998859c");
extern const char setRotationRequest[] __asm__("s_099885c4");
extern const char setOrientationRequest[] __asm__("s_099885ec");
extern const char setMapViewportByLDRequest[] __asm__("s_09988618");
extern const char setLocationRequest[] __asm__("s_09988648");
extern const char setLocationByLocationRequest[] __asm__("s_09988670");
extern const char setLocationByLocationAndViewRequest[] __asm__("s_099886a0");
extern const char setCarPositionRequest[] __asm__("s_099886d8");
extern const char selectNextPOIRequest[] __asm__("s_09988704");
extern const char selectPrevPOIRequest[] __asm__("s_0998872c");
extern const char startScrollToDirectionRequest[] __asm__("s_09988754");
extern const char stopScrollToDirectionRequest[] __asm__("s_09988788");
extern const char configureVisiblePOIsRequest[] __asm__("s_099887b8");
extern const char showTMCMessagesRequest[] __asm__("s_099887e8");
extern const char goToTMCMessageRequest[] __asm__("s_09988814");
extern const char autoZoomEnableRequest[] __asm__("s_09988840");
extern const char manoeuvreZoomEnableRequest[] __asm__("s_0998886c");
extern const char setType3DRequest[] __asm__("s_0998889c");
extern const char configureISZRequest[] __asm__("s_099888c0");
extern const char selectManoeuvreViewRequest[] __asm__("s_099888e8");
extern const char hideManoeuvreViewRequest[] __asm__("s_09988918");
extern const char setDistanceStringRequest[] __asm__("s_09988944");
extern const char rBSelectNextSegmentRequest[] __asm__("s_09988970");
extern const char rBSelectPreviousSegmentRequest[] __asm__("s_099889a0");
extern const char rBSelectAlternativeRouteRequest[] __asm__("s_099889d4");
extern const char rBSetSegmentScalesRequest[] __asm__("s_09988a08");
extern const char rBStartOfSelectionRequest[] __asm__("s_09988a38");
extern const char rBBlockSegmentsRequest[] __asm__("s_09988a68");
extern const char rBUnblockAllSegmentsRequest[] __asm__("s_09988a94");
extern const char showLandmarkRequest[] __asm__("s_09988ac4");
extern const char getNumberOfPOIsRequest[] __asm__("s_09988aec");
extern const char unpackPOIContainerRequest[] __asm__("s_09988b18");
extern const char packPOIContainerRequest[] __asm__("s_09988b48");
extern const char hideLandmarkRequest[] __asm__("s_09988b74");
extern const char configureFlagsRequest[] __asm__("s_09988b9c");
extern const char setZoomAreaRequest[] __asm__("s_09988bc8");
extern const char getInfoForPositionRequest[] __asm__("s_09988bf0");
extern const char showSpeedAndFlowRequest[] __asm__("s_09988c20");
extern const char rBSetPositionRequest[] __asm__("s_09988c4c");
extern const char setCitymodelVisibleRequest[] __asm__("s_09988c74");
extern const char changeCarUpdateIntervalRequest[] __asm__("s_09988ca4");
extern const char scrollToDirectionRequest[] __asm__("s_09988cd8");

struct ViewSetScreenViewportValue2 {
    int m_0[4];
};

struct SetViewTypeValue {
    int m_0[1];
};

struct SetModeValue {
    int m_0[1];
};

struct SetMapPositionValue {
    int m_0[2];
};

struct SetMapViewPortValue {
    int m_0[2];
};

struct SetOrientationValue {
    int m_0[1];
};

struct SetOrientationValue2 {
    int m_0[2];
};

struct SetMapViewportByLDValue {
    int m_0[26];
};

struct SetMapViewportByLDValue2 {
    int m_0[26];
};

struct SetLocationValue {
    int m_0[1];
};

struct SetLocationByLocationValue {
    int m_0[26];
};

struct SetLocationByLocationAndViewValue {
    int m_0[26];
};

struct SetCarPositionValue {
    int m_0[2];
};

struct ConfigureVisiblePOIsValue {
    int m_0[5];
};

struct SetType3DValue {
    int m_0[1];
};

struct SelectManoeuvreViewValue {
    int m_0[1];
};

struct SetDistanceStringValue {
    int m_0[2];
};

struct ShowLandmarkValue {
    int m_0[2];
};

struct ConfigureFlagsValue {
    int m_0[1];
};

struct ConfigureFlagsValue2 {
    int m_0[7];
};

struct SetZoomAreaValue {
    int m_0[5];
};

struct RBSetPositionValue {
    int m_0[1];
};

struct ScrollToDirectionValue2 {
    int m_0[1];
};

class CSPHMapViewerSAListener {
    char m_0[32];
};

class CSPHMapViewerSAProxy {
public:
    void requestViewSetScreenViewport(unsigned char value, const ViewSetScreenViewportValue2 &value2) __asm__("FUN_090650c8");
    void requestViewSetVisible(unsigned char value, int value2) __asm__("FUN_0906511c");
    void requestViewFreeze(unsigned char value, int value2) __asm__("FUN_0906515c");
    void requestSetDayView() __asm__("FUN_0906519c");
    void requestSetNightView() __asm__("FUN_090651c4");
    void requestSelectView(unsigned char value) __asm__("FUN_090651ec");
    void requestSetViewType(const SetViewTypeValue &value) __asm__("FUN_09065224");
    void requestSetMode(const SetModeValue &value) __asm__("FUN_0906525c");
    void requestSetMapPosition(const SetMapPositionValue &value) __asm__("FUN_09065294");
    void requestSetMapViewPort(const SetMapViewPortValue &value, short value2, int value3) __asm__("FUN_090652d8");
    void requestZoomIn() __asm__("FUN_0906533c");
    void requestZoomOut() __asm__("FUN_09065364");
    void requestSetZoomLevel(float value, int value2) __asm__("FUN_0906538c");
    void requestSetRotation(short value) __asm__("FUN_090653d0");
    void requestSetOrientation(const SetOrientationValue &value, const SetOrientationValue2 &value2) __asm__("FUN_09065408");
    void requestSetMapViewportByLD(const SetMapViewportByLDValue &value, const SetMapViewportByLDValue2 &value2) __asm__("FUN_09066120");
    void requestSetLocation(const SetLocationValue &value, unsigned char value2) __asm__("FUN_09065458");
    void requestSetLocationByLocation(const SetLocationByLocationValue &value) __asm__("FUN_090660d8");
    void requestSetLocationByLocationAndView(const SetLocationByLocationAndViewValue &value, short value2, int value3) __asm__("FUN_09066070");
    void requestSetCarPosition(const SetCarPositionValue &value) __asm__("FUN_090654a8");
    void requestSelectNextPOI() __asm__("FUN_090654f0");
    void requestSelectPrevPOI() __asm__("FUN_09065518");
    void requestStartScrollToDirection(unsigned short value) __asm__("FUN_09065540");
    void requestStopScrollToDirection() __asm__("FUN_09065578");
    void requestConfigureVisiblePOIs(const ConfigureVisiblePOIsValue &value) __asm__("FUN_09066180");
    void requestShowTMCMessages(int value) __asm__("FUN_090655a0");
    void requestGoToTMCMessage(int value) __asm__("FUN_090655d8");
    void requestAutoZoomEnable(int value) __asm__("FUN_09065610");
    void requestManoeuvreZoomEnable(int value) __asm__("FUN_09065648");
    void requestSetType3D(const SetType3DValue &value) __asm__("FUN_09065680");
    void requestConfigureISZ(unsigned char value) __asm__("FUN_090656b8");
    void requestSelectManoeuvreView(const SelectManoeuvreViewValue &value, int value2) __asm__("FUN_090656f0");
    void requestHideManoeuvreView() __asm__("FUN_09065738");
    void requestSetDistanceString(const SetDistanceStringValue &value) __asm__("FUN_09065760");
    void requestRBSelectNextSegment() __asm__("FUN_090657a8");
    void requestRBSelectPreviousSegment() __asm__("FUN_090657d0");
    void requestRBSelectAlternativeRoute(int value) __asm__("FUN_090657f8");
    void requestRBSetSegmentScales(int value, int value2) __asm__("FUN_09065830");
    void requestRBStartOfSelection() __asm__("FUN_09065870");
    void requestRBBlockSegments() __asm__("FUN_09065898");
    void requestRBUnblockAllSegments() __asm__("FUN_090658c0");
    void requestShowLandmark(const ShowLandmarkValue &value, int value2, int value3) __asm__("FUN_090658e8");
    int requestGetNumberOfPOIs(CSPHMapViewerSAListener *listener) __asm__("FUN_09065950");
    int requestUnpackPOIContainer(CSPHMapViewerSAListener *listener, long long value) __asm__("FUN_09065998");
    void requestPackPOIContainer() __asm__("FUN_090659f8");
    void requestHideLandmark() __asm__("FUN_09065a20");
    int requestConfigureFlags(CSPHMapViewerSAListener *listener, const ConfigureFlagsValue &value, const ConfigureFlagsValue2 &value2) __asm__("FUN_090661c8");
    void requestSetZoomArea(const SetZoomAreaValue &value) __asm__("FUN_09065a48");
    int requestGetInfoForPosition(CSPHMapViewerSAListener *listener) __asm__("FUN_09065a90");
    void requestShowSpeedAndFlow(int value) __asm__("FUN_09065ad8");
    void requestRBSetPosition(const RBSetPositionValue &value) __asm__("FUN_09065b10");
    void requestSetCitymodelVisible(int value) __asm__("FUN_09065b48");
    void requestChangeCarUpdateInterval(int value) __asm__("FUN_09065b80");
    void requestScrollToDirection(short value, const ScrollToDirectionValue2 &value2, short value3) __asm__("FUN_09065bb8");
};

struct CSPHMapViewerSARequest {
    short m_client;
    short m_type;
    char m_4[4];
    unsigned char m_viewSetScreenViewportValue;
    ViewSetScreenViewportValue2 m_viewSetScreenViewportValue2;
    unsigned char m_viewSetVisibleValue;
    int m_viewSetVisibleValue2;
    unsigned char m_viewFreezeValue;
    int m_viewFreezeValue2;
    char m_44[2];
    unsigned char m_selectViewValue;
    SetViewTypeValue m_setViewTypeValue;
    SetModeValue m_setModeValue;
    SetMapPositionValue m_setMapPositionValue;
    SetMapViewPortValue m_setMapViewPortValue;
    short m_setMapViewPortValue2;
    int m_setMapViewPortValue3;
    char m_80[4];
    float m_setZoomLevelValue;
    int m_setZoomLevelValue2;
    short m_setRotationValue;
    SetOrientationValue m_setOrientationValue;
    SetOrientationValue2 m_setOrientationValue2;
    SetMapViewportByLDValue m_setMapViewportByLDValue;
    SetMapViewportByLDValue2 m_setMapViewportByLDValue2;
    SetLocationValue m_setLocationValue;
    unsigned char m_setLocationValue2;
    SetLocationByLocationValue m_setLocationByLocationValue;
    SetLocationByLocationAndViewValue m_setLocationByLocationAndViewValue;
    short m_setLocationByLocationAndViewValue2;
    int m_setLocationByLocationAndViewValue3;
    SetCarPositionValue m_setCarPositionValue;
    char m_548[2];
    unsigned short m_startScrollToDirectionValue;
    char m_552[4];
    ConfigureVisiblePOIsValue m_configureVisiblePOIsValue;
    int m_showTMCMessagesValue;
    int m_goToTMCMessageValue;
    int m_autoZoomEnableValue;
    int m_manoeuvreZoomEnableValue;
    SetType3DValue m_setType3DValue;
    unsigned char m_configureISZValue;
    SelectManoeuvreViewValue m_selectManoeuvreViewValue;
    int m_selectManoeuvreViewValue2;
    char m_608[4];
    SetDistanceStringValue m_setDistanceStringValue;
    int m_rBSelectAlternativeRouteValue;
    int m_rBSetSegmentScalesValue;
    int m_rBSetSegmentScalesValue2;
    char m_632[4];
    ShowLandmarkValue m_showLandmarkValue;
    int m_showLandmarkValue2;
    int m_showLandmarkValue3;
    char m_652[4];
    long long m_unpackPOIContainerValue;
    char m_664[4];
    ConfigureFlagsValue m_configureFlagsValue;
    ConfigureFlagsValue2 m_configureFlagsValue2;
    SetZoomAreaValue m_setZoomAreaValue;
    int m_showSpeedAndFlowValue;
    RBSetPositionValue m_rBSetPositionValue;
    int m_setCitymodelVisibleValue;
    int m_changeCarUpdateIntervalValue;
    short m_scrollToDirectionValue;
    ScrollToDirectionValue2 m_scrollToDirectionValue2;
    short m_scrollToDirectionValue3;
};

struct CSPHMapViewerSAMessage {
    char m_0[20];
    CSPHMapViewerSARequest m_request;
};

class CSPHMapViewerSA {
public:
    void onMessage(CSPHMapViewerSAMessage *const message) __asm__("FUN_09055b04");

private:
    bool isForeign(CSPHMapViewerSARequest *request) __asm__("FUN_086fd83c");
    const char *name() __asm__("FUN_086fcfd8");

    char m_0[148];
    CSPHMapViewerSAListener m_listener;
    CSPHMapViewerSAProxy *m_proxy;
};

void CSPHMapViewerSA::onMessage(CSPHMapViewerSAMessage *const message)
{
    CHBTrace trace(&requestTrace);
    CSPHMapViewerSARequest *request = &message->m_request;
    if (isForeign(request))
        return;
    if (request->m_type == 1000) {
        trace.info(viewSetScreenViewportRequest, name());
        if (!m_proxy)
            hbAssertFailed(1729, sourceFile);
        m_proxy->requestViewSetScreenViewport(request->m_viewSetScreenViewportValue, request->m_viewSetScreenViewportValue2);
    } else if (request->m_type == 1001) {
        trace.info(viewSetVisibleRequest, name());
        if (!m_proxy)
            hbAssertFailed(1737, sourceFile);
        m_proxy->requestViewSetVisible(request->m_viewSetVisibleValue, request->m_viewSetVisibleValue2);
    } else if (request->m_type == 1002) {
        trace.info(viewFreezeRequest, name());
        if (!m_proxy)
            hbAssertFailed(1745, sourceFile);
        m_proxy->requestViewFreeze(request->m_viewFreezeValue, request->m_viewFreezeValue2);
    } else if (request->m_type == 1003) {
        trace.info(setDayViewRequest, name());
        if (!m_proxy)
            hbAssertFailed(1753, sourceFile);
        m_proxy->requestSetDayView();
    } else if (request->m_type == 1004) {
        trace.info(setNightViewRequest, name());
        if (!m_proxy)
            hbAssertFailed(1761, sourceFile);
        m_proxy->requestSetNightView();
    } else if (request->m_type == 1005) {
        trace.info(selectViewRequest, name());
        if (!m_proxy)
            hbAssertFailed(1769, sourceFile);
        m_proxy->requestSelectView(request->m_selectViewValue);
    } else if (request->m_type == 1006) {
        trace.info(setViewTypeRequest, name());
        if (!m_proxy)
            hbAssertFailed(1777, sourceFile);
        m_proxy->requestSetViewType(request->m_setViewTypeValue);
    } else if (request->m_type == 1007) {
        trace.info(setModeRequest, name());
        if (!m_proxy)
            hbAssertFailed(1785, sourceFile);
        m_proxy->requestSetMode(request->m_setModeValue);
    } else if (request->m_type == 1008) {
        trace.info(setMapPositionRequest, name());
        if (!m_proxy)
            hbAssertFailed(1793, sourceFile);
        m_proxy->requestSetMapPosition(request->m_setMapPositionValue);
    } else if (request->m_type == 1009) {
        trace.info(setMapViewPortRequest, name());
        if (!m_proxy)
            hbAssertFailed(1801, sourceFile);
        m_proxy->requestSetMapViewPort(request->m_setMapViewPortValue, request->m_setMapViewPortValue2, request->m_setMapViewPortValue3);
    } else if (request->m_type == 1010) {
        trace.info(zoomInRequest, name());
        if (!m_proxy)
            hbAssertFailed(1809, sourceFile);
        m_proxy->requestZoomIn();
    } else if (request->m_type == 1011) {
        trace.info(zoomOutRequest, name());
        if (!m_proxy)
            hbAssertFailed(1817, sourceFile);
        m_proxy->requestZoomOut();
    } else if (request->m_type == 1012) {
        trace.info(setZoomLevelRequest, name());
        if (!m_proxy)
            hbAssertFailed(1825, sourceFile);
        m_proxy->requestSetZoomLevel(request->m_setZoomLevelValue, request->m_setZoomLevelValue2);
    } else if (request->m_type == 1013) {
        trace.info(setRotationRequest, name());
        if (!m_proxy)
            hbAssertFailed(1833, sourceFile);
        m_proxy->requestSetRotation(request->m_setRotationValue);
    } else if (request->m_type == 1014) {
        trace.info(setOrientationRequest, name());
        if (!m_proxy)
            hbAssertFailed(1841, sourceFile);
        m_proxy->requestSetOrientation(request->m_setOrientationValue, request->m_setOrientationValue2);
    } else if (request->m_type == 1015) {
        trace.info(setMapViewportByLDRequest, name());
        if (!m_proxy)
            hbAssertFailed(1849, sourceFile);
        m_proxy->requestSetMapViewportByLD(request->m_setMapViewportByLDValue, request->m_setMapViewportByLDValue2);
    } else if (request->m_type == 1016) {
        trace.info(setLocationRequest, name());
        if (!m_proxy)
            hbAssertFailed(1857, sourceFile);
        m_proxy->requestSetLocation(request->m_setLocationValue, request->m_setLocationValue2);
    } else if (request->m_type == 1017) {
        trace.info(setLocationByLocationRequest, name());
        if (!m_proxy)
            hbAssertFailed(1865, sourceFile);
        m_proxy->requestSetLocationByLocation(request->m_setLocationByLocationValue);
    } else if (request->m_type == 1018) {
        trace.info(setLocationByLocationAndViewRequest, name());
        if (!m_proxy)
            hbAssertFailed(1873, sourceFile);
        m_proxy->requestSetLocationByLocationAndView(request->m_setLocationByLocationAndViewValue, request->m_setLocationByLocationAndViewValue2, request->m_setLocationByLocationAndViewValue3);
    } else if (request->m_type == 1019) {
        trace.info(setCarPositionRequest, name());
        if (!m_proxy)
            hbAssertFailed(1881, sourceFile);
        m_proxy->requestSetCarPosition(request->m_setCarPositionValue);
    } else if (request->m_type == 1020) {
        trace.info(selectNextPOIRequest, name());
        if (!m_proxy)
            hbAssertFailed(1889, sourceFile);
        m_proxy->requestSelectNextPOI();
    } else if (request->m_type == 1021) {
        trace.info(selectPrevPOIRequest, name());
        if (!m_proxy)
            hbAssertFailed(1897, sourceFile);
        m_proxy->requestSelectPrevPOI();
    } else if (request->m_type == 1022) {
        trace.info(startScrollToDirectionRequest, name());
        if (!m_proxy)
            hbAssertFailed(1905, sourceFile);
        m_proxy->requestStartScrollToDirection(request->m_startScrollToDirectionValue);
    } else if (request->m_type == 1023) {
        trace.info(stopScrollToDirectionRequest, name());
        if (!m_proxy)
            hbAssertFailed(1913, sourceFile);
        m_proxy->requestStopScrollToDirection();
    } else if (request->m_type == 1024) {
        trace.info(configureVisiblePOIsRequest, name());
        if (!m_proxy)
            hbAssertFailed(1921, sourceFile);
        m_proxy->requestConfigureVisiblePOIs(request->m_configureVisiblePOIsValue);
    } else if (request->m_type == 1025) {
        trace.info(showTMCMessagesRequest, name());
        if (!m_proxy)
            hbAssertFailed(1929, sourceFile);
        m_proxy->requestShowTMCMessages(request->m_showTMCMessagesValue);
    } else if (request->m_type == 1026) {
        trace.info(goToTMCMessageRequest, name());
        if (!m_proxy)
            hbAssertFailed(1937, sourceFile);
        m_proxy->requestGoToTMCMessage(request->m_goToTMCMessageValue);
    } else if (request->m_type == 1027) {
        trace.info(autoZoomEnableRequest, name());
        if (!m_proxy)
            hbAssertFailed(1945, sourceFile);
        m_proxy->requestAutoZoomEnable(request->m_autoZoomEnableValue);
    } else if (request->m_type == 1028) {
        trace.info(manoeuvreZoomEnableRequest, name());
        if (!m_proxy)
            hbAssertFailed(1953, sourceFile);
        m_proxy->requestManoeuvreZoomEnable(request->m_manoeuvreZoomEnableValue);
    } else if (request->m_type == 1029) {
        trace.info(setType3DRequest, name());
        if (!m_proxy)
            hbAssertFailed(1961, sourceFile);
        m_proxy->requestSetType3D(request->m_setType3DValue);
    } else if (request->m_type == 1030) {
        trace.info(configureISZRequest, name());
        if (!m_proxy)
            hbAssertFailed(1969, sourceFile);
        m_proxy->requestConfigureISZ(request->m_configureISZValue);
    } else if (request->m_type == 1031) {
        trace.info(selectManoeuvreViewRequest, name());
        if (!m_proxy)
            hbAssertFailed(1977, sourceFile);
        m_proxy->requestSelectManoeuvreView(request->m_selectManoeuvreViewValue, request->m_selectManoeuvreViewValue2);
    } else if (request->m_type == 1032) {
        trace.info(hideManoeuvreViewRequest, name());
        if (!m_proxy)
            hbAssertFailed(1985, sourceFile);
        m_proxy->requestHideManoeuvreView();
    } else if (request->m_type == 1033) {
        trace.info(setDistanceStringRequest, name());
        if (!m_proxy)
            hbAssertFailed(1993, sourceFile);
        m_proxy->requestSetDistanceString(request->m_setDistanceStringValue);
    } else if (request->m_type == 1034) {
        trace.info(rBSelectNextSegmentRequest, name());
        if (!m_proxy)
            hbAssertFailed(2001, sourceFile);
        m_proxy->requestRBSelectNextSegment();
    } else if (request->m_type == 1035) {
        trace.info(rBSelectPreviousSegmentRequest, name());
        if (!m_proxy)
            hbAssertFailed(2009, sourceFile);
        m_proxy->requestRBSelectPreviousSegment();
    } else if (request->m_type == 1036) {
        trace.info(rBSelectAlternativeRouteRequest, name());
        if (!m_proxy)
            hbAssertFailed(2017, sourceFile);
        m_proxy->requestRBSelectAlternativeRoute(request->m_rBSelectAlternativeRouteValue);
    } else if (request->m_type == 1037) {
        trace.info(rBSetSegmentScalesRequest, name());
        if (!m_proxy)
            hbAssertFailed(2025, sourceFile);
        m_proxy->requestRBSetSegmentScales(request->m_rBSetSegmentScalesValue, request->m_rBSetSegmentScalesValue2);
    } else if (request->m_type == 1038) {
        trace.info(rBStartOfSelectionRequest, name());
        if (!m_proxy)
            hbAssertFailed(2033, sourceFile);
        m_proxy->requestRBStartOfSelection();
    } else if (request->m_type == 1039) {
        trace.info(rBBlockSegmentsRequest, name());
        if (!m_proxy)
            hbAssertFailed(2041, sourceFile);
        m_proxy->requestRBBlockSegments();
    } else if (request->m_type == 1040) {
        trace.info(rBUnblockAllSegmentsRequest, name());
        if (!m_proxy)
            hbAssertFailed(2049, sourceFile);
        m_proxy->requestRBUnblockAllSegments();
    } else if (request->m_type == 1041) {
        trace.info(showLandmarkRequest, name());
        if (!m_proxy)
            hbAssertFailed(2057, sourceFile);
        m_proxy->requestShowLandmark(request->m_showLandmarkValue, request->m_showLandmarkValue2, request->m_showLandmarkValue3);
    } else if (request->m_type == 1042) {
        trace.info(getNumberOfPOIsRequest, name());
        if (!m_proxy)
            hbAssertFailed(2065, sourceFile);
        m_proxy->requestGetNumberOfPOIs(&m_listener);
    } else if (request->m_type == 1043) {
        trace.info(unpackPOIContainerRequest, name());
        if (!m_proxy)
            hbAssertFailed(2073, sourceFile);
        m_proxy->requestUnpackPOIContainer(&m_listener, request->m_unpackPOIContainerValue);
    } else if (request->m_type == 1044) {
        trace.info(packPOIContainerRequest, name());
        if (!m_proxy)
            hbAssertFailed(2081, sourceFile);
        m_proxy->requestPackPOIContainer();
    } else if (request->m_type == 1045) {
        trace.info(hideLandmarkRequest, name());
        if (!m_proxy)
            hbAssertFailed(2089, sourceFile);
        m_proxy->requestHideLandmark();
    } else if (request->m_type == 1046) {
        trace.info(configureFlagsRequest, name());
        if (!m_proxy)
            hbAssertFailed(2097, sourceFile);
        m_proxy->requestConfigureFlags(&m_listener, request->m_configureFlagsValue, request->m_configureFlagsValue2);
    } else if (request->m_type == 1047) {
        trace.info(setZoomAreaRequest, name());
        if (!m_proxy)
            hbAssertFailed(2105, sourceFile);
        m_proxy->requestSetZoomArea(request->m_setZoomAreaValue);
    } else if (request->m_type == 1048) {
        trace.info(getInfoForPositionRequest, name());
        if (!m_proxy)
            hbAssertFailed(2113, sourceFile);
        m_proxy->requestGetInfoForPosition(&m_listener);
    } else if (request->m_type == 1049) {
        trace.info(showSpeedAndFlowRequest, name());
        if (!m_proxy)
            hbAssertFailed(2121, sourceFile);
        m_proxy->requestShowSpeedAndFlow(request->m_showSpeedAndFlowValue);
    } else if (request->m_type == 1050) {
        trace.info(rBSetPositionRequest, name());
        if (!m_proxy)
            hbAssertFailed(2129, sourceFile);
        m_proxy->requestRBSetPosition(request->m_rBSetPositionValue);
    } else if (request->m_type == 1051) {
        trace.info(setCitymodelVisibleRequest, name());
        if (!m_proxy)
            hbAssertFailed(2137, sourceFile);
        m_proxy->requestSetCitymodelVisible(request->m_setCitymodelVisibleValue);
    } else if (request->m_type == 1052) {
        trace.info(changeCarUpdateIntervalRequest, name());
        if (!m_proxy)
            hbAssertFailed(2145, sourceFile);
        m_proxy->requestChangeCarUpdateInterval(request->m_changeCarUpdateIntervalValue);
    } else if (request->m_type == 1053) {
        trace.info(scrollToDirectionRequest, name());
        if (!m_proxy)
            hbAssertFailed(2153, sourceFile);
        m_proxy->requestScrollToDirection(request->m_scrollToDirectionValue, request->m_scrollToDirectionValue2, request->m_scrollToDirectionValue3);
    }
}
