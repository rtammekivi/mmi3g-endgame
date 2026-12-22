/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CGNavDevUtil.h"

extern const char s_rPDistanceTimeInfo[] __asm__("s_09845f30");
extern const char s_rGVoiceAdvice[] __asm__("s_09845f44");
extern const char s_rGStartGuidance[] __asm__("s_09845f54");
extern const char s_navStateOfOperationChange[] __asm__("s_09845f68");
extern const char s_navUserInterfaceLanguage[] __asm__("s_09845f84");
extern const char s_deAllocate[] __asm__("s_09845fa0");
extern const char s_allocate[] __asm__("s_09845fac");
extern const char s_sourceActivity[] __asm__("s_09845fb8");
extern const char s_syncDataInfo[] __asm__("s_09845fc8");
extern const char s_navMetricSystem[] __asm__("s_09845fd8");
extern const char s_navCharacterSet[] __asm__("s_09845fec");
extern const char s_navDatabaseStatus[] __asm__("s_09846000");
extern const char s_navStateOfOperation[] __asm__("s_09846014");
extern const char s_lIValueListGet[] __asm__("s_0984602c");
extern const char s_posPosition[] __asm__("s_0984603c");
extern const char s_posSensorStatus[] __asm__("s_0984604c");
extern const char s_lISelectionCriteria[] __asm__("s_09846060");
extern const char s_lIValueCountGet[] __asm__("s_09846078");
extern const char s_routeNewTrip[] __asm__("s_0984608c");
extern const char s_lIValueSpellGet[] __asm__("s_0984609c");
extern const char s_routeKillRoute[] __asm__("s_098460b0");
extern const char s_routeRouteSummary[] __asm__("s_098460c0");
extern const char s_navAvailableMetricSystems[] __asm__("s_098460d4");
extern const char s_rGTurnToInfo[] __asm__("s_098460f0");
extern const char s_rGGuidanceActive[] __asm__("s_09846100");
extern const char s_rGStopGuidance[] __asm__("s_09846114");
extern const char s_rGDistanceToNextManeuver[] __asm__("s_09846124");
extern const char s_rGCurrentPositionInfo[] __asm__("s_09846140");
extern const char s_navDatabaseAvailableLanguages[] __asm__("s_09846158");
extern const char s_navUserInterfaceAvailableLanguages[] __asm__("s_09846178");
extern const char s_navDatabaseLanguage[] __asm__("s_0984619c");
extern const char s_navAvailableCharacterSets[] __asm__("s_098461b4");
extern const char s_gPSRawData[] __asm__("s_098461d0");
extern const char s_navDiskInfo[] __asm__("s_098461dc");
extern const char s_navDiskStatus[] __asm__("s_098461ec");
extern const char s_navDeckStatus[] __asm__("s_098461fc");
extern const char s_navDateTime[] __asm__("s_0984620c");
extern const char s_speechLanguage[] __asm__("s_0984621c");
extern const char s_posPositionDescription[] __asm__("s_0984622c");
extern const char s_speechAvailableLanguages[] __asm__("s_09846244");
extern const char s_speechAvailableSpeakers[] __asm__("s_09846260");
extern const char s_speechSpeaker[] __asm__("s_0984627c");
extern const char s_rIRouteInfoChanged[] __asm__("s_0984628c");
extern const char s_dTIDistanceTimeToFinalDestination[] __asm__("s_098462a0");
extern const char s_routeGetTripDefinition[] __asm__("s_098462c4");
extern const char s_lISelectionCriteriaDescription[] __asm__("s_098462dc");
extern const char s_rGVoiceRequest[] __asm__("s_098462fc");
extern const char s_lILocationDescriptionTransform[] __asm__("s_0984630c");
extern const char s_lIValueDetailGet[] __asm__("s_0984632c");
extern const char s_rPRouteCalculate[] __asm__("s_09846340");
extern const char s_routeGetTripStatus[] __asm__("s_09846354");
extern const char s_rPDeviationCalculate[] __asm__("s_09846368");
extern const char s_dTIDistanceTimeToNextDestination[] __asm__("s_09846380");
extern const char s_rCGetRouteOptions[] __asm__("s_098463a4");
extern const char s_rCGetCapabilities[] __asm__("s_098463b8");
extern const char s_dTIDistanceTimeToDestination[] __asm__("s_098463cc");
extern const char s_rCGetDestinationTypes[] __asm__("s_098463ec");
extern const char s_routeGetDestinationTypeDescription[] __asm__("s_09846404");
extern const char s_rIGetRouteInfo[] __asm__("s_09846428");
extern const char s_rCGetRouteOptionDescription[] __asm__("s_09846438");
extern const char s_rIGetAvailableRouteInfo[] __asm__("s_09846458");
extern const char s_rIGetRouteInfoDescription[] __asm__("s_09846474");
extern const char s_iSSoftwareLoad[] __asm__("s_09846490");
extern const char s_iSDistanceToNextManeuver[] __asm__("s_098464a0");
extern const char s_rGGuidanceMode[] __asm__("s_098464bc");
extern const char s_rGStopGuidanceTxt2XML[] __asm__("s_098464cc");
extern const char s_rGGuidedRoute[] __asm__("s_098464e4");
extern const char s_rGGuidanceStatus[] __asm__("s_098464f4");
extern const char s_rGNextTurnToInfo[] __asm__("s_09846508");
extern const char s_rGNextPositionInfo[] __asm__("s_0984651c");
extern const char s_rGNextManeuverTrigger[] __asm__("s_09846530");
extern const char s_rGNextManeuverDescriptor[] __asm__("s_09846548");
extern const char s_isMapStreamDownPrefetch[] __asm__("s_09846564");
extern const char s_posLogMeter[] __asm__("s_0984657c");
extern const char s_iSPositioningStatus[] __asm__("s_0984658c");
extern const char s_isMapStreamUpCC[] __asm__("s_098465a4");
extern const char s_isMapStreamDownCC[] __asm__("s_098465b4");
extern const char s_navProgressOfLoading[] __asm__("s_098465c8");
extern const char s_gPSSatelliteInfo[] __asm__("s_098465e0");
extern const char s_navDiskInsertStatus[] __asm__("s_098465f4");
extern const char s_navVersionInfo[] __asm__("s_0984660c");
extern const char s_navUpdateStart[] __asm__("s_0984661c");
extern const char s_wPTrackpointNavigationDataGet[] __asm__("s_0984662c");
extern const char s_posCarPosDisplayFrequency[] __asm__("s_0984664c");
extern const char s_iSIZManeuverAnnouncements[] __asm__("s_09846668");
extern const char s_rGNextManeuverDescriptorEx[] __asm__("s_09846684");
extern const char s_rPDeviationSegmentsGet[] __asm__("s_098466a0");
extern const char s_rPReorderTripDefinition[] __asm__("s_098466b8");
extern const char s_dTIDistanceTimeToNextWaypoint[] __asm__("s_098466d4");
extern const char s_rGSignPost[] __asm__("s_098466f4");
extern const char s_lITryBestMatchPlus[] __asm__("s_09846700");
extern const char s_lITryBestMatch[] __asm__("s_09846714");
extern const char s_rITripDestinationInfo[] __asm__("s_09846724");
extern const char s_iZDistanceToManeuverId[] __asm__("s_0984673c");
extern const char s_sDSPrepareList[] __asm__("s_09846754");
extern const char s_iSIZIntersectionDescription[] __asm__("s_09846764");
extern const char s_iSIZPositionToManeuver[] __asm__("s_09846784");
extern const char s_iSIZISPropXACIntersectionDescription[] __asm__("s_0984679c");
extern const char s_diagDeviceInfo[] __asm__("s_098467c4");
extern const char s_posPositionAttributes[] __asm__("s_098467d4");
extern const char s_sDSReleaseList[] __asm__("s_098467ec");
extern const char s_posVicinityDescription[] __asm__("s_098467fc");
extern const char s_posCarPosDisplay[] __asm__("s_09846814");
extern const char s_rINewRouteSectionEntered[] __asm__("s_09846828");
extern const char s_routeChangeRouteOptions[] __asm__("s_09846844");
extern const char s_navPreloadDatabase[] __asm__("s_09846860");
extern const char s_speechTriggerVoiceOutput[] __asm__("s_09846874");
extern const char s_lISearchRadiusProgress[] __asm__("s_09846890");
extern const char s_lIValueListGetStatus[] __asm__("s_098468a8");
extern const char s_rPRouteCalculateEx[] __asm__("s_098468c0");
extern const char s_routeUnfulfilledRouteOptions[] __asm__("s_098468d4");
extern const char s_dTIDistanceTimeToNextDestinationEx[] __asm__("s_098468f4");
extern const char s_rIGetRouteSections[] __asm__("s_09846918");
extern const char s_rGEstimatedTravelTimeOfNextAnnouncement[] __asm__("s_0984692c");
extern const char s_mRDGetSegments[] __asm__("s_09846958");
extern const char s_rIRouteSectionChanged[] __asm__("s_09846968");
extern const char s_mRDSegmentChanged[] __asm__("s_09846980");
extern const char s_rGManeuverDescriptionList[] __asm__("s_09846994");
extern const char s_wPTrackpointDataGet[] __asm__("s_098469b0");
extern const char s_rGSignPostDescription[] __asm__("s_098469c8");
extern const char s_rGRerouteInformation[] __asm__("s_098469e0");
extern const char s_wPWayPointCreate[] __asm__("s_098469f8");
extern const char s_wPTrackpointDataClean[] __asm__("s_09846a0c");
extern const char s_wPRecording[] __asm__("s_09846a24");
extern const char s_wPDistanceTimeToFinalWaypoint[] __asm__("s_09846a34");
extern const char s_wPDistanceToBaseline[] __asm__("s_09846a54");
extern const char s_wPTrackpointLatest[] __asm__("s_09846a6c");
extern const char s_wPTrackInfo[] __asm__("s_09846a80");
extern const char s_wPTrackpointUpdate[] __asm__("s_09846a90");
extern const char s_wPDistanceToNextWaypoint[] __asm__("s_09846aa4");
extern const char s_wPWaypointInfo[] __asm__("s_09846ac0");
extern const char s_wPDirectionToWaypoint[] __asm__("s_09846ad0");
extern const char s_wPNextWaypointInfo[] __asm__("s_09846ae8");
extern const char s_wPDistanceTimeToNextWaypoint[] __asm__("s_09846afc");
extern const char s_wPAddWaypoint[] __asm__("s_09846b1c");
extern const char s_wPTrackpointMode[] __asm__("s_09846b2c");
extern const char s_wPDistanceTimeToWaypoint[] __asm__("s_09846b40");
extern const char s_wPGetCapabilities[] __asm__("s_09846b5c");
extern const char s_wPAddTrack[] __asm__("s_09846b70");
extern const char s_wPTrackpointMemoryUtilization[] __asm__("s_09846b7c");
extern const char s_wPKillTripSegment[] __asm__("s_09846b9c");
extern const char s_wPTrackpointSetOperatingMode[] __asm__("s_09846bb0");
extern const char s_wPTrackpointGuidanceDataGet[] __asm__("s_09846bd0");
extern const char s_wPTrackpointGuidanceInfo[] __asm__("s_09846bf0");
extern const char s_aTPTriggeredAttentionPoints[] __asm__("s_09846c0c");
extern const char s_aTPGetDatabaseInfo[] __asm__("s_09846c2c");
extern const char s_hRITrailStoreMetaInfo[] __asm__("s_09846c40");
extern const char s_wPTrailStore[] __asm__("s_09846c58");
extern const char s_hRITrailVisibility[] __asm__("s_09846c68");
extern const char s_hRITrailDelete[] __asm__("s_09846c7c");
extern const char s_lRLaneDescription[] __asm__("s_09846c8c");
extern const char s_aTPDatabases[] __asm__("s_09846ca0");
extern const char s_aTPCategoriesStatus[] __asm__("s_09846cb0");
extern const char s_aTPGetCategoryInfo[] __asm__("s_09846cc8");
extern const char s_gDTVisibility[] __asm__("s_09846cdc");
extern const char s_aTPGeoQuery[] __asm__("s_09846cec");
extern const char s_aTPGetAttentionPointInfo[] __asm__("s_09846cfc");
extern const char s_gDTImport[] __asm__("s_09846d18");
extern const char s_gDTDelete[] __asm__("s_09846d24");
extern const char s_iSNaviDebug[] __asm__("s_09846d30");
extern const char s_getSensorReplayActiveTripDefinition[] __asm__("s_09846d40");
extern const char s_navTriggerCommand[] __asm__("s_09846d68");
extern const char s_iSNaviGNTerm[] __asm__("s_09846d7c");
extern const char s_iSLogDevVersion[] __asm__("s_09846d8c");
extern const char s_uNDEFINEDFUNCID[] __asm__("s_09846da0");
extern const char s_nAVSTATEOFOPERATIONCDSETCD8WISH[] __asm__("s_09846db4");
extern const char s_nAVSTATEOFOPERATIONNOTOPERABLE[] __asm__("s_09846dd8");
extern const char s_nAVSTATEOFOPERATIONSOFTWARELOAD[] __asm__("s_09846dfc");
extern const char s_nAVSTATEOFOPERATIONDOWN[] __asm__("s_09846e20");
extern const char s_nAVSTATEOFOPERATIONFULLYOPERABLE[] __asm__("s_09846e5c");
extern const char s_nAVSTATEOFOPERATIONFATALERROR[] __asm__("s_09846e80");
extern const char s_nAVSTATEOFOPERATIONCDROMNOTACCESSABLE[] __asm__("s_09846ea4");
extern const char s_nAVSTATEOFOPERATIONDIAGNOSISMODE[] __asm__("s_09846ed0");
extern const char s_nAVSTATEOFOPERATIONSTARTED[] __asm__("s_09846ef4");
extern const char s_nAVSTATEOFOPERATIONASAPCDROMRequest[] __asm__("s_09846f14");
extern const char s_nAVSTATEOFOPERATIONDATALOAD[] __asm__("s_09846f3c");
extern const char s_nAVSTATEOFOPERATIONCDSETCD2WISH[] __asm__("s_09846f5c");
extern const char s_nAVSTATEOFOPERATIONLIMREADY[] __asm__("s_09846f80");
extern const char s_nAVSTATEOFOPERATIONIDLEMODESTART[] __asm__("s_09846fa0");
extern const char s_nAVSTATEOFOPERATIONIDLEMODEEND[] __asm__("s_09846fc8");
extern const char s_nAVSTATEOFOPERATIONCDSETANYNAVCDREQUEST[] __asm__("s_09846fec");
extern const char s_nAVSTATEOFOPERATIONCDSETCD1WISH[] __asm__("s_0984701c");
extern const char s_nAVSTATEOFOPERATIONCDSETCD5WISH[] __asm__("s_09847040");
extern const char s_nAVSTATEOFOPERATIONCDSETCD3WISH[] __asm__("s_09847064");
extern const char s_nAVSTATEOFOPERATIONCDSETCD4WISH[] __asm__("s_09847088");
extern const char s_nAVSTATEOFOPERATIONCDSETCD6WISH[] __asm__("s_098470ac");
extern const char s_nAVSTATEOFOPERATIONCDSETCD7WISH[] __asm__("s_098470d0");
extern const char s_nAVSTATEOFOPERATIONCDSETREQUESTCD4[] __asm__("s_098470f4");
extern const char s_nAVSTATEOFOPERATIONCDSETCD14WISH[] __asm__("s_0984711c");
extern const char s_nAVSTATEOFOPERATIONCDSETCD11WISH[] __asm__("s_09847144");
extern const char s_nAVSTATEOFOPERATIONCDSETCD9WISH[] __asm__("s_0984716c");
extern const char s_nAVSTATEOFOPERATIONCDSETCD10WISH[] __asm__("s_09847190");
extern const char s_nAVSTATEOFOPERATIONCDSETCD12WISH[] __asm__("s_098471b8");
extern const char s_nAVSTATEOFOPERATIONCDSETCD13WISH[] __asm__("s_098471e0");
extern const char s_nAVSTATEOFOPERATIONCDSETREQUESTCD1[] __asm__("s_09847208");
extern const char s_nAVSTATEOFOPERATIONCDSETCD15WISH[] __asm__("s_09847230");
extern const char s_nAVSTATEOFOPERATIONCDSETREQUESTOFFSET[] __asm__("s_09847258");
extern const char s_nAVSTATEOFOPERATIONCDSETREQUESTCD2[] __asm__("s_09847284");
extern const char s_nAVSTATEOFOPERATIONCDSETREQUESTCD3[] __asm__("s_098472ac");
extern const char s_nAVSTATEOFOPERATIONCDSETREQUESTCD10[] __asm__("s_098472d4");
extern const char s_nAVSTATEOFOPERATIONCDSETREQUESTCD7[] __asm__("s_098472fc");
extern const char s_nAVSTATEOFOPERATIONCDSETREQUESTCD5[] __asm__("s_09847324");
extern const char s_nAVSTATEOFOPERATIONCDSETREQUESTCD6[] __asm__("s_0984734c");
extern const char s_nAVSTATEOFOPERATIONCDSETREQUESTCD8[] __asm__("s_09847374");
extern const char s_nAVSTATEOFOPERATIONCDSETREQUESTCD9[] __asm__("s_0984739c");
extern const char s_nAVSTATEOFOPERATIONCDSETREQUESTCD13[] __asm__("s_098473c4");
extern const char s_nAVSTATEOFOPERATIONCDSETREQUESTCD11[] __asm__("s_098473ec");
extern const char s_nAVSTATEOFOPERATIONCDSETREQUESTCD12[] __asm__("s_09847414");
extern const char s_nAVSTATEOFOPERATIONCDSETREQUESTCD14[] __asm__("s_0984743c");
extern const char s_nAVSTATEOFOPERATIONCDSETREQUESTCD15[] __asm__("s_09847464");
extern const char s_nAVSTATEOFOPERATIONRESERVED[] __asm__("s_09846e3c");
extern const char s_uNDEFINEDNAVSTATE[] __asm__("s_0984748c");
extern const char s_uNDEFINEDREASON[] __asm__("s_09845f1c");

