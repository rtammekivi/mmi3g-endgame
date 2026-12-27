/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CLocationC1ERKS_=0x08343194 _ZN9CLocationD1Ev=0x080ff20c _ZN16CLocationElementC1Ev=0x08340884 _ZN16CLocationElementD1Ev=0x08340920 _ZN12CNavByteListC1Ev=0x08085636 _ZN12CNavByteListD1Ev=0x0808588c _ZN15CNavMatchResultC1Ev=0x085cc7a4 _ZN15CNavMatchResultD1Ev=0x085746ac */
#include "CNavCtrlEvent.h"

extern const CHBTraceInfo traceEvent __asm__("d_09ce0a44");
extern const CHBTraceInfo traceRouteList __asm__("d_09ce0924");
extern const CHBTraceInfo traceCalculatedRoute __asm__("d_09ce093c");
extern const CHBTraceInfo traceBlocks __asm__("d_09ce0948");
extern const CHBTraceInfo traceRrd __asm__("d_09ce096c");
extern const CHBTraceInfo traceGuidance __asm__("d_09ce099c");
extern const CHBTraceInfo traceAudio __asm__("d_09ce09b4");
extern const CHBTraceInfo traceManeuver __asm__("d_09ce09c0");
extern const CHBTraceInfo traceDetails __asm__("d_09ce09d8");
extern const CHBTraceInfo traceState __asm__("d_09ce0a08");
extern const CHBTraceInfo traceLanguage __asm__("d_09ce0a50");
extern const char sRESULTOK[] __asm__("s_09566b44");
extern const char sRESULTINVALID[] __asm__("s_09566b50");
extern const char sRESULTDATAOK[] __asm__("s_09566b60");
extern const char sRESULTDATAINVALID[] __asm__("s_09566b70");
extern const char sRESULTREQUESTERROR[] __asm__("s_09566b84");
extern const char sRESULTREQUESTBUSY[] __asm__("s_09566b9c");
extern const char sUnbekannt[] __asm__("s_09566bb0");
extern const char sProcessEventNavDevCtrlResultTypeId[] __asm__("s_09566bc0");
extern const char sErrorResponseOrAttributeFromNavDevCtrlFailed[] __asm__("s_09566c04");
extern const char sProcessEventNavDevCtrlRepeatTheLastAclineCommand[] __asm__("s_09566c40");
extern const char sProcessEventNavDevCtrlAclineCommandIsAcceptedByTheNavi[] __asm__("s_09566c8c");
extern const char sProcessEventNavDevCtrlAclineCommandIsAcceptedByTheNaviRepe[] __asm__("s_09566ce4");
extern const char sErrorUPDIDRGRouteGuidanceState[] __asm__("s_09566d4c");
extern const char sUPDIDRGRouteGuidanceStateRouteGuidanceNotPossible[] __asm__("s_09566d78");
extern const char sUPDIDRGRouteGuidanceStateTriggerVoiceOutputRouteNotPossibl[] __asm__("s_09566dc8");
extern const char sRG67[] __asm__("s_09566e24");
extern const char sErrorUPDIDRGTimeToNextDestinationEx[] __asm__("s_09566e2c");
extern const char sErrorUPDIDResponseLIGetDetailsResult[] __asm__("s_09566e5c");
extern const char sErrorUPDIDRRDActive[] __asm__("s_09566e88");
extern const char sUpdateRRDActive[] __asm__("s_09566ea4");
extern const char sErrorUPDIDRGBlockActive[] __asm__("s_09566ed0");
extern const char sSetRgBlockActive[] __asm__("s_09566ef0");
extern const char sErrorUPDIDResponseLIGetLocationDescriptionTransformResult[] __asm__("s_09566f1c");
extern const char sErrorUPDIDResponseLIGetLocationDescriptionTransformResultN[] __asm__("s_09566f5c");
extern const char sResponseLiGetLocationDescriptionTransformResult[] __asm__("s_09566fb0");
extern const char sLocation[] __asm__("s_09566ff8");
extern const char sErrorUPDIDETCTestCommand[] __asm__("s_09567000");
extern const char sErrorUPDIDETCTestStartPosition[] __asm__("s_09567020");
extern const char sErrorUPDIDETCTestRoute[] __asm__("s_09567044");
extern const char sErrorUPDIDRGNextManeuverDescriptorKombiDisplay[] __asm__("s_09567060");
extern const char sRGNextManeuverDescriptorKombiDisplayRouteOptionsChangedHan[] __asm__("s_09567094");
extern const char sRGNextManeuverDescriptorKombiDisplayReplaceNoSymbolWithNoI[] __asm__("s_095670f0");
extern const char sHexByte[] __asm__("s_09567148");
extern const char sRGNextManeuverDescriptorKombiDisplay[] __asm__("s_09567150");
extern const char sErrorUPDIDAFARequestAudio[] __asm__("s_09567190");
extern const char sAFARequestAudio[] __asm__("s_095671b0");
extern const char sErrorUPDIDLANGAvailableLangSpeaker[] __asm__("s_095671dc");
extern const char sErrorUPDIDLANGCurrentSpeakerId[] __asm__("s_09567204");
extern const char sErrorUPDIDRGManeuverDescriptionList[] __asm__("s_09567228");
extern const char sErrorUPDIDLANGLoadProgress[] __asm__("s_09567254");
extern const char sUpdateEtcLanguageLoadProgress[] __asm__("s_09567274");
extern const char sUpdateEtcLanguageLoadStatus[] __asm__("s_095672b0");
extern const char sErrorUPDIDRT2Route[] __asm__("s_095672e8");
extern const char sUPDIDRT2RouteSize[] __asm__("s_09567300");
extern const char sErrorUPDIDRT2Previous[] __asm__("s_09567330");
extern const char sUPDIDRT2PreviousSize[] __asm__("s_0956734c");
extern const char sErrorUPDIDRGRerouteInformation[] __asm__("s_09567380");
extern const char sUPDIDRGRerouteInformation[] __asm__("s_095673ac");
extern const char sErrorUPDIDRT2Blocks[] __asm__("s_095673e4");
extern const char sUPDIDRT2BlocksSize[] __asm__("s_09567404");
extern const char sErrorUPDIDResponseETCCountryAbbreviationResult[] __asm__("s_09567438");
extern const char sUPDIDResponseETCCountryAbbreviationResultAbbreviation[] __asm__("s_0956746c");
extern const char sErrorUPDIDResponseLITryBestMatchResult[] __asm__("s_095674c0");
extern const char sUPDIDResponseLITryBestMatchResult[] __asm__("s_095674ec");
extern const char sLocationDescriptorStates[] __asm__("s_09567528");
extern const char sState[] __asm__("s_09567544");

