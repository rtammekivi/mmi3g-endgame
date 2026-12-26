/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN9CGMapAreaC1ERK10CGMapPointS2_=0x080bc2a0 _ZN7CHBListIjE6appendERKj=0x0806bec8 _ZN7CHBListIjEaSERKS0_=0x080d6bd4 _ZN7CHBListIjED1Ev=0x0804d504 _ZN7CHBListIjEC1Ev=0x08073e7c _ZN7CHBListI20CGMapRestrictionInfoE6removeEii=0x08115918 _ZN7CHBListI20CGMapRestrictionInfoE6appendERKS0_=0x08119860 _ZN7CHBListI20CGMapRestrictionInfoE5clearEv=0x081196b4 _ZN7CHBListI20CGMapRestrictionInfoEixEi=0x08112060 _ZN20CGMapRestrictionInfoC1Ev=0x08d66ca8 _ZN7CHBListI12CGMapPoiInfoED1Ev=0x081117ac _ZN20CGMapObjectSelectionC1Ev=0x08d32a78 _ZN7CHBListI12CGMapFeatureE5clearEv=0x08115864 _ZN7CHBListI14CGMapRouteCardE6appendERKS0_=0x08117334 _ZN7CHBListI14CGMapRouteCardE7reserveEi=0x08112564 _ZN7CHBListI14CGMapRouteCardED1Ev=0x08111ac0 _ZN7CHBListI14CGMapRouteCardEC1Ev=0x08110b6c _ZNK7CHBListI14CGMapRouteCardEixEi=0x0811225c _ZN7CHBListI14CGMapRouteCardEixEi=0x081122cc _ZN7CHBListI15CGMapRouteRangeE6appendERKS0_=0x081174b8 _ZN7CHBListI15CGMapRouteRangeE7reserveEi=0x08112740 _ZN7CHBListI15CGMapRouteRangeED1Ev=0x08111a68 _ZN7CHBListI15CGMapRouteRangeEC1Ev=0x08110b8c _ZN7CHBListI15CGMapRouteRangeEixEi=0x08112224 _ZN15CGMapRouteRangeC1ERKS_iiii=0x08d65e60 _ZN14CGMapRouteCardD1Ev=0x08d65d54 _ZN14CGMapRouteCardC1ERK16CGMapFeatureInfoiiiii=0x08d65d14 _ZN14CGMapRouteCardC1Ev=0x08d65c98 _ZN16CGMapFeatureInfoC1ERK14CGMapRoutePath=0x08338c2c _ZN15CGMapScreenAreaC1ERKS_=0x08d6640c _ZN15CGMapScreenAreaC1Ev=0x08d663f4 _Z10hbListCopyI15CGMapScreenAreaEvPT_PKS1_i=0x08116850 _ZN7CHBListI20CGMapRouteVisibilityEC1Ei=0x08112b64 _ZN7CHBListI15CGMapScreenAreaEC1ERKS1_=0x081168cc _ZN7CHBListIfEC1ERKS0_=0x081129bc _ZN7CHBListIfEC1Ev=0x081231d0 _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN7CHBListI22CGMapTransformedObjectE5clearEv=0x0811f09c _ZN7CHBListI22CGMapTransformedObjectE7reserveEi=0x0811ed10 _ZN7CHBListI22CGMapTransformedObjectE6removeEii=0x0811efac _ZN7CHBListI22CGMapTransformedObjectE6insertEiiPKS0_=0x0811d9fc _ZN7CHBListI22CGMapTransformedObjectE6appendERKS0_=0x0811db6c _ZN7CHBListI22CGMapTransformedObjectEixEi=0x0811e744 _ZN22CGMapTransformedObjectD1Ev=0x0811233c _ZN22CGMapTransformedObjectC1ERK19CNavLocationDetails=0x08d677ec _ZN22CGMapTransformedObjectC1Ev=0x08d67868 _ZN12CNavSignpostD1Ev=0x08052a70 _ZN12CNavSignpostC1Ev=0x08340e70 _ZN7CHBListI12CGMapPoiInfoE6appendERKS0_=0x081205ec _ZNK7CHBListI12CGMapPoiInfoEixEi=0x08114430 _ZN7CHBListI12CGMapPoiInfoEixEi=0x08114348 _ZN12CGMapPoiInfoD1Ev=0x08110c84 _ZN12CGMapPoiInfoC1Ev=0x08114978 _ZN7CHBListI12CGMapFeatureEaSERKS1_=0x0811525c _ZN20CGMapRouteDescriptorD1Ev=0x08d6608c _ZN20CGMapRouteDescriptorC1ERKS_=0x08d66004 _ZN20CGMapRouteDescriptorC1Ev=0x08d65fcc _ZNK7CHBListI20CGMapRouteDescriptorEixEi=0x08114004 _ZN7CHBListI20CGMapRouteVisibilityE6appendERKS0_=0x081191b8 _ZN7CHBListI20CGMapRouteVisibilityED1Ev=0x08111b44 _ZN7CHBListI20CGMapRouteVisibilityEC1Ev=0x08110bac _ZN7CHBListI15CGMapObjectInfoE6appendERKS0_=0x0811db6c _ZN7CHBListI15CGMapObjectInfoED1Ev=0x08112394 _ZN7CHBListI15CGMapObjectInfoEC1Ev=0x08112374 _ZN15CGMapObjectInfoC1ERK19CNavLocationDetails=0x08d677ec _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN18CGMapPickedObjectsC1Ev=0x08d67d90 _ZN16CGMapGeoPositionC1ERK13CGMapPosition=0x08d6654c _ZN7CHBListIiEixEi=0x08113974 _ZN7CHBListIiEaSERKS0_=0x081153c4 _ZN7CHBListIiED1Ev=0x08111b6c _ZN7CHBListIiEC1Ev=0x0810f770 _ZNK7CHBListI15CGMapRouteStyleEixEi=0x08113eb8 _ZN7CHBListI13CGMapViewInfoEixEi=0x08113d6c _ZN13CGMapViewInfoD1Ev=0x0810f73c _ZN13CGMapViewInfoC1ERKiRK9CHBString=0x0810f720 _ZN17CGMapManeuverInfoD1Ev=0x0833fb48 _ZN17CGMapManeuverInfoC1Ev=0x0833fb94 _ZNK7CHBListI20CGMapRouteVisibilityEixEi=0x081121ec _ZNK7CHBListI15CGMapRouteRangeEixEi=0x08112224 _ZN7CHBListI20CGMapRouteVisibilityEixEi=0x081121b4 _ZN7CHBListI20CGMapRouteVisibilityE6removeEii=0x08115990 _ZN7CHBListI20CGMapRouteVisibilityE6insertEiiPKS0_=0x08118c10 _ZN7CHBListI14CGMapRouteCardE5clearEv=0x0811562c _ZN7CHBListI16CGMapFeatureInfoED1Ev=0x08111974 _ZN7CHBListI16CGMapFeatureInfoEC1Ev=0x081119d0 _ZN7CHBListI16CGMapFeatureInfoE6appendERKS0_=0x08115b74 _ZN7CHBListI16CGMapFeatureInfoE5clearEv=0x081157a8 _ZN7CHBListI15CGMapRouteRangeE5clearEv=0x081156ec _ZN7CHBListI12CGMapFeatureE7reserveEi=0x081140b8 _ZN20CGMapRouteVisibilityC1Ev=0x08d669cc _ZN20CGMapRouteVisibilityC1Eiii=0x08d669fe _ZN16CGMapFeatureInfoD1Ev=0x08338b6c _ZN16CGMapFeatureInfoC1Ev=0x08338bac _ZN15CGMapRouteRangeD1Ev=0x08d65ef4 _ZN15CGMapRouteRangeC1Ev=0x08d65de4 _ZN12CGMapFeatureC1Ev=0x08d30564 _ZN12CGMapFeatureC1ERK15CGMapRouteRangeiiii=0x08d3063c _ZN7CHBListI15CGMapObjectFlagEixEi=0x08114310 _ZN7CHBListI15CGMapObjectFlagED1Ev=0x08111b94 _ZN7CHBListI15CGMapObjectFlagEC1Ev=0x08111bec _ZN7CHBListI15CGMapObjectFlagEaSERKS1_=0x081151f0 _ZN7CHBListI15CGMapObjectFlagE7reserveEi=0x08113748 _ZN7CHBListI15CGMapObjectFlagE6removeEii=0x081158a0 _ZN7CHBListI15CGMapObjectFlagE6insertEiiPKS0_=0x08115b90 _ZN7CHBListI15CGMapObjectFlagE6appendERKS0_=0x08115cf8 _ZN15CGMapObjectFlagD1Ev=0x08110be2 _ZN15CGMapObjectFlagC1Ev=0x08110c10 _ZN15CGMapObjectFlagC1ERKiS1_=0x08110bcc _ZN15CGMapViewCameraD1Ev=0x0834043a _ZN15CNavGeoPositionC1ERKiS1_=0x080c0750 _ZN16CGMapTrafficAreaD1Ev=0x0811175c _ZN16CGMapTrafficAreaC1Ev=0x08d65b54 _ZN15CGMapViewCameraC1Ev=0x08d666bc _ZN7CHBListI15CGMapScreenAreaEixEi=0x081139a8 _ZN7CHBListI15CGMapScreenAreaEaSERKS1_=0x0811695c _ZN7CHBListI15CGMapScreenAreaED1Ev=0x08111784 _ZN7CHBListI15CGMapScreenAreaEC1Ev=0x0810f788 _ZN15CGMapObjectInfoD1Ev=0x0811233c _ZN15CGMapObjectInfoC1Ev=0x08d67868 _ZN15CNavGeoPositionC1ERKS_=0x08340424 _ZN12CGMapCommandD1Ev=0x0810f9ac _ZN12CGMapCommandC1EiiiM14CGMapViewerAppFiR15CHBMemoryStreamERKS1_=0x0810f984 _ZN15CHBMemoryStreamD1Ev=0x0807d524 _ZN15CHBMemoryStreamC1ERKS_=0x0807d454 _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN7CHBListI12CGMapCommandE6removeEii=0x0811a76c _ZN7CHBListI12CGMapCommandEixEi=0x081146b4 _ZN7CHBListI15CGMapRouteStyleEixEi=0x08112098 _ZN7CHBListIP22CGMapViewConfigurationEixEi=0x0805f3e4 _ZN9CGMapRectC1Ev=0x080bbd60 _ZN18CGMapPickedObjectsD1Ev=0x08111804 _ZN15CGMapWindowInfoD1Ev=0x0810f6b4 _ZN15CGMapWindowInfoC1Ev=0x08d6777c _ZN16CGMapCameraStateD1Ev=0x08111e34 _ZN16CGMapCameraStateC1Ev=0x08d67dec _ZN12CNavLocationD1Ev=0x080ff20c _ZN12CNavLocationC1Ev=0x08343ed8 _ZN14CGMapScaleInfoD1Ev=0x0810f67c _ZN14CGMapScaleInfoC1Ev=0x08111654 _ZN15CNavGeoPositionD1Ev=0x0834043a _ZN15CNavGeoPositionC1ERK13CGMapPosition=0x08d666ec _ZN15CNavGeoPositionC1Ev=0x08340410 _ZN16CGMapScreenPointC1Ev=0x08d6633c _ZN16CGMapGeoPositionC1Ev=0x08d66538 _ZN13CGNavDistanceD1Ev=0x0834557e _ZN14CMapTypeScalesC1Ev=0x08d67638 _ZN10CScaleListD1Ev=0x08111b1c _ZN12CMapTypeZoomD1Ev=0x081135f0 _ZN12CMapTypeZoomC1ERKiS1_=0x08121294 _ZN12CMapTypeZoomC1Ev=0x08121244 _ZN21CGMapOverviewSettingsD1Ev=0x0810f6b4 _ZN15CGMap2DSettingsD1Ev=0x081267f4 _ZN22CGMapViewConfiguration17createCompassViewEPKciiiPv=0x081266f8 _ZN22CGMapViewConfiguration10createViewEPKciiiP16CGMapWindowState=0x081265fc _ZN22CGMapViewConfiguration10createViewEPKciiiP16CGISZoomSettings=0x08126500 _ZN22CGMapViewConfiguration10createViewEPKciiiP19CGMapWindowSettings=0x08126404 _ZN22CGMapViewConfiguration10createViewEPKciiiP15CGMap2DSettings=0x08126308 _ZN22CGMapViewConfigurationD1Ev=0x0812681c _ZN22CGMapViewConfigurationC1Eiii=0x081262e0 _ZN16CGMapGeoPositionC1ERK12CNavPosition=0x08d66588 _ZNK7CHBListI20CGMapRestrictionInfoEixEi=0x08114288 _ZN7CHBListI16CGMapRestrictionE6appendERKS0_=0x081247f0 _ZN7CHBListI16CGMapRestrictionED1Ev=0x08123058 _ZN7CHBListI16CGMapRestrictionEC1Ev=0x08122f14 _ZNK7CHBListI15CGMapObjectFlagEixEi=0x08114250 _ZN7CHBListI16CGMapObjectStateE6appendERKS0_=0x08124584 _ZN7CHBListI16CGMapObjectStateED1Ev=0x08123080 _ZN7CHBListI16CGMapObjectStateEC1Ev=0x08d32668 _ZN11CGMap2DCtrl16showRestrictionsERK7CHBListI20CGMapRestrictionInfoE=0x0812480c _ZN11CGMap2DCtrl16showObjectStatesERK7CHBListI15CGMapObjectFlagE=0x081245a0 _ZN11CGMap2DCtrl12processEventERK12CHBEventBase=0x08123ee4 _ZN11CGMap2DCtrl4dragERK10CGMapPointRKiS4_=0x0812286c _ZN11CGMap2DCtrl17scrollByDirectionEPKvS1_RKiS3_=0x08122db4 _ZN11CGMap2DCtrl16scrollByDistanceEPKvS1_RKiS3_=0x08122d90 _ZN11CGMap2DCtrl11addFeaturesERK7CHBListI12CGMapFeatureERKiS6_S6_=0x08122f94 _ZN11CGMap2DCtrl12showFeaturesERK7CHBListI12CGMapFeatureERKiS6_S6_=0x08122fc8 _ZN11CGMap2DCtrl11addFeaturesERK7CHBListI16CGMapFeatureInfoERKiS6_S6_S6_S6_S6_=0x08124a10 _ZN11CGMap2DCtrl12showFeaturesERK7CHBListI16CGMapFeatureInfoERKiS6_S6_S6_=0x08124940 _ZN7CHBListI12CGMapFeatureE6appendERKS0_=0x08117640 _ZN7CHBListI12CGMapFeatureED1Ev=0x0811191c _ZN7CHBListI12CGMapFeatureEC1Ev=0x08110b4c _ZNK7CHBListI16CGMapFeatureInfoEixEi=0x08112294 _ZN12CGMapFeatureD1Ev=0x08d30690 _ZN12CGMapFeatureC1ERK16CGMapFeatureInfoiii=0x08d305a4 _ZN12CGMapFeatureC1ERK16CGMapFeatureInfoiiii=0x08d305f0 memcpy=0x08049910 _Znwj=0x0807e738 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _Z10hbListCopyI13CGMapManeuverEvPT_PKS1_i=0x080c16b0 _ZN7CHBListI13CGMapManeuverEC1Ev=0x080c09d4 _ZN7CHBListI13CGMapManeuverEaSERKS1_=0x08125720 _ZN7CHBListI13CGMapManeuverEixEi=0x08125568 _ZN7CHBListI13CGMapManeuverE6resizeEiRKS0_=0x0812580c _ZN7CHBListI13CGMapManeuverE5clearEv=0x0812588c _ZN7CHBListI13CGMapManeuverE7reserveEi=0x08125760 _ZN7CHBListI13CGMapManeuverEC1ERKS1_=0x08125680 _ZN12CGMapJctCtrl12findManeuverERKhiP13CGMapManeuver=0x081255a0 _ZN12CGISZoomCtrl12findManeuverERKhiP13CGMapManeuver=0x08125ec8 _ZN12CGISZoomCtrl13applySettingsEi=0x08125e58 _ZN12CGISZoomCtrl19requestShowManeuverERK17CGMapManeuverInfo=0x08125aa0 _ZN12CGISZoomCtrl10setEnabledEi=0x08125a5c _ZN16CGISZoomViewport11setViewportERK13CGMapViewport=0x08126284 _ZN13CGISZoomScaleC2EP13CGISZoomProxy=0x08125a18 _ZN16CGISZoomViewportC2EP13CGISZoomProxy=0x08125fb4 _ZN14CGISZoomClientC2Ev=0x08d27668 _ZN12CGISZoomZoomC2EP13CGISZoomProxyP14CGISZoomClient=0x08125dac _ZN14CGISZoomWindowC2EP13CGISZoomProxy=0x08125cf8 _ZN12CGISZoomCtrl12processEventERK12CHBEventBase=0x0812615c _ZN12CGISZoomCtrlC1EP13CGISZoomProxyhRK16CGISZoomSettings=0x08126004 _ZTV12CGISZoomCtrl=0x093ebeb4 _ZN18CGMapCompassClientC2Ev=0x08d233a0 _ZN16CGMapCompassZoomC2EP17CGMapCompassProxy=0x08121dd8 _ZN18CGMapCompassWindow7setSizeERK10CGMapPoint=0x08121f2c _ZN18CGMapCompassWindowC2EP17CGMapCompassProxy=0x08121d6c _ZN16CGMapCompassCtrlC1EP17CGMapCompassProxyh=0x08121df4 _ZTV16CGMapCompassCtrl=0x093ebb58 _ZN14CGMapJctClientC2Ev=0x08d24f08 _ZN12CGMapJctZoomC2EP13CGMapJctProxyP14CGMapJctClient=0x08125334 _ZN14CGMapJctWindow7setSizeERK10CGMapPoint=0x081254e8 _ZN14CGMapJctWindowC2EP13CGMapJctProxy=0x081252c8 _ZN12CGMapJctCtrl12processEventERK12CHBEventBase=0x081258d8 _ZN12CGMapJctCtrlC1EP13CGMapJctProxyhRK16CGMapWindowState=0x08125354 _ZTV12CGMapJctCtrl=0x093ebe1c _ZN17CGMapRgsHighlightD2Ev=0x08122068 _ZN17CGMapRgsHighlightC2EP13CGMapRgsProxy=0x08122050 _ZN14CGMapRgsClientD2Ev=0x08d263b8 _ZN14CGMapRgsClientC2Ev=0x08d26394 _ZN12CGMapRgsZoomD2Ev=0x08122038 _ZN12CGMapRgsZoomC2EP13CGMapRgsProxyP14CGMapRgsClient=0x08122320 _ZN14CGMapRgsWindow7setSizeERK10CGMapPoint=0x08122520 _ZN14CGMapRgsWindowD2Ev=0x08122144 _ZN14CGMapRgsWindowC2EP13CGMapRgsProxy=0x081222b4 _ZN12CGMapRgsCtrlD0Ev=0x0812218c _ZN12CGMapRgsCtrlD1Ev=0x0812223c _ZN12CGMapRgsCtrl12processEventERK12CHBEventBase=0x0812209c _ZN12CGMapRgsCtrlC1EP13CGMapRgsProxyhRK19CGMapWindowSettings=0x08122340 _ZTV12CGMapRgsCtrl=0x093ebbf0 _ZdaPv=0x0807e79c _Znaj=0x0807e760 _Z10hbListCopyIfEvPT_PKS0_i=0x0811296c _Z10hbListCopyIdEvPT_PKS0_i=0x08124ec4 _Z10hbListCopyI16CGMapRestrictionEvPT_PKS1_i=0x08124630 _Z10hbListCopyI16CGMapObjectStateEvPT_PKS1_i=0x081243f0 _ZN7CHBListIfE6insertEiiPKf=0x08120f3c _ZN7CHBListIdE6insertEiiPKd=0x08124f24 _ZN7CHBListI16CGMapRestrictionE6insertEiiPKS0_=0x081246ac _ZN7CHBListI16CGMapObjectStateE6insertEiiPKS0_=0x08124450 _ZN13CGMap2DCamera14findScaleIndexEf=0x08124db0 _ZN13CGMap2DCamera13setScaleIndexEi=0x08124d18 _ZN13CGMap2DCamera7zoomOutEv=0x08124c14 _ZN13CGMap2DCamera6zoomInEv=0x08124bcc _ZN13CGMap2DCamera9transformERK13CGMapPositionS2_RKiS4_=0x08124b58 _ZN13CGMap2DCamera13setScaleTableERK7CHBListIfE=0x08125054 _ZdlPv=0x0807e414 _ZN11CGMap2DCtrlD0Ev=0x081238bc _ZN11CGMap2DCtrlD1Ev=0x08123998 _ZN11CGMap2DCtrlC1EP12CGMap2DProxyhRK15CGMap2DSettings=0x08123b40 _ZTV11CGMap2DCtrl=0x093ebca8 _ZN13CGMap2DClientD2Ev=0x08d2d168 _ZN13CGMap2DClientC2Ev=0x08d2d144 _ZN13CGMap2DCameraD2Ev=0x08123834 _ZN13CGMap2DCameraC2EP12CGMap2DProxy=0x08123ac4 _ZN11CGMap2DZoomD2Ev=0x0812266c _ZN11CGMap2DZoomC2EP12CGMap2DProxyP13CGMap2DClient=0x0812317c _ZN15CGMap2DViewportD2Ev=0x08122654 _ZN15CGMap2DViewportC2EP12CGMap2DProxyP13CGMap2DClient=0x081231f4 _ZN13CGMap2DWindowD2Ev=0x081230a8 _ZN13CGMap2DWindowC2EP12CGMap2DProxy=0x081230c8 _ZN13CGMapViewCtrlD2Ev=0x0804d544 _ZN13CGMapViewCtrlC2Eih=0x0811e550 _ZN11CGMap2DCtrl4zoomEii=0x08122c04 __sdivsi3_i4=0x08048e3c __fpscr_values=0x09a61230 _ZN16CGMapUpdateEventD1Ev=0x08126c6c _ZN16CGMapUpdateEventC1ERKS_=0x08126c7a _ZN16CGMapUpdateEventC1Eihii=0x08126c52 _ZN9CGMapAreaC1Ev=0x08d663f4 _ZN9CGMapAreaC1ERKS_=0x08d6642a _ZN14CGMapHighlightC1Ev=0x08d66ab4 _ZN11CGMapCameraD1Ev=0x0810f6c2 _ZN11CGMapCameraC1ERKS_=0x08d30ae8 _ZN13CGMap2DCamera8setScaleERKfRKi=0x08123478 _ZN13CGMap2DCamera12setZoomStateERKi=0x08122684 _ZN11CGMap2DCtrl9configureERK13CGMapViewportRK19CGMapCameraSettings=0x081237ac _ZN11CGMap2DCtrl13applySettingsEi=0x0812367c _ZN11CGMap2DCtrl14setVisibleAreaERK9CGMapArea=0x081235c0 _ZN11CGMap2DCtrl10moveCameraERK13CGMapPositionRKiRKs=0x08123504 _ZN11CGMap2DCtrl9highlightERK7CHBListI14CGMapHighlightE=0x08123410 _ZN11CGMap2DCtrl11setViewModeERKi=0x08123318 _ZNK11CGMap2DCtrl8dragAreaEv=0x081232e0 _ZN11CGMap2DCtrl11setHotPointERKtS1_=0x08122e10 _ZN11CGMap2DCtrl6scrollEiRK13CGMapPositionRKt=0x08122cdc _ZN11CGMap2DCtrl4zoomEij=0x08122c04 _ZN11CGMap2DCtrl17setScrollSettingsERK19CGMapScrollSettings=0x08122bbc _ZN11CGMap2DCtrl8selectAtEiiij=0x08122b2c _ZN11CGMap2DCtrl8hasLayerEjj=0x08122a4a _ZN11CGMap2DCtrl11layerFilterEj=0x0812293c _ZN11CGMap2DCtrl11setLanguageERKi=0x08122840 _ZN11CGMap2DCtrl10setEnabledEi=0x081227dc _ZN11CGMap2DCtrl10showLayersEi=0x08122798 _ZN11CGMap2DCtrl9setCenterERK16CGMapGeoPosition=0x08122734 _ZN11CGMap2DCtrl15setMaximumScaleERKf=0x081226bc _ZN7CHBListIfEixEi=0x081139e0 _ZNK7CHBListIfEixEi=0x08124e74 _ZN7CHBListIfEaSERKS0_=0x081152c8 _ZN7CHBListIdEC1Ev=0x08124b04 _ZN7CHBListIdED1Ev=0x08124b30 _ZN7CHBListIdE6appendERKd=0x08125038 _ZN7CHBListI14CGMapHighlightEixEi=0x081233d8 _ZNK7CHBListI14CGMapHighlightEixEi=0x081233d8 */
#include "CGMapPosInfoCollector.h"