extern const char s_reasonErrorack[] __asm__("s_09845dd4");
extern const char s_reasonStatus[] __asm__("s_09845de4");
extern const char s_reasonResultack[] __asm__("s_09845df4");
extern const char s_reasonInterface[] __asm__("s_09845e08");
extern const char s_reasonError[] __asm__("s_09845e1c");
extern const char s_reasonProcessingack[] __asm__("s_09845e2c");
extern const char s_reasonProcessing[] __asm__("s_09845e44");
extern const char s_reasonResult[] __asm__("s_09845e58");
extern const char s_reasonMethodTimeout[] __asm__("s_09845e68");
extern const char s_reasonNotificationTimeout[] __asm__("s_09845e80");
extern const char s_reasonConnected[] __asm__("s_09845e9c");
extern const char s_reasonDisconnected[] __asm__("s_09845eb0");
extern const char s_reasonInstsChange[] __asm__("s_09845ec4");
extern const char s_reasonErrorInternal[] __asm__("s_09845ed8");
extern const char s_reasonUndefined[] __asm__("s_09845ef0");
extern const char s_reasonStatusTimeout[] __asm__("s_09845f04");

const char *navFunctionName(int function)
{
    switch (function) {
    case 0xd64:
        return s_rPDistanceTimeInfo;
    case 0x44c:
        return s_rGVoiceAdvice;
    case 0x274:
        return s_rGStartGuidance;
    case 0x23d:
        return s_navStateOfOperationChange;
    case 0x231:
        return s_navUserInterfaceLanguage;
    case 0x102:
        return s_deAllocate;
    case 0x101:
        return s_allocate;
    case 0x103:
        return s_sourceActivity;
    case 0x116:
        return s_syncDataInfo;
    case 0x237:
        return s_navMetricSystem;
    case 0x235:
        return s_navCharacterSet;
    case 0x238:
        return s_navDatabaseStatus;
    case 0x23c:
        return s_navStateOfOperation;
    case 0x254:
        return s_lIValueListGet;
    case 0x243:
        return s_posPosition;
    case 0x242:
        return s_posSensorStatus;
    case 0x251:
        return s_lISelectionCriteria;
    case 0x253:
        return s_lIValueCountGet;
    case 0x260:
        return s_routeNewTrip;
    case 0x255:
        return s_lIValueSpellGet;
    case 0x263:
        return s_routeKillRoute;
    case 0x264:
        return s_routeRouteSummary;
    case 0x436:
        return s_navAvailableMetricSystems;
    case 0x27c:
        return s_rGTurnToInfo;
    case 0x276:
        return s_rGGuidanceActive;
    case 0x275:
        return s_rGStopGuidance;
    case 0x27a:
        return s_rGDistanceToNextManeuver;
    case 0x27b:
        return s_rGCurrentPositionInfo;
    case 0x432:
        return s_navDatabaseAvailableLanguages;
    case 0x430:
        return s_navUserInterfaceAvailableLanguages;
    case 0x433:
        return s_navDatabaseLanguage;
    case 0x434:
        return s_navAvailableCharacterSets;
    case 0x440:
        return s_gPSRawData;
    case 0x43a:
        return s_navDiskInfo;
    case 0x439:
        return s_navDiskStatus;
    case 0x43b:
        return s_navDeckStatus;
    case 0x43f:
        return s_navDateTime;
    case 0x449:
        return s_speechLanguage;
    case 0x444:
        return s_posPositionDescription;
    case 0x448:
        return s_speechAvailableLanguages;
    case 0x44a:
        return s_speechAvailableSpeakers;
    case 0x44b:
        return s_speechSpeaker;
    case 0x473:
        return s_rIRouteInfoChanged;
    case 0x468:
        return s_dTIDistanceTimeToFinalDestination;
    case 0x461:
        return s_routeGetTripDefinition;
    case 0x450:
        return s_lISelectionCriteriaDescription;
    case 0x44d:
        return s_rGVoiceRequest;
    case 0x452:
        return s_lILocationDescriptionTransform;
    case 0x456:
        return s_lIValueDetailGet;
    case 0x465:
        return s_rPRouteCalculate;
    case 0x462:
        return s_routeGetTripStatus;
    case 0x466:
        return s_rPDeviationCalculate;
    case 0x467:
        return s_dTIDistanceTimeToNextDestination;
    case 0x46d:
        return s_rCGetRouteOptions;
    case 0x46a:
        return s_rCGetCapabilities;
    case 0x469:
        return s_dTIDistanceTimeToDestination;
    case 0x46b:
        return s_rCGetDestinationTypes;
    case 0x46c:
        return s_routeGetDestinationTypeDescription;
    case 0x470:
        return s_rIGetRouteInfo;
    case 0x46e:
        return s_rCGetRouteOptionDescription;
    case 0x471:
        return s_rIGetAvailableRouteInfo;
    case 0x472:
        return s_rIGetRouteInfoDescription;
    case 0xc3c:
        return s_iSSoftwareLoad;
    case 0x47a:
        return s_iSDistanceToNextManeuver;
    case 0x477:
        return s_rGGuidanceMode;
    case 0x475:
        return s_rGStopGuidanceTxt2XML;
    case 0x478:
        return s_rGGuidedRoute;
    case 0x479:
        return s_rGGuidanceStatus;
    case 0x47d:
        return s_rGNextTurnToInfo;
    case 0x47b:
        return s_rGNextPositionInfo;
    case 0x47e:
        return s_rGNextManeuverTrigger;
    case 0x47f:
        return s_rGNextManeuverDescriptor;
    case 0xd13:
        return s_isMapStreamDownPrefetch;
    case 0xc43:
        return s_posLogMeter;
    case 0xc42:
        return s_iSPositioningStatus;
    case 0xd11:
        return s_isMapStreamUpCC;
    case 0xd12:
        return s_isMapStreamDownCC;
    case 0xd3d:
        return s_navProgressOfLoading;
    case 0xd18:
        return s_gPSSatelliteInfo;
    case 0xd39:
        return s_navDiskInsertStatus;
    case 0xd3e:
        return s_navVersionInfo;
    case 0xd3f:
        return s_navUpdateStart;
    case 0xf93:
        return s_wPTrackpointNavigationDataGet;
    case 0xf47:
        return s_posCarPosDisplayFrequency;
    case 0xe20:
        return s_iSIZManeuverAnnouncements;
    case 0xd7e:
        return s_rGNextManeuverDescriptorEx;
    case 0xd66:
        return s_rPDeviationSegmentsGet;
    case 0xd65:
        return s_rPReorderTripDefinition;
    case 0xd67:
        return s_dTIDistanceTimeToNextWaypoint;
    case 0xd7b:
        return s_rGSignPost;
    case 0xdf3:
        return s_lITryBestMatchPlus;
    case 0xdf2:
        return s_lITryBestMatch;
    case 0xdf4:
        return s_rITripDestinationInfo;
    case 0xe13:
        return s_iZDistanceToManeuverId;
    case 0xf20:
        return s_sDSPrepareList;
    case 0xe24:
        return s_iSIZIntersectionDescription;
    case 0xe21:
        return s_iSIZPositionToManeuver;
    case 0xe25:
        return s_iSIZISPropXACIntersectionDescription;
    case 0xf01:
        return s_diagDeviceInfo;
    case 0xf43:
        return s_posPositionAttributes;
    case 0xf21:
        return s_sDSReleaseList;
    case 0xf45:
        return s_posVicinityDescription;
    case 0xf46:
        return s_posCarPosDisplay;
    case 0xf71:
        return s_rINewRouteSectionEntered;
    case 0xf60:
        return s_routeChangeRouteOptions;
    case 0xf52:
        return s_navPreloadDatabase;
    case 0xf4c:
        return s_speechTriggerVoiceOutput;
    case 0xf55:
        return s_lISearchRadiusProgress;
    case 0xf56:
        return s_lIValueListGetStatus;
    case 0xf65:
        return s_rPRouteCalculateEx;
    case 0xf64:
        return s_routeUnfulfilledRouteOptions;
    case 0xf67:
        return s_dTIDistanceTimeToNextDestinationEx;
    case 0xf70:
        return s_rIGetRouteSections;
    case 0xf7f:
        return s_rGEstimatedTravelTimeOfNextAnnouncement;
    case 0xf7a:
        return s_mRDGetSegments;
    case 0xf72:
        return s_rIRouteSectionChanged;
    case 0xf7c:
        return s_mRDSegmentChanged;
    case 0xf7e:
        return s_rGManeuverDescriptionList;
    case 0xf90:
        return s_wPTrackpointDataGet;
    case 0xf8b:
        return s_rGSignPostDescription;
    case 0xf8d:
        return s_rGRerouteInformation;
    case 0xf91:
        return s_wPWayPointCreate;
    case 0xf92:
        return s_wPTrackpointDataClean;
    case 0xfaa:
        return s_wPRecording;
    case 0xf9d:
        return s_wPDistanceTimeToFinalWaypoint;
    case 0xf98:
        return s_wPDistanceToBaseline;
    case 0xf95:
        return s_wPTrackpointLatest;
    case 0xf94:
        return s_wPTrackInfo;
    case 0xf96:
        return s_wPTrackpointUpdate;
    case 0xf97:
        return s_wPDistanceToNextWaypoint;
    case 0xf9a:
        return s_wPWaypointInfo;
    case 0xf99:
        return s_wPDirectionToWaypoint;
    case 0xf9b:
        return s_wPNextWaypointInfo;
    case 0xf9c:
        return s_wPDistanceTimeToNextWaypoint;
    case 0xfa2:
        return s_wPAddWaypoint;
    case 0xf9f:
        return s_wPTrackpointMode;
    case 0xf9e:
        return s_wPDistanceTimeToWaypoint;
    case 0xfa0:
        return s_wPGetCapabilities;
    case 0xfa1:
        return s_wPAddTrack;
    case 0xfa5:
        return s_wPTrackpointMemoryUtilization;
    case 0xfa3:
        return s_wPKillTripSegment;
    case 0xfa4:
        return s_wPTrackpointSetOperatingMode;
    case 0xfa6:
        return s_wPTrackpointGuidanceDataGet;
    case 0xfa7:
        return s_wPTrackpointGuidanceInfo;
    case 0xfb5:
        return s_aTPTriggeredAttentionPoints;
    case 0xfb0:
        return s_aTPGetDatabaseInfo;
    case 0xfac:
        return s_hRITrailStoreMetaInfo;
    case 0xfab:
        return s_wPTrailStore;
    case 0xfad:
        return s_hRITrailVisibility;
    case 0xfae:
        return s_hRITrailDelete;
    case 0xfb2:
        return s_lRLaneDescription;
    case 0xfb1:
        return s_aTPDatabases;
    case 0xfb3:
        return s_aTPCategoriesStatus;
    case 0xfb4:
        return s_aTPGetCategoryInfo;
    case 0xfba:
        return s_gDTVisibility;
    case 0xfb7:
        return s_aTPGeoQuery;
    case 0xfb6:
        return s_aTPGetAttentionPointInfo;
    case 0xfb8:
        return s_gDTImport;
    case 0xfb9:
        return s_gDTDelete;
    case 0xfcd:
        return s_iSNaviDebug;
    case 0xfca:
        return s_getSensorReplayActiveTripDefinition;
    case 0xfcc:
        return s_navTriggerCommand;
    case 0xfce:
        return s_iSNaviGNTerm;
    case 0xfcf:
        return s_iSLogDevVersion;
    default:
        return s_uNDEFINEDFUNCID;
    }
}

