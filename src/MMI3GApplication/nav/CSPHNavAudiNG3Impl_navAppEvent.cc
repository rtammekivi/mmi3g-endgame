/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CLocationC1ERKS_=0x08343194 _ZN9CLocationD1Ev=0x080ff20c _ZN22CTransformDescriptionsC1Ev=0x085cfef0 _ZN22CTransformDescriptionsD1Ev=0x0855e270 _ZN17CRouteDescriptionC1Ev=0x08569e24 _ZN17CRouteDescriptionD1Ev=0x08569dd8 _ZN24CRouteOptionsDescriptionC1Ev=0x085cee00 _ZN23CCalculatedRouteEntriesC1ERKS_=0x0813d89c _ZN23CCalculatedRouteEntriesD1Ev=0x0813b55c _ZN16CNavLaneInfoListC1Ev=0x08574af8 _ZN16CNavLaneInfoListD1Ev=0x0857419c _ZN23CNavManeuverElementListC1Ev=0x0856ffe0 _ZN23CNavManeuverElementListD1Ev=0x085740a0 _ZN14CRouteCostListC1ERKS_=0x08100a54 _ZN14CRouteCostListD1Ev=0x080fe54c _ZN16CNavManeuverPoisC1Ev=0x08574630 _ZN16CNavManeuverPoisD1Ev=0x08574650 _ZN15CNavManeuverPoiC1Ev=0x08574618 _ZN26CTransformDescriptionsListD1Ev=0x08569c90 _ZN12CPoiCriteriaC1Ev=0x08099b5c _ZN12CPoiCriteriaD1Ev=0x080728e0 _ZN12CDestinationC1ERK9CLocationRK9CHBString=0x08345384 _ZN12CDestinationD1Ev=0x08112304 _ZN14CNavTravelTimeC1ERKS_=0x083356b4 _ZN18CRouteListElementsC1Ev=0x08570018 _ZN18CRouteListElementsD1Ev=0x08574044 _ZN17CRouteListElementC1Ev=0x08570000 */
#include "CNavCtrlEvent.h"

class CPoiCriteria {
public:
    CPoiCriteria();
    ~CPoiCriteria();
    int count() const { return m_count; }
    void append(const int &criterion) __asm__("FUN_0806dfe8");
    int &operator[](int index) __asm__("FUN_08073230");

private:
    int m_count;
    int m_4[3];
};

int parseSelectionCriterion(const CHBString &text) __asm__("FUN_085a10f0");
int convertAdrMode(int mode) __asm__("FUN_085ccd8e");
const char *calculationStatusName(int status) __asm__("FUN_0833a464");
void convertLaneInfo(const CHmiLaneInfoList &from, CNavLaneInfoList &to) __asm__("FUN_085cdaa8");
void convertManeuverElements(const CHmiManeuverElementList &from, CNavManeuverElementList &to) __asm__("FUN_085cde20");
void logGuidanceEnd(int distance, int time, char state, int reason, int flags) __asm__("FUN_09028d78");

