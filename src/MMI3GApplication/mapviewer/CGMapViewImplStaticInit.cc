/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-gcse -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
#include "CHBTrace.h"
#include "CGStaticPoints.h"

class CGMapViewCallbacks;
class CGMapViewFeatures;
class CGMapViewListeners;
class CGMapViewRequests;
class CParameterInfo;
class CRequestInfo;
class CResultInfo;

struct CGMapViewState {
    int m_first;
    int m_last;
    int m_count;
    int m_limit;
    char m_state;
};

typedef void (*RequestHandler)();

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructListeners(CGMapViewListeners *listeners) __asm__("FUN_08338bac");
void constructCallbacks(CGMapViewCallbacks *callbacks) __asm__("FUN_0833891c");
void constructFeatures(CGMapViewFeatures *features) __asm__("FUN_08110b4c");
void constructRequests(CGMapViewRequests *requests) __asm__("FUN_08164f0c");
void requestInfoInit(CRequestInfo *info, RequestHandler handler, const char *name, const char *help) __asm__("FUN_0807c028");
void parameterInfoInit(CParameterInfo *info, CRequestInfo *request, const char *name, int type) __asm__("FUN_0807b720");
void resultInfoInit(CResultInfo *info, CRequestInfo *request, const char *name, int type) __asm__("FUN_0807b6ec");
void resultInfoFini(CResultInfo *info) __asm__("FUN_0807b710");
void parameterInfoFini(CParameterInfo *info) __asm__("FUN_0807b794");
void requestInfoFini(CRequestInfo *info) __asm__("FUN_0807c174");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void destroyRequests(CGMapViewRequests *requests) __asm__("FUN_08111cdc");
void destroyFeatures(CGMapViewFeatures *features) __asm__("FUN_0811191c");
void destroyCallbacks(CGMapViewCallbacks *callbacks) __asm__("FUN_08338b08");
void destroyListeners(CGMapViewListeners *listeners) __asm__("FUN_08338b6c");

extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetMapMode __asm__("d_09d0f094");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetMapMode[] __asm__("s_09835bc4");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetRotation __asm__("d_09d0f088");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetRotation[] __asm__("s_09835bf8");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetMapViewport __asm__("d_09d0f07c");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetMapViewport[] __asm__("s_09835c2c");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetMapViewportConfirmed __asm__("d_09d0f070");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetMapViewportConfirmed[] __asm__("s_09835c64");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplResponseSetMapViewportConfirme __asm__("d_09d0f064");
extern const char textMapviewerMusthaveCGMapViewImplResponseSetMapViewportConfirme[] __asm__("s_09835ca4");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetOrientation __asm__("d_09d0f058");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetOrientation[] __asm__("s_09835cec");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestStartAutomaticScroll __asm__("d_09d0f04c");
extern const char textMapviewerMusthaveCGMapViewImplRequestStartAutomaticScroll[] __asm__("s_09835d24");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestStopAutomaticScroll __asm__("d_09d0f040");
extern const char textMapviewerMusthaveCGMapViewImplRequestStopAutomaticScroll[] __asm__("s_09835d64");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetPosition __asm__("d_09d0f034");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetPosition[] __asm__("s_09835da0");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSelectNextPOI __asm__("d_09d0f028");
extern const char textMapviewerMusthaveCGMapViewImplRequestSelectNextPOI[] __asm__("s_09835dd4");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSelectPrevPOI __asm__("d_09d0f01c");
extern const char textMapviewerMusthaveCGMapViewImplRequestSelectPrevPOI[] __asm__("s_09835e0c");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetVisible __asm__("d_09d0f010");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetVisible[] __asm__("s_09835e44");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetVisibleConfirmed __asm__("d_09d0f004");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetVisibleConfirmed[] __asm__("s_09835e78");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetScreenViewport __asm__("d_09d0eff8");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetScreenViewport[] __asm__("s_09835eb4");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetScreenViewportConfir __asm__("d_09d0efec");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetScreenViewportConfir[] __asm__("s_09835ef0");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetViewportFrame __asm__("d_09d0efe0");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetViewportFrame[] __asm__("s_09835f34");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetAppearance __asm__("d_09d0efd4");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetAppearance[] __asm__("s_09835f70");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestFreeze __asm__("d_09d0efc8");
extern const char textMapviewerMusthaveCGMapViewImplRequestFreeze[] __asm__("s_09835fa8");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestUnfreeze __asm__("d_09d0efbc");
extern const char textMapviewerMusthaveCGMapViewImplRequestUnfreeze[] __asm__("s_09835fd8");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestUnfreezeConfirmed __asm__("d_09d0efb0");
extern const char textMapviewerMusthaveCGMapViewImplRequestUnfreezeConfirmed[] __asm__("s_0983600c");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplResponseUnfreezeConfirmedPubli __asm__("d_09d0efa4");
extern const char textMapviewerMusthaveCGMapViewImplResponseUnfreezeConfirmedPubli[] __asm__("s_09836048");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetUp __asm__("d_09d0ef98");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetUp[] __asm__("s_0983608c");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestStartSoftScrollingCurve __asm__("d_09d0ef8c");
extern const char textMapviewerMusthaveCGMapViewImplRequestStartSoftScrollingCurve[] __asm__("s_098360bc");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestStopSoftScrollingCurve __asm__("d_09d0ef80");
extern const char textMapviewerMusthaveCGMapViewImplRequestStopSoftScrollingCurve[] __asm__("s_098360fc");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestGetGeoPosition __asm__("d_09d0ef74");
extern const char textMapviewerMusthaveCGMapViewImplRequestGetGeoPosition[] __asm__("s_0983613c");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestScrollToGeoPosition __asm__("d_09d0ef68");
extern const char textMapviewerMusthaveCGMapViewImplRequestScrollToGeoPosition[] __asm__("s_09836174");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestScrollToPosition __asm__("d_09d0ef5c");
extern const char textMapviewerMusthaveCGMapViewImplRequestScrollToPosition[] __asm__("s_098361b0");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestGetMapViewport __asm__("d_09d0ef50");
extern const char textMapviewerMusthaveCGMapViewImplRequestGetMapViewport[] __asm__("s_098361ec");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetStartDestinationView __asm__("d_09d0ef44");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetStartDestinationView[] __asm__("s_09836224");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestStartAutomaticRotation __asm__("d_09d0ef38");
extern const char textMapviewerMusthaveCGMapViewImplRequestStartAutomaticRotation[] __asm__("s_09836268");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestStopAutomaticRotation __asm__("d_09d0ef2c");
extern const char textMapviewerMusthaveCGMapViewImplRequestStopAutomaticRotation[] __asm__("s_098362a8");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestTestNewFeature __asm__("d_09d0ef20");
extern const char textMapviewerMusthaveCGMapViewImplRequestTestNewFeature[] __asm__("s_098362e8");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetTmcVisible __asm__("d_09d0ef14");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetTmcVisible[] __asm__("s_09836320");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetCarsorPosition __asm__("d_09d0ef08");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetCarsorPosition[] __asm__("s_09836358");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetPOIVisibility __asm__("d_09d0eefc");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetPOIVisibility[] __asm__("s_09836394");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetCameraParameter __asm__("d_09d0eef0");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetCameraParameter[] __asm__("s_098363d0");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetMapViewtype __asm__("d_09d0eee4");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetMapViewtype[] __asm__("s_0983640c");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetRouteAttributes __asm__("d_09d0eed8");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetRouteAttributes[] __asm__("s_09836444");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestZoomToRoutes __asm__("d_09d0eecc");
extern const char textMapviewerMusthaveCGMapViewImplRequestZoomToRoutes[] __asm__("s_09836480");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestScrollRoute __asm__("d_09d0eec0");
extern const char textMapviewerMusthaveCGMapViewImplRequestScrollRoute[] __asm__("s_098364b8");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestStartScrollRoute __asm__("d_09d0eeb4");
extern const char textMapviewerMusthaveCGMapViewImplRequestStartScrollRoute[] __asm__("s_098364ec");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestStopScrollRoute __asm__("d_09d0eea8");
extern const char textMapviewerMusthaveCGMapViewImplRequestStopScrollRoute[] __asm__("s_09836528");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetZoomLevel __asm__("d_09d0ee9c");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetZoomLevel[] __asm__("s_09836560");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetCrosshairPos __asm__("d_09d0ee90");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetCrosshairPos[] __asm__("s_09836598");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetMapViewportWithTwoPo __asm__("d_09d0ee84");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetMapViewportWithTwoPo[] __asm__("s_098365d0");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetObjectVisibility __asm__("d_09d0ee78");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetObjectVisibility[] __asm__("s_09836614");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetRegion __asm__("d_09d0ee6c");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetRegion[] __asm__("s_09836650");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSelectPOI __asm__("d_09d0ee60");
extern const char textMapviewerMusthaveCGMapViewImplRequestSelectPOI[] __asm__("s_09836684");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSelectPOIByObjectID __asm__("d_09d0ee54");
extern const char textMapviewerMusthaveCGMapViewImplRequestSelectPOIByObjectID[] __asm__("s_098366b8");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetVisibleTmcMessages __asm__("d_09d0ee48");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetVisibleTmcMessages[] __asm__("s_098366f4");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetShading __asm__("d_09d0ee3c");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetShading[] __asm__("s_09836734");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestUnpackPOIContainer __asm__("d_09d0ee30");
extern const char textMapviewerMusthaveCGMapViewImplRequestUnpackPOIContainer[] __asm__("s_09836768");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplResponseUnpackPOIContainer __asm__("d_09d0ee24");
extern const char textMapviewerMusthaveCGMapViewImplResponseUnpackPOIContainer[] __asm__("s_098367a4");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestZoomToManeuver __asm__("d_09d0ee18");
extern const char textMapviewerMusthaveCGMapViewImplRequestZoomToManeuver[] __asm__("s_098367e0");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetTargetPOIs __asm__("d_09d0ee0c");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetTargetPOIs[] __asm__("s_09836818");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSelectMapElement __asm__("d_09d0ee00");
extern const char textMapviewerMusthaveCGMapViewImplRequestSelectMapElement[] __asm__("s_09836850");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetPOISelectionState __asm__("d_09d0edf4");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetPOISelectionState[] __asm__("s_0983688c");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSearchInfoForPosition __asm__("d_09d0ede8");
extern const char textMapviewerMusthaveCGMapViewImplRequestSearchInfoForPosition[] __asm__("s_098368cc");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSearchInfoForArea __asm__("d_09d0eddc");
extern const char textMapviewerMusthaveCGMapViewImplRequestSearchInfoForArea[] __asm__("s_0983690c");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplResponseSetVisiblePublic __asm__("d_09d0edd0");
extern const char textMapviewerMusthaveCGMapViewImplResponseSetVisiblePublic[] __asm__("s_09836948");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestChangeCarUpdateInterval __asm__("d_09d0edc4");
extern const char textMapviewerMusthaveCGMapViewImplRequestChangeCarUpdateInterval[] __asm__("s_09836984");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestSetCitymodelVisible __asm__("d_09d0edb8");
extern const char textMapviewerMusthaveCGMapViewImplRequestSetCitymodelVisible[] __asm__("s_098369c4");
extern const CHBTraceInfo traceMapviewerMusthaveCGMapViewImplRequestStartAutomaticScrollByI __asm__("d_09d0edac");
extern const char textMapviewerMusthaveCGMapViewImplRequestStartAutomaticScrollByI[] __asm__("s_09836a00");
extern const CHBTraceInfo traceMapviewerMapviewCGMapViewImplCGMapViewImpl __asm__("d_09d0eda0");
extern const char textMapviewerMapviewCGMapViewImplCGMapViewImpl[] __asm__("s_09836a44");
extern const CHBTraceInfo traceMapviewerMapviewCGMapViewImplSetScale __asm__("d_09d0ed94");
extern const char textMapviewerMapviewCGMapViewImplSetScale[] __asm__("s_09836a74");
extern const CHBTraceInfo traceMapviewerMapviewCGMapViewImplSetRotation __asm__("d_09d0ed88");
extern const char textMapviewerMapviewCGMapViewImplSetRotation[] __asm__("s_09836aa0");
extern const CHBTraceInfo traceMapviewerMapviewCGMapViewImplSetVisible __asm__("d_09d0ed7c");
extern const char textMapviewerMapviewCGMapViewImplSetVisible[] __asm__("s_09836acc");
extern const CHBTraceInfo traceMapviewerMapviewCGMapViewImplSetOrientation __asm__("d_09d0ed70");
extern const char textMapviewerMapviewCGMapViewImplSetOrientation[] __asm__("s_09836af8");
extern const CHBTraceInfo traceMapviewerMapviewCGMapViewImplSetDrawjobdone __asm__("d_09d0ed64");
extern const char textMapviewerMapviewCGMapViewImplSetDrawjobdone[] __asm__("s_09836b28");
extern const CHBTraceInfo traceMapviewerMapviewCGMapViewImplSetMapReady __asm__("d_09d0ed58");
extern const char textMapviewerMapviewCGMapViewImplSetMapReady[] __asm__("s_09836b58");
extern const CHBTraceInfo traceMapviewerMapviewCGMapViewImplSetPosition __asm__("d_09d0ed4c");
extern const char textMapviewerMapviewCGMapViewImplSetPosition[] __asm__("s_09836b84");
extern const CHBTraceInfo traceMapviewerMapviewCGMapViewImplSetVisibleRoutes __asm__("d_09d0ed40");
extern const char textMapviewerMapviewCGMapViewImplSetVisibleRoutes[] __asm__("s_09836bb0");
extern const CHBTraceInfo traceMapviewerMapviewCGMapViewImplSetAvailableRoutes __asm__("d_09d0ed34");
extern const char textMapviewerMapviewCGMapViewImplSetAvailableRoutes[] __asm__("s_09836be4");
extern const CHBTraceInfo traceMapviewerMapviewCGMapViewImplSetAlternativeRouteStyles __asm__("d_09d0ed28");
extern const char textMapviewerMapviewCGMapViewImplSetAlternativeRouteStyles[] __asm__("s_09836c18");
extern const CHBTraceInfo traceMapviewerMapviewCGMapViewImplIsEverySysInfoOK __asm__("d_09d0ed1c");
extern const char textMapviewerMapviewCGMapViewImplIsEverySysInfoOK[] __asm__("s_09836c54");
extern const CHBTraceInfo traceMapviewerMapviewCGMapViewImplResponseInfoForSelectedPOI __asm__("d_09d0ed10");
extern const char textMapviewerMapviewCGMapViewImplResponseInfoForSelectedPOI[] __asm__("s_09836c88");
extern const CHBTraceInfo traceMapviewerMapviewCGMapViewImplResponseInfoForArea __asm__("d_09d0ed04");
extern const char textMapviewerMapviewCGMapViewImplResponseInfoForArea[] __asm__("s_09836cc4");
extern const CHBTraceInfo traceMapviewerMapviewCGMapViewImplResponseInfoForPosition __asm__("d_09d0ecf8");
extern const char textMapviewerMapviewCGMapViewImplResponseInfoForPosition[] __asm__("s_09836cf8");
extern const CHBTraceInfo traceMapviewerMapviewCGMapViewImplOutputObjectInfo __asm__("d_09d0ecec");
extern const char textMapviewerMapviewCGMapViewImplOutputObjectInfo[] __asm__("s_09836d30");
extern const CHBTraceInfo traceMapviewerMapviewCGMapViewImplPropertyChanged __asm__("d_09d0ece0");
extern const char textMapviewerMapviewCGMapViewImplPropertyChanged[] __asm__("s_09836d64");
extern const CHBTraceInfo traceCallbackMapViewerCGDummyMapEventConsumerProcessEvent __asm__("d_09d0ecd4");
extern const char textCallbackMapViewerCGDummyMapEventConsumerProcessEvent[] __asm__("s_09836d94");
extern const CHBTraceInfo traceCallbackMapViewerCGTestAttributeConsumerEventLogs __asm__("d_09d0ecc8");
extern const char textCallbackMapViewerCGTestAttributeConsumerEventLogs[] __asm__("s_09836dcc");
extern CGMapViewListeners mapViewListeners __asm__("d_09d0ebb0");
extern CGMapViewCallbacks mapViewCallbacks __asm__("d_09d0ebe0");
extern CGMapViewFeatures mapViewFeatures __asm__("d_09d0ec08");
extern CGMapViewState viewState __asm__("d_09d0ec88");
extern CGMapViewRequests mapViewRequests __asm__("d_09d0ec9c");
extern const CHBTraceInfo traceCallbackMapViewerRouteBrowserDumps __asm__("d_09d0eba4");
extern const char textCallbackMapViewerRouteBrowserDumps[] __asm__("s_09836e04");
extern CRequestInfo requestInfoMapViewerZoomToManeuver __asm__("d_09d0eb88");
void handleMapViewerZoomToManeuver() __asm__("FUN_08d402bc");
extern const char nameMapViewerZoomToManeuver[] __asm__("s_09836e2c");
extern const char helpMapViewerZoomToManeuver[] __asm__("s_0983515c");
extern CParameterInfo parameterInfoMapViewerZoomToManeuverRoleName __asm__("d_09d0eb78");
extern const char textRoleName[] __asm__("s_09836e48");
extern CResultInfo resultInfoMapViewerZoomToManeuverResult __asm__("d_09d0eb70");
extern const char textResult[] __asm__("s_09836e54");
extern CRequestInfo requestInfoMapViewerStartAnimation __asm__("d_09d0eb54");
void handleMapViewerStartAnimation() __asm__("FUN_08d4036c");
extern const char nameMapViewerStartAnimation[] __asm__("s_09836e5c");
extern const char helpMapViewerStartAnimation[] __asm__("s_09836e78");
extern CParameterInfo parameterInfoMapViewerStartAnimationRoleName __asm__("d_09d0eb44");
extern CParameterInfo parameterInfoMapViewerStartAnimationTimeToRotate __asm__("d_09d0eb34");
extern const char textTimeToRotate[] __asm__("s_09836e98");
extern CParameterInfo parameterInfoMapViewerStartAnimationTimeToScroll __asm__("d_09d0eb24");
extern const char textTimeToScroll[] __asm__("s_09836ea8");
extern CParameterInfo parameterInfoMapViewerStartAnimationScale __asm__("d_09d0eb14");
extern const char textScale[] __asm__("s_09836eb8");
extern CResultInfo resultInfoMapViewerStartAnimationResult __asm__("d_09d0eb0c");
extern CRequestInfo requestInfoMapViewerSetMapMode __asm__("d_09d0eaf0");
void handleMapViewerSetMapMode() __asm__("FUN_08d405c0");
extern const char nameMapViewerSetMapMode[] __asm__("s_09836ec0");
extern const char helpMapViewerSetMapMode[] __asm__("s_09836ed8");
extern CParameterInfo parameterInfoMapViewerSetMapModeRoleName __asm__("d_09d0eae0");
extern CParameterInfo parameterInfoMapViewerSetMapModeMode __asm__("d_09d0ead0");
extern const char textMode[] __asm__("s_09836f48");
extern CResultInfo resultInfoMapViewerSetMapModeResult __asm__("d_09d0eac8");
extern CRequestInfo requestInfoMapViewerSetZoomLevel __asm__("d_09d0eaac");
void handleMapViewerSetZoomLevel() __asm__("FUN_08d40688");
extern const char nameMapViewerSetZoomLevel[] __asm__("s_09836f50");
extern const char helpMapViewerSetZoomLevel[] __asm__("s_09836f68");
extern CParameterInfo parameterInfoMapViewerSetZoomLevelRoleName __asm__("d_09d0ea9c");
extern CParameterInfo parameterInfoMapViewerSetZoomLevelScale __asm__("d_09d0ea8c");
extern CResultInfo resultInfoMapViewerSetZoomLevelResult __asm__("d_09d0ea84");
extern CRequestInfo requestInfoMapViewerSetRotation __asm__("d_09d0ea68");
void handleMapViewerSetRotation() __asm__("FUN_08d4075c");
extern const char nameMapViewerSetRotation[] __asm__("s_09836f80");
extern const char helpMapViewerSetRotation[] __asm__("s_09836f98");
extern CParameterInfo parameterInfoMapViewerSetRotationRoleName __asm__("d_09d0ea58");
extern CParameterInfo parameterInfoMapViewerSetRotationAngle __asm__("d_09d0ea48");
extern const char textAngle[] __asm__("s_09836fb8");
extern CResultInfo resultInfoMapViewerSetRotationResult __asm__("d_09d0ea40");
extern CRequestInfo requestInfoMapViewerSetMapViewport __asm__("d_09d0ea24");
void handleMapViewerSetMapViewport() __asm__("FUN_08d40820");
extern const char nameMapViewerSetMapViewport[] __asm__("s_09836fc0");
extern const char helpMapViewerSetMapViewport[] __asm__("s_09836fdc");
extern CParameterInfo parameterInfoMapViewerSetMapViewportRoleName __asm__("d_09d0ea14");
extern CParameterInfo parameterInfoMapViewerSetMapViewportX __asm__("d_09d0ea04");
extern const char textX[] __asm__("s_09836ff8");
extern CParameterInfo parameterInfoMapViewerSetMapViewportY __asm__("d_09d0e9f4");
extern const char textY[] __asm__("s_09836ffc");
extern CParameterInfo parameterInfoMapViewerSetMapViewportRotation __asm__("d_09d0e9e4");
extern const char textRotation[] __asm__("s_09837000");
extern CParameterInfo parameterInfoMapViewerSetMapViewportScale __asm__("d_09d0e9d4");
extern CResultInfo resultInfoMapViewerSetMapViewportResult __asm__("d_09d0e9cc");
extern CRequestInfo requestInfoMapViewerSetOrientation __asm__("d_09d0e9b0");
void handleMapViewerSetOrientation() __asm__("FUN_08d40958");
extern const char nameMapViewerSetOrientation[] __asm__("s_0983700c");
extern const char helpMapViewerSetOrientation[] __asm__("s_09837028");
extern CParameterInfo parameterInfoMapViewerSetOrientationRoleName __asm__("d_09d0e9a0");
extern CParameterInfo parameterInfoMapViewerSetOrientationOrientation __asm__("d_09d0e990");
extern const char textOrientation[] __asm__("s_09837094");
extern CResultInfo resultInfoMapViewerSetOrientationResult __asm__("d_09d0e988");
extern CRequestInfo requestInfoMapViewerStartAutomaticScroll __asm__("d_09d0e96c");
void handleMapViewerStartAutomaticScroll() __asm__("FUN_08d40a20");
extern const char nameMapViewerStartAutomaticScroll[] __asm__("s_098370a0");
extern const char helpMapViewerStartAutomaticScroll[] __asm__("s_098370c0");
extern CParameterInfo parameterInfoMapViewerStartAutomaticScrollRoleName __asm__("d_09d0e95c");
extern CParameterInfo parameterInfoMapViewerStartAutomaticScrollX __asm__("d_09d0e94c");
extern CParameterInfo parameterInfoMapViewerStartAutomaticScrollY __asm__("d_09d0e93c");
extern CParameterInfo parameterInfoMapViewerStartAutomaticScrollTimeInterval __asm__("d_09d0e92c");
extern const char textTimeInterval[] __asm__("s_098370d4");
extern CResultInfo resultInfoMapViewerStartAutomaticScrollResult __asm__("d_09d0e924");
extern CRequestInfo requestInfoMapViewerStartAutomaticScrollByIndex __asm__("d_09d0e908");
void handleMapViewerStartAutomaticScrollByIndex() __asm__("FUN_08d40b08");
extern const char nameMapViewerStartAutomaticScrollByIndex[] __asm__("s_098370e4");
extern const char helpMapViewerStartAutomaticScrollByIndex[] __asm__("s_0983710c");
extern CParameterInfo parameterInfoMapViewerStartAutomaticScrollByIndexRoleName __asm__("d_09d0e8f8");
extern CParameterInfo parameterInfoMapViewerStartAutomaticScrollByIndexIndex __asm__("d_09d0e8e8");
extern const char textIndex[] __asm__("s_0983713c");
extern CParameterInfo parameterInfoMapViewerStartAutomaticScrollByIndexScrollDirX __asm__("d_09d0e8d8");
extern const char textScrollDirX[] __asm__("s_09837144");
extern CParameterInfo parameterInfoMapViewerStartAutomaticScrollByIndexScrollDirY __asm__("d_09d0e8c8");
extern const char textScrollDirY[] __asm__("s_09837150");
extern CResultInfo resultInfoMapViewerStartAutomaticScrollByIndexResult __asm__("d_09d0e8c0");
extern CRequestInfo requestInfoMapViewerStopAutomaticScroll __asm__("d_09d0e8a4");
void handleMapViewerStopAutomaticScroll() __asm__("FUN_08d40bf8");
extern const char nameMapViewerStopAutomaticScroll[] __asm__("s_0983715c");
extern const char helpMapViewerStopAutomaticScroll[] __asm__("s_0983717c");
extern CParameterInfo parameterInfoMapViewerStopAutomaticScrollRoleName __asm__("d_09d0e894");
extern CResultInfo resultInfoMapViewerStopAutomaticScrollResult __asm__("d_09d0e88c");
extern CRequestInfo requestInfoMapViewerStartSoftScrollingCurve __asm__("d_09d0e870");
void handleMapViewerStartSoftScrollingCurve() __asm__("FUN_08d40ca4");
extern const char nameMapViewerStartSoftScrollingCurve[] __asm__("s_0983718c");
extern const char helpMapViewerStartSoftScrollingCurve[] __asm__("s_098371b0");
extern CParameterInfo parameterInfoMapViewerStartSoftScrollingCurveRoleName __asm__("d_09d0e860");
extern CParameterInfo parameterInfoMapViewerStartSoftScrollingCurveDirection __asm__("d_09d0e850");
extern const char textDirection[] __asm__("s_098371cc");
extern CParameterInfo parameterInfoMapViewerStartSoftScrollingCurveCurveScrollingTimeInterval __asm__("d_09d0e840");
extern const char textCurveScrollingTimeInterval[] __asm__("s_098371d8");
extern CParameterInfo parameterInfoMapViewerStartSoftScrollingCurveAutomaticScrollingTimeInterval __asm__("d_09d0e830");
extern const char textAutomaticScrollingTimeInterval[] __asm__("s_098371f4");
extern CParameterInfo parameterInfoMapViewerStartSoftScrollingCurveMaxScrollSpeed __asm__("d_09d0e820");
extern const char textMaxScrollSpeed[] __asm__("s_09837214");
extern CResultInfo resultInfoMapViewerStartSoftScrollingCurveResult __asm__("d_09d0e818");
extern CRequestInfo requestInfoMapViewerStartAutomaticRotation __asm__("d_09d0e7fc");
void handleMapViewerStartAutomaticRotation() __asm__("FUN_08d40dc8");
extern const char nameMapViewerStartAutomaticRotation[] __asm__("s_09837224");
extern const char helpMapViewerStartAutomaticRotation[] __asm__("s_09837248");
extern CParameterInfo parameterInfoMapViewerStartAutomaticRotationRoleName __asm__("d_09d0e7ec");
extern CParameterInfo parameterInfoMapViewerStartAutomaticRotationDirection __asm__("d_09d0e7dc");
extern CParameterInfo parameterInfoMapViewerStartAutomaticRotationTimeInterval __asm__("d_09d0e7cc");
extern CResultInfo resultInfoMapViewerStartAutomaticRotationResult __asm__("d_09d0e7c4");
extern CRequestInfo requestInfoMapViewerStopAutomaticRotation __asm__("d_09d0e7a8");
void handleMapViewerStopAutomaticRotation() __asm__("FUN_08d40ea0");
extern const char nameMapViewerStopAutomaticRotation[] __asm__("s_09837264");
extern const char helpMapViewerStopAutomaticRotation[] __asm__("s_09837284");
extern CParameterInfo parameterInfoMapViewerStopAutomaticRotationRoleName __asm__("d_09d0e798");
extern CResultInfo resultInfoMapViewerStopAutomaticRotationResult __asm__("d_09d0e790");
extern CRequestInfo requestInfoMapViewerScrollToPosition __asm__("d_09d0e774");
void handleMapViewerScrollToPosition() __asm__("FUN_08d40f4c");
extern const char nameMapViewerScrollToPosition[] __asm__("s_098372a0");
extern const char helpMapViewerScrollToPosition[] __asm__("s_098372bc");
extern CParameterInfo parameterInfoMapViewerScrollToPositionRoleName __asm__("d_09d0e764");
extern CParameterInfo parameterInfoMapViewerScrollToPositionDirectionX __asm__("d_09d0e754");
extern const char textDirectionX[] __asm__("s_098372f8");
extern CParameterInfo parameterInfoMapViewerScrollToPositionDirectionY __asm__("d_09d0e744");
extern const char textDirectionY[] __asm__("s_09837304");
extern CParameterInfo parameterInfoMapViewerScrollToPositionEnableSoftScrolling __asm__("d_09d0e734");
extern const char textEnableSoftScrolling[] __asm__("s_09837310");
extern CParameterInfo parameterInfoMapViewerScrollToPositionScrollingSpeed __asm__("d_09d0e724");
extern const char textScrollingSpeed[] __asm__("s_09837324");
extern CParameterInfo parameterInfoMapViewerScrollToPositionAutomaticScrollingTimeInterval __asm__("d_09d0e714");
extern CParameterInfo parameterInfoMapViewerScrollToPositionCurveScrollingTimeInterval __asm__("d_09d0e704");
extern CResultInfo resultInfoMapViewerScrollToPositionResult __asm__("d_09d0e6fc");
extern CRequestInfo requestInfoMapViewerScrollToGeoPosition __asm__("d_09d0e6e0");
void handleMapViewerScrollToGeoPosition() __asm__("FUN_08d410f0");
extern const char nameMapViewerScrollToGeoPosition[] __asm__("s_09837334");
extern CParameterInfo parameterInfoMapViewerScrollToGeoPositionRoleName __asm__("d_09d0e6d0");
extern CParameterInfo parameterInfoMapViewerScrollToGeoPositionDestGeoPosX __asm__("d_09d0e6c0");
extern const char textDestGeoPosX[] __asm__("s_09837354");
extern CParameterInfo parameterInfoMapViewerScrollToGeoPositionDestGeoPosY __asm__("d_09d0e6b0");
extern const char textDestGeoPosY[] __asm__("s_09837360");
extern CParameterInfo parameterInfoMapViewerScrollToGeoPositionEnableSoftScrolling __asm__("d_09d0e6a0");
extern CParameterInfo parameterInfoMapViewerScrollToGeoPositionScrollingSpeed __asm__("d_09d0e690");
extern CParameterInfo parameterInfoMapViewerScrollToGeoPositionAutomaticScrollingTimeInterval __asm__("d_09d0e680");
extern CParameterInfo parameterInfoMapViewerScrollToGeoPositionCurveScrollingTimeInterval __asm__("d_09d0e670");
extern CResultInfo resultInfoMapViewerScrollToGeoPositionResult __asm__("d_09d0e668");
extern CRequestInfo requestInfoMapViewerScrollRoute __asm__("d_09d0e64c");
void handleMapViewerScrollRoute() __asm__("FUN_08d41294");
extern const char nameMapViewerScrollRoute[] __asm__("s_0983736c");
extern const char helpMapViewerScrollRoute[] __asm__("s_09837384");
extern CParameterInfo parameterInfoMapViewerScrollRouteRoleName __asm__("d_09d0e63c");
extern CParameterInfo parameterInfoMapViewerScrollRouteStartPos __asm__("d_09d0e62c");
extern const char textStartPos[] __asm__("s_098373b4");
extern CParameterInfo parameterInfoMapViewerScrollRouteDistance __asm__("d_09d0e61c");
extern const char textDistance[] __asm__("s_098373c0");
extern CParameterInfo parameterInfoMapViewerScrollRoutePassCarPos __asm__("d_09d0e60c");
extern const char textPassCarPos[] __asm__("s_098373cc");
extern CResultInfo resultInfoMapViewerScrollRouteResult __asm__("d_09d0e604");
extern CRequestInfo requestInfoMapViewerStartScrollRoute __asm__("d_09d0e5e8");
void handleMapViewerStartScrollRoute() __asm__("FUN_08d413dc");
extern const char nameMapViewerStartScrollRoute[] __asm__("s_098373d8");
extern const char helpMapViewerStartScrollRoute[] __asm__("s_098373f4");
extern CParameterInfo parameterInfoMapViewerStartScrollRouteRoleName __asm__("d_09d0e5d8");
extern CParameterInfo parameterInfoMapViewerStartScrollRouteStartPos __asm__("d_09d0e5c8");
extern CParameterInfo parameterInfoMapViewerStartScrollRouteBackward __asm__("d_09d0e5b8");
extern const char textBackward[] __asm__("s_0983742c");
extern CParameterInfo parameterInfoMapViewerStartScrollRoutePassCarPos __asm__("d_09d0e5a8");
extern CResultInfo resultInfoMapViewerStartScrollRouteResult __asm__("d_09d0e5a0");
extern CRequestInfo requestInfoMapViewerStopScrollRoute __asm__("d_09d0e584");
void handleMapViewerStopScrollRoute() __asm__("FUN_08d41528");
extern const char nameMapViewerStopScrollRoute[] __asm__("s_09837438");
extern const char helpMapViewerStopScrollRoute[] __asm__("s_09837454");
extern CParameterInfo parameterInfoMapViewerStopScrollRouteRoleName __asm__("d_09d0e574");
extern CResultInfo resultInfoMapViewerStopScrollRouteResult __asm__("d_09d0e56c");
extern CRequestInfo requestInfoMapViewerGetAntiAliasing __asm__("d_09d0e550");
void handleMapViewerGetAntiAliasing() __asm__("FUN_08d41644");
extern const char nameMapViewerGetAntiAliasing[] __asm__("s_0983748c");
extern CParameterInfo parameterInfoMapViewerGetAntiAliasingRoleName __asm__("d_09d0e540");
extern CResultInfo resultInfoMapViewerGetAntiAliasingResult __asm__("d_09d0e538");
extern CRequestInfo requestInfoMapViewerSetAntiAliasing __asm__("d_09d0e51c");
void handleMapViewerSetAntiAliasing() __asm__("FUN_08d41730");
extern const char nameMapViewerSetAntiAliasing[] __asm__("s_098374a8");
extern CParameterInfo parameterInfoMapViewerSetAntiAliasingRoleName __asm__("d_09d0e50c");
extern CParameterInfo parameterInfoMapViewerSetAntiAliasingSetting __asm__("d_09d0e4fc");
extern const char textSetting[] __asm__("s_098374c4");
extern CParameterInfo parameterInfoMapViewerSetAntiAliasingState __asm__("d_09d0e4ec");
extern const char textState[] __asm__("s_098374cc");
extern CResultInfo resultInfoMapViewerSetAntiAliasingResult __asm__("d_09d0e4e4");
extern CRequestInfo requestInfoMapViewerStopSoftScrollingCurve __asm__("d_09d0e4c8");
void handleMapViewerStopSoftScrollingCurve() __asm__("FUN_08d4181c");
extern const char nameMapViewerStopSoftScrollingCurve[] __asm__("s_098374d4");
extern const char helpMapViewerStopSoftScrollingCurve[] __asm__("s_098374f8");
extern CParameterInfo parameterInfoMapViewerStopSoftScrollingCurveRoleName __asm__("d_09d0e4b8");
extern CResultInfo resultInfoMapViewerStopSoftScrollingCurveResult __asm__("d_09d0e4b0");
extern CRequestInfo requestInfoMapViewerSetCarsorPosition __asm__("d_09d0e494");
void handleMapViewerSetCarsorPosition() __asm__("FUN_08d418c8");
extern const char nameMapViewerSetCarsorPosition[] __asm__("s_09837514");
extern const char helpMapViewerSetCarsorPosition[] __asm__("s_09837530");
extern CParameterInfo parameterInfoMapViewerSetCarsorPositionRoleName __asm__("d_09d0e484");
extern CParameterInfo parameterInfoMapViewerSetCarsorPositionXPosition __asm__("d_09d0e474");
extern const char textXPosition[] __asm__("s_09837584");
extern CParameterInfo parameterInfoMapViewerSetCarsorPositionYPosition __asm__("d_09d0e464");
extern const char textYPosition[] __asm__("s_09837590");
extern CResultInfo resultInfoMapViewerSetCarsorPositionResult __asm__("d_09d0e45c");
extern CRequestInfo requestInfoMapViewerSetPosition __asm__("d_09d0e440");
void handleMapViewerSetPosition() __asm__("FUN_08d419a4");
extern const char nameMapViewerSetPosition[] __asm__("s_0983759c");
extern const char helpMapViewerSetPosition[] __asm__("s_098375b4");
extern CParameterInfo parameterInfoMapViewerSetPositionRoleName __asm__("d_09d0e430");
extern CParameterInfo parameterInfoMapViewerSetPositionX __asm__("d_09d0e420");
extern CParameterInfo parameterInfoMapViewerSetPositionY __asm__("d_09d0e410");
extern CResultInfo resultInfoMapViewerSetPositionResult __asm__("d_09d0e408");
extern CRequestInfo requestInfoMapViewerSelectNextPOI __asm__("d_09d0e3ec");
void handleMapViewerSelectNextPOI() __asm__("FUN_08d41a90");
extern const char nameMapViewerSelectNextPOI[] __asm__("s_098375d8");
extern const char helpMapViewerSelectNextPOI[] __asm__("s_098375f0");
extern CParameterInfo parameterInfoMapViewerSelectNextPOIRoleName __asm__("d_09d0e3dc");
extern CResultInfo resultInfoMapViewerSelectNextPOIResult __asm__("d_09d0e3d4");
extern CRequestInfo requestInfoMapViewerSelectPOI __asm__("d_09d0e3b8");
void handleMapViewerSelectPOI() __asm__("FUN_08d41b3c");
extern const char nameMapViewerSelectPOI[] __asm__("s_09837600");
extern const char helpMapViewerSelectPOI[] __asm__("s_09837614");
extern CParameterInfo parameterInfoMapViewerSelectPOIRoleName __asm__("d_09d0e3a8");
extern CParameterInfo parameterInfoMapViewerSelectPOIXpos __asm__("d_09d0e398");
extern const char textXpos[] __asm__("s_09837630");
extern CParameterInfo parameterInfoMapViewerSelectPOIYpos __asm__("d_09d0e388");
extern const char textYpos[] __asm__("s_09837638");
extern CParameterInfo parameterInfoMapViewerSelectPOIDiameter __asm__("d_09d0e378");
extern const char textDiameter[] __asm__("s_09837640");
extern CResultInfo resultInfoMapViewerSelectPOIResult __asm__("d_09d0e370");
extern CRequestInfo requestInfoMapViewerSelectTMC __asm__("d_09d0e354");
void handleMapViewerSelectTMC() __asm__("FUN_08d41c28");
extern const char nameMapViewerSelectTMC[] __asm__("s_0983764c");
extern const char helpMapViewerSelectTMC[] __asm__("s_09837660");
extern CParameterInfo parameterInfoMapViewerSelectTMCRoleName __asm__("d_09d0e344");
extern CParameterInfo parameterInfoMapViewerSelectTMCOffset __asm__("d_09d0e334");
extern const char textOffset[] __asm__("s_098376a0");
extern CResultInfo resultInfoMapViewerSelectTMCResult __asm__("d_09d0e32c");
extern CRequestInfo requestInfoMapViewerSelectPOIByID __asm__("d_09d0e310");
void handleMapViewerSelectPOIByID() __asm__("FUN_08d41d70");
extern const char nameMapViewerSelectPOIByID[] __asm__("s_098376a8");
extern const char helpMapViewerSelectPOIByID[] __asm__("s_098376c0");
extern CParameterInfo parameterInfoMapViewerSelectPOIByIDRoleName __asm__("d_09d0e300");
extern CParameterInfo parameterInfoMapViewerSelectPOIByIDHigh __asm__("d_09d0e2f0");
extern const char textHigh[] __asm__("s_098376dc");
extern CParameterInfo parameterInfoMapViewerSelectPOIByIDLow __asm__("d_09d0e2e0");
extern const char textLow[] __asm__("s_098376e4");
extern CParameterInfo parameterInfoMapViewerSelectPOIByIDTilehandle __asm__("d_09d0e2d0");
extern const char textTilehandle[] __asm__("s_098376e8");
extern CParameterInfo parameterInfoMapViewerSelectPOIByIDElementIndex __asm__("d_09d0e2c0");
extern const char textElementIndex[] __asm__("s_098376f4");
extern CParameterInfo parameterInfoMapViewerSelectPOIByIDGeoX __asm__("d_09d0e2b0");
extern const char textGeoX[] __asm__("s_09837704");
extern CParameterInfo parameterInfoMapViewerSelectPOIByIDGeoY __asm__("d_09d0e2a0");
extern const char textGeoY[] __asm__("s_0983770c");
extern CParameterInfo parameterInfoMapViewerSelectPOIByIDPOIType __asm__("d_09d0e290");
extern const char textPOIType[] __asm__("s_09837714");
extern CResultInfo resultInfoMapViewerSelectPOIByIDResult __asm__("d_09d0e288");
extern CRequestInfo requestInfoMapViewerSelectPrevPOI __asm__("d_09d0e26c");
void handleMapViewerSelectPrevPOI() __asm__("FUN_08d41eb0");
extern const char nameMapViewerSelectPrevPOI[] __asm__("s_0983771c");
extern CParameterInfo parameterInfoMapViewerSelectPrevPOIRoleName __asm__("d_09d0e25c");
extern CResultInfo resultInfoMapViewerSelectPrevPOIResult __asm__("d_09d0e254");
extern CRequestInfo requestInfoMapViewerSetVisible __asm__("d_09d0e238");
void handleMapViewerSetVisible() __asm__("FUN_08d41f5c");
extern const char nameMapViewerSetVisible[] __asm__("s_09837734");
extern const char helpMapViewerSetVisible[] __asm__("s_0983774c");
extern CParameterInfo parameterInfoMapViewerSetVisibleRoleName __asm__("d_09d0e228");
extern CResultInfo resultInfoMapViewerSetVisibleResult __asm__("d_09d0e220");
extern CRequestInfo requestInfoMapViewerSetScreenViewport __asm__("d_09d0e204");
void handleMapViewerSetScreenViewport() __asm__("FUN_08d46ec4");
extern const char nameMapViewerSetScreenViewport[] __asm__("s_09837780");
extern const char helpMapViewerSetScreenViewport[] __asm__("s_0983779c");
extern CParameterInfo parameterInfoMapViewerSetScreenViewportRoleName __asm__("d_09d0e1f4");
extern CParameterInfo parameterInfoMapViewerSetScreenViewportX __asm__("d_09d0e1e4");
extern CParameterInfo parameterInfoMapViewerSetScreenViewportY __asm__("d_09d0e1d4");
extern CParameterInfo parameterInfoMapViewerSetScreenViewportWidth __asm__("d_09d0e1c4");
extern const char textWidth[] __asm__("s_098377cc");
extern CParameterInfo parameterInfoMapViewerSetScreenViewportHeight __asm__("d_09d0e1b4");
extern const char textHeight[] __asm__("s_098377d4");
extern CResultInfo resultInfoMapViewerSetScreenViewportResult __asm__("d_09d0e1ac");
extern CRequestInfo requestInfoMapViewerSetViewportFrame __asm__("d_09d0e190");
void handleMapViewerSetViewportFrame() __asm__("FUN_08d42020");
extern const char nameMapViewerSetViewportFrame[] __asm__("s_098377dc");
extern const char helpMapViewerSetViewportFrame[] __asm__("s_098377f8");
extern CParameterInfo parameterInfoMapViewerSetViewportFrameRoleName __asm__("d_09d0e180");
extern CParameterInfo parameterInfoMapViewerSetViewportFrameLeft __asm__("d_09d0e170");
extern const char textLeft[] __asm__("s_09837824");
extern CParameterInfo parameterInfoMapViewerSetViewportFrameTop __asm__("d_09d0e160");
extern const char textTop[] __asm__("s_0983782c");
extern CParameterInfo parameterInfoMapViewerSetViewportFrameRight __asm__("d_09d0e150");
extern const char textRight[] __asm__("s_09837830");
extern CParameterInfo parameterInfoMapViewerSetViewportFrameBottom __asm__("d_09d0e140");
extern const char textBottom[] __asm__("s_09837838");
extern CResultInfo resultInfoMapViewerSetViewportFrameResult __asm__("d_09d0e138");
extern CRequestInfo requestInfoMapViewerSetAppearance __asm__("d_09d0e11c");
void handleMapViewerSetAppearance() __asm__("FUN_08d42120");
extern const char nameMapViewerSetAppearance[] __asm__("s_09837840");
extern const char helpMapViewerSetAppearance[] __asm__("s_09837858");
extern CParameterInfo parameterInfoMapViewerSetAppearanceRoleName __asm__("d_09d0e10c");
extern CParameterInfo parameterInfoMapViewerSetAppearanceAppearance __asm__("d_09d0e0fc");
extern const char textAppearance[] __asm__("s_09837878");
extern CParameterInfo parameterInfoMapViewerSetAppearanceShowTMCMap __asm__("d_09d0e0ec");
extern const char textShowTMCMap[] __asm__("s_09837884");
extern CResultInfo resultInfoMapViewerSetAppearanceResult __asm__("d_09d0e0e4");
extern CRequestInfo requestInfoMapViewerFreeze __asm__("d_09d0e0c8");
void handleMapViewerFreeze() __asm__("FUN_08d42224");
extern const char nameMapViewerFreeze[] __asm__("s_09837890");
extern const char helpMapViewerFreeze[] __asm__("s_098378a4");
extern CParameterInfo parameterInfoMapViewerFreezeRoleName __asm__("d_09d0e0b8");
extern CResultInfo resultInfoMapViewerFreezeResult __asm__("d_09d0e0b0");
extern CRequestInfo requestInfoMapViewerUnfreeze __asm__("d_09d0e094");
void handleMapViewerUnfreeze() __asm__("FUN_08d42310");
extern const char nameMapViewerUnfreeze[] __asm__("s_098378cc");
extern const char helpMapViewerUnfreeze[] __asm__("s_098378e0");
extern CParameterInfo parameterInfoMapViewerUnfreezeRoleName __asm__("d_09d0e084");
extern CResultInfo resultInfoMapViewerUnfreezeResult __asm__("d_09d0e07c");
extern CRequestInfo requestInfoMapViewerUnfreezeConfirmed __asm__("d_09d0e060");
void handleMapViewerUnfreezeConfirmed() __asm__("FUN_08d423e0");
extern const char nameMapViewerUnfreezeConfirmed[] __asm__("s_09837904");
extern CParameterInfo parameterInfoMapViewerUnfreezeConfirmedRoleName __asm__("d_09d0e050");
extern CResultInfo resultInfoMapViewerUnfreezeConfirmedResult __asm__("d_09d0e048");
extern CRequestInfo requestInfoMapViewerSaveMapViewport __asm__("d_09d0e02c");
void handleMapViewerSaveMapViewport() __asm__("FUN_08d424cc");
extern const char nameMapViewerSaveMapViewport[] __asm__("s_09837920");
extern const char helpMapViewerSaveMapViewport[] __asm__("s_0983793c");
extern CParameterInfo parameterInfoMapViewerSaveMapViewportRoleName __asm__("d_09d0e01c");
extern CResultInfo resultInfoMapViewerSaveMapViewportResult __asm__("d_09d0e014");
extern CRequestInfo requestInfoMapViewerSetMaxNumberOfManeuverPoints __asm__("d_09d0dff8");
void handleMapViewerSetMaxNumberOfManeuverPoints() __asm__("FUN_08d425b8");
extern const char nameMapViewerSetMaxNumberOfManeuverPoints[] __asm__("s_098379c4");
extern const char helpMapViewerSetMaxNumberOfManeuverPoints[] __asm__("s_098379ec");
extern CParameterInfo parameterInfoMapViewerSetMaxNumberOfManeuverPointsRoleName __asm__("d_09d0dfe8");
extern CParameterInfo parameterInfoMapViewerSetMaxNumberOfManeuverPointsNumber __asm__("d_09d0dfd8");
extern const char textNumber[] __asm__("s_09837a1c");
extern CResultInfo resultInfoMapViewerSetMaxNumberOfManeuverPointsResult __asm__("d_09d0dfd0");
extern CRequestInfo requestInfoMapViewerReadMapViewport __asm__("d_09d0dfb4");
void handleMapViewerReadMapViewport() __asm__("FUN_08d42680");
extern const char nameMapViewerReadMapViewport[] __asm__("s_09837a24");
extern const char helpMapViewerReadMapViewport[] __asm__("s_09837a40");
extern CParameterInfo parameterInfoMapViewerReadMapViewportRoleName __asm__("d_09d0dfa4");
extern CParameterInfo parameterInfoMapViewerReadMapViewportDataSetNr __asm__("d_09d0df94");
extern const char textDataSetNr[] __asm__("s_09837adc");
extern CResultInfo resultInfoMapViewerReadMapViewportResult __asm__("d_09d0df8c");
extern CRequestInfo requestInfoMapViewerRequestInfoForPosition __asm__("d_09d0df70");
void handleMapViewerRequestInfoForPosition() __asm__("FUN_08d4287c");
extern const char nameMapViewerRequestInfoForPosition[] __asm__("s_09837ae8");
extern const char helpMapViewerRequestInfoForPosition[] __asm__("s_09837b0c");
extern CParameterInfo parameterInfoMapViewerRequestInfoForPositionRoleName __asm__("d_09d0df60");
extern CParameterInfo parameterInfoMapViewerRequestInfoForPositionXpos __asm__("d_09d0df50");
extern CParameterInfo parameterInfoMapViewerRequestInfoForPositionYpos __asm__("d_09d0df40");
extern CParameterInfo parameterInfoMapViewerRequestInfoForPositionForPOIs __asm__("d_09d0df30");
extern const char textForPOIs[] __asm__("s_09837b28");
extern CParameterInfo parameterInfoMapViewerRequestInfoForPositionForCities __asm__("d_09d0df20");
extern const char textForCities[] __asm__("s_09837b30");
extern CParameterInfo parameterInfoMapViewerRequestInfoForPositionForStreets __asm__("d_09d0df10");
extern const char textForStreets[] __asm__("s_09837b3c");
extern CResultInfo resultInfoMapViewerRequestInfoForPositionResult __asm__("d_09d0df08");
extern CRequestInfo requestInfoMapViewerSetUp __asm__("d_09d0deec");
void handleMapViewerSetUp() __asm__("FUN_08d48158");
extern const char nameMapViewerSetUp[] __asm__("s_09837b48");
extern const char helpMapViewerSetUp[] __asm__("s_09837b58");
extern CParameterInfo parameterInfoMapViewerSetUpRoleName __asm__("d_09d0dedc");
extern CResultInfo resultInfoMapViewerSetUpResult __asm__("d_09d0ded4");
extern CRequestInfo requestInfoMapViewerRequestGeoPosition __asm__("d_09d0deb8");
void handleMapViewerRequestGeoPosition() __asm__("FUN_08d42a24");
extern const char nameMapViewerRequestGeoPosition[] __asm__("s_09837b6c");
extern const char helpMapViewerRequestGeoPosition[] __asm__("s_09837b8c");
extern CParameterInfo parameterInfoMapViewerRequestGeoPositionRoleName __asm__("d_09d0dea8");
extern CResultInfo resultInfoMapViewerRequestGeoPositionResult __asm__("d_09d0dea0");
extern CRequestInfo requestInfoMapViewerSetStartDestinationViewport __asm__("d_09d0de84");
void handleMapViewerSetStartDestinationViewport() __asm__("FUN_08d42b10");
extern const char nameMapViewerSetStartDestinationViewport[] __asm__("s_09837ba4");
extern const char helpMapViewerSetStartDestinationViewport[] __asm__("s_09837bcc");
extern CParameterInfo parameterInfoMapViewerSetStartDestinationViewportRoleName __asm__("d_09d0de74");
extern CParameterInfo parameterInfoMapViewerSetStartDestinationViewportDestPointX __asm__("d_09d0de64");
extern const char textDestPointX[] __asm__("s_09837c24");
extern CParameterInfo parameterInfoMapViewerSetStartDestinationViewportDestPointY __asm__("d_09d0de54");
extern const char textDestPointY[] __asm__("s_09837c30");
extern CParameterInfo parameterInfoMapViewerSetStartDestinationViewportLeftBorderSize __asm__("d_09d0de44");
extern const char textLeftBorderSize[] __asm__("s_09837c3c");
extern CResultInfo resultInfoMapViewerSetStartDestinationViewportResult __asm__("d_09d0de3c");
extern CRequestInfo requestInfoMapViewerSetMapViewportWithTwoPoints __asm__("d_09d0de20");
void handleMapViewerSetMapViewportWithTwoPoints() __asm__("FUN_08d42c14");
extern const char nameMapViewerSetMapViewportWithTwoPoints[] __asm__("s_09837c4c");
extern const char helpMapViewerSetMapViewportWithTwoPoints[] __asm__("s_09837c74");
extern CParameterInfo parameterInfoMapViewerSetMapViewportWithTwoPointsRoleName __asm__("d_09d0de10");
extern CParameterInfo parameterInfoMapViewerSetMapViewportWithTwoPointsFirstPointX __asm__("d_09d0de00");
extern const char textFirstPointX[] __asm__("s_09837cc8");
extern CParameterInfo parameterInfoMapViewerSetMapViewportWithTwoPointsFirstPointY __asm__("d_09d0ddf0");
extern const char textFirstPointY[] __asm__("s_09837cd8");
extern CParameterInfo parameterInfoMapViewerSetMapViewportWithTwoPointsSecondPointX __asm__("d_09d0dde0");
extern const char textSecondPointX[] __asm__("s_09837ce8");
extern CParameterInfo parameterInfoMapViewerSetMapViewportWithTwoPointsSecondPointY __asm__("d_09d0ddd0");
extern const char textSecondPointY[] __asm__("s_09837cf8");
extern CParameterInfo parameterInfoMapViewerSetMapViewportWithTwoPointsLeftBorderSize __asm__("d_09d0ddc0");
extern CParameterInfo parameterInfoMapViewerSetMapViewportWithTwoPointsMinScale __asm__("d_09d0ddb0");
extern const char textMinScale[] __asm__("s_09837d08");
extern CResultInfo resultInfoMapViewerSetMapViewportWithTwoPointsResult __asm__("d_09d0dda8");
extern CRequestInfo requestInfoMapViewerSetMapViewportWithTwoPoints2 __asm__("d_09d0dd8c");
void handleMapViewerSetMapViewportWithTwoPoints2() __asm__("FUN_08d42d70");
extern const char nameMapViewerSetMapViewportWithTwoPoints2[] __asm__("s_09837d14");
extern CParameterInfo parameterInfoMapViewerSetMapViewportWithTwoPoints2RoleName __asm__("d_09d0dd7c");
extern CParameterInfo parameterInfoMapViewerSetMapViewportWithTwoPoints2Index __asm__("d_09d0dd6c");
extern CParameterInfo parameterInfoMapViewerSetMapViewportWithTwoPoints2LeftBorder __asm__("d_09d0dd5c");
extern const char textLeftBorder[] __asm__("s_09837d3c");
extern CParameterInfo parameterInfoMapViewerSetMapViewportWithTwoPoints2MinScale __asm__("d_09d0dd4c");
extern CResultInfo resultInfoMapViewerSetMapViewportWithTwoPoints2Result __asm__("d_09d0dd44");
extern CRequestInfo requestInfoMapViewerTimesStatistics __asm__("d_09d0dd28");
void handleMapViewerTimesStatistics() __asm__("FUN_08d42f20");
extern const char nameMapViewerTimesStatistics[] __asm__("s_09837d48");
extern const char helpMapViewerTimesStatistics[] __asm__("s_09837d64");
extern CResultInfo resultInfoMapViewerTimesStatisticsResult __asm__("d_09d0dd20");
extern CRequestInfo requestInfoMapViewerSetPOIVisibility __asm__("d_09d0dd04");
void handleMapViewerSetPOIVisibility() __asm__("FUN_08d48578");
extern const char nameMapViewerSetPOIVisibility[] __asm__("s_09837d80");
extern const char helpMapViewerSetPOIVisibility[] __asm__("s_09837d9c");
extern CParameterInfo parameterInfoMapViewerSetPOIVisibilityRoleName __asm__("d_09d0dcf4");
extern CParameterInfo parameterInfoMapViewerSetPOIVisibilityType __asm__("d_09d0dce4");
extern const char textType[] __asm__("s_09837db0");
extern CParameterInfo parameterInfoMapViewerSetPOIVisibilityState __asm__("d_09d0dcd4");
extern CResultInfo resultInfoMapViewerSetPOIVisibilityResult __asm__("d_09d0dccc");
extern CRequestInfo requestInfoMapViewerSetRegion __asm__("d_09d0dcb0");
void handleMapViewerSetRegion() __asm__("FUN_08d42f5c");
extern const char nameMapViewerSetRegion[] __asm__("s_09837db8");
extern const char helpMapViewerSetRegion[] __asm__("s_09837dcc");
extern CParameterInfo parameterInfoMapViewerSetRegionRoleName __asm__("d_09d0dca0");
extern CParameterInfo parameterInfoMapViewerSetRegionRegion __asm__("d_09d0dc90");
extern const char textRegion[] __asm__("s_09837df4");
extern CResultInfo resultInfoMapViewerSetRegionResult __asm__("d_09d0dc88");
extern CRequestInfo requestInfoMapViewerSetMapViewtype __asm__("d_09d0dc6c");
void handleMapViewerSetMapViewtype() __asm__("FUN_08d43080");
extern const char nameMapViewerSetMapViewtype[] __asm__("s_09837dfc");
extern const char helpMapViewerSetMapViewtype[] __asm__("s_09837e18");
extern CParameterInfo parameterInfoMapViewerSetMapViewtypeRoleName __asm__("d_09d0dc5c");
extern CParameterInfo parameterInfoMapViewerSetMapViewtypeType __asm__("d_09d0dc4c");
extern CResultInfo resultInfoMapViewerSetMapViewtypeResult __asm__("d_09d0dc44");
extern CRequestInfo requestInfoMapViewerAdjustCameraParameter __asm__("d_09d0dc28");
void handleMapViewerAdjustCameraParameter() __asm__("FUN_08d43148");
extern const char nameMapViewerAdjustCameraParameter[] __asm__("s_09837e50");
extern const char helpMapViewerAdjustCameraParameter[] __asm__("s_09837e70");
extern CParameterInfo parameterInfoMapViewerAdjustCameraParameterRoleName __asm__("d_09d0dc18");
extern CParameterInfo parameterInfoMapViewerAdjustCameraParameterDeltaPitch __asm__("d_09d0dc08");
extern const char textDeltaPitch[] __asm__("s_09837e8c");
extern CParameterInfo parameterInfoMapViewerAdjustCameraParameterDeltaFovy __asm__("d_09d0dbf8");
extern const char textDeltaFovy[] __asm__("s_09837e98");
extern CParameterInfo parameterInfoMapViewerAdjustCameraParameterDeltaViewRange __asm__("d_09d0dbe8");
extern const char textDeltaViewRange[] __asm__("s_09837ea4");
extern CResultInfo resultInfoMapViewerAdjustCameraParameterResult __asm__("d_09d0dbe0");
extern CRequestInfo requestInfoMapViewerTriggerTest __asm__("d_09d0dbc4");
void handleMapViewerTriggerTest() __asm__("FUN_08d43268");
extern const char nameMapViewerTriggerTest[] __asm__("s_09837eb4");
extern const char helpMapViewerTriggerTest[] __asm__("s_09837ecc");
extern CParameterInfo parameterInfoMapViewerTriggerTestRoleName __asm__("d_09d0dbb4");
extern CParameterInfo parameterInfoMapViewerTriggerTestTestNumber __asm__("d_09d0dba4");
extern const char textTestNumber[] __asm__("s_09837fcc");
extern CParameterInfo parameterInfoMapViewerTriggerTestVValue1 __asm__("d_09d0db94");
extern const char textVValue1[] __asm__("s_09837fd8");
extern CParameterInfo parameterInfoMapViewerTriggerTestVValue2 __asm__("d_09d0db84");
extern const char textVValue2[] __asm__("s_09837fe4");
extern CResultInfo resultInfoMapViewerTriggerTestResult __asm__("d_09d0db7c");
extern CRequestInfo requestInfoMapViewerRequestTestNewFeature __asm__("d_09d0db60");
void handleMapViewerRequestTestNewFeature() __asm__("FUN_08d43350");
extern const char nameMapViewerRequestTestNewFeature[] __asm__("s_09837ff0");
extern const char helpMapViewerRequestTestNewFeature[] __asm__("s_09838010");
extern CParameterInfo parameterInfoMapViewerRequestTestNewFeatureRoleName __asm__("d_09d0db50");
extern CParameterInfo parameterInfoMapViewerRequestTestNewFeatureFeatureType __asm__("d_09d0db40");
extern const char textFeatureType[] __asm__("s_09838028");
extern CParameterInfo parameterInfoMapViewerRequestTestNewFeatureParam __asm__("d_09d0db30");
extern const char textParam[] __asm__("s_09838034");
extern CResultInfo resultInfoMapViewerRequestTestNewFeatureResult __asm__("d_09d0db28");
extern CRequestInfo requestInfoMapViewerDataManagementDumps __asm__("d_09d0db0c");
void handleMapViewerDataManagementDumps() __asm__("FUN_08d43458");
extern const char nameMapViewerDataManagementDumps[] __asm__("s_0983803c");
extern const char helpMapViewerDataManagementDumps[] __asm__("s_0983805c");
extern CParameterInfo parameterInfoMapViewerDataManagementDumpsRoleName __asm__("d_09d0dafc");
extern CParameterInfo parameterInfoMapViewerDataManagementDumpsParam __asm__("d_09d0daec");
extern CResultInfo resultInfoMapViewerDataManagementDumpsResult __asm__("d_09d0dae4");
extern CRequestInfo requestInfoMapViewerSetCrosshairPos __asm__("d_09d0dac8");
void handleMapViewerSetCrosshairPos() __asm__("FUN_08d43554");
extern const char nameMapViewerSetCrosshairPos[] __asm__("s_09838078");
extern const char helpMapViewerSetCrosshairPos[] __asm__("s_09838094");
extern CParameterInfo parameterInfoMapViewerSetCrosshairPosRoleName __asm__("d_09d0dab8");
extern CParameterInfo parameterInfoMapViewerSetCrosshairPosPosX __asm__("d_09d0daa8");
extern const char textPosX[] __asm__("s_098380b0");
extern CParameterInfo parameterInfoMapViewerSetCrosshairPosPosY __asm__("d_09d0da98");
extern const char textPosY[] __asm__("s_098380b8");
extern CResultInfo resultInfoMapViewerSetCrosshairPosResult __asm__("d_09d0da90");
extern CRequestInfo requestInfoMapViewerSetObjectVisibility __asm__("d_09d0da74");
void handleMapViewerSetObjectVisibility() __asm__("FUN_08d43640");
extern const char nameMapViewerSetObjectVisibility[] __asm__("s_098380c0");
extern const char helpMapViewerSetObjectVisibility[] __asm__("s_098380e0");
extern CParameterInfo parameterInfoMapViewerSetObjectVisibilityRoleName __asm__("d_09d0da64");
extern CParameterInfo parameterInfoMapViewerSetObjectVisibilityElementType __asm__("d_09d0da54");
extern const char textElementType[] __asm__("s_09838104");
extern CParameterInfo parameterInfoMapViewerSetObjectVisibilityElementIndex __asm__("d_09d0da44");
extern CParameterInfo parameterInfoMapViewerSetObjectVisibilityEnable __asm__("d_09d0da34");
extern const char textEnable[] __asm__("s_09838110");
extern CResultInfo resultInfoMapViewerSetObjectVisibilityResult __asm__("d_09d0da2c");
extern CRequestInfo requestInfoMapViewerSetVisibleTmcMessages __asm__("d_09d0da10");
void handleMapViewerSetVisibleTmcMessages() __asm__("FUN_08d47320");
extern const char nameMapViewerSetVisibleTmcMessages[] __asm__("s_09838118");
extern const char helpMapViewerSetVisibleTmcMessages[] __asm__("s_09838138");
extern CParameterInfo parameterInfoMapViewerSetVisibleTmcMessagesRoleName __asm__("d_09d0da00");
extern CParameterInfo parameterInfoMapViewerSetVisibleTmcMessagesMsgId1 __asm__("d_09d0d9f0");
extern const char textMsgId1[] __asm__("s_09838154");
extern CParameterInfo parameterInfoMapViewerSetVisibleTmcMessagesMsgId2 __asm__("d_09d0d9e0");
extern const char textMsgId2[] __asm__("s_0983815c");
extern CParameterInfo parameterInfoMapViewerSetVisibleTmcMessagesMsgId3 __asm__("d_09d0d9d0");
extern const char textMsgId3[] __asm__("s_09838164");
extern CResultInfo resultInfoMapViewerSetVisibleTmcMessagesResult __asm__("d_09d0d9c8");
extern CRequestInfo requestInfoMapViewerShowAttributeEvents __asm__("d_09d0d9ac");
void handleMapViewerShowAttributeEvents() __asm__("FUN_08d43734");
extern const char nameMapViewerShowAttributeEvents[] __asm__("s_0983816c");
extern const char helpMapViewerShowAttributeEvents[] __asm__("s_0983818c");
extern CParameterInfo parameterInfoMapViewerShowAttributeEventsRoleName __asm__("d_09d0d99c");
extern CResultInfo resultInfoMapViewerShowAttributeEventsResult __asm__("d_09d0d994");
extern CRequestInfo requestInfoMapViewerRouteBrowserRequestSetRouteAttributes __asm__("d_09d0d978");
void handleMapViewerRouteBrowserRequestSetRouteAttributes() __asm__("FUN_08d43800");
extern const char nameMapViewerRouteBrowserRequestSetRouteAttributes[] __asm__("s_098381e4");
extern CParameterInfo parameterInfoMapViewerRouteBrowserRequestSetRouteAttributesRoleName __asm__("d_09d0d968");
extern CParameterInfo parameterInfoMapViewerRouteBrowserRequestSetRouteAttributesResetOtherAttributes __asm__("d_09d0d958");
extern const char textResetOtherAttributes[] __asm__("s_09838218");
extern CParameterInfo parameterInfoMapViewerRouteBrowserRequestSetRouteAttributesFromCar __asm__("d_09d0d948");
extern const char textFromCar[] __asm__("s_09838230");
extern CParameterInfo parameterInfoMapViewerRouteBrowserRequestSetRouteAttributesAutoUpdate __asm__("d_09d0d938");
extern const char textAutoUpdate[] __asm__("s_09838238");
extern CResultInfo resultInfoMapViewerRouteBrowserRequestSetRouteAttributesResult __asm__("d_09d0d930");
extern CRequestInfo requestInfoMapViewerRouteBrowserRequestZoomToRoutes __asm__("d_09d0d914");
void handleMapViewerRouteBrowserRequestZoomToRoutes() __asm__("FUN_08d438fc");
extern const char nameMapViewerRouteBrowserRequestZoomToRoutes[] __asm__("s_09838244");
extern CParameterInfo parameterInfoMapViewerRouteBrowserRequestZoomToRoutesRoleName __asm__("d_09d0d904");
extern CParameterInfo parameterInfoMapViewerRouteBrowserRequestZoomToRoutesResetOtherAttributes __asm__("d_09d0d8f4");
extern CParameterInfo parameterInfoMapViewerRouteBrowserRequestZoomToRoutesFromCar __asm__("d_09d0d8e4");
extern CParameterInfo parameterInfoMapViewerRouteBrowserRequestZoomToRoutesAutoUpdate __asm__("d_09d0d8d4");
extern CResultInfo resultInfoMapViewerRouteBrowserRequestZoomToRoutesResult __asm__("d_09d0d8cc");
extern CRequestInfo requestInfoMapViewerRouteBrowserAddWay __asm__("d_09d0d8b0");
void handleMapViewerRouteBrowserAddWay() __asm__("FUN_08d482cc");
extern const char nameMapViewerRouteBrowserAddWay[] __asm__("s_09838270");
extern const char helpMapViewerRouteBrowserAddWay[] __asm__("s_09838290");
extern CParameterInfo parameterInfoMapViewerRouteBrowserAddWayNavId __asm__("d_09d0d8a0");
extern const char textNavId[] __asm__("s_098382a0");
extern CParameterInfo parameterInfoMapViewerRouteBrowserAddWayId0 __asm__("d_09d0d890");
extern const char textId0[] __asm__("s_098382a8");
extern CParameterInfo parameterInfoMapViewerRouteBrowserAddWayId1 __asm__("d_09d0d880");
extern const char textId1[] __asm__("s_098382ac");
extern CParameterInfo parameterInfoMapViewerRouteBrowserAddWayId2 __asm__("d_09d0d870");
extern const char textId2[] __asm__("s_098382b0");
extern CParameterInfo parameterInfoMapViewerRouteBrowserAddWayId3 __asm__("d_09d0d860");
extern const char textId3[] __asm__("s_098382b4");
extern CParameterInfo parameterInfoMapViewerRouteBrowserAddWayUpdateCounter __asm__("d_09d0d850");
extern const char textUpdateCounter[] __asm__("s_098382b8");
extern CResultInfo resultInfoMapViewerRouteBrowserAddWayResult __asm__("d_09d0d848");
extern CRequestInfo requestInfoMapViewerRouteBrowserResetWayList __asm__("d_09d0d82c");
void handleMapViewerRouteBrowserResetWayList() __asm__("FUN_08d470b4");
extern const char nameMapViewerRouteBrowserResetWayList[] __asm__("s_098382c8");
extern const char helpMapViewerRouteBrowserResetWayList[] __asm__("s_098382ec");
extern CResultInfo resultInfoMapViewerRouteBrowserResetWayListResult __asm__("d_09d0d824");
extern CRequestInfo requestInfoMapViewerRouteBrowserSetRouteCard __asm__("d_09d0d808");
void handleMapViewerRouteBrowserSetRouteCard() __asm__("FUN_08d47120");
extern const char nameMapViewerRouteBrowserSetRouteCard[] __asm__("s_098382fc");
extern const char helpMapViewerRouteBrowserSetRouteCard[] __asm__("s_09838320");
extern CResultInfo resultInfoMapViewerRouteBrowserSetRouteCardResult __asm__("d_09d0d800");
extern CRequestInfo requestInfoMapViewerRouteBrowserSetRouteSegmentCard __asm__("d_09d0d7e4");
void handleMapViewerRouteBrowserSetRouteSegmentCard() __asm__("FUN_08d439f8");
extern const char nameMapViewerRouteBrowserSetRouteSegmentCard[] __asm__("s_09838330");
extern const char helpMapViewerRouteBrowserSetRouteSegmentCard[] __asm__("s_0983835c");
extern CParameterInfo parameterInfoMapViewerRouteBrowserSetRouteSegmentCardNavId __asm__("d_09d0d7d4");
extern CParameterInfo parameterInfoMapViewerRouteBrowserSetRouteSegmentCardId0 __asm__("d_09d0d7c4");
extern CParameterInfo parameterInfoMapViewerRouteBrowserSetRouteSegmentCardId1 __asm__("d_09d0d7b4");
extern CParameterInfo parameterInfoMapViewerRouteBrowserSetRouteSegmentCardId2 __asm__("d_09d0d7a4");
extern CParameterInfo parameterInfoMapViewerRouteBrowserSetRouteSegmentCardId3 __asm__("d_09d0d794");
extern CParameterInfo parameterInfoMapViewerRouteBrowserSetRouteSegmentCardUpdateCounter __asm__("d_09d0d784");
extern CParameterInfo parameterInfoMapViewerRouteBrowserSetRouteSegmentCardRawRouteIndexStart __asm__("d_09d0d774");
extern const char textRawRouteIndexStart[] __asm__("s_09838394");
extern CParameterInfo parameterInfoMapViewerRouteBrowserSetRouteSegmentCardRawRouteIndexEnd __asm__("d_09d0d764");
extern const char textRawRouteIndexEnd[] __asm__("s_098383a8");
extern CParameterInfo parameterInfoMapViewerRouteBrowserSetRouteSegmentCardDetailLevel __asm__("d_09d0d754");
extern const char textDetailLevel[] __asm__("s_098383bc");
extern CResultInfo resultInfoMapViewerRouteBrowserSetRouteSegmentCardResult __asm__("d_09d0d74c");
extern CRequestInfo requestInfoMapViewerRouteBrowserAddRouteDescriptor __asm__("d_09d0d730");
void handleMapViewerRouteBrowserAddRouteDescriptor() __asm__("FUN_08d4844c");
extern const char nameMapViewerRouteBrowserAddRouteDescriptor[] __asm__("s_098383c8");
extern const char helpMapViewerRouteBrowserAddRouteDescriptor[] __asm__("s_098383f4");
extern CParameterInfo parameterInfoMapViewerRouteBrowserAddRouteDescriptorIsRouteSegmentCard __asm__("d_09d0d720");
extern const char textIsRouteSegmentCard[] __asm__("s_0983841c");
extern CParameterInfo parameterInfoMapViewerRouteBrowserAddRouteDescriptorVisibility __asm__("d_09d0d710");
extern const char textVisibility[] __asm__("s_09838430");
extern CParameterInfo parameterInfoMapViewerRouteBrowserAddRouteDescriptorForwardStyleIndex __asm__("d_09d0d700");
extern const char textForwardStyleIndex[] __asm__("s_0983843c");
extern CParameterInfo parameterInfoMapViewerRouteBrowserAddRouteDescriptorBackwardStyleIndex __asm__("d_09d0d6f0");
extern const char textBackwardStyleIndex[] __asm__("s_09838450");
extern CParameterInfo parameterInfoMapViewerRouteBrowserAddRouteDescriptorZoomability __asm__("d_09d0d6e0");
extern const char textZoomability[] __asm__("s_09838464");
extern CResultInfo resultInfoMapViewerRouteBrowserAddRouteDescriptorResult __asm__("d_09d0d6d8");
extern CRequestInfo requestInfoMapViewerRouteBrowserResetRouteDescriptorList __asm__("d_09d0d6bc");
void handleMapViewerRouteBrowserResetRouteDescriptorList() __asm__("FUN_08d483e0");
extern const char nameMapViewerRouteBrowserResetRouteDescriptorList[] __asm__("s_09838470");
extern const char helpMapViewerRouteBrowserResetRouteDescriptorList[] __asm__("s_098384a0");
extern CResultInfo resultInfoMapViewerRouteBrowserResetRouteDescriptorListResult __asm__("d_09d0d6b4");
extern CRequestInfo requestInfoMapViewerRouteBrowserDumpInfos __asm__("d_09d0d698");
void handleMapViewerRouteBrowserDumpInfos() __asm__("FUN_08d43b50");
extern const char nameMapViewerRouteBrowserDumpInfos[] __asm__("s_098384bc");
extern CParameterInfo parameterInfoMapViewerRouteBrowserDumpInfosRoleName __asm__("d_09d0d688");
extern CResultInfo resultInfoMapViewerRouteBrowserDumpInfosResult __asm__("d_09d0d680");
extern CRequestInfo requestInfoMapViewerRouteBrowserDumpTestValues __asm__("d_09d0d664");
void handleMapViewerRouteBrowserDumpTestValues() __asm__("FUN_08d46b88");
extern const char nameMapViewerRouteBrowserDumpTestValues[] __asm__("s_098384e0");
extern CResultInfo resultInfoMapViewerRouteBrowserDumpTestValuesResult __asm__("d_09d0d65c");
extern CRequestInfo requestInfoMapViewerRequestPackPOIContainer __asm__("d_09d0d640");
void handleMapViewerRequestPackPOIContainer() __asm__("FUN_08d43c64");
extern const char nameMapViewerRequestPackPOIContainer[] __asm__("s_09838508");
extern const char helpMapViewerRequestPackPOIContainer[] __asm__("s_0983852c");
extern CParameterInfo parameterInfoMapViewerRequestPackPOIContainerRoleName __asm__("d_09d0d630");
extern CResultInfo resultInfoMapViewerRequestPackPOIContainerResult __asm__("d_09d0d628");
extern CRequestInfo requestInfoMapViewerRequestUnpackPOIContainer __asm__("d_09d0d60c");
void handleMapViewerRequestUnpackPOIContainer() __asm__("FUN_08d43d34");
extern const char nameMapViewerRequestUnpackPOIContainer[] __asm__("s_09838548");
extern const char helpMapViewerRequestUnpackPOIContainer[] __asm__("s_0983856c");
extern CParameterInfo parameterInfoMapViewerRequestUnpackPOIContainerRoleName __asm__("d_09d0d5fc");
extern CParameterInfo parameterInfoMapViewerRequestUnpackPOIContainerIdlow __asm__("d_09d0d5ec");
extern const char textIdlow[] __asm__("s_09838588");
extern CParameterInfo parameterInfoMapViewerRequestUnpackPOIContainerIdhigh __asm__("d_09d0d5dc");
extern const char textIdhigh[] __asm__("s_09838590");
extern CResultInfo resultInfoMapViewerRequestUnpackPOIContainerResult __asm__("d_09d0d5d4");
extern CRequestInfo requestInfoMapViewerSetCitymodelVisiblity __asm__("d_09d0d5b8");
void handleMapViewerSetCitymodelVisiblity() __asm__("FUN_08d43e60");
extern const char nameMapViewerSetCitymodelVisiblity[] __asm__("s_09838598");
extern const char helpMapViewerSetCitymodelVisiblity[] __asm__("s_098385b8");
extern CParameterInfo parameterInfoMapViewerSetCitymodelVisiblityRoleName __asm__("d_09d0d5a8");
extern CParameterInfo parameterInfoMapViewerSetCitymodelVisiblityVisible __asm__("d_09d0d598");
extern const char textVisible[] __asm__("s_09835108");
extern CResultInfo resultInfoMapViewerSetCitymodelVisiblityResult __asm__("d_09d0d590");
extern CRequestInfo requestInfoMapViewerXMLCfgXMLOutput __asm__("d_09d0d574");
void handleMapViewerXMLCfgXMLOutput() __asm__("FUN_08d43f2c");
extern const char nameMapViewerXMLCfgXMLOutput[] __asm__("s_098385d8");
extern const char helpMapViewerXMLCfgXMLOutput[] __asm__("s_098385f4");
extern CParameterInfo parameterInfoMapViewerXMLCfgXMLOutputHDDfile __asm__("d_09d0d564");
extern const char textHDDfile[] __asm__("s_0983867c");
extern CParameterInfo parameterInfoMapViewerXMLCfgXMLOutputPathName __asm__("d_09d0d554");
extern const char textPathName[] __asm__("s_09838684");
extern CParameterInfo parameterInfoMapViewerXMLCfgXMLOutputMapViewType __asm__("d_09d0d544");
extern const char textMapViewType[] __asm__("s_09838690");
extern CResultInfo resultInfoMapViewerXMLCfgXMLOutputResult __asm__("d_09d0d53c");
extern CRequestInfo requestInfoMapViewerXMLCfgXMLfileAccess __asm__("d_09d0d520");
void handleMapViewerXMLCfgXMLfileAccess() __asm__("FUN_08d4404c");
extern const char nameMapViewerXMLCfgXMLfileAccess[] __asm__("s_0983869c");
extern const char helpMapViewerXMLCfgXMLfileAccess[] __asm__("s_098386bc");
extern CParameterInfo parameterInfoMapViewerXMLCfgXMLfileAccessFAccess __asm__("d_09d0d510");
extern const char textFAccess[] __asm__("s_098386f4");
extern CResultInfo resultInfoMapViewerXMLCfgXMLfileAccessResult __asm__("d_09d0d508");
extern CRequestInfo requestInfoMapViewerDumpDebugMsg __asm__("d_09d0d4ec");
void handleMapViewerDumpDebugMsg() __asm__("FUN_08d440e0");
extern const char nameMapViewerDumpDebugMsg[] __asm__("s_098386fc");
extern const char helpMapViewerDumpDebugMsg[] __asm__("s_09838714");
extern CParameterInfo parameterInfoMapViewerDumpDebugMsgRoleName __asm__("d_09d0d4dc");
extern CResultInfo resultInfoMapViewerDumpDebugMsgResult __asm__("d_09d0d4d4");
extern CRequestInfo requestInfoMapViewerDumpStyleDBStatus __asm__("d_09d0d4b8");
void handleMapViewerDumpStyleDBStatus() __asm__("FUN_08d441bc");
extern const char nameMapViewerDumpStyleDBStatus[] __asm__("s_09838744");
extern const char helpMapViewerDumpStyleDBStatus[] __asm__("s_09838760");
extern CParameterInfo parameterInfoMapViewerDumpStyleDBStatusRoleName __asm__("d_09d0d4a8");
extern CResultInfo resultInfoMapViewerDumpStyleDBStatusResult __asm__("d_09d0d4a0");
extern CRequestInfo requestInfoMapViewerVRAMUsageSetColor __asm__("d_09d0d484");
void handleMapViewerVRAMUsageSetColor() __asm__("FUN_08d44298");
extern const char nameMapViewerVRAMUsageSetColor[] __asm__("s_09838798");
extern const char helpMapViewerVRAMUsageSetColor[] __asm__("s_098387b8");
extern CParameterInfo parameterInfoMapViewerVRAMUsageSetColorThreadID __asm__("d_09d0d474");
extern const char textThreadID[] __asm__("s_098387d8");
extern CParameterInfo parameterInfoMapViewerVRAMUsageSetColorColor __asm__("d_09d0d464");
extern const char textColor[] __asm__("s_098387e4");
extern CRequestInfo requestInfoMapViewerVRAMUsageResetAllColor __asm__("d_09d0d448");
void handleMapViewerVRAMUsageResetAllColor() __asm__("FUN_08d442e8");
extern const char nameMapViewerVRAMUsageResetAllColor[] __asm__("s_098387ec");
extern const char helpMapViewerVRAMUsageResetAllColor[] __asm__("s_09838810");
extern CRequestInfo requestInfoMapViewerInitPOIHopping __asm__("d_09d0d42c");
void handleMapViewerInitPOIHopping() __asm__("FUN_08d44300");
extern const char nameMapViewerInitPOIHopping[] __asm__("s_09838840");
extern CParameterInfo parameterInfoMapViewerInitPOIHoppingRoleName __asm__("d_09d0d41c");
extern CResultInfo resultInfoMapViewerInitPOIHoppingResult __asm__("d_09d0d414");
extern CRequestInfo requestInfoMapViewerNextPOI __asm__("d_09d0d3f8");
void handleMapViewerNextPOI() __asm__("FUN_08d4440c");
extern const char nameMapViewerNextPOI[] __asm__("s_0983885c");
extern CParameterInfo parameterInfoMapViewerNextPOIRoleName __asm__("d_09d0d3e8");
extern CResultInfo resultInfoMapViewerNextPOIResult __asm__("d_09d0d3e0");
extern CRequestInfo requestInfoMapViewerSelectTarget __asm__("d_09d0d3c4");
void handleMapViewerSelectTarget() __asm__("FUN_08d444f0");
extern const char nameMapViewerSelectTarget[] __asm__("s_09838870");
extern const char helpMapViewerSelectTarget[] __asm__("s_09838888");
extern CParameterInfo parameterInfoMapViewerSelectTargetRoleName __asm__("d_09d0d3b4");
extern CParameterInfo parameterInfoMapViewerSelectTargetType __asm__("d_09d0d3a4");
extern CParameterInfo parameterInfoMapViewerSelectTargetNumber __asm__("d_09d0d394");
extern CResultInfo resultInfoMapViewerSelectTargetResult __asm__("d_09d0d38c");
extern CRequestInfo requestInfoMapViewerPrevPOI __asm__("d_09d0d370");
void handleMapViewerPrevPOI() __asm__("FUN_08d445e0");
extern const char nameMapViewerPrevPOI[] __asm__("s_0983889c");
extern CParameterInfo parameterInfoMapViewerPrevPOIRoleName __asm__("d_09d0d360");
extern CResultInfo resultInfoMapViewerPrevPOIResult __asm__("d_09d0d358");
extern CRequestInfo requestInfoMapViewerAcLineCommand __asm__("d_09d0d33c");
void handleMapViewerAcLineCommand() __asm__("FUN_08d44734");
extern const char nameMapViewerAcLineCommand[] __asm__("s_098388b0");
extern const char helpMapViewerAcLineCommand[] __asm__("s_098388c8");
extern CParameterInfo parameterInfoMapViewerAcLineCommandCommand __asm__("d_09d0d32c");
extern const char textCommand[] __asm__("s_098388e0");
extern CResultInfo resultInfoMapViewerAcLineCommandResult __asm__("d_09d0d324");