const char *navStateName(int state)
{
    switch (state) {
    case 0xe8:
        return s_nAVSTATEOFOPERATIONCDSETCD8WISH;
    case 0x84:
        return s_nAVSTATEOFOPERATIONNOTOPERABLE;
    case 0x4:
        return s_nAVSTATEOFOPERATIONSOFTWARELOAD;
    case 0x1:
        return s_nAVSTATEOFOPERATIONDOWN;
    case 0x2:
        return s_nAVSTATEOFOPERATIONFULLYOPERABLE;
    case 0x3:
        return s_nAVSTATEOFOPERATIONFATALERROR;
    case 0x81:
        return s_nAVSTATEOFOPERATIONCDROMNOTACCESSABLE;
    case 0x5:
        return s_nAVSTATEOFOPERATIONDIAGNOSISMODE;
    case 0x80:
        return s_nAVSTATEOFOPERATIONSTARTED;
    case 0x82:
        return s_nAVSTATEOFOPERATIONASAPCDROMRequest;
    case 0x83:
        return s_nAVSTATEOFOPERATIONDATALOAD;
    case 0xe2:
        return s_nAVSTATEOFOPERATIONCDSETCD2WISH;
    case 0xa0:
        return s_nAVSTATEOFOPERATIONLIMREADY;
    case 0x85:
        return s_nAVSTATEOFOPERATIONIDLEMODESTART;
    case 0x86:
        return s_nAVSTATEOFOPERATIONIDLEMODEEND;
    case 0xe0:
        return s_nAVSTATEOFOPERATIONCDSETANYNAVCDREQUEST;
    case 0xe1:
        return s_nAVSTATEOFOPERATIONCDSETCD1WISH;
    case 0xe5:
        return s_nAVSTATEOFOPERATIONCDSETCD5WISH;
    case 0xe3:
        return s_nAVSTATEOFOPERATIONCDSETCD3WISH;
    case 0xe4:
        return s_nAVSTATEOFOPERATIONCDSETCD4WISH;
    case 0xe6:
        return s_nAVSTATEOFOPERATIONCDSETCD6WISH;
    case 0xe7:
        return s_nAVSTATEOFOPERATIONCDSETCD7WISH;
    case 0xf4:
        return s_nAVSTATEOFOPERATIONCDSETREQUESTCD4;
    case 0xee:
        return s_nAVSTATEOFOPERATIONCDSETCD14WISH;
    case 0xeb:
        return s_nAVSTATEOFOPERATIONCDSETCD11WISH;
    case 0xe9:
        return s_nAVSTATEOFOPERATIONCDSETCD9WISH;
    case 0xea:
        return s_nAVSTATEOFOPERATIONCDSETCD10WISH;
    case 0xec:
        return s_nAVSTATEOFOPERATIONCDSETCD12WISH;
    case 0xed:
        return s_nAVSTATEOFOPERATIONCDSETCD13WISH;
    case 0xf1:
        return s_nAVSTATEOFOPERATIONCDSETREQUESTCD1;
    case 0xef:
        return s_nAVSTATEOFOPERATIONCDSETCD15WISH;
    case 0xf0:
        return s_nAVSTATEOFOPERATIONCDSETREQUESTOFFSET;
    case 0xf2:
        return s_nAVSTATEOFOPERATIONCDSETREQUESTCD2;
    case 0xf3:
        return s_nAVSTATEOFOPERATIONCDSETREQUESTCD3;
    case 0xfa:
        return s_nAVSTATEOFOPERATIONCDSETREQUESTCD10;
    case 0xf7:
        return s_nAVSTATEOFOPERATIONCDSETREQUESTCD7;
    case 0xf5:
        return s_nAVSTATEOFOPERATIONCDSETREQUESTCD5;
    case 0xf6:
        return s_nAVSTATEOFOPERATIONCDSETREQUESTCD6;
    case 0xf8:
        return s_nAVSTATEOFOPERATIONCDSETREQUESTCD8;
    case 0xf9:
        return s_nAVSTATEOFOPERATIONCDSETREQUESTCD9;
    case 0xfd:
        return s_nAVSTATEOFOPERATIONCDSETREQUESTCD13;
    case 0xfb:
        return s_nAVSTATEOFOPERATIONCDSETREQUESTCD11;
    case 0xfc:
        return s_nAVSTATEOFOPERATIONCDSETREQUESTCD12;
    case 0xfe:
        return s_nAVSTATEOFOPERATIONCDSETREQUESTCD14;
    case 0xff:
        return s_nAVSTATEOFOPERATIONCDSETREQUESTCD15;
    case 0x0:
        return s_nAVSTATEOFOPERATIONRESERVED;
    default:
        return s_uNDEFINEDNAVSTATE;
    }
}

const char *navReasonName(int reason)
{
    switch (reason) {
    case 0:
        return s_reasonErrorack;
    case 1:
        return s_reasonStatus;
    case 2:
        return s_reasonResultack;
    case 3:
        return s_reasonInterface;
    case 4:
        return s_reasonError;
    case 5:
        return s_reasonProcessingack;
    case 6:
        return s_reasonProcessing;
    case 7:
        return s_reasonResult;
    case 8:
        return s_reasonMethodTimeout;
    case 9:
        return s_reasonNotificationTimeout;
    case 11:
        return s_reasonConnected;
    case 12:
        return s_reasonDisconnected;
    case 13:
        return s_reasonInstsChange;
    case 14:
        return s_reasonErrorInternal;
    case 26:
        return s_reasonUndefined;
    case 10:
        return s_reasonStatusTimeout;
    default:
        return s_uNDEFINEDREASON;
    }
}