extern const CHBTraceInfo traceEvent __asm__("d_09ce0a44");
extern const CHBTraceInfo traceRouteList __asm__("d_09ce0924");
extern const CHBTraceInfo traceGuidance __asm__("d_09ce099c");
extern const CHBTraceInfo traceDetails __asm__("d_09ce09d8");
extern const CHBTraceInfo traceSpeller __asm__("d_09ce09f0");
extern const CHBTraceInfo traceState __asm__("d_09ce0a08");
extern const CHBTraceInfo traceDestinations __asm__("d_09ce0a20");
extern const CHBTraceInfo traceDisk __asm__("d_09ce0a38");
extern const CHBTraceInfo traceEtc __asm__("d_09ce0a50");
extern const CHBTraceInfo traceSpeech __asm__("d_09ce0a68");
extern const char s5[] __asm__("s_09564c30");
extern const char s[] __asm__("s_09565410");
extern const char s4[] __asm__("s_0956645c");
extern const char sRESULTOK[] __asm__("s_09566b44");
extern const char sRESULTINVALID[] __asm__("s_09566b50");
extern const char sRESULTDATAOK[] __asm__("s_09566b60");
extern const char sRESULTDATAINVALID[] __asm__("s_09566b70");
extern const char sRESULTREQUESTERROR[] __asm__("s_09566b84");
extern const char sRESULTREQUESTBUSY[] __asm__("s_09566b9c");
extern const char sUnbekannt[] __asm__("s_09566bb0");
extern const char sRG67[] __asm__("s_09566e24");
extern const char sLocation[] __asm__("s_09566ff8");
extern const char sProcessEventNavAppCtrlResultTypeId[] __asm__("s_095676f0");
extern const char sErrorSGNavAppResponseOrAttributeFromNavAppCtrlFailed[] __asm__("s_09567734");
extern const char sErrorUPDIDResponseDMLastDestinationsGetResult[] __asm__("s_09567774");
extern const char sResponseDmLastDestinationsGetResultResultCode[] __asm__("s_095677a8");
extern const char sErrorUPDIDResponseDMRecentRoutesGetResult[] __asm__("s_095677f4");
extern const char sResponseDmRecentRoutesGetResultResultCode[] __asm__("s_09567824");
extern const char sErrorUPDIDResponseDMResult[] __asm__("s_0956786c");
extern const char sResponseDmResultResultCodeItemID[] __asm__("s_0956788c");
extern const char sErrorUPDIDResponseLIResult[] __asm__("s_095678d0");
extern const char sResponseLiResultReturnCode[] __asm__("s_095678f0");
extern const char sErrorUPDIDResponsePoiGetDetailsResult[] __asm__("s_09567928");
extern const char sResponsePoiGetDetailsResult[] __asm__("s_09567954");
extern const char sErrorUPDIDADRMode[] __asm__("s_09567988");
extern const char sUpdateADRMode[] __asm__("s_095679a0");
extern const char sErrorUPDIDADRIsSpeaking[] __asm__("s_095679cc");
extern const char sUpdateAfaSpeaking[] __asm__("s_095679ec");
extern const char sErrorUPDIDDISKIsAccessingDisk[] __asm__("s_09567a18");
extern const char sUpdateDiskDatabaseAccess[] __asm__("s_09567a3c");
extern const char sErrorUPDIDDMLastDestinationsList[] __asm__("s_09567a70");
extern const char sCGNavAppLDList[] __asm__("s_09567a98");
extern const char sElement[] __asm__("s_09567abc");
extern const char sElement2[] __asm__("s_09567ac8");
extern const char s2[] __asm__("s_09567ad4");
extern const char sErrorUPDIDDMRecentRoutesList[] __asm__("s_09567ad8");
extern const char sErrorUPDIDETCIsDemoModeEnabled[] __asm__("s_09567afc");
extern const char sUpdateDemoModeState[] __asm__("s_09567b20");
extern const char sErrorUPDIDETCMetricSystem[] __asm__("s_09567b50");
extern const char sUpdateEtcMetricSystem[] __asm__("s_09567b70");
extern const char sErrorUPDIDLISPIsActive[] __asm__("s_09567ba0");
extern const char sUpdateLispIsSpellerActive[] __asm__("s_09567bc0");
extern const char sErrorUPDIDRGIsActive[] __asm__("s_09567bf4");
extern const char sUpdateRgActive[] __asm__("s_09567c10");
extern const char sErrorUPDIDRGNextDestinationAirDistance[] __asm__("s_09567c3c");
extern const char sUPDIDRGCurrentRouteCallSendCurrentRouteWithIndex0[] __asm__("s_09567c6c");
extern const char sErrorUPDIDRIRouteOptions[] __asm__("s_09567cc0");
extern const char sUpdateRgCurrentRouteOptions[] __asm__("s_09567ce0");
extern const char sErrorUPDIDRICStatus[] __asm__("s_09567d18");
extern const char sUPDIDRICStatus[] __asm__("s_09567d34");
extern const char sErrorUPDIDRICRoutes[] __asm__("s_09567d60");
extern const char sUPDIDRICRoutes[] __asm__("s_09567d7c");
extern const char sErrorUPDIDRGCurrentStreet[] __asm__("s_09567da4");
extern const char sUpdateRgCurrentStreet[] __asm__("s_09567dc4");
extern const char sErrorUPDIDRGNextDestinationDirection[] __asm__("s_09567df4");
extern const char sUpdateRgDirectionToNextDestination[] __asm__("s_09567e20");
extern const char sErrorUPDIDRGNextDestinationDistance[] __asm__("s_09567e60");
extern const char sErrorUPDIDRGLaneRecommendation[] __asm__("s_09567e8c");
extern const char sUpdateRgLaneRecommendation[] __asm__("s_09567eb0");
extern const char s3[] __asm__("s_09567ee4");
extern const char sErrorUPDIDRGNextManeuverDescriptor[] __asm__("s_09567ef0");
extern const char sUPDIDRGNextManeuverDescriptorNoRoute[] __asm__("s_09567f1c");
extern const char sUPDIDRGNextManeuverDescriptorTriggerVoiceOutputRouteNotPos[] __asm__("s_09567f5c");
extern const char sCPNavManeuver[] __asm__("s_09567fbc");
extern const char sUpdateNextManeuverDescriptor[] __asm__("s_09567fcc");
extern const char sErrorUPDIDRGNextManeuverDistance[] __asm__("s_09568000");
extern const char sErrorUPDIDRGPOIOnRouteList[] __asm__("s_09568028");
extern const char sResponsePoiOnRouteNumPOISDistTime[] __asm__("s_09568048");
extern const char sResponsePoiOnRoutePrioPOIAddLocation[] __asm__("s_0956809c");
extern const char sResponsePoiOnRouteRemainingPOIsAddLocation[] __asm__("s_095680f0");
extern const char sErrorUPDIDRGEstimatedTravelTimeOfNextAnnouncement[] __asm__("s_09568144");
extern const char sSetRgTimeAfaToDestination[] __asm__("s_0956817c");
extern const char sErrorUPDIDRGIsStopped[] __asm__("s_095681b0");
extern const char sUpdateRgStopped[] __asm__("s_095681cc");
extern const char sErrorUPDIDRGTurnToStreet[] __asm__("s_095681f8");
extern const char sUpdateRgTurnToStreet[] __asm__("s_09568218");
extern const char s6[] __asm__("s_09568244");
extern const char sErrorUPDIDRGUnfulfilledRouteOptions[] __asm__("s_09568248");
extern const char sUpdateRgUnfulfilledRouteOptions[] __asm__("s_09568274");
extern const char sErrorUPDIDRGNumberOfReachedDestinations[] __asm__("s_095682ac");
extern const char sSPHNavigationUPDIDRGNumberOfReachedDestinations[] __asm__("s_095682dc");
extern const char sErrorUPDIDResponsePOIResult[] __asm__("s_09568318");
extern const char sPOIResultReceived[] __asm__("s_0956833c");
extern const char sUPDIDResponsePOIGetStateResult[] __asm__("s_09568368");
extern const char sUPDIDPOIValueList[] __asm__("s_095683a0");
extern const char sUPDIDPOIValueListCount[] __asm__("s_095683cc");
extern const char sUPDIDLICurrentLD[] __asm__("s_095683fc");
extern const char sErrorUPDIDPOIIsValidDestination[] __asm__("s_09568428");
extern const char sUPDIDPOIIsValidDestination[] __asm__("s_09568450");
extern const char sErrorUPDIDPOISortOrder[] __asm__("s_09568484");
extern const char sPOISortOrder[] __asm__("s_095684a0");
extern const char sErrorUPDIDLIIsStreetNameFirstAvailable[] __asm__("s_095684c8");
extern const char sUpdateIsStreetNameFirstAvailable[] __asm__("s_095684f4");
extern const char sErrorUPDIDLIIsStreetNameInCityAvailable[] __asm__("s_09568530");
extern const char sUpdateIsStreetNameInCityAvailable[] __asm__("s_09568560");
extern const char sErrorUPDIDLIIsZipCodeStreetListAvailable[] __asm__("s_095685a4");
extern const char sUpdateIsStreetNameInPLZAvailable[] __asm__("s_095685d4");
extern const char sErrorUPDIDLIIsValidDestination[] __asm__("s_09568614");
extern const char sLIIsValidDestinationReceived[] __asm__("s_09568638");
extern const char sErrorUPDIDRGMajorRoadList[] __asm__("s_0956866c");
extern const char sUPDIDRGMajorRoadListReceived[] __asm__("s_0956868c");
extern const char sErrorUPDIDRGMotorwayExitList[] __asm__("s_095686c4");
extern const char sUPDIDRGMotorwayExitListReceived[] __asm__("s_095686e8");