extern const char s_cGMapPosInfoCollectorShowLD[] __asm__("s_093eb71c");
extern const char s_position[] __asm__("s_093eb744");
extern const char s_critXXData[] __asm__("s_093eb754");
extern const char s_critXXDataType[] __asm__("s_093eb774");
extern const char s_format[] __asm__("s_093eb798");
extern const char s_improvePreconfiguredPoiLD[] __asm__("s_093eb854");
extern const char s_improvePreconfiguredLocation[] __asm__("s_093eb870");
extern const char s_empty[] __asm__("s_093eb890");
extern const char s_mMapPositionInfoListIs[] __asm__("s_093eb894");
extern const char s_object[] __asm__("s_093eb8b0");
extern const CHBTraceInfo traceCGMapPosInfoCollectorInfo __asm__("d_09a6cd98");
extern const CHBTraceInfo traceCGMapPosInfoCollectorTransformed __asm__("d_09a6cda4");
extern const CHBTraceInfo traceCGMapPosInfoCollectorStart __asm__("d_09a6cdb0");
extern const char s_transformedListCount[] __asm__("s_093eb7b8");
extern const char s_transformedListItem[] __asm__("s_093eb7f0");
extern const char s_transformedListLocation[] __asm__("s_093eb808");
extern const char s_transformedListDetails[] __asm__("s_093eb81c");
extern const char s_transformedListId[] __asm__("s_093eb830");