enum {
    ResponseLiGetDetailsResult = 0x80000003,
    ResponseEtcCountryAbbreviationResult = 0x80000005,
    ResponseLiTransformResult = 0x8000000a,
    ResponseAclineResult = 0x80000010,
    ResponseLiTryBestMatchResult = 0x8000001a,
    UpdateRgGuidanceState = 0xc0000000,
    UpdateAfaRequestAudio = 0xc0000009,
    UpdateRgBlockActive = 0xc000000e,
    UpdateLangLoadProgress = 0xc000001e,
    UpdateLangLoadState = 0xc000001f,
    UpdateRrdActive = 0xc0000022,
    UpdateRrdCalculated = 0xc0000023,
    UpdateEtcTestCommand = 0xc0000027,
    UpdateEtcTestStartPosition = 0xc0000028,
    UpdateEtcTestRoute = 0xc0000029,
    UpdateLangCurrentSpeaker = 0xc000002a,
    UpdateRgRerouteInformation = 0xc0000030,
    UpdateRgManeuverDescriptor = 0xc0000031,
    UpdateRt2Route = 0xc0000034,
    UpdateRt2Blocks = 0xc0000036,
    UpdateLangAvailableSpeakers = 0xc000003a,
    UpdateRt2Previous = 0xc000003c,
    UpdateRgTimeToDestination = 0xc0000043,
    UpdateRgManeuverList = 0xc0000045
};