enum { ElementInternalData = 121, ElementGeoPosition = 124, ElementSelectionCriterion = 4096 };

enum {
    ResponseDmRecentRoutesGetResult = 0x80000000,
    ResponseLiResult = 0x80000001,
    ResponseLiGetStateResult = 0x80000002,
    ResponseDmResult = 0x80000004,
    ResponseDmLastDestinationsGetResult = 0x80000005,
    ResponsePoiResult = 0x80000006,
    ResponsePoiGetStateResult = 0x80000007,
    ResponsePoiGetDetailsResult = 0x80000008,
    UpdateRgIsActive = 0xc0000001,
    UpdateRgIsStopped = 0xc0000002,
    UpdateRgTurnToStreet = 0xc0000003,
    UpdateRgCurrentStreet = 0xc0000004,
    UpdateRgManeuverDistance = 0xc0000005,
    UpdateRgManeuverDescriptor = 0xc0000006,
    UpdateDmRecentRoutes = 0xc0000007,
    UpdateRgCurrentRoute = 0xc0000009,
    UpdateRgDirection = 0xc000000a,
    UpdateRgAirDistance = 0xc000000b,
    UpdateRgLaneRecommendation = 0xc000000c,
    UpdateRgUnfulfilledRouteOptions = 0xc000000d,
    UpdateRgDistance = 0xc000000f,
    UpdateLiCurrentLD = 0xc0000010,
    UpdateLiIsValidDestination = 0xc0000012,
    UpdateLiSpellerActive = 0xc0000014,
    UpdateEtcDemoMode = 0xc000001f,
    UpdateLiZipCodeStreetList = 0xc0000021,
    UpdateDiskIsAccessing = 0xc0000022,
    UpdateAdrIsSpeaking = 0xc0000023,
    UpdateAdrMode = 0xc0000024,
    UpdateEtcMetricSystem = 0xc000002a,
    UpdateDmLastDestinations = 0xc000002e,
    UpdatePoiIsValidDestination = 0xc0000034,
    UpdatePoiValueListCount = 0xc0000037,
    UpdatePoiValueList = 0xc0000038,
    UpdatePoiSortOrder = 0xc0000039,
    UpdateRiRouteOptions = 0xc000003f,
    UpdateRgReachedDestinations = 0xc0000041,
    UpdateRicStatus = 0xc000004c,
    UpdateRicRoutes = 0xc000004e,
    UpdateLiStreetNameFirst = 0xc0000050,
    UpdateLiStreetNameInCity = 0xc0000051,
    UpdateRgTravelTimeOfNextAnnouncement = 0xc0000056,
    UpdateRgPoisOnRoute = 0xc0000057,
    UpdateRgMajorRoadList = 0xc000005b,
    UpdateRgMotorwayExitList = 0xc000005d
};

enum {
    RequestDmRecentRoutesGet = 0x80000000,
    RequestLiResult = 0x80000001,
    RequestDmResultId = 0x80000003,
    RequestDmResult = 0x80000004,
    RequestPoiGetDetails = 0x80000008,
    RequestRgIsActive = 0xc0000000,
    RequestRgIsStopped = 0xc0000001,
    RequestRgTurnToStreet = 0xc0000002,
    RequestRgCurrentStreet = 0xc0000003,
    RequestDmRecentRoutes = 0xc0000004,
    RequestRgDirection = 0xc0000006,
    RequestRgAirDistance = 0xc0000007,
    RequestRgLaneRecommendation = 0xc0000008,
    RequestRgUnfulfilledRouteOptions = 0xc0000009,
    RequestRgDistance = 0xc000000b,
    RequestLiSpellerActive = 0xc000000c,
    RequestEtcDemoMode = 0xc000000e,
    RequestDiskIsAccessing = 0xc000000f,
    RequestAdrIsSpeaking = 0xc0000010,
    RequestAdrMode = 0xc0000011,
    RequestEtcMetricSystem = 0xc0000012,
    RequestRiRouteOptions = 0xc0000015,
    RequestDmLastDestinations = 0xc0000016,
    RequestRgPoisOnRoute = 0xc0000021,
    RequestRgTravelTime = 0xc0000026
};