void CGMapPosInfoCollector::showLocation(const CNavLocation &location, const char *title)
{
    CHBTrace trace(&traceCGMapPosInfoCollectorInfo);
    CNavLocationEntry entry;
    if (trace.isEnabled(8)) {
        trace.info(s_cGMapPosInfoCollectorShowLD, title);
        for (int i = 0; i < location.size(); i++) {
            entry = location.at(i);
            switch (entry.format()) {
            case 18:
                trace.info(s_position, entry.position().toString().c_str());
                break;
            case 1:
                trace.info(s_critXXData, i, entry.criterion(), entry.text().c_str());
                break;
            default:
                trace.info(s_critXXDataType, i, entry.criterion(), entry.format());
                break;
            }
        }
    }
}

CNavLocation CGMapPosInfoCollector::requestLocation(int longitude, int latitude, int type, CHBString name)
{
    CNavLocation location;
    CNavLocation result;
    CGMapGeoPosition position;
    position.assign(CGMapPosition(longitude, latitude));
    location.setPosition(124, position.toNavPosition());
    if (name.size() != -1 && type != 0) {
        toLowerCase(name);
        location.setText(type, name);
    }
    result = location;
    if (m_radius) {
        CHBString radius;
        radius.format(s_format, m_radius);
        location.setText(123, radius);
    }
    m_proxy->requestLI_GetLocationDescriptionTransform(&m_listener, location);
    return result;
}