void staticInitMapViewImpl(int initialize, int priority) __asm__("FUN_08d4869c");

void staticInitMapViewImpl(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetMapMode, textMapviewerMusthaveCGMapViewImplRequestSetMapMode);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetRotation, textMapviewerMusthaveCGMapViewImplRequestSetRotation);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetMapViewport, textMapviewerMusthaveCGMapViewImplRequestSetMapViewport);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetMapViewportConfirmed, textMapviewerMusthaveCGMapViewImplRequestSetMapViewportConfirmed);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplResponseSetMapViewportConfirme, textMapviewerMusthaveCGMapViewImplResponseSetMapViewportConfirme);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetOrientation, textMapviewerMusthaveCGMapViewImplRequestSetOrientation);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestStartAutomaticScroll, textMapviewerMusthaveCGMapViewImplRequestStartAutomaticScroll);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestStopAutomaticScroll, textMapviewerMusthaveCGMapViewImplRequestStopAutomaticScroll);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetPosition, textMapviewerMusthaveCGMapViewImplRequestSetPosition);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSelectNextPOI, textMapviewerMusthaveCGMapViewImplRequestSelectNextPOI);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSelectPrevPOI, textMapviewerMusthaveCGMapViewImplRequestSelectPrevPOI);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetVisible, textMapviewerMusthaveCGMapViewImplRequestSetVisible);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetVisibleConfirmed, textMapviewerMusthaveCGMapViewImplRequestSetVisibleConfirmed);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetScreenViewport, textMapviewerMusthaveCGMapViewImplRequestSetScreenViewport);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetScreenViewportConfir, textMapviewerMusthaveCGMapViewImplRequestSetScreenViewportConfir);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetViewportFrame, textMapviewerMusthaveCGMapViewImplRequestSetViewportFrame);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetAppearance, textMapviewerMusthaveCGMapViewImplRequestSetAppearance);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestFreeze, textMapviewerMusthaveCGMapViewImplRequestFreeze);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestUnfreeze, textMapviewerMusthaveCGMapViewImplRequestUnfreeze);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestUnfreezeConfirmed, textMapviewerMusthaveCGMapViewImplRequestUnfreezeConfirmed);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplResponseUnfreezeConfirmedPubli, textMapviewerMusthaveCGMapViewImplResponseUnfreezeConfirmedPubli);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetUp, textMapviewerMusthaveCGMapViewImplRequestSetUp);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestStartSoftScrollingCurve, textMapviewerMusthaveCGMapViewImplRequestStartSoftScrollingCurve);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestStopSoftScrollingCurve, textMapviewerMusthaveCGMapViewImplRequestStopSoftScrollingCurve);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestGetGeoPosition, textMapviewerMusthaveCGMapViewImplRequestGetGeoPosition);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestScrollToGeoPosition, textMapviewerMusthaveCGMapViewImplRequestScrollToGeoPosition);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestScrollToPosition, textMapviewerMusthaveCGMapViewImplRequestScrollToPosition);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestGetMapViewport, textMapviewerMusthaveCGMapViewImplRequestGetMapViewport);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetStartDestinationView, textMapviewerMusthaveCGMapViewImplRequestSetStartDestinationView);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestStartAutomaticRotation, textMapviewerMusthaveCGMapViewImplRequestStartAutomaticRotation);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestStopAutomaticRotation, textMapviewerMusthaveCGMapViewImplRequestStopAutomaticRotation);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestTestNewFeature, textMapviewerMusthaveCGMapViewImplRequestTestNewFeature);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetTmcVisible, textMapviewerMusthaveCGMapViewImplRequestSetTmcVisible);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetCarsorPosition, textMapviewerMusthaveCGMapViewImplRequestSetCarsorPosition);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetPOIVisibility, textMapviewerMusthaveCGMapViewImplRequestSetPOIVisibility);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetCameraParameter, textMapviewerMusthaveCGMapViewImplRequestSetCameraParameter);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetMapViewtype, textMapviewerMusthaveCGMapViewImplRequestSetMapViewtype);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetRouteAttributes, textMapviewerMusthaveCGMapViewImplRequestSetRouteAttributes);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestZoomToRoutes, textMapviewerMusthaveCGMapViewImplRequestZoomToRoutes);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestScrollRoute, textMapviewerMusthaveCGMapViewImplRequestScrollRoute);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestStartScrollRoute, textMapviewerMusthaveCGMapViewImplRequestStartScrollRoute);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestStopScrollRoute, textMapviewerMusthaveCGMapViewImplRequestStopScrollRoute);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetZoomLevel, textMapviewerMusthaveCGMapViewImplRequestSetZoomLevel);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetCrosshairPos, textMapviewerMusthaveCGMapViewImplRequestSetCrosshairPos);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetMapViewportWithTwoPo, textMapviewerMusthaveCGMapViewImplRequestSetMapViewportWithTwoPo);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetObjectVisibility, textMapviewerMusthaveCGMapViewImplRequestSetObjectVisibility);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetRegion, textMapviewerMusthaveCGMapViewImplRequestSetRegion);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSelectPOI, textMapviewerMusthaveCGMapViewImplRequestSelectPOI);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSelectPOIByObjectID, textMapviewerMusthaveCGMapViewImplRequestSelectPOIByObjectID);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetVisibleTmcMessages, textMapviewerMusthaveCGMapViewImplRequestSetVisibleTmcMessages);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetShading, textMapviewerMusthaveCGMapViewImplRequestSetShading);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestUnpackPOIContainer, textMapviewerMusthaveCGMapViewImplRequestUnpackPOIContainer);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplResponseUnpackPOIContainer, textMapviewerMusthaveCGMapViewImplResponseUnpackPOIContainer);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestZoomToManeuver, textMapviewerMusthaveCGMapViewImplRequestZoomToManeuver);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetTargetPOIs, textMapviewerMusthaveCGMapViewImplRequestSetTargetPOIs);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSelectMapElement, textMapviewerMusthaveCGMapViewImplRequestSelectMapElement);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetPOISelectionState, textMapviewerMusthaveCGMapViewImplRequestSetPOISelectionState);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSearchInfoForPosition, textMapviewerMusthaveCGMapViewImplRequestSearchInfoForPosition);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSearchInfoForArea, textMapviewerMusthaveCGMapViewImplRequestSearchInfoForArea);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplResponseSetVisiblePublic, textMapviewerMusthaveCGMapViewImplResponseSetVisiblePublic);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestChangeCarUpdateInterval, textMapviewerMusthaveCGMapViewImplRequestChangeCarUpdateInterval);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestSetCitymodelVisible, textMapviewerMusthaveCGMapViewImplRequestSetCitymodelVisible);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMusthaveCGMapViewImplRequestStartAutomaticScrollByI, textMapviewerMusthaveCGMapViewImplRequestStartAutomaticScrollByI);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMapviewCGMapViewImplCGMapViewImpl, textMapviewerMapviewCGMapViewImplCGMapViewImpl);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMapviewCGMapViewImplSetScale, textMapviewerMapviewCGMapViewImplSetScale);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMapviewCGMapViewImplSetRotation, textMapviewerMapviewCGMapViewImplSetRotation);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMapviewCGMapViewImplSetVisible, textMapviewerMapviewCGMapViewImplSetVisible);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMapviewCGMapViewImplSetOrientation, textMapviewerMapviewCGMapViewImplSetOrientation);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMapviewCGMapViewImplSetDrawjobdone, textMapviewerMapviewCGMapViewImplSetDrawjobdone);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMapviewCGMapViewImplSetMapReady, textMapviewerMapviewCGMapViewImplSetMapReady);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMapviewCGMapViewImplSetPosition, textMapviewerMapviewCGMapViewImplSetPosition);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMapviewCGMapViewImplSetVisibleRoutes, textMapviewerMapviewCGMapViewImplSetVisibleRoutes);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMapviewCGMapViewImplSetAvailableRoutes, textMapviewerMapviewCGMapViewImplSetAvailableRoutes);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMapviewCGMapViewImplSetAlternativeRouteStyles, textMapviewerMapviewCGMapViewImplSetAlternativeRouteStyles);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMapviewCGMapViewImplIsEverySysInfoOK, textMapviewerMapviewCGMapViewImplIsEverySysInfoOK);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMapviewCGMapViewImplResponseInfoForSelectedPOI, textMapviewerMapviewCGMapViewImplResponseInfoForSelectedPOI);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMapviewCGMapViewImplResponseInfoForArea, textMapviewerMapviewCGMapViewImplResponseInfoForArea);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMapviewCGMapViewImplResponseInfoForPosition, textMapviewerMapviewCGMapViewImplResponseInfoForPosition);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMapviewCGMapViewImplOutputObjectInfo, textMapviewerMapviewCGMapViewImplOutputObjectInfo);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMapviewCGMapViewImplPropertyChanged, textMapviewerMapviewCGMapViewImplPropertyChanged);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCallbackMapViewerCGDummyMapEventConsumerProcessEvent, textCallbackMapViewerCGDummyMapEventConsumerProcessEvent);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCallbackMapViewerCGTestAttributeConsumerEventLogs, textCallbackMapViewerCGTestAttributeConsumerEventLogs);
    if (int now = priority == 0xffff && initialize == 1) {
        constructListeners(&mapViewListeners);
        constructCallbacks(&mapViewCallbacks);
        constructFeatures(&mapViewFeatures);
        viewState.m_state = -18;
        viewState.m_first = 0;
        viewState.m_last = 0;
        viewState.m_count = 0;
        viewState.m_limit = 0;
        constructRequests(&mapViewRequests);
    }
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCallbackMapViewerRouteBrowserDumps, textCallbackMapViewerRouteBrowserDumps);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerZoomToManeuver, handleMapViewerZoomToManeuver, nameMapViewerZoomToManeuver, helpMapViewerZoomToManeuver);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerZoomToManeuverRoleName, &requestInfoMapViewerZoomToManeuver, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerZoomToManeuverResult, &requestInfoMapViewerZoomToManeuver, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerStartAnimation, handleMapViewerStartAnimation, nameMapViewerStartAnimation, helpMapViewerStartAnimation);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerStartAnimationRoleName, &requestInfoMapViewerStartAnimation, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerStartAnimationTimeToRotate, &requestInfoMapViewerStartAnimation, textTimeToRotate, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerStartAnimationTimeToScroll, &requestInfoMapViewerStartAnimation, textTimeToScroll, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerStartAnimationScale, &requestInfoMapViewerStartAnimation, textScale, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerStartAnimationResult, &requestInfoMapViewerStartAnimation, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSetMapMode, handleMapViewerSetMapMode, nameMapViewerSetMapMode, helpMapViewerSetMapMode);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetMapModeRoleName, &requestInfoMapViewerSetMapMode, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetMapModeMode, &requestInfoMapViewerSetMapMode, textMode, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSetMapModeResult, &requestInfoMapViewerSetMapMode, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSetZoomLevel, handleMapViewerSetZoomLevel, nameMapViewerSetZoomLevel, helpMapViewerSetZoomLevel);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetZoomLevelRoleName, &requestInfoMapViewerSetZoomLevel, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetZoomLevelScale, &requestInfoMapViewerSetZoomLevel, textScale, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSetZoomLevelResult, &requestInfoMapViewerSetZoomLevel, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSetRotation, handleMapViewerSetRotation, nameMapViewerSetRotation, helpMapViewerSetRotation);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetRotationRoleName, &requestInfoMapViewerSetRotation, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetRotationAngle, &requestInfoMapViewerSetRotation, textAngle, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSetRotationResult, &requestInfoMapViewerSetRotation, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSetMapViewport, handleMapViewerSetMapViewport, nameMapViewerSetMapViewport, helpMapViewerSetMapViewport);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetMapViewportRoleName, &requestInfoMapViewerSetMapViewport, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetMapViewportX, &requestInfoMapViewerSetMapViewport, textX, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetMapViewportY, &requestInfoMapViewerSetMapViewport, textY, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetMapViewportRotation, &requestInfoMapViewerSetMapViewport, textRotation, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetMapViewportScale, &requestInfoMapViewerSetMapViewport, textScale, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSetMapViewportResult, &requestInfoMapViewerSetMapViewport, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSetOrientation, handleMapViewerSetOrientation, nameMapViewerSetOrientation, helpMapViewerSetOrientation);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetOrientationRoleName, &requestInfoMapViewerSetOrientation, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetOrientationOrientation, &requestInfoMapViewerSetOrientation, textOrientation, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSetOrientationResult, &requestInfoMapViewerSetOrientation, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerStartAutomaticScroll, handleMapViewerStartAutomaticScroll, nameMapViewerStartAutomaticScroll, helpMapViewerStartAutomaticScroll);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerStartAutomaticScrollRoleName, &requestInfoMapViewerStartAutomaticScroll, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerStartAutomaticScrollX, &requestInfoMapViewerStartAutomaticScroll, textX, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerStartAutomaticScrollY, &requestInfoMapViewerStartAutomaticScroll, textY, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerStartAutomaticScrollTimeInterval, &requestInfoMapViewerStartAutomaticScroll, textTimeInterval, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerStartAutomaticScrollResult, &requestInfoMapViewerStartAutomaticScroll, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerStartAutomaticScrollByIndex, handleMapViewerStartAutomaticScrollByIndex, nameMapViewerStartAutomaticScrollByIndex, helpMapViewerStartAutomaticScrollByIndex);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerStartAutomaticScrollByIndexRoleName, &requestInfoMapViewerStartAutomaticScrollByIndex, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerStartAutomaticScrollByIndexIndex, &requestInfoMapViewerStartAutomaticScrollByIndex, textIndex, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerStartAutomaticScrollByIndexScrollDirX, &requestInfoMapViewerStartAutomaticScrollByIndex, textScrollDirX, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerStartAutomaticScrollByIndexScrollDirY, &requestInfoMapViewerStartAutomaticScrollByIndex, textScrollDirY, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerStartAutomaticScrollByIndexResult, &requestInfoMapViewerStartAutomaticScrollByIndex, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerStopAutomaticScroll, handleMapViewerStopAutomaticScroll, nameMapViewerStopAutomaticScroll, helpMapViewerStopAutomaticScroll);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerStopAutomaticScrollRoleName, &requestInfoMapViewerStopAutomaticScroll, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerStopAutomaticScrollResult, &requestInfoMapViewerStopAutomaticScroll, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerStartSoftScrollingCurve, handleMapViewerStartSoftScrollingCurve, nameMapViewerStartSoftScrollingCurve, helpMapViewerStartSoftScrollingCurve);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerStartSoftScrollingCurveRoleName, &requestInfoMapViewerStartSoftScrollingCurve, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerStartSoftScrollingCurveDirection, &requestInfoMapViewerStartSoftScrollingCurve, textDirection, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerStartSoftScrollingCurveCurveScrollingTimeInterval, &requestInfoMapViewerStartSoftScrollingCurve, textCurveScrollingTimeInterval, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerStartSoftScrollingCurveAutomaticScrollingTimeInterval, &requestInfoMapViewerStartSoftScrollingCurve, textAutomaticScrollingTimeInterval, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerStartSoftScrollingCurveMaxScrollSpeed, &requestInfoMapViewerStartSoftScrollingCurve, textMaxScrollSpeed, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerStartSoftScrollingCurveResult, &requestInfoMapViewerStartSoftScrollingCurve, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerStartAutomaticRotation, handleMapViewerStartAutomaticRotation, nameMapViewerStartAutomaticRotation, helpMapViewerStartAutomaticRotation);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerStartAutomaticRotationRoleName, &requestInfoMapViewerStartAutomaticRotation, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerStartAutomaticRotationDirection, &requestInfoMapViewerStartAutomaticRotation, textDirection, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerStartAutomaticRotationTimeInterval, &requestInfoMapViewerStartAutomaticRotation, textTimeInterval, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerStartAutomaticRotationResult, &requestInfoMapViewerStartAutomaticRotation, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerStopAutomaticRotation, handleMapViewerStopAutomaticRotation, nameMapViewerStopAutomaticRotation, helpMapViewerStopAutomaticRotation);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerStopAutomaticRotationRoleName, &requestInfoMapViewerStopAutomaticRotation, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerStopAutomaticRotationResult, &requestInfoMapViewerStopAutomaticRotation, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerScrollToPosition, handleMapViewerScrollToPosition, nameMapViewerScrollToPosition, helpMapViewerScrollToPosition);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerScrollToPositionRoleName, &requestInfoMapViewerScrollToPosition, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerScrollToPositionDirectionX, &requestInfoMapViewerScrollToPosition, textDirectionX, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerScrollToPositionDirectionY, &requestInfoMapViewerScrollToPosition, textDirectionY, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerScrollToPositionEnableSoftScrolling, &requestInfoMapViewerScrollToPosition, textEnableSoftScrolling, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerScrollToPositionScrollingSpeed, &requestInfoMapViewerScrollToPosition, textScrollingSpeed, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerScrollToPositionAutomaticScrollingTimeInterval, &requestInfoMapViewerScrollToPosition, textAutomaticScrollingTimeInterval, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerScrollToPositionCurveScrollingTimeInterval, &requestInfoMapViewerScrollToPosition, textCurveScrollingTimeInterval, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerScrollToPositionResult, &requestInfoMapViewerScrollToPosition, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerScrollToGeoPosition, handleMapViewerScrollToGeoPosition, nameMapViewerScrollToGeoPosition, helpMapViewerScrollToPosition);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerScrollToGeoPositionRoleName, &requestInfoMapViewerScrollToGeoPosition, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerScrollToGeoPositionDestGeoPosX, &requestInfoMapViewerScrollToGeoPosition, textDestGeoPosX, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerScrollToGeoPositionDestGeoPosY, &requestInfoMapViewerScrollToGeoPosition, textDestGeoPosY, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerScrollToGeoPositionEnableSoftScrolling, &requestInfoMapViewerScrollToGeoPosition, textEnableSoftScrolling, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerScrollToGeoPositionScrollingSpeed, &requestInfoMapViewerScrollToGeoPosition, textScrollingSpeed, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerScrollToGeoPositionAutomaticScrollingTimeInterval, &requestInfoMapViewerScrollToGeoPosition, textAutomaticScrollingTimeInterval, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerScrollToGeoPositionCurveScrollingTimeInterval, &requestInfoMapViewerScrollToGeoPosition, textCurveScrollingTimeInterval, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerScrollToGeoPositionResult, &requestInfoMapViewerScrollToGeoPosition, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerScrollRoute, handleMapViewerScrollRoute, nameMapViewerScrollRoute, helpMapViewerScrollRoute);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerScrollRouteRoleName, &requestInfoMapViewerScrollRoute, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerScrollRouteStartPos, &requestInfoMapViewerScrollRoute, textStartPos, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerScrollRouteDistance, &requestInfoMapViewerScrollRoute, textDistance, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerScrollRoutePassCarPos, &requestInfoMapViewerScrollRoute, textPassCarPos, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerScrollRouteResult, &requestInfoMapViewerScrollRoute, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerStartScrollRoute, handleMapViewerStartScrollRoute, nameMapViewerStartScrollRoute, helpMapViewerStartScrollRoute);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerStartScrollRouteRoleName, &requestInfoMapViewerStartScrollRoute, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerStartScrollRouteStartPos, &requestInfoMapViewerStartScrollRoute, textStartPos, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerStartScrollRouteBackward, &requestInfoMapViewerStartScrollRoute, textBackward, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerStartScrollRoutePassCarPos, &requestInfoMapViewerStartScrollRoute, textPassCarPos, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerStartScrollRouteResult, &requestInfoMapViewerStartScrollRoute, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerStopScrollRoute, handleMapViewerStopScrollRoute, nameMapViewerStopScrollRoute, helpMapViewerStopScrollRoute);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerStopScrollRouteRoleName, &requestInfoMapViewerStopScrollRoute, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerStopScrollRouteResult, &requestInfoMapViewerStopScrollRoute, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerGetAntiAliasing, handleMapViewerGetAntiAliasing, nameMapViewerGetAntiAliasing, helpMapViewerStopScrollRoute);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerGetAntiAliasingRoleName, &requestInfoMapViewerGetAntiAliasing, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerGetAntiAliasingResult, &requestInfoMapViewerGetAntiAliasing, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSetAntiAliasing, handleMapViewerSetAntiAliasing, nameMapViewerSetAntiAliasing, helpMapViewerStopScrollRoute);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetAntiAliasingRoleName, &requestInfoMapViewerSetAntiAliasing, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetAntiAliasingSetting, &requestInfoMapViewerSetAntiAliasing, textSetting, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetAntiAliasingState, &requestInfoMapViewerSetAntiAliasing, textState, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSetAntiAliasingResult, &requestInfoMapViewerSetAntiAliasing, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerStopSoftScrollingCurve, handleMapViewerStopSoftScrollingCurve, nameMapViewerStopSoftScrollingCurve, helpMapViewerStopSoftScrollingCurve);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerStopSoftScrollingCurveRoleName, &requestInfoMapViewerStopSoftScrollingCurve, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerStopSoftScrollingCurveResult, &requestInfoMapViewerStopSoftScrollingCurve, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSetCarsorPosition, handleMapViewerSetCarsorPosition, nameMapViewerSetCarsorPosition, helpMapViewerSetCarsorPosition);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetCarsorPositionRoleName, &requestInfoMapViewerSetCarsorPosition, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetCarsorPositionXPosition, &requestInfoMapViewerSetCarsorPosition, textXPosition, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetCarsorPositionYPosition, &requestInfoMapViewerSetCarsorPosition, textYPosition, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSetCarsorPositionResult, &requestInfoMapViewerSetCarsorPosition, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSetPosition, handleMapViewerSetPosition, nameMapViewerSetPosition, helpMapViewerSetPosition);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetPositionRoleName, &requestInfoMapViewerSetPosition, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetPositionX, &requestInfoMapViewerSetPosition, textX, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetPositionY, &requestInfoMapViewerSetPosition, textY, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSetPositionResult, &requestInfoMapViewerSetPosition, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSelectNextPOI, handleMapViewerSelectNextPOI, nameMapViewerSelectNextPOI, helpMapViewerSelectNextPOI);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSelectNextPOIRoleName, &requestInfoMapViewerSelectNextPOI, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSelectNextPOIResult, &requestInfoMapViewerSelectNextPOI, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSelectPOI, handleMapViewerSelectPOI, nameMapViewerSelectPOI, helpMapViewerSelectPOI);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSelectPOIRoleName, &requestInfoMapViewerSelectPOI, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSelectPOIXpos, &requestInfoMapViewerSelectPOI, textXpos, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSelectPOIYpos, &requestInfoMapViewerSelectPOI, textYpos, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSelectPOIDiameter, &requestInfoMapViewerSelectPOI, textDiameter, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSelectPOIResult, &requestInfoMapViewerSelectPOI, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSelectTMC, handleMapViewerSelectTMC, nameMapViewerSelectTMC, helpMapViewerSelectTMC);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSelectTMCRoleName, &requestInfoMapViewerSelectTMC, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSelectTMCOffset, &requestInfoMapViewerSelectTMC, textOffset, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSelectTMCResult, &requestInfoMapViewerSelectTMC, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSelectPOIByID, handleMapViewerSelectPOIByID, nameMapViewerSelectPOIByID, helpMapViewerSelectPOIByID);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSelectPOIByIDRoleName, &requestInfoMapViewerSelectPOIByID, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSelectPOIByIDHigh, &requestInfoMapViewerSelectPOIByID, textHigh, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSelectPOIByIDLow, &requestInfoMapViewerSelectPOIByID, textLow, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSelectPOIByIDTilehandle, &requestInfoMapViewerSelectPOIByID, textTilehandle, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSelectPOIByIDElementIndex, &requestInfoMapViewerSelectPOIByID, textElementIndex, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSelectPOIByIDGeoX, &requestInfoMapViewerSelectPOIByID, textGeoX, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSelectPOIByIDGeoY, &requestInfoMapViewerSelectPOIByID, textGeoY, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSelectPOIByIDPOIType, &requestInfoMapViewerSelectPOIByID, textPOIType, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSelectPOIByIDResult, &requestInfoMapViewerSelectPOIByID, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSelectPrevPOI, handleMapViewerSelectPrevPOI, nameMapViewerSelectPrevPOI, helpMapViewerSelectNextPOI);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSelectPrevPOIRoleName, &requestInfoMapViewerSelectPrevPOI, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSelectPrevPOIResult, &requestInfoMapViewerSelectPrevPOI, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSetVisible, handleMapViewerSetVisible, nameMapViewerSetVisible, helpMapViewerSetVisible);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetVisibleRoleName, &requestInfoMapViewerSetVisible, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSetVisibleResult, &requestInfoMapViewerSetVisible, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSetScreenViewport, handleMapViewerSetScreenViewport, nameMapViewerSetScreenViewport, helpMapViewerSetScreenViewport);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetScreenViewportRoleName, &requestInfoMapViewerSetScreenViewport, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetScreenViewportX, &requestInfoMapViewerSetScreenViewport, textX, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetScreenViewportY, &requestInfoMapViewerSetScreenViewport, textY, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetScreenViewportWidth, &requestInfoMapViewerSetScreenViewport, textWidth, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetScreenViewportHeight, &requestInfoMapViewerSetScreenViewport, textHeight, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSetScreenViewportResult, &requestInfoMapViewerSetScreenViewport, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSetViewportFrame, handleMapViewerSetViewportFrame, nameMapViewerSetViewportFrame, helpMapViewerSetViewportFrame);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetViewportFrameRoleName, &requestInfoMapViewerSetViewportFrame, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetViewportFrameLeft, &requestInfoMapViewerSetViewportFrame, textLeft, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetViewportFrameTop, &requestInfoMapViewerSetViewportFrame, textTop, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetViewportFrameRight, &requestInfoMapViewerSetViewportFrame, textRight, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetViewportFrameBottom, &requestInfoMapViewerSetViewportFrame, textBottom, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSetViewportFrameResult, &requestInfoMapViewerSetViewportFrame, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSetAppearance, handleMapViewerSetAppearance, nameMapViewerSetAppearance, helpMapViewerSetAppearance);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetAppearanceRoleName, &requestInfoMapViewerSetAppearance, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetAppearanceAppearance, &requestInfoMapViewerSetAppearance, textAppearance, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetAppearanceShowTMCMap, &requestInfoMapViewerSetAppearance, textShowTMCMap, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSetAppearanceResult, &requestInfoMapViewerSetAppearance, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerFreeze, handleMapViewerFreeze, nameMapViewerFreeze, helpMapViewerFreeze);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerFreezeRoleName, &requestInfoMapViewerFreeze, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerFreezeResult, &requestInfoMapViewerFreeze, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerUnfreeze, handleMapViewerUnfreeze, nameMapViewerUnfreeze, helpMapViewerUnfreeze);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerUnfreezeRoleName, &requestInfoMapViewerUnfreeze, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerUnfreezeResult, &requestInfoMapViewerUnfreeze, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerUnfreezeConfirmed, handleMapViewerUnfreezeConfirmed, nameMapViewerUnfreezeConfirmed, helpMapViewerUnfreeze);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerUnfreezeConfirmedRoleName, &requestInfoMapViewerUnfreezeConfirmed, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerUnfreezeConfirmedResult, &requestInfoMapViewerUnfreezeConfirmed, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSaveMapViewport, handleMapViewerSaveMapViewport, nameMapViewerSaveMapViewport, helpMapViewerSaveMapViewport);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSaveMapViewportRoleName, &requestInfoMapViewerSaveMapViewport, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSaveMapViewportResult, &requestInfoMapViewerSaveMapViewport, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSetMaxNumberOfManeuverPoints, handleMapViewerSetMaxNumberOfManeuverPoints, nameMapViewerSetMaxNumberOfManeuverPoints, helpMapViewerSetMaxNumberOfManeuverPoints);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetMaxNumberOfManeuverPointsRoleName, &requestInfoMapViewerSetMaxNumberOfManeuverPoints, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetMaxNumberOfManeuverPointsNumber, &requestInfoMapViewerSetMaxNumberOfManeuverPoints, textNumber, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSetMaxNumberOfManeuverPointsResult, &requestInfoMapViewerSetMaxNumberOfManeuverPoints, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerReadMapViewport, handleMapViewerReadMapViewport, nameMapViewerReadMapViewport, helpMapViewerReadMapViewport);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerReadMapViewportRoleName, &requestInfoMapViewerReadMapViewport, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerReadMapViewportDataSetNr, &requestInfoMapViewerReadMapViewport, textDataSetNr, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerReadMapViewportResult, &requestInfoMapViewerReadMapViewport, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerRequestInfoForPosition, handleMapViewerRequestInfoForPosition, nameMapViewerRequestInfoForPosition, helpMapViewerRequestInfoForPosition);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRequestInfoForPositionRoleName, &requestInfoMapViewerRequestInfoForPosition, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRequestInfoForPositionXpos, &requestInfoMapViewerRequestInfoForPosition, textXpos, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRequestInfoForPositionYpos, &requestInfoMapViewerRequestInfoForPosition, textYpos, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRequestInfoForPositionForPOIs, &requestInfoMapViewerRequestInfoForPosition, textForPOIs, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRequestInfoForPositionForCities, &requestInfoMapViewerRequestInfoForPosition, textForCities, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRequestInfoForPositionForStreets, &requestInfoMapViewerRequestInfoForPosition, textForStreets, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerRequestInfoForPositionResult, &requestInfoMapViewerRequestInfoForPosition, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSetUp, handleMapViewerSetUp, nameMapViewerSetUp, helpMapViewerSetUp);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetUpRoleName, &requestInfoMapViewerSetUp, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSetUpResult, &requestInfoMapViewerSetUp, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerRequestGeoPosition, handleMapViewerRequestGeoPosition, nameMapViewerRequestGeoPosition, helpMapViewerRequestGeoPosition);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRequestGeoPositionRoleName, &requestInfoMapViewerRequestGeoPosition, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerRequestGeoPositionResult, &requestInfoMapViewerRequestGeoPosition, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSetStartDestinationViewport, handleMapViewerSetStartDestinationViewport, nameMapViewerSetStartDestinationViewport, helpMapViewerSetStartDestinationViewport);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetStartDestinationViewportRoleName, &requestInfoMapViewerSetStartDestinationViewport, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetStartDestinationViewportDestPointX, &requestInfoMapViewerSetStartDestinationViewport, textDestPointX, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetStartDestinationViewportDestPointY, &requestInfoMapViewerSetStartDestinationViewport, textDestPointY, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetStartDestinationViewportLeftBorderSize, &requestInfoMapViewerSetStartDestinationViewport, textLeftBorderSize, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSetStartDestinationViewportResult, &requestInfoMapViewerSetStartDestinationViewport, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSetMapViewportWithTwoPoints, handleMapViewerSetMapViewportWithTwoPoints, nameMapViewerSetMapViewportWithTwoPoints, helpMapViewerSetMapViewportWithTwoPoints);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetMapViewportWithTwoPointsRoleName, &requestInfoMapViewerSetMapViewportWithTwoPoints, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetMapViewportWithTwoPointsFirstPointX, &requestInfoMapViewerSetMapViewportWithTwoPoints, textFirstPointX, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetMapViewportWithTwoPointsFirstPointY, &requestInfoMapViewerSetMapViewportWithTwoPoints, textFirstPointY, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetMapViewportWithTwoPointsSecondPointX, &requestInfoMapViewerSetMapViewportWithTwoPoints, textSecondPointX, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetMapViewportWithTwoPointsSecondPointY, &requestInfoMapViewerSetMapViewportWithTwoPoints, textSecondPointY, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetMapViewportWithTwoPointsLeftBorderSize, &requestInfoMapViewerSetMapViewportWithTwoPoints, textLeftBorderSize, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetMapViewportWithTwoPointsMinScale, &requestInfoMapViewerSetMapViewportWithTwoPoints, textMinScale, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSetMapViewportWithTwoPointsResult, &requestInfoMapViewerSetMapViewportWithTwoPoints, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSetMapViewportWithTwoPoints2, handleMapViewerSetMapViewportWithTwoPoints2, nameMapViewerSetMapViewportWithTwoPoints2, helpMapViewerSetMapViewportWithTwoPoints);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetMapViewportWithTwoPoints2RoleName, &requestInfoMapViewerSetMapViewportWithTwoPoints2, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetMapViewportWithTwoPoints2Index, &requestInfoMapViewerSetMapViewportWithTwoPoints2, textIndex, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetMapViewportWithTwoPoints2LeftBorder, &requestInfoMapViewerSetMapViewportWithTwoPoints2, textLeftBorder, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetMapViewportWithTwoPoints2MinScale, &requestInfoMapViewerSetMapViewportWithTwoPoints2, textMinScale, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSetMapViewportWithTwoPoints2Result, &requestInfoMapViewerSetMapViewportWithTwoPoints2, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerTimesStatistics, handleMapViewerTimesStatistics, nameMapViewerTimesStatistics, helpMapViewerTimesStatistics);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerTimesStatisticsResult, &requestInfoMapViewerTimesStatistics, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSetPOIVisibility, handleMapViewerSetPOIVisibility, nameMapViewerSetPOIVisibility, helpMapViewerSetPOIVisibility);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetPOIVisibilityRoleName, &requestInfoMapViewerSetPOIVisibility, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetPOIVisibilityType, &requestInfoMapViewerSetPOIVisibility, textType, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetPOIVisibilityState, &requestInfoMapViewerSetPOIVisibility, textState, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSetPOIVisibilityResult, &requestInfoMapViewerSetPOIVisibility, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSetRegion, handleMapViewerSetRegion, nameMapViewerSetRegion, helpMapViewerSetRegion);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetRegionRoleName, &requestInfoMapViewerSetRegion, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetRegionRegion, &requestInfoMapViewerSetRegion, textRegion, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSetRegionResult, &requestInfoMapViewerSetRegion, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSetMapViewtype, handleMapViewerSetMapViewtype, nameMapViewerSetMapViewtype, helpMapViewerSetMapViewtype);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetMapViewtypeRoleName, &requestInfoMapViewerSetMapViewtype, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetMapViewtypeType, &requestInfoMapViewerSetMapViewtype, textType, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSetMapViewtypeResult, &requestInfoMapViewerSetMapViewtype, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerAdjustCameraParameter, handleMapViewerAdjustCameraParameter, nameMapViewerAdjustCameraParameter, helpMapViewerAdjustCameraParameter);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerAdjustCameraParameterRoleName, &requestInfoMapViewerAdjustCameraParameter, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerAdjustCameraParameterDeltaPitch, &requestInfoMapViewerAdjustCameraParameter, textDeltaPitch, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerAdjustCameraParameterDeltaFovy, &requestInfoMapViewerAdjustCameraParameter, textDeltaFovy, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerAdjustCameraParameterDeltaViewRange, &requestInfoMapViewerAdjustCameraParameter, textDeltaViewRange, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerAdjustCameraParameterResult, &requestInfoMapViewerAdjustCameraParameter, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerTriggerTest, handleMapViewerTriggerTest, nameMapViewerTriggerTest, helpMapViewerTriggerTest);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerTriggerTestRoleName, &requestInfoMapViewerTriggerTest, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerTriggerTestTestNumber, &requestInfoMapViewerTriggerTest, textTestNumber, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerTriggerTestVValue1, &requestInfoMapViewerTriggerTest, textVValue1, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerTriggerTestVValue2, &requestInfoMapViewerTriggerTest, textVValue2, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerTriggerTestResult, &requestInfoMapViewerTriggerTest, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerRequestTestNewFeature, handleMapViewerRequestTestNewFeature, nameMapViewerRequestTestNewFeature, helpMapViewerRequestTestNewFeature);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRequestTestNewFeatureRoleName, &requestInfoMapViewerRequestTestNewFeature, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRequestTestNewFeatureFeatureType, &requestInfoMapViewerRequestTestNewFeature, textFeatureType, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRequestTestNewFeatureParam, &requestInfoMapViewerRequestTestNewFeature, textParam, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerRequestTestNewFeatureResult, &requestInfoMapViewerRequestTestNewFeature, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerDataManagementDumps, handleMapViewerDataManagementDumps, nameMapViewerDataManagementDumps, helpMapViewerDataManagementDumps);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerDataManagementDumpsRoleName, &requestInfoMapViewerDataManagementDumps, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerDataManagementDumpsParam, &requestInfoMapViewerDataManagementDumps, textParam, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerDataManagementDumpsResult, &requestInfoMapViewerDataManagementDumps, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSetCrosshairPos, handleMapViewerSetCrosshairPos, nameMapViewerSetCrosshairPos, helpMapViewerSetCrosshairPos);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetCrosshairPosRoleName, &requestInfoMapViewerSetCrosshairPos, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetCrosshairPosPosX, &requestInfoMapViewerSetCrosshairPos, textPosX, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetCrosshairPosPosY, &requestInfoMapViewerSetCrosshairPos, textPosY, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSetCrosshairPosResult, &requestInfoMapViewerSetCrosshairPos, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSetObjectVisibility, handleMapViewerSetObjectVisibility, nameMapViewerSetObjectVisibility, helpMapViewerSetObjectVisibility);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetObjectVisibilityRoleName, &requestInfoMapViewerSetObjectVisibility, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetObjectVisibilityElementType, &requestInfoMapViewerSetObjectVisibility, textElementType, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetObjectVisibilityElementIndex, &requestInfoMapViewerSetObjectVisibility, textElementIndex, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetObjectVisibilityEnable, &requestInfoMapViewerSetObjectVisibility, textEnable, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSetObjectVisibilityResult, &requestInfoMapViewerSetObjectVisibility, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSetVisibleTmcMessages, handleMapViewerSetVisibleTmcMessages, nameMapViewerSetVisibleTmcMessages, helpMapViewerSetVisibleTmcMessages);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetVisibleTmcMessagesRoleName, &requestInfoMapViewerSetVisibleTmcMessages, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetVisibleTmcMessagesMsgId1, &requestInfoMapViewerSetVisibleTmcMessages, textMsgId1, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetVisibleTmcMessagesMsgId2, &requestInfoMapViewerSetVisibleTmcMessages, textMsgId2, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetVisibleTmcMessagesMsgId3, &requestInfoMapViewerSetVisibleTmcMessages, textMsgId3, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSetVisibleTmcMessagesResult, &requestInfoMapViewerSetVisibleTmcMessages, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerShowAttributeEvents, handleMapViewerShowAttributeEvents, nameMapViewerShowAttributeEvents, helpMapViewerShowAttributeEvents);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerShowAttributeEventsRoleName, &requestInfoMapViewerShowAttributeEvents, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerShowAttributeEventsResult, &requestInfoMapViewerShowAttributeEvents, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerRouteBrowserRequestSetRouteAttributes, handleMapViewerRouteBrowserRequestSetRouteAttributes, nameMapViewerRouteBrowserRequestSetRouteAttributes, helpMapViewerZoomToManeuver);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserRequestSetRouteAttributesRoleName, &requestInfoMapViewerRouteBrowserRequestSetRouteAttributes, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserRequestSetRouteAttributesResetOtherAttributes, &requestInfoMapViewerRouteBrowserRequestSetRouteAttributes, textResetOtherAttributes, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserRequestSetRouteAttributesFromCar, &requestInfoMapViewerRouteBrowserRequestSetRouteAttributes, textFromCar, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserRequestSetRouteAttributesAutoUpdate, &requestInfoMapViewerRouteBrowserRequestSetRouteAttributes, textAutoUpdate, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerRouteBrowserRequestSetRouteAttributesResult, &requestInfoMapViewerRouteBrowserRequestSetRouteAttributes, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerRouteBrowserRequestZoomToRoutes, handleMapViewerRouteBrowserRequestZoomToRoutes, nameMapViewerRouteBrowserRequestZoomToRoutes, helpMapViewerZoomToManeuver);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserRequestZoomToRoutesRoleName, &requestInfoMapViewerRouteBrowserRequestZoomToRoutes, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserRequestZoomToRoutesResetOtherAttributes, &requestInfoMapViewerRouteBrowserRequestZoomToRoutes, textResetOtherAttributes, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserRequestZoomToRoutesFromCar, &requestInfoMapViewerRouteBrowserRequestZoomToRoutes, textFromCar, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserRequestZoomToRoutesAutoUpdate, &requestInfoMapViewerRouteBrowserRequestZoomToRoutes, textAutoUpdate, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerRouteBrowserRequestZoomToRoutesResult, &requestInfoMapViewerRouteBrowserRequestZoomToRoutes, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerRouteBrowserAddWay, handleMapViewerRouteBrowserAddWay, nameMapViewerRouteBrowserAddWay, helpMapViewerRouteBrowserAddWay);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserAddWayNavId, &requestInfoMapViewerRouteBrowserAddWay, textNavId, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserAddWayId0, &requestInfoMapViewerRouteBrowserAddWay, textId0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserAddWayId1, &requestInfoMapViewerRouteBrowserAddWay, textId1, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserAddWayId2, &requestInfoMapViewerRouteBrowserAddWay, textId2, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserAddWayId3, &requestInfoMapViewerRouteBrowserAddWay, textId3, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserAddWayUpdateCounter, &requestInfoMapViewerRouteBrowserAddWay, textUpdateCounter, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerRouteBrowserAddWayResult, &requestInfoMapViewerRouteBrowserAddWay, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerRouteBrowserResetWayList, handleMapViewerRouteBrowserResetWayList, nameMapViewerRouteBrowserResetWayList, helpMapViewerRouteBrowserResetWayList);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerRouteBrowserResetWayListResult, &requestInfoMapViewerRouteBrowserResetWayList, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerRouteBrowserSetRouteCard, handleMapViewerRouteBrowserSetRouteCard, nameMapViewerRouteBrowserSetRouteCard, helpMapViewerRouteBrowserSetRouteCard);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerRouteBrowserSetRouteCardResult, &requestInfoMapViewerRouteBrowserSetRouteCard, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerRouteBrowserSetRouteSegmentCard, handleMapViewerRouteBrowserSetRouteSegmentCard, nameMapViewerRouteBrowserSetRouteSegmentCard, helpMapViewerRouteBrowserSetRouteSegmentCard);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserSetRouteSegmentCardNavId, &requestInfoMapViewerRouteBrowserSetRouteSegmentCard, textNavId, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserSetRouteSegmentCardId0, &requestInfoMapViewerRouteBrowserSetRouteSegmentCard, textId0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserSetRouteSegmentCardId1, &requestInfoMapViewerRouteBrowserSetRouteSegmentCard, textId1, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserSetRouteSegmentCardId2, &requestInfoMapViewerRouteBrowserSetRouteSegmentCard, textId2, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserSetRouteSegmentCardId3, &requestInfoMapViewerRouteBrowserSetRouteSegmentCard, textId3, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserSetRouteSegmentCardUpdateCounter, &requestInfoMapViewerRouteBrowserSetRouteSegmentCard, textUpdateCounter, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserSetRouteSegmentCardRawRouteIndexStart, &requestInfoMapViewerRouteBrowserSetRouteSegmentCard, textRawRouteIndexStart, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserSetRouteSegmentCardRawRouteIndexEnd, &requestInfoMapViewerRouteBrowserSetRouteSegmentCard, textRawRouteIndexEnd, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserSetRouteSegmentCardDetailLevel, &requestInfoMapViewerRouteBrowserSetRouteSegmentCard, textDetailLevel, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerRouteBrowserSetRouteSegmentCardResult, &requestInfoMapViewerRouteBrowserSetRouteSegmentCard, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerRouteBrowserAddRouteDescriptor, handleMapViewerRouteBrowserAddRouteDescriptor, nameMapViewerRouteBrowserAddRouteDescriptor, helpMapViewerRouteBrowserAddRouteDescriptor);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserAddRouteDescriptorIsRouteSegmentCard, &requestInfoMapViewerRouteBrowserAddRouteDescriptor, textIsRouteSegmentCard, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserAddRouteDescriptorVisibility, &requestInfoMapViewerRouteBrowserAddRouteDescriptor, textVisibility, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserAddRouteDescriptorForwardStyleIndex, &requestInfoMapViewerRouteBrowserAddRouteDescriptor, textForwardStyleIndex, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserAddRouteDescriptorBackwardStyleIndex, &requestInfoMapViewerRouteBrowserAddRouteDescriptor, textBackwardStyleIndex, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserAddRouteDescriptorZoomability, &requestInfoMapViewerRouteBrowserAddRouteDescriptor, textZoomability, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerRouteBrowserAddRouteDescriptorResult, &requestInfoMapViewerRouteBrowserAddRouteDescriptor, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerRouteBrowserResetRouteDescriptorList, handleMapViewerRouteBrowserResetRouteDescriptorList, nameMapViewerRouteBrowserResetRouteDescriptorList, helpMapViewerRouteBrowserResetRouteDescriptorList);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerRouteBrowserResetRouteDescriptorListResult, &requestInfoMapViewerRouteBrowserResetRouteDescriptorList, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerRouteBrowserDumpInfos, handleMapViewerRouteBrowserDumpInfos, nameMapViewerRouteBrowserDumpInfos, helpMapViewerDataManagementDumps);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRouteBrowserDumpInfosRoleName, &requestInfoMapViewerRouteBrowserDumpInfos, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerRouteBrowserDumpInfosResult, &requestInfoMapViewerRouteBrowserDumpInfos, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerRouteBrowserDumpTestValues, handleMapViewerRouteBrowserDumpTestValues, nameMapViewerRouteBrowserDumpTestValues, helpMapViewerZoomToManeuver);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerRouteBrowserDumpTestValuesResult, &requestInfoMapViewerRouteBrowserDumpTestValues, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerRequestPackPOIContainer, handleMapViewerRequestPackPOIContainer, nameMapViewerRequestPackPOIContainer, helpMapViewerRequestPackPOIContainer);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRequestPackPOIContainerRoleName, &requestInfoMapViewerRequestPackPOIContainer, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerRequestPackPOIContainerResult, &requestInfoMapViewerRequestPackPOIContainer, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerRequestUnpackPOIContainer, handleMapViewerRequestUnpackPOIContainer, nameMapViewerRequestUnpackPOIContainer, helpMapViewerRequestUnpackPOIContainer);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRequestUnpackPOIContainerRoleName, &requestInfoMapViewerRequestUnpackPOIContainer, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRequestUnpackPOIContainerIdlow, &requestInfoMapViewerRequestUnpackPOIContainer, textIdlow, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRequestUnpackPOIContainerIdhigh, &requestInfoMapViewerRequestUnpackPOIContainer, textIdhigh, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerRequestUnpackPOIContainerResult, &requestInfoMapViewerRequestUnpackPOIContainer, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSetCitymodelVisiblity, handleMapViewerSetCitymodelVisiblity, nameMapViewerSetCitymodelVisiblity, helpMapViewerSetCitymodelVisiblity);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetCitymodelVisiblityRoleName, &requestInfoMapViewerSetCitymodelVisiblity, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSetCitymodelVisiblityVisible, &requestInfoMapViewerSetCitymodelVisiblity, textVisible, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSetCitymodelVisiblityResult, &requestInfoMapViewerSetCitymodelVisiblity, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerXMLCfgXMLOutput, handleMapViewerXMLCfgXMLOutput, nameMapViewerXMLCfgXMLOutput, helpMapViewerXMLCfgXMLOutput);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerXMLCfgXMLOutputHDDfile, &requestInfoMapViewerXMLCfgXMLOutput, textHDDfile, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerXMLCfgXMLOutputPathName, &requestInfoMapViewerXMLCfgXMLOutput, textPathName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerXMLCfgXMLOutputMapViewType, &requestInfoMapViewerXMLCfgXMLOutput, textMapViewType, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerXMLCfgXMLOutputResult, &requestInfoMapViewerXMLCfgXMLOutput, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerXMLCfgXMLfileAccess, handleMapViewerXMLCfgXMLfileAccess, nameMapViewerXMLCfgXMLfileAccess, helpMapViewerXMLCfgXMLfileAccess);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerXMLCfgXMLfileAccessFAccess, &requestInfoMapViewerXMLCfgXMLfileAccess, textFAccess, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerXMLCfgXMLfileAccessResult, &requestInfoMapViewerXMLCfgXMLfileAccess, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerDumpDebugMsg, handleMapViewerDumpDebugMsg, nameMapViewerDumpDebugMsg, helpMapViewerDumpDebugMsg);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerDumpDebugMsgRoleName, &requestInfoMapViewerDumpDebugMsg, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerDumpDebugMsgResult, &requestInfoMapViewerDumpDebugMsg, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerDumpStyleDBStatus, handleMapViewerDumpStyleDBStatus, nameMapViewerDumpStyleDBStatus, helpMapViewerDumpStyleDBStatus);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerDumpStyleDBStatusRoleName, &requestInfoMapViewerDumpStyleDBStatus, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerDumpStyleDBStatusResult, &requestInfoMapViewerDumpStyleDBStatus, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerVRAMUsageSetColor, handleMapViewerVRAMUsageSetColor, nameMapViewerVRAMUsageSetColor, helpMapViewerVRAMUsageSetColor);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerVRAMUsageSetColorThreadID, &requestInfoMapViewerVRAMUsageSetColor, textThreadID, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerVRAMUsageSetColorColor, &requestInfoMapViewerVRAMUsageSetColor, textColor, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerVRAMUsageResetAllColor, handleMapViewerVRAMUsageResetAllColor, nameMapViewerVRAMUsageResetAllColor, helpMapViewerVRAMUsageResetAllColor);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerInitPOIHopping, handleMapViewerInitPOIHopping, nameMapViewerInitPOIHopping, helpMapViewerRouteBrowserResetRouteDescriptorList);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerInitPOIHoppingRoleName, &requestInfoMapViewerInitPOIHopping, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerInitPOIHoppingResult, &requestInfoMapViewerInitPOIHopping, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerNextPOI, handleMapViewerNextPOI, nameMapViewerNextPOI, helpMapViewerRouteBrowserResetRouteDescriptorList);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerNextPOIRoleName, &requestInfoMapViewerNextPOI, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerNextPOIResult, &requestInfoMapViewerNextPOI, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerSelectTarget, handleMapViewerSelectTarget, nameMapViewerSelectTarget, helpMapViewerSelectTarget);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSelectTargetRoleName, &requestInfoMapViewerSelectTarget, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSelectTargetType, &requestInfoMapViewerSelectTarget, textType, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerSelectTargetNumber, &requestInfoMapViewerSelectTarget, textNumber, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerSelectTargetResult, &requestInfoMapViewerSelectTarget, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerPrevPOI, handleMapViewerPrevPOI, nameMapViewerPrevPOI, helpMapViewerRouteBrowserResetRouteDescriptorList);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerPrevPOIRoleName, &requestInfoMapViewerPrevPOI, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerPrevPOIResult, &requestInfoMapViewerPrevPOI, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerAcLineCommand, handleMapViewerAcLineCommand, nameMapViewerAcLineCommand, helpMapViewerAcLineCommand);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerAcLineCommandCommand, &requestInfoMapViewerAcLineCommand, textCommand, 2);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerAcLineCommandResult, &requestInfoMapViewerAcLineCommand, textResult, 2);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerAcLineCommandResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerAcLineCommandCommand);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerAcLineCommand);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerPrevPOIResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerPrevPOIRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerPrevPOI);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSelectTargetResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSelectTargetNumber);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSelectTargetType);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSelectTargetRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSelectTarget);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerNextPOIResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerNextPOIRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerNextPOI);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerInitPOIHoppingResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerInitPOIHoppingRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerInitPOIHopping);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerVRAMUsageResetAllColor);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerVRAMUsageSetColorColor);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerVRAMUsageSetColorThreadID);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerVRAMUsageSetColor);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerDumpStyleDBStatusResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerDumpStyleDBStatusRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerDumpStyleDBStatus);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerDumpDebugMsgResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerDumpDebugMsgRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerDumpDebugMsg);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerXMLCfgXMLfileAccessResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerXMLCfgXMLfileAccessFAccess);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerXMLCfgXMLfileAccess);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerXMLCfgXMLOutputResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerXMLCfgXMLOutputMapViewType);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerXMLCfgXMLOutputPathName);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerXMLCfgXMLOutputHDDfile);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerXMLCfgXMLOutput);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSetCitymodelVisiblityResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetCitymodelVisiblityVisible);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetCitymodelVisiblityRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSetCitymodelVisiblity);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerRequestUnpackPOIContainerResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRequestUnpackPOIContainerIdhigh);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRequestUnpackPOIContainerIdlow);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRequestUnpackPOIContainerRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerRequestUnpackPOIContainer);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerRequestPackPOIContainerResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRequestPackPOIContainerRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerRequestPackPOIContainer);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerRouteBrowserDumpTestValuesResult);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerRouteBrowserDumpTestValues);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerRouteBrowserDumpInfosResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserDumpInfosRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerRouteBrowserDumpInfos);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerRouteBrowserResetRouteDescriptorListResult);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerRouteBrowserResetRouteDescriptorList);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerRouteBrowserAddRouteDescriptorResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserAddRouteDescriptorZoomability);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserAddRouteDescriptorBackwardStyleIndex);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserAddRouteDescriptorForwardStyleIndex);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserAddRouteDescriptorVisibility);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserAddRouteDescriptorIsRouteSegmentCard);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerRouteBrowserAddRouteDescriptor);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerRouteBrowserSetRouteSegmentCardResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserSetRouteSegmentCardDetailLevel);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserSetRouteSegmentCardRawRouteIndexEnd);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserSetRouteSegmentCardRawRouteIndexStart);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserSetRouteSegmentCardUpdateCounter);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserSetRouteSegmentCardId3);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserSetRouteSegmentCardId2);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserSetRouteSegmentCardId1);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserSetRouteSegmentCardId0);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserSetRouteSegmentCardNavId);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerRouteBrowserSetRouteSegmentCard);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerRouteBrowserSetRouteCardResult);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerRouteBrowserSetRouteCard);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerRouteBrowserResetWayListResult);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerRouteBrowserResetWayList);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerRouteBrowserAddWayResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserAddWayUpdateCounter);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserAddWayId3);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserAddWayId2);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserAddWayId1);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserAddWayId0);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserAddWayNavId);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerRouteBrowserAddWay);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerRouteBrowserRequestZoomToRoutesResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserRequestZoomToRoutesAutoUpdate);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserRequestZoomToRoutesFromCar);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserRequestZoomToRoutesResetOtherAttributes);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserRequestZoomToRoutesRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerRouteBrowserRequestZoomToRoutes);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerRouteBrowserRequestSetRouteAttributesResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserRequestSetRouteAttributesAutoUpdate);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserRequestSetRouteAttributesFromCar);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserRequestSetRouteAttributesResetOtherAttributes);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRouteBrowserRequestSetRouteAttributesRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerRouteBrowserRequestSetRouteAttributes);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerShowAttributeEventsResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerShowAttributeEventsRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerShowAttributeEvents);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSetVisibleTmcMessagesResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetVisibleTmcMessagesMsgId3);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetVisibleTmcMessagesMsgId2);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetVisibleTmcMessagesMsgId1);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetVisibleTmcMessagesRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSetVisibleTmcMessages);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSetObjectVisibilityResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetObjectVisibilityEnable);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetObjectVisibilityElementIndex);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetObjectVisibilityElementType);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetObjectVisibilityRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSetObjectVisibility);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSetCrosshairPosResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetCrosshairPosPosY);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetCrosshairPosPosX);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetCrosshairPosRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSetCrosshairPos);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerDataManagementDumpsResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerDataManagementDumpsParam);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerDataManagementDumpsRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerDataManagementDumps);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerRequestTestNewFeatureResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRequestTestNewFeatureParam);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRequestTestNewFeatureFeatureType);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRequestTestNewFeatureRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerRequestTestNewFeature);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerTriggerTestResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerTriggerTestVValue2);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerTriggerTestVValue1);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerTriggerTestTestNumber);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerTriggerTestRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerTriggerTest);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerAdjustCameraParameterResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerAdjustCameraParameterDeltaViewRange);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerAdjustCameraParameterDeltaFovy);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerAdjustCameraParameterDeltaPitch);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerAdjustCameraParameterRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerAdjustCameraParameter);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSetMapViewtypeResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetMapViewtypeType);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetMapViewtypeRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSetMapViewtype);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSetRegionResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetRegionRegion);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetRegionRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSetRegion);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSetPOIVisibilityResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetPOIVisibilityState);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetPOIVisibilityType);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetPOIVisibilityRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSetPOIVisibility);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerTimesStatisticsResult);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerTimesStatistics);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSetMapViewportWithTwoPoints2Result);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetMapViewportWithTwoPoints2MinScale);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetMapViewportWithTwoPoints2LeftBorder);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetMapViewportWithTwoPoints2Index);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetMapViewportWithTwoPoints2RoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSetMapViewportWithTwoPoints2);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSetMapViewportWithTwoPointsResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetMapViewportWithTwoPointsMinScale);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetMapViewportWithTwoPointsLeftBorderSize);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetMapViewportWithTwoPointsSecondPointY);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetMapViewportWithTwoPointsSecondPointX);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetMapViewportWithTwoPointsFirstPointY);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetMapViewportWithTwoPointsFirstPointX);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetMapViewportWithTwoPointsRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSetMapViewportWithTwoPoints);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSetStartDestinationViewportResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetStartDestinationViewportLeftBorderSize);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetStartDestinationViewportDestPointY);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetStartDestinationViewportDestPointX);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetStartDestinationViewportRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSetStartDestinationViewport);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerRequestGeoPositionResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRequestGeoPositionRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerRequestGeoPosition);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSetUpResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetUpRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSetUp);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerRequestInfoForPositionResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRequestInfoForPositionForStreets);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRequestInfoForPositionForCities);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRequestInfoForPositionForPOIs);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRequestInfoForPositionYpos);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRequestInfoForPositionXpos);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRequestInfoForPositionRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerRequestInfoForPosition);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerReadMapViewportResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerReadMapViewportDataSetNr);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerReadMapViewportRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerReadMapViewport);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSetMaxNumberOfManeuverPointsResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetMaxNumberOfManeuverPointsNumber);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetMaxNumberOfManeuverPointsRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSetMaxNumberOfManeuverPoints);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSaveMapViewportResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSaveMapViewportRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSaveMapViewport);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerUnfreezeConfirmedResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerUnfreezeConfirmedRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerUnfreezeConfirmed);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerUnfreezeResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerUnfreezeRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerUnfreeze);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerFreezeResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerFreezeRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerFreeze);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSetAppearanceResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetAppearanceShowTMCMap);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetAppearanceAppearance);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetAppearanceRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSetAppearance);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSetViewportFrameResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetViewportFrameBottom);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetViewportFrameRight);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetViewportFrameTop);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetViewportFrameLeft);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetViewportFrameRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSetViewportFrame);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSetScreenViewportResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetScreenViewportHeight);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetScreenViewportWidth);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetScreenViewportY);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetScreenViewportX);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetScreenViewportRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSetScreenViewport);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSetVisibleResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetVisibleRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSetVisible);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSelectPrevPOIResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSelectPrevPOIRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSelectPrevPOI);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSelectPOIByIDResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSelectPOIByIDPOIType);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSelectPOIByIDGeoY);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSelectPOIByIDGeoX);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSelectPOIByIDElementIndex);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSelectPOIByIDTilehandle);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSelectPOIByIDLow);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSelectPOIByIDHigh);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSelectPOIByIDRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSelectPOIByID);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSelectTMCResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSelectTMCOffset);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSelectTMCRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSelectTMC);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSelectPOIResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSelectPOIDiameter);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSelectPOIYpos);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSelectPOIXpos);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSelectPOIRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSelectPOI);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSelectNextPOIResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSelectNextPOIRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSelectNextPOI);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSetPositionResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetPositionY);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetPositionX);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetPositionRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSetPosition);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSetCarsorPositionResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetCarsorPositionYPosition);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetCarsorPositionXPosition);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetCarsorPositionRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSetCarsorPosition);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerStopSoftScrollingCurveResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerStopSoftScrollingCurveRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerStopSoftScrollingCurve);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSetAntiAliasingResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetAntiAliasingState);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetAntiAliasingSetting);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetAntiAliasingRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSetAntiAliasing);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerGetAntiAliasingResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerGetAntiAliasingRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerGetAntiAliasing);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerStopScrollRouteResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerStopScrollRouteRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerStopScrollRoute);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerStartScrollRouteResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerStartScrollRoutePassCarPos);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerStartScrollRouteBackward);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerStartScrollRouteStartPos);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerStartScrollRouteRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerStartScrollRoute);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerScrollRouteResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerScrollRoutePassCarPos);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerScrollRouteDistance);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerScrollRouteStartPos);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerScrollRouteRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerScrollRoute);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerScrollToGeoPositionResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerScrollToGeoPositionCurveScrollingTimeInterval);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerScrollToGeoPositionAutomaticScrollingTimeInterval);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerScrollToGeoPositionScrollingSpeed);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerScrollToGeoPositionEnableSoftScrolling);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerScrollToGeoPositionDestGeoPosY);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerScrollToGeoPositionDestGeoPosX);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerScrollToGeoPositionRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerScrollToGeoPosition);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerScrollToPositionResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerScrollToPositionCurveScrollingTimeInterval);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerScrollToPositionAutomaticScrollingTimeInterval);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerScrollToPositionScrollingSpeed);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerScrollToPositionEnableSoftScrolling);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerScrollToPositionDirectionY);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerScrollToPositionDirectionX);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerScrollToPositionRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerScrollToPosition);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerStopAutomaticRotationResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerStopAutomaticRotationRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerStopAutomaticRotation);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerStartAutomaticRotationResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerStartAutomaticRotationTimeInterval);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerStartAutomaticRotationDirection);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerStartAutomaticRotationRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerStartAutomaticRotation);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerStartSoftScrollingCurveResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerStartSoftScrollingCurveMaxScrollSpeed);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerStartSoftScrollingCurveAutomaticScrollingTimeInterval);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerStartSoftScrollingCurveCurveScrollingTimeInterval);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerStartSoftScrollingCurveDirection);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerStartSoftScrollingCurveRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerStartSoftScrollingCurve);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerStopAutomaticScrollResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerStopAutomaticScrollRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerStopAutomaticScroll);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerStartAutomaticScrollByIndexResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerStartAutomaticScrollByIndexScrollDirY);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerStartAutomaticScrollByIndexScrollDirX);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerStartAutomaticScrollByIndexIndex);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerStartAutomaticScrollByIndexRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerStartAutomaticScrollByIndex);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerStartAutomaticScrollResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerStartAutomaticScrollTimeInterval);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerStartAutomaticScrollY);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerStartAutomaticScrollX);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerStartAutomaticScrollRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerStartAutomaticScroll);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSetOrientationResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetOrientationOrientation);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetOrientationRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSetOrientation);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSetMapViewportResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetMapViewportScale);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetMapViewportRotation);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetMapViewportY);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetMapViewportX);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetMapViewportRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSetMapViewport);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSetRotationResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetRotationAngle);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetRotationRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSetRotation);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSetZoomLevelResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetZoomLevelScale);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetZoomLevelRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSetZoomLevel);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerSetMapModeResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetMapModeMode);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerSetMapModeRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerSetMapMode);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerStartAnimationResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerStartAnimationScale);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerStartAnimationTimeToScroll);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerStartAnimationTimeToRotate);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerStartAnimationRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerStartAnimation);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerZoomToManeuverResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerZoomToManeuverRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerZoomToManeuver);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCallbackMapViewerRouteBrowserDumps);
    if (int now = priority == 0xffff && initialize == 0) {
        destroyRequests(&mapViewRequests);
        destroyFeatures(&mapViewFeatures);
        destroyCallbacks(&mapViewCallbacks);
        destroyListeners(&mapViewListeners);
    }
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCallbackMapViewerCGTestAttributeConsumerEventLogs);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCallbackMapViewerCGDummyMapEventConsumerProcessEvent);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMapviewCGMapViewImplPropertyChanged);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMapviewCGMapViewImplOutputObjectInfo);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMapviewCGMapViewImplResponseInfoForPosition);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMapviewCGMapViewImplResponseInfoForArea);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMapviewCGMapViewImplResponseInfoForSelectedPOI);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMapviewCGMapViewImplIsEverySysInfoOK);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMapviewCGMapViewImplSetAlternativeRouteStyles);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMapviewCGMapViewImplSetAvailableRoutes);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMapviewCGMapViewImplSetVisibleRoutes);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMapviewCGMapViewImplSetPosition);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMapviewCGMapViewImplSetMapReady);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMapviewCGMapViewImplSetDrawjobdone);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMapviewCGMapViewImplSetOrientation);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMapviewCGMapViewImplSetVisible);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMapviewCGMapViewImplSetRotation);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMapviewCGMapViewImplSetScale);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMapviewCGMapViewImplCGMapViewImpl);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestStartAutomaticScrollByI);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetCitymodelVisible);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestChangeCarUpdateInterval);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplResponseSetVisiblePublic);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSearchInfoForArea);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSearchInfoForPosition);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetPOISelectionState);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSelectMapElement);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetTargetPOIs);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestZoomToManeuver);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplResponseUnpackPOIContainer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestUnpackPOIContainer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetShading);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetVisibleTmcMessages);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSelectPOIByObjectID);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSelectPOI);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetRegion);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetObjectVisibility);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetMapViewportWithTwoPo);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetCrosshairPos);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetZoomLevel);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestStopScrollRoute);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestStartScrollRoute);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestScrollRoute);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestZoomToRoutes);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetRouteAttributes);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetMapViewtype);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetCameraParameter);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetPOIVisibility);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetCarsorPosition);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetTmcVisible);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestTestNewFeature);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestStopAutomaticRotation);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestStartAutomaticRotation);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetStartDestinationView);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestGetMapViewport);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestScrollToPosition);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestScrollToGeoPosition);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestGetGeoPosition);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestStopSoftScrollingCurve);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestStartSoftScrollingCurve);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetUp);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplResponseUnfreezeConfirmedPubli);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestUnfreezeConfirmed);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestUnfreeze);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestFreeze);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetAppearance);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetViewportFrame);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetScreenViewportConfir);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetScreenViewport);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetVisibleConfirmed);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetVisible);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSelectPrevPOI);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSelectNextPOI);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetPosition);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestStopAutomaticScroll);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestStartAutomaticScroll);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetOrientation);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplResponseSetMapViewportConfirme);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetMapViewportConfirmed);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetMapViewport);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetRotation);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMusthaveCGMapViewImplRequestSetMapMode);
}