void CSPHNavAudiNG3Impl::processEventNavAppCtrl(const CNavAppEvent &event)
{
    CHBTrace trace(&traceEvent);
    int result = event.m_result;
    CHBString name;
    switch (result) {
    case eResultOk:
        name = CHBString(sRESULTOK);
        break;
    case eResultInvalid:
        name = CHBString(sRESULTINVALID);
        break;
    case eResultDataOk:
        name = CHBString(sRESULTDATAOK);
        break;
    case eResultDataInvalid:
        name = CHBString(sRESULTDATAINVALID);
        break;
    case eResultRequestError:
        name = CHBString(sRESULTREQUESTERROR);
        break;
    case eResultRequestBusy:
        name = CHBString(sRESULTREQUESTBUSY);
        break;
    default:
        name.format(sUnbekannt, result);
    }
    if (trace.isEnabled(64))
        trace.debug(sProcessEventNavAppCtrlResultTypeId, name.c_str(), event.m_id);
    int isNotDataOk = result != eResultDataOk;
    int isNotOk = result != eResultOk;
    if (isNotDataOk & isNotOk) {
        if (trace.isEnabled(2))
            trace.critical(sErrorSGNavAppResponseOrAttributeFromNavAppCtrlFailed);
        return;
    }
    switch (event.m_id) {
    case ResponseDmRecentRoutesGetResult:
    case ResponseLiResult:
    case ResponseLiGetStateResult:
    case ResponseDmResult:
    case ResponseDmLastDestinationsGetResult:
        m_hasReturnCode = 1;
        break;
    }
    int status;
    switch (event.m_id) {
    case ResponseDmLastDestinationsGetResult: {
        CHBTrace trace(&traceDestinations);
        int destinationStatus;
        int returnCode = m_device->returnCode(status);
        const CDestination &destination = m_device->lastDestination(destinationStatus);
        if (status != 2 || destinationStatus != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDResponseDMLastDestinationsGetResult);
            sendError(RequestDmResult);
            break;
        }
        CTransformDescriptions descriptions;
        descriptions.convertFrom(destination);
        responseDmLastDestinationsGetResult(returnCode, descriptions);
        if (trace.isEnabled(64))
            trace.debug(sResponseDmLastDestinationsGetResultResultCode, returnCode);
        if (trace.isEnabled(64))
            trace.debug(sLocation, destination.toString().c_str());
        break;
    }
    case ResponseDmRecentRoutesGetResult: {
        CHBTrace trace(&traceDestinations);
        int routeStatus;
        int returnCode = m_device->returnCode(status);
        const CRoute &route = m_device->recentRoute(routeStatus);
        if (m_device->recentRoutesStatus() != 2 || status != 2 || routeStatus != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDResponseDMRecentRoutesGetResult);
            sendError(RequestDmRecentRoutesGet);
            break;
        }
        CRouteDescription description;
        description.write(route);
        description.m_current = 0;
        responseDmRecentRoutesGetResult(returnCode, description);
        if (trace.isEnabled(8)) {
            if (trace.isEnabled(64))
                trace.debug(sResponseDmRecentRoutesGetResultResultCode, returnCode);
            for (unsigned char i = 0; i < route.count(); i++) {
                if (trace.isEnabled(64))
                    trace.debug(s, route.location(i).toString().c_str());
            }
        }
        break;
    }
    case ResponseDmResult: {
        CHBTrace trace(&traceDestinations);
        int itemStatus;
        int returnCode = m_device->returnCode(status);
        int itemId = m_device->itemId(itemStatus);
        if (status != 2 || itemStatus != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDResponseDMResult);
            sendError(RequestDmResultId);
            break;
        }
        responseDmResult(returnCode, itemId);
        if (trace.isEnabled(64))
            trace.debug(sResponseDmResultResultCodeItemID, returnCode, itemId);
        break;
    }
    case ResponseLiGetStateResult:
        responseLiGetStateResult();
        break;
    case ResponseLiResult: {
        int returnCode = m_device->responseCode(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDResponseLIResult);
            sendError(RequestLiResult);
            break;
        }
        int locationStatus;
        CLocation location = m_device->location(locationStatus);
        CLocation detail = m_speller->m_currentDetail;
        CLocation guidable = m_speller->m_guidable;
        CLocation input = m_speller->m_location;
        m_speller->setInternalDataContained(0);
        if (locationStatus == 2 && (location.contains(ElementInternalData)
                || detail.contains(ElementInternalData) || guidable.contains(ElementInternalData) || input.contains(ElementInternalData)))
            m_speller->m_containsInternalData = 1;
        m_speller->setGeoPositionContained(0);
        if (locationStatus == 2 && (location.contains(ElementGeoPosition)
                || detail.contains(ElementGeoPosition) || guidable.contains(ElementGeoPosition) || input.contains(ElementGeoPosition)))
            m_speller->m_containsGeoPosition = 1;
        m_speller->liResultReceived();
        m_speller->setTransformNeeded(0);
        responseLiResult(returnCode);
        CHBTrace trace(&traceState);
        if (trace.isEnabled(64))
            trace.debug(sResponseLiResultReturnCode, returnCode);
        break;
    }
    case ResponsePoiGetDetailsResult: {
        int detailsStatus;
        m_device->responseCode(status);
        const CDestination &details = m_device->poiDetails(detailsStatus);
        if (status != 2 || detailsStatus != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDResponsePoiGetDetailsResult);
            sendError(RequestPoiGetDetails);
            break;
        }
        CTransformDescriptions descriptions;
        descriptions.convertFrom(details);
        requestPoiDetails(reinterpret_cast<const CLocationDescriptions &>(descriptions));
        CHBTrace trace(&traceDetails);
        if (trace.isEnabled(64))
            trace.debug(sResponsePoiGetDetailsResult);
        if (trace.isEnabled(64))
            trace.debug(sLocation, details.toString().c_str());
        break;
    }
    case UpdateAdrMode: {
        int mode = m_device->adrMode(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDADRMode);
            sendError(RequestAdrMode);
            break;
        }
        int adrMode = convertAdrMode(mode);
        updateAdrMode(adrMode);
        CHBTrace trace(&traceSpeech);
        if (trace.isEnabled(64))
            trace.debug(sUpdateADRMode, adrMode);
        break;
    }
    case UpdateAdrIsSpeaking: {
        int value = m_device->isAdrSpeaking(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDADRIsSpeaking);
            sendError(RequestAdrIsSpeaking);
            break;
        }
        updateAfaSpeaking(value);
        m_language.setSpeaking(value);
        CHBTrace trace(&traceSpeech);
        if (trace.isEnabled(64))
            trace.debug(sUpdateAfaSpeaking, value);
        break;
    }
    case UpdateDiskIsAccessing: {
        int value = m_device->isAccessingDisk(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDDISKIsAccessingDisk);
            sendError(RequestDiskIsAccessing);
            break;
        }
        updateDiskDatabaseAccess(value);
        CHBTrace trace(&traceDisk);
        if (trace.isEnabled(64))
            trace.debug(sUpdateDiskDatabaseAccess, value);
        break;
    }
    case UpdateDmLastDestinations: {
        const CNavTitleList &titles = m_device->lastDestinations(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDDMLastDestinationsList);
            sendError(RequestDmLastDestinations);
            break;
        }
        updateDmLastDestinations(titles);
        CHBTrace trace(&traceState);
        if (trace.isEnabled(8)) {
            CHBString text(sCGNavAppLDList);
            short count = titles.count();
            for (short i = 0; i < count; i++) {
                CHBString element;
                if (i == 0)
                    element.format(sElement);
                else
                    element.format(sElement2);
                element.append(titles.at(i).toString());
                element.append(CHBString(s2));
                text.append(element);
            }
            text.append(CHBString(s2));
            if (trace.isEnabled(64))
                trace.debug(text.c_str());
        }
        break;
    }
    case UpdateDmRecentRoutes: {
        const CNavTitleList &titles = m_device->recentRoutes(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDDMRecentRoutesList);
            sendError(RequestDmRecentRoutes);
            break;
        }
        updateDmRecentRoutes(titles);
        CHBTrace trace(&traceDestinations);
        if (trace.isEnabled(8)) {
            CHBString text(sCGNavAppLDList);
            short count = titles.count();
            for (short i = 0; i < count; i++) {
                CHBString element;
                if (i == 0)
                    element.format(sElement);
                else
                    element.format(sElement2);
                element.append(titles.at(i).toString());
                element.append(CHBString(s2));
                text.append(element);
            }
            text.append(CHBString(s2));
            if (trace.isEnabled(64))
                trace.debug(text.c_str());
        }
        break;
    }
    case UpdateEtcDemoMode: {
        int value = m_device->isDemoModeEnabled(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDETCIsDemoModeEnabled);
            sendError(RequestEtcDemoMode);
            break;
        }
        updateDemoModeState(value);
        CHBTrace trace(&traceEtc);
        if (trace.isEnabled(64))
            trace.debug(sUpdateDemoModeState, value);
        break;
    }
    case UpdateEtcMetricSystem: {
        int value = m_device->metricSystem(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDETCMetricSystem);
            sendError(RequestEtcMetricSystem);
            break;
        }
        updateEtcMetricSystem(value);
        CHBTrace trace(&traceEtc);
        if (trace.isEnabled(64))
            trace.debug(sUpdateEtcMetricSystem, value);
        break;
    }
    case UpdateLiSpellerActive: {
        int value = m_device->isSpellerActive(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDLISPIsActive);
            sendError(RequestLiSpellerActive);
            break;
        }
        updateLispIsSpellerActive(value);
        CHBTrace trace(&traceSpeller);
        if (trace.isEnabled(64))
            trace.debug(sUpdateLispIsSpellerActive, value);
        break;
    }
    case UpdateRgIsActive: {
        m_isRgActive = m_device->isRgActive(status);
        m_language.setGuidanceActive(m_isRgActive);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDRGIsActive);
            sendError(RequestRgIsActive);
            break;
        }
        if (!m_isRgActive) {
            setRgTimeAfaToDestination(0);
            if (!m_6252)
                logGuidanceEnd(m_distanceToDestination, m_timeToDestination, 1, 0, 0);
            m_6252 = 2;
        } else {
            m_6252 = 0;
        }
        updateRgActive(m_isRgActive);
        CHBTrace trace(&traceGuidance);
        if (trace.isEnabled(64))
            trace.debug(sUpdateRgActive, m_isRgActive);
        break;
    }
    case UpdateRgAirDistance: {
        m_airDistanceToDestination = m_device->airDistance(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDRGNextDestinationAirDistance);
            sendError(RequestRgAirDistance);
            break;
        }
        if (requestTimeUpdate(m_isAirDistanceSent))
            sendAirDistanceToNextDestination();
        break;
    }
    case UpdateRgCurrentRoute: {
        CHBTrace trace(&traceGuidance);
        if (trace.isEnabled(64))
            trace.debug(sUPDIDRGCurrentRouteCallSendCurrentRouteWithIndex0);
        sendCurrentRoute(0);
        break;
    }
    case UpdateRiRouteOptions: {
        const CNavRouteOptions &options = m_device->routeOptions(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDRIRouteOptions);
            sendError(RequestRiRouteOptions);
            break;
        }
        CRouteOptionsDescription description;
        description.convertFrom(options);
        updateRgCurrentRouteOptions(description);
        CHBTrace trace(&traceGuidance);
        if (trace.isEnabled(64))
            trace.debug(sUpdateRgCurrentRouteOptions, options.toString().c_str());
        break;
    }
    case UpdateRicStatus: {
        int calculationStatus = m_device->calculationStatus(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDRICStatus);
            sendError(RequestRiRouteOptions);
            break;
        }
        CHBTrace trace(&traceGuidance);
        if (trace.isEnabled(64))
            trace.debug(sUPDIDRICStatus, calculationStatusName(calculationStatus));
        switch (calculationStatus) {
        case 2:
            updateRicStatus(2);
            break;
        case 0:
            updateRicStatus(0);
            break;
        case 1:
            updateRicStatus(1);
            break;
        }
        break;
    }
    case UpdateRicRoutes: {
        CCalculatedRouteEntries routes = m_device->calculatedRoutes(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDRICRoutes);
            sendError(RequestRiRouteOptions);
            break;
        }
        CHBTrace trace(&traceRouteList);
        if (trace.isEnabled(64))
            trace.debug(sUPDIDRICRoutes);
        sendRouteListToHmi(routes);
        break;
    }
    case UpdateRgCurrentStreet: {
        const CHBString &street = m_device->currentStreet(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDRGCurrentStreet);
            sendError(RequestRgCurrentStreet);
            break;
        }
        m_currentStreet = street;
        updateRgCurrentStreet(street);
        CHBTrace trace(&traceGuidance);
        if (trace.isEnabled(64))
            trace.debug(sUpdateRgCurrentStreet, street.c_str());
        break;
    }
    case UpdateRgDirection: {
        unsigned char value = m_device->direction(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDRGNextDestinationDirection);
            sendError(RequestRgDirection);
            break;
        }
        updateRgDirectionToNextDestination(value);
        CHBTrace trace(&traceGuidance);
        if (trace.isEnabled(64))
            trace.debug(sUpdateRgDirectionToNextDestination, value);
        break;
    }
    case UpdateRgDistance: {
        m_distanceToDestination = m_device->distance(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDRGNextDestinationDistance);
            sendError(RequestRgDistance);
            break;
        }
        if (requestTimeUpdate(m_isDistanceSent))
            sendDistToNextDestination();
        break;
    }
    case UpdateRgLaneRecommendation: {
        const CHmiLaneInfoList &source = m_device->lanes(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDRGLaneRecommendation);
            sendError(RequestRgLaneRecommendation);
            break;
        }
        CNavLaneInfoList lanes;
        convertLaneInfo(source, lanes);
        updateRgLaneRecommendation(lanes);
        CHBTrace trace(&traceGuidance);
        if (trace.isEnabled(8)) {
            if (trace.isEnabled(64))
                trace.debug(sUpdateRgLaneRecommendation);
            for (unsigned short i = 0; i < lanes.count(); i++) {
                if (trace.isEnabled(64))
                    trace.debug(s3, i + 1, lanes.count(), lanes.at(i).toString().c_str());
            }
        }
        break;
    }
    case UpdateRgManeuverDescriptor: {
        CHBTrace trace(&traceGuidance);
        int rrdStatus;
        const CHmiManeuverElementList &source = m_device->maneuverElements(status);
        int isRrdActive = m_voice->isRrdActive(rrdStatus);
        if (status != 2 || rrdStatus != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDRGNextManeuverDescriptor);
            break;
        }
        CNavManeuverElementList elements;
        convertManeuverElements(source, elements);
        updateNextManeuverDescriptor(elements);
        short count = elements.count();
        for (int i = 0; i < count; i++) {
            if (isRrdActive && elements.at(i).m_type == 3)
                m_voice->skipRrdAnnouncement();
            if (elements.at(i).m_type == 8) {
                if (trace.isEnabled(64))
                    trace.debug(sUPDIDRGNextManeuverDescriptorNoRoute);
                if (trace.isEnabled(64))
                    trace.debug(sUPDIDRGNextManeuverDescriptorTriggerVoiceOutputRouteNotPos);
                m_device->requestRG_Stop();
                m_voice->trigger(CHBString(sRG67), 5);
                cancelRouteCalculation();
            }
        }
        if (trace.isEnabled(8)) {
            CHBString text(sCPNavManeuver);
            for (int i = 0; i < count; i++) {
                if (i != 0)
                    text.append(CHBString(s4));
                text.append(elements.at(i).toString());
            }
            text.append(CHBString(s2));
            if (trace.isEnabled(64))
                trace.debug(sUpdateNextManeuverDescriptor);
            if (trace.isEnabled(64))
                trace.debug(sLocation, text.c_str());
        }
        break;
    }
    case UpdateRgManeuverDistance: {
        CHBTrace trace(&traceGuidance);
        const CManeuverDistanceData &distance = m_device->maneuverDistance(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDRGNextManeuverDistance);
            break;
        }
        if (m_maneuverDistance.m_maneuver != distance.m_maneuver
            || m_maneuverDistance.m_distance != distance.m_distance
            || m_maneuverDistance.m_isBargraphShown != distance.m_isBargraphShown
            || m_maneuverDistance.m_bargraph - distance.m_bargraph > 25
            || distance.m_bargraph <= 0) {
            m_maneuverDistance = distance;
            sendDistToManeuver();
        }
        break;
    }
    case UpdateRgPoisOnRoute: {
        CHBTrace trace(&traceGuidance);
        CRouteCostList sections = m_device->poisOnRoute(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDRGPOIOnRouteList);
            sendError(RequestRgPoisOnRoute);
            break;
        }
        CNavManeuverPois pois;
        CPoiCriteria criteria;
        criteria.append(73);
        criteria.append(44);
        criteria.append(40);
        criteria.append(56);
        criteria.append(46);
        criteria.append(29);
        criteria.append(1);
        for (int i = 0; i < sections.size(); i++) {
            CRouteCostEntry &section = static_cast<CRouteCostEntry &>(sections.at(i));
            CNavManeuverPoi poi;
            poi.m_distance = section.m_distance;
            poi.m_time = section.m_time;
            if (trace.isEnabled(64))
                trace.debug(sResponsePoiOnRouteNumPOISDistTime, i, section.m_pois.count(), poi.m_distance, poi.m_time);
            for (int j = 0; j < criteria.count(); j++) {
                for (int k = 0; k < section.m_pois.count(); k++) {
                    CTransformDescriptions descriptions;
                    CDestination destination(section.m_pois[k], CHBString(s5));
                    descriptions.convertFrom(destination);
                    int index = section.m_pois[k].indexOf(ElementSelectionCriterion);
                    if (index >= 0) {
                        if (parseSelectionCriterion(section.m_pois[k].element(index).getText()) == 2) {
                            int criterion = parseSelectionCriterion(section.m_pois[k].element(index + 1).getText());
                            if (criterion == criteria[j]) {
                                poi.m_locations.append(descriptions);
                                if (trace.isEnabled(64))
                                    trace.debug(sResponsePoiOnRoutePrioPOIAddLocation, criterion, i, k, descriptions.toString().c_str());
                                section.m_pois.remove(k, k);
                                k--;
                            }
                        }
                    }
                }
            }
            for (int k = 0; k < section.m_pois.count(); k++) {
                CTransformDescriptions descriptions;
                CDestination destination(section.m_pois[k], CHBString(s5));
                descriptions.convertFrom(destination);
                poi.m_locations.append(descriptions);
                if (trace.isEnabled(64))
                    trace.debug(sResponsePoiOnRouteRemainingPOIsAddLocation, i, k, descriptions.toString().c_str());
            }
            pois.append(poi);
        }
        updateManeuverPois(pois);
        break;
    }
    case UpdateRgTravelTimeOfNextAnnouncement: {
        CHBTrace trace(&traceGuidance);
        CNavTravelTime time = m_device->travelTime(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDRGEstimatedTravelTimeOfNextAnnouncement);
            sendError(RequestRgTravelTime);
            break;
        }
        if (trace.isEnabled(64))
            trace.debug(sSetRgTimeAfaToDestination, time.seconds());
        setRgTimeAfaToDestination(time.seconds());
        break;
    }
    case UpdateRgIsStopped: {
        int isStopped = m_device->isRgStopped(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDRGIsStopped);
            sendError(RequestRgIsStopped);
            break;
        }
        updateRgStopped(isStopped);
        if (isStopped)
            startTestGuidance(0);
        CHBTrace trace(&traceGuidance);
        if (trace.isEnabled(64))
            trace.debug(sUpdateRgStopped, isStopped);
        break;
    }
    case UpdateRgTurnToStreet: {
        const CHBString &street = m_device->turnToStreet(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDRGTurnToStreet);
            sendError(RequestRgTurnToStreet);
            break;
        }
        updateRgTurnToStreet(street);
        CHBTrace trace(&traceGuidance);
        if (trace.isEnabled(8)) {
            CHBString text;
            text.append(CHBString(sUpdateRgTurnToStreet));
            text.append(street);
            text.append(CHBString(s6));
            if (trace.isEnabled(64))
                trace.debug(text.c_str());
        }
        break;
    }
    case UpdateRgUnfulfilledRouteOptions: {
        const CNavRouteOptions &options = m_device->unfulfilledOptions(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDRGUnfulfilledRouteOptions);
            sendError(RequestRgUnfulfilledRouteOptions);
            break;
        }
        CRouteOptionsDescription description;
        description.convertFrom(options);
        updateRgUnfulfilledRouteOptions(description);
        CHBTrace trace(&traceGuidance);
        if (trace.isEnabled(8)) {
            CHBString text;
            text.append(CHBString(sUpdateRgUnfulfilledRouteOptions));
            text.append(description.toString());
            text.append(CHBString(s6));
            if (trace.isEnabled(64))
                trace.debug(text.c_str());
        }
        break;
    }
    case UpdateRgReachedDestinations: {
        int reachedDestinations = m_device->reachedDestinations(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDRGNumberOfReachedDestinations);
            break;
        }
        CHBTrace trace(&traceGuidance);
        if (trace.isEnabled(64))
            trace.debug(sSPHNavigationUPDIDRGNumberOfReachedDestinations, reachedDestinations);
        sendCurrentRoute(reachedDestinations);
        break;
    }
    case ResponsePoiResult: {
        const CLocation &detail = m_device->poiDetail(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDResponsePOIResult);
            m_speller->poiResultReceived();
            break;
        }
        CHBTrace trace(&traceGuidance);
        if (trace.isEnabled(64))
            trace.debug(sPOIResultReceived);
        m_speller->m_poiDetail = detail;
        m_speller->poiResultReceived();
        break;
    }
    case ResponsePoiGetStateResult: {
        CHBTrace trace(&traceDetails);
        if (trace.isEnabled(64))
            trace.debug(sUPDIDResponsePOIGetStateResult);
        responseLiGetStateResult();
        break;
    }
    case UpdatePoiValueList: {
        CHBTrace trace(&traceDetails);
        if (trace.isEnabled(64))
            trace.debug(sUPDIDPOIValueList);
        break;
    }
    case UpdatePoiValueListCount: {
        CHBTrace trace(&traceDetails);
        if (trace.isEnabled(64))
            trace.debug(sUPDIDPOIValueListCount);
        break;
    }
    case UpdateLiCurrentLD: {
        CHBTrace trace(&traceState);
        if (trace.isEnabled(64))
            trace.debug(sUPDIDLICurrentLD);
        break;
    }
    case UpdatePoiIsValidDestination: {
        int isValid = m_device->isPoiValidDestination(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDPOIIsValidDestination);
            break;
        }
        CHBTrace trace(&traceDetails);
        if (trace.isEnabled(64))
            trace.debug(sUPDIDPOIIsValidDestination);
        m_speller->m_isPoiValidDestination = isValid;
        break;
    }
    case UpdatePoiSortOrder: {
        int sortOrder = m_device->sortOrder(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDPOISortOrder);
            break;
        }
        m_sortOrder = sortOrder;
        if (trace.isEnabled(64))
            trace.debug(sPOISortOrder, m_sortOrder);
        break;
    }
    case UpdateLiStreetNameFirst: {
        CHBTrace trace(&traceState);
        int isAvailable = m_device->isStreetNameFirst(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDLIIsStreetNameFirstAvailable);
            break;
        }
        updateIsStreetNameFirstAvailable(isAvailable);
        if (trace.isEnabled(64))
            trace.debug(sUpdateIsStreetNameFirstAvailable, isAvailable);
        break;
    }
    case UpdateLiStreetNameInCity: {
        CHBTrace trace(&traceState);
        m_isStreetNameInCity = m_device->isStreetNameInCity(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDLIIsStreetNameInCityAvailable);
            break;
        }
        updateIsStreetNameInCityAvailable(m_isStreetNameInCity || m_isZipCodeStreetList);
        if (trace.isEnabled(64))
            trace.debug(sUpdateIsStreetNameInCityAvailable, m_isStreetNameInCity, m_isZipCodeStreetList);
        break;
    }
    case UpdateLiZipCodeStreetList: {
        CHBTrace trace(&traceState);
        m_isZipCodeStreetList = m_device->isZipCodeStreetListAvailable(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDLIIsZipCodeStreetListAvailable);
            break;
        }
        updateIsStreetNameInCityAvailable(m_isStreetNameInCity || m_isZipCodeStreetList);
        if (trace.isEnabled(64))
            trace.debug(sUpdateIsStreetNameInPLZAvailable, m_isZipCodeStreetList, m_isStreetNameInCity);
        break;
    }
    case UpdateLiIsValidDestination: {
        int isValid = m_device->isValidDestination(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDLIIsValidDestination);
            break;
        }
        CHBTrace trace(&traceDetails);
        if (trace.isEnabled(64))
            trace.debug(sLIIsValidDestinationReceived);
        m_speller->m_isLiValidDestination = isValid;
        break;
    }
    case UpdateRgMajorRoadList: {
        const CRouteCostList &sections = m_device->majorRoads(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDRGMajorRoadList);
            break;
        }
        CHBTrace trace(&traceGuidance);
        if (trace.isEnabled(64))
            trace.debug(sUPDIDRGMajorRoadListReceived);
        CRouteListElements elements;
        CRouteListElement element;
        for (int i = 0; i < sections.size(); i++) {
            buildRouteListElement(element, sections.at(i), 0);
            elements.append(element);
        }
        updateRgMajorRoadList(elements);
        break;
    }
    case UpdateRgMotorwayExitList: {
        const CRouteCostList &sections = m_device->motorwayExits(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDRGMotorwayExitList);
            break;
        }
        CHBTrace trace(&traceGuidance);
        if (trace.isEnabled(64))
            trace.debug(sUPDIDRGMotorwayExitListReceived);
        CRouteListElements elements;
        CRouteListElement element;
        for (int i = 0; i < sections.size(); i++) {
            buildRouteListElement(element, sections.at(i), 1);
            elements.append(element);
        }
        updateRgMotorwayExitList(elements);
        break;
    }
    }
}