int CGMapPosInfoCollector::requestVicinityDescription()
{
    CHBString street;
    CGMapTransformedObject object;
    int isRequested = 0;
    for (int i = m_index; i < m_objects.count(); i++) {
        object = m_objects[i];
        CNavLocation location(object.m_details.location());
        if (object.m_type == 0 && location.street(street) == 1) {
            isRequested = 1;
            m_proxy->requestLI_GetVicinityDescription(&m_listener, location, 1, 0);
            m_index = i;
            break;
        }
    }
    return isRequested;
}

int CGMapPosInfoCollector::requestCountryAbbreviation()
{
    CGMapTransformedObject object;
    int isRequested = 0;
    for (int i = m_index; i < m_objects.count(); i++) {
        object = m_objects[m_index];
        if (object.m_type == 0) {
            CHBString country;
            if (object.m_details.location().country(country) == 1) {
                isRequested = 1;
                m_proxy->requestETC_CountryAbbreviation(&m_listener, country);
                m_index = i;
                break;
            }
        }
    }
    return isRequested;
}

void CGMapPosInfoCollector::improvePreconfiguredPoi(const CNavLocation &poi)
{
    CGMapTransformedObject object;
    CNavGeoPosition position;
    CNavLocation location(poi);
    CNavLocationEntry entry;
    showLocation(poi, s_improvePreconfiguredPoiLD);
    if (m_objects.count() > 0 && !poi.isEmpty()) {
        object = lastOf(m_objects);
        removeLast(m_objects);
        location.remove(8);
        location.remove(123);
        location.remove(258);
        location.remove(259);
        location.remove(4096);
        location.remove(4097);
        location.remove(283);
        location.remove(282);
        location.remove(121);
        location.remove(6);
        object.m_details.setLocation(location);
        object.m_details.setDetails(poi);
        m_objects.append(object);
        object = lastOf(m_objects);
    }
}