void CSPHNavAudiNG3Impl::processEventNavDevCtrl(const CNavAppEvent &event)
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
        trace.debug(sProcessEventNavDevCtrlResultTypeId, name.c_str(), event.m_id);
    int isNotDataOk = result != eResultDataOk;
    int isNotOk = result != eResultOk;
    if (isNotDataOk & isNotOk) {
        if (trace.isEnabled(2))
            trace.critical(sErrorResponseOrAttributeFromNavDevCtrlFailed);
        if (result == eResultRequestBusy && event.m_id == 30 && m_aclineQueue.count() != 0) {
            if (trace.isEnabled(64))
                trace.debug(sProcessEventNavDevCtrlRepeatTheLastAclineCommand);
            m_isAclineBusy = 1;
            m_aclineTimer.start(5000, 1);
        }
        return;
    }
    int status;
    switch (event.m_id) {
    case ResponseAclineResult:
        if (m_aclineQueue.count() != 0) {
            if (!m_isAclineBusy || !m_aclineTimer.isRunning()) {
                if (trace.isEnabled(64))
                    trace.debug(sProcessEventNavDevCtrlAclineCommandIsAcceptedByTheNavi, m_aclineQueue.at(0).c_str());
                m_aclineQueue.remove(0, 0);
                sendAclineFromQueue();
            } else {
                if (trace.isEnabled(64))
                    trace.debug(sProcessEventNavDevCtrlAclineCommandIsAcceptedByTheNaviRepe);
            }
        } else {
            if (m_aclineTimer.isRunning()) {
                m_isAclineBusy = 0;
                m_aclineTimer.stop();
            }
        }
        break;
    case UpdateRgGuidanceState: {
        CHBTrace trace(&traceGuidance);
        int state = m_voice->guidanceState(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDRGRouteGuidanceState);
            break;
        }
        if (state == 4) {
            if (trace.isEnabled(64))
                trace.debug(sUPDIDRGRouteGuidanceStateRouteGuidanceNotPossible);
            if (trace.isEnabled(64))
                trace.debug(sUPDIDRGRouteGuidanceStateTriggerVoiceOutputRouteNotPossibl);
            m_voice->trigger(CHBString(sRG67), 5);
            cancelRouteCalculation();
        }
        break;
    }
    case UpdateRgTimeToDestination: {
        CHBTrace trace(&traceGuidance);
        m_timeToDestination = m_voice->timeToDestination(status) / 1000;
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDRGTimeToNextDestinationEx);
            break;
        }
        if (requestTimeUpdate(m_isTimeSent))
            sendTimeToNextDestination();
        break;
    }
    case ResponseLiGetDetailsResult: {
        CHBTrace trace(&traceDetails);
        const CLocation &location = m_voice->details(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDResponseLIGetDetailsResult);
            break;
        }
        CHBString town;
        location.town(town);
        m_speller->m_language = location;
        m_speller->m_detailsLocation = location;
        m_speller->m_town = town;
        if (location.has(124)) {
            CLocationElement element;
            m_speller->m_hasGeoPosition = 1;
            location.find(124, element);
            m_speller->m_geoPosition = element;
        } else {
            m_speller->m_hasGeoPosition = 0;
        }
        if (location.has(121)) {
            CLocationElement element;
            m_speller->m_hasInternalData = 1;
            location.find(121, element);
            m_speller->m_internalData = element;
        } else {
            m_speller->m_hasInternalData = 0;
        }
        m_speller->onDetails();
        break;
    }
    case UpdateRrdActive: {
        CHBTrace trace(&traceRrd);
        m_poiNotifier.startQueuedRequest(m_voice->isRrdActive(status));
        if (trace.isEnabled(8)) {
            int isActive = m_voice->isRrdActive(status);
            if (status != 2) {
                if (trace.isEnabled(2))
                    trace.critical(sErrorUPDIDRRDActive);
            } else {
                if (trace.isEnabled(64))
                    trace.debug(sUpdateRRDActive, isActive);
            }
        }
        break;
    }
    case UpdateRrdCalculated:
        m_poiNotifier.updateCalculatedInfo();
        break;
    case UpdateRgBlockActive: {
        CHBTrace trace(&traceGuidance);
        int isActive = m_voice->isBlockActive(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDRGBlockActive);
            break;
        }
        if (trace.isEnabled(64))
            trace.debug(sSetRgBlockActive, isActive);
        setRgBlockActive(isActive);
        break;
    }
    case ResponseLiTransformResult: {
        CHBTrace trace(&traceState);
        CLocation location(m_voice->details(status));
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDResponseLIGetLocationDescriptionTransformResult);
            break;
        }
        CHBString abbreviation;
        CHBString country;
        int hasCountry = location.country(country);
        int hasAbbreviation = location.countryAbbreviation(abbreviation);
        m_speller->m_isAbbreviationMissing = 0;
        if (!hasCountry || country.isEmpty()) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDResponseLIGetLocationDescriptionTransformResultN);
            m_speller->m_isAbbreviationMissing = 1;
        } else if ((!hasAbbreviation || abbreviation.isEmpty()) && country == m_speller->m_country) {
            location.insert((unsigned short)location.indexOf(1) + 1, 263, m_speller->m_countryAbbreviation);
            m_speller->m_isAbbreviationMissing = 1;
        }
        m_speller->m_country = country;
        if (trace.isEnabled(64))
            trace.debug(sResponseLiGetLocationDescriptionTransformResult);
        if (trace.isEnabled(64))
            trace.debug(sLocation, location.toString().c_str());
        m_speller->m_transformedLocation = location;
        m_speller->m_language = location;
        m_speller->onLocationTransformed();
        break;
    }
    case UpdateEtcTestCommand: {
        CHBTrace trace(&traceState);
        const int &command = m_voice->testCommand(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDETCTestCommand);
            break;
        }
        onETC_TestCommandUpdate(command, status);
        break;
    }
    case UpdateEtcTestStartPosition: {
        CHBTrace trace(&traceState);
        status = m_voice->testPositionStatus();
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDETCTestStartPosition);
            break;
        }
        break;
    }
    case UpdateEtcTestRoute: {
        CHBTrace trace(&traceState);
        const CNavTestRoute &route = m_voice->testRoute(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDETCTestRoute);
            break;
        }
        onTestRoute(route, status);
        break;
    }
    case UpdateRgManeuverDescriptor: {
        CHBTrace trace(&traceManeuver);
        const CNavByteArray &descriptor = m_voice->maneuverDescriptor(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDRGNextManeuverDescriptorKombiDisplay);
            break;
        }
        CNavByteList bytes;
        const unsigned char *data = descriptor.data();
        for (unsigned int i = 0; i < descriptor.size(); i++)
            bytes.append(data[i]);
        if ((m_routeOptionsState >> 1 & 1)) {
            if (trace.isEnabled(64))
                trace.debug(sRGNextManeuverDescriptorKombiDisplayRouteOptionsChangedHan);
            m_routeOptionsState &= ~2;
            if (bytes.count() == 0 && m_isRgActive) {
                if (trace.isEnabled(64))
                    trace.debug(sRGNextManeuverDescriptorKombiDisplayReplaceNoSymbolWithNoI);
                bytes.append(1);
            }
        }
        if (trace.isEnabled(8)) {
            CHBString text;
            CHBString value;
            for (int i = 0; i < bytes.count(); i++) {
                value.format(sHexByte, bytes.at(i));
                text.append(value);
            }
            if (trace.isEnabled(64))
                trace.debug(sRGNextManeuverDescriptorKombiDisplay, text.c_str());
        }
        updateRgiString(bytes);
        break;
    }
    case UpdateAfaRequestAudio: {
        CHBTrace trace(&traceAudio);
        int request = m_voice->audioRequest(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDAFARequestAudio);
            break;
        }
        if (trace.isEnabled(64))
            trace.debug(sAFARequestAudio, request);
        requestAudio(request);
        break;
    }
    case UpdateLangAvailableSpeakers: {
        CHBTrace trace(&traceLanguage);
        const CNavSpeakerList &speakers = m_voice->speakers(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDLANGAvailableLangSpeaker);
            break;
        }
        m_language.setAvailableNavLanguages(speakers);
        break;
    }
    case UpdateLangCurrentSpeaker: {
        CHBTrace trace(&traceLanguage);
        unsigned char speakerId = m_voice->speakerId(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDLANGCurrentSpeakerId);
            break;
        }
        m_language.setCurrentSpeaker(speakerId);
        break;
    }
    case UpdateRgManeuverList: {
        CHBTrace trace(&traceLanguage);
        const CNavManeuvers &maneuvers = m_voice->maneuvers(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDRGManeuverDescriptionList);
            break;
        }
        sendManeuverList(maneuvers);
        break;
    }
    case UpdateLangLoadProgress: {
        CHBTrace trace(&traceLanguage);
        int progress = m_voice->languageLoadProgress(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDLANGLoadProgress);
            break;
        }
        if (trace.isEnabled(64))
            trace.debug(sUpdateEtcLanguageLoadProgress, progress);
        updateLanguageLoadProgress(progress);
        break;
    }
    case UpdateLangLoadState: {
        CHBTrace trace(&traceLanguage);
        int state = m_voice->languageLoadState(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDLANGCurrentSpeakerId);
            break;
        }
        if (trace.isEnabled(64))
            trace.debug(sUpdateEtcLanguageLoadStatus, state);
        updateLanguageLoadState(state);
        break;
    }
    case UpdateRt2Route: {
        CHBTrace trace(&traceCalculatedRoute);
        const CRouteCostList &route = m_voice->calculatedRoute(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDRT2Route);
            break;
        }
        if (trace.isEnabled(64))
            trace.debug(sUPDIDRT2RouteSize, route.count());
        onRouteUpdate(route);
        break;
    }
    case UpdateRt2Previous: {
        CHBTrace trace(&traceCalculatedRoute);
        const CRouteCostList &route = m_voice->previousRoute(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDRT2Previous);
            break;
        }
        if (trace.isEnabled(64))
            trace.debug(sUPDIDRT2PreviousSize, route.count());
        m_changedCosts = route;
        m_isCostDistanceChanged = 1;
        checkRCCI();
        break;
    }
    case UpdateRgRerouteInformation: {
        CHBTrace trace(&traceRouteList);
        const CRouteCostChangeInfo &information = m_voice->rerouteInformation(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDRGRerouteInformation);
            break;
        }
        if (trace.isEnabled(64))
            trace.debug(sUPDIDRGRerouteInformation, information.toString().c_str());
        m_costDistance = information;
        m_isCostListChanged = 1;
        m_isCostPositionChanged = 0;
        m_isCostDistanceChanged = 0;
        checkRCCI();
        break;
    }
    case UpdateRt2Blocks: {
        CHBTrace trace(&traceBlocks);
        const CRouteBlocks &blocks = m_voice->blocks(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDRT2Blocks);
            break;
        }
        if (trace.isEnabled(64))
            trace.debug(sUPDIDRT2BlocksSize, blocks.m_count);
        break;
    }
    case ResponseEtcCountryAbbreviationResult: {
        CHBTrace trace(&traceLanguage);
        int responseStatus = m_voice->responseStatus();
        int countryCode = m_voice->countryCode();
        status = m_voice->abbreviationStatus();
        const CHBString &abbreviation = m_voice->abbreviation();
        if (!isStatusValid(status) && responseStatus != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDResponseETCCountryAbbreviationResult);
            break;
        }
        if (trace.isEnabled(64))
            trace.debug(sUPDIDResponseETCCountryAbbreviationResultAbbreviation, abbreviation.c_str());
        m_speller->m_requestedAbbreviation = abbreviation;
        m_speller->m_countryCode = countryCode;
        m_speller->m_countryAbbreviation = abbreviation;
        CLocation location(m_speller->m_transformedLocation);
        location.insert((unsigned short)location.indexOf(1) + 1, 263, abbreviation);
        m_speller->m_transformedLocation = location;
        m_speller->onAbbreviation();
        break;
    }
    case ResponseLiTryBestMatchResult: {
        CHBTrace trace(&traceState);
        int responseStatus = m_voice->responseStatus();
        int locationStatus = m_voice->matchLocationStatus();
        unsigned char cardId = m_voice->matchCardId();
        int cardStatus = m_voice->matchCardStatus();
        const CLocation &location = m_voice->matchLocation();
        int statesStatus = m_voice->matchStatesStatus();
        const CNavByteArray &states = m_voice->matchStates();
        if (!isStatusValid(responseStatus) || !isStatusValid(locationStatus) || !isStatusValid(cardStatus) || !isStatusValid(statesStatus)) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUPDIDResponseLITryBestMatchResult);
            break;
        }
        if (trace.isEnabled(8)) {
            if (trace.isEnabled(64))
                trace.debug(sUPDIDResponseLITryBestMatchResult);
            if (trace.isEnabled(64))
                trace.debug(sLocation, location.toString().c_str());
            if (trace.isEnabled(64))
                trace.debug(sLocationDescriptorStates);
            for (unsigned char i = 0; i < states.count(); i++) {
                if (trace.isEnabled(64))
                    trace.debug(sState, states[i]);
            }
        }
        CNavMatchResult match;
        location.describe(match.m_location);
        match.m_states = states;
        responseLiTryBestMatch(cardId, match);
        break;
    }
    }
}