void CGMapPosInfoCollector::improvePreconfiguredLocation(const CNavLocation &original)
{
    CGMapTransformedObject object;
    CNavLocation location(original);
    CNavGeoPosition position;
    showLocation(original, s_improvePreconfiguredLocation);
    if (m_objects.count() > 0 && original.position(124, position) == 1) {
        object = lastOf(m_objects);
        removeLast(m_objects);
        location.remove(121);
        if (!object.m_details.location().contains(3)) {
            int index = location.indexOf(3) + 1;
            if (index < location.size() && location.entries()[index].criterion() == 127)
                location.removeAt(index);
            location.remove(3);
        } else if (object.m_details.location().contains(3) == 1) {
            location.setText(5, CHBString());
        }
        object.m_details.setLocation(location);
        object.m_details.setDetails(CNavLocation());
        m_objects.append(object);
    }
}

void CGMapPosInfoCollector::appendObjects()
{
    CGMapTransformedObject object;
    for (int i = 0; i < m_selection.m_objects.count(); i++) {
        if (m_selection.m_objects[i].m_type == 0 || m_selection.m_objects[i].m_type == 7 || m_selection.m_objects[i].m_type == 6) {
            object = m_selection.m_objects[i];
            m_objects.append(object);
        }
    }
}

void CGMapPosInfoCollector::handleCountryAbbreviation()
{
    CGMapTransformedObject object;
    int state = m_proxy->m_requestState;
    if (m_proxy->m_error == 0) {
        if (state == 2) {
            CNavLocation location;
            object = m_objects[m_index];
            location = object.m_details.location();
            m_objects.remove(m_index, m_index);
            location.setCountryAbbreviation(m_proxy->m_countryAbbreviation);
            object.m_details.setLocation(location);
            m_objects.insert(m_index, 1, &object);
            m_index++;
        }
    }
    if (!requestCountryAbbreviation()) {
        m_index = 0;
        m_notifier.notify(1);
    }
}

void CGMapPosInfoCollector::handleVicinityDescription()
{
    CGMapTransformedObject object;
    int state = m_proxy->m_requestState;
    if (m_proxy->m_error == 0) {
        if (state == 2) {
            object = m_objects[m_index];
            m_objects.remove(m_index, m_index);
            int signpostState = m_proxy->m_signpostState;
            object.m_signpost = m_proxy->m_signpost;
            if (signpostState != 2)
                object.m_signpost = CNavSignpost();
            m_objects.insert(m_index, 1, &object);
            m_index++;
        }
    }
    if (!requestVicinityDescription())
        m_notifier.notify(3);
}

int CGMapPosInfoCollector::requestDetails()
{
    int isRequested = 0;
    CGMapPoiInfo info;
    CGMapTransformedObject object;
    CNavLocation location;
    for (unsigned char i = m_index; i < m_selection.m_objects.count(); i++) {
        info = m_selection.m_objects[i];
        if (info.isUnnamed()) {
            object = info;
            m_objects.append(object);
            if (info.m_name.length() != 0) {
                CGMapGeoPosition position = CGMapPosition(info.m_longitude, info.m_latitude);
                location.setPosition(124, position.toNavPosition());
                location.setText(info.m_category + 1281, info.m_name);
                m_proxy->requestLI_GetDetails(&m_listener, location);
                isRequested = 1;
                m_index = i + 1;
                break;
            }
        }
    }
    return isRequested;
}

void CGMapPosInfoCollector::handleDetails()
{
    if (m_proxy->m_error == 0)
        improvePreconfiguredPoi(m_proxy->m_location);
    else
        improvePreconfiguredPoi(CNavLocation());
    if (!requestDetails()) {
        m_index = 0;
        m_notifier.notify(2);
    }
}

int CGMapPosInfoCollector::requestLocationOf(int type)
{
    CGMapPoiInfo info;
    CGMapTransformedObject object;
    CNavLocation location;
    int isRequested = 0;
    for (unsigned char i = m_index; i < m_selection.m_objects.count(); i++) {
        info = m_selection.m_objects[i];
        if (type == info.m_type) {
            object = info;
            m_objects.append(object);
            requestLocation(info.m_longitude, info.m_latitude, 0, CHBString());
            m_index = i + 1;
            isRequested = 1;
            break;
        }
    }
    return isRequested;
}

void CGMapPosInfoCollector::handleLocation()
{
    CGMapPoiInfo info;
    CGMapTransformedObject object;
    int i = 0;
    if (m_state == 1) {
        if (m_proxy->m_error == 0)
            improvePreconfiguredLocation(m_proxy->m_location);
        else
            improvePreconfiguredLocation(CNavLocation());
        CGMapCoordinates position;
        CHBString name;
        int type = 0;
        for (i = m_index; i < m_selection.m_objects.count(); i++) {
            info = m_selection.m_objects[i];
            if (info.m_type == 1 && m_isDestinationFound == 1) {
                {
                    position.m_longitude = m_selection.m_objects[i].m_longitude;
                    position.m_latitude = m_selection.m_objects[i].m_latitude;
                    type = 3;
                    const CHBString &text = m_selection.m_objects[i].m_name;
                    name = text;
                    break;
                }
            } else if (info.m_type == 2 && m_isDestinationFound == 0) {
                {
                    position.m_longitude = m_selection.m_position.m_x;
                    position.m_latitude = m_selection.m_position.m_y;
                    type = 2;
                    const CHBString &text = m_selection.m_objects[i].m_name;
                    name = text;
                    break;
                }
            }
        }
        if (m_selection.m_objects.count() == i) {
            m_state = 3;
            m_index = 0;
        } else {
            if (position.m_longitude == 0 && position.m_latitude == 0) {
                position.m_longitude = m_selection.m_position.m_x;
                position.m_latitude = m_selection.m_position.m_y;
            }
            object.m_details.setLocation(requestLocation(position.longitude(), position.latitude(), type, name));
            object = info;
            m_objects.append(object);
            m_index = i + 1;
        }
    }
    if (m_state == 3) {
        if (m_selection.m_objects.count() != i) {
            if (m_proxy->m_error == 0)
                improvePreconfiguredLocation(m_proxy->m_location);
            else
                improvePreconfiguredLocation(CNavLocation());
        }
        if (!requestLocationOf(6)) {
            m_state = 0;
            m_index = 0;
            m_notifier.notify(0);
        }
    }
}

void CGMapPosInfoCollector::appendNamedObjects()
{
    CGMapTransformedObject object;
    CGMapPoiInfo info;
    for (unsigned short i = 0; i < m_selection.m_objects.count(); i++) {
        info = m_selection.m_objects[i];
        if (info.isListed()) {
            object = info;
            m_objects.append(object);
            if (object.m_type == 7 && object.m_name.length() == 0)
                removeLast(m_objects);
        }
    }
}

void CGMapPosInfoCollector::appendRouteObjects()
{
    int count = m_objects.count();
    int townIndex = -1;
    CGMapPoiInfo info;
    CNavLocation location;
    int i;
    for (i = 0; i < m_selection.m_objects.count(); i++) {
        info = m_selection.m_objects[i];
        if (info.m_type == 2) {
            townIndex = i;
            break;
        }
    }
    for (i = 0; i < m_selection.m_objects.count(); i++) {
        info = m_selection.m_objects[i];
        if (info.m_type == 1) {
            if (info.m_longitude == 0 && info.m_latitude == 0)
                location.setPosition(124, toGeoPosition(CGMapPosition(m_selection.m_position.m_x, m_selection.m_position.m_y)));
            else
                location.setPosition(124, toGeoPosition(CGMapPosition(info.m_longitude, info.m_latitude)));
            if (townIndex != -1)
                location.setTown(m_selection.m_objects[townIndex].m_name);
            location.setStreet(info.m_name);
            m_objects.append(CGMapTransformedObject(CNavLocationDetails(location, CHBString(s_empty))));
            location.clear();
        }
    }
    if (count == m_objects.count()) {
        if (townIndex != -1) {
            info = m_selection.m_objects[townIndex];
            if (info.m_longitude == 0 && info.m_latitude == 0)
                location.setPosition(124, toGeoPosition(CGMapPosition(m_selection.m_position.m_x, m_selection.m_position.m_y)));
            else
                location.setPosition(124, toGeoPosition(CGMapPosition(info.m_longitude, info.m_latitude)));
            location.setTown(info.m_name);
        } else {
            location.setPosition(124, toGeoPosition(CGMapPosition(m_selection.m_position.m_x, m_selection.m_position.m_y)));
        }
        m_objects.append(CGMapTransformedObject(CNavLocationDetails(location, CHBString(s_empty))));
    }
}

void CGMapPosInfoCollector::requestPositionInfo(const int &radius)
{
    CGMapCoordinates position;
    CHBString name;
    int type = 0;
    CGMapPoiInfo info;
    CGMapTransformedObject object;
    int i = 0;
    m_radius = radius;
    for (; i < m_selection.m_objects.count(); i++) {
        info = m_selection.m_objects[i];
        position.m_longitude = m_selection.m_objects[i].m_longitude;
        position.m_latitude = m_selection.m_objects[i].m_latitude;
        if (info.m_type == 1) {
            m_index = i + 1;
            name = info.m_name;
            object = info;
            m_isDestinationFound = 1;
            type = 3;
            break;
        }
        int isTown = info.m_type == 2;
        int isTownNeeded = type != 2;
        if (isTown & isTownNeeded) {
            m_index = i + 1;
            name = info.m_name;
            object = info;
            type = 2;
        }
    }
    if (position.m_longitude == 0 && position.m_latitude == 0) {
        position.m_longitude = m_selection.m_position.m_x;
        position.m_latitude = m_selection.m_position.m_y;
    }
    object.m_details.setLocation(requestLocation(position.longitude(), position.latitude(), type, name));
    object.m_type = 0;
    m_objects.append(object);
    m_state = 1;
}

void CGMapPosInfoCollector::collect(const CGMapObjectSelection &selected, const CGMapObjectSelection &nearby)
{
    CHBTrace trace(&traceCGMapPosInfoCollectorStart);
    CGMapPoiInfo info;
    m_selection = selected;
    for (int i = 0; i < nearby.m_objects.count(); i++) {
        info = nearby.m_objects[i];
        if (indexOf(m_selection.m_objects, info) == -1)
            m_selection.m_objects.append(info);
    }
    m_objects.clear();
    m_index = 0;
    m_objects.reserve(m_selection.m_objects.count());
    if (trace.isEnabled(8)) {
        trace.info(s_mMapPositionInfoListIs, m_selection.toString().c_str());
        for (int i = 0; i < m_selection.m_objects.count(); i++)
            trace.info(s_object, i, m_selection.m_objects[i].toString().c_str());
    }
}

CHBList<CGMapTransformedObject> &CGMapPosInfoCollector::transformedList()
{
    CHBTrace trace(&traceCGMapPosInfoCollectorTransformed);
    if (trace.isEnabled(8)) {
        CGMapTransformedObject object;
        trace.info(s_transformedListCount, m_objects.count());
        for (int i = 0; i < m_objects.count(); i++) {
            object = m_objects[i];
            trace.info(s_transformedListItem, i, object.m_type);
            trace.info(s_transformedListLocation, object.m_details.location().toString().c_str());
            trace.info(s_transformedListDetails, object.m_details.details().toString().c_str());
            trace.info(s_transformedListId, (unsigned)(object.id() >> 32), (unsigned)object.id());
        }
    }
    return m_objects;
}
