/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN12CNavPositionC1Ev=0x0833c870 _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN7CHBListI9CHBStringEC1Ev=0x080642b0 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN12CNavPositionD1Ev=0x0834043a _ZN14CSPHNavSDSCtrl12processEventERK26CSGNavSdsNotificationEvent=0x085998cc */
#include "CSGNavEvents.h"
#include "CSGNavProxies.h"
#include "CSPHNavPresCtrl.h"
#include "CSPHNavSDSCtrl.h"
#include "navLocationFilters.h"

extern const CHBTraceInfo traceSdsEvents __asm__("d_09ce13a8");
extern const char sResultOk[] __asm__("s_09575104");
extern const char sResultInvalid[] __asm__("s_09575110");
extern const char sResultDataOk[] __asm__("s_09575120");
extern const char sResultDataInvalid[] __asm__("s_09575130");
extern const char sResultRequestError[] __asm__("s_09575144");
extern const char sResultRequestBusy[] __asm__("s_0957515c");
extern const char sUnknownResult[] __asm__("s_095753f4");
extern const char sEmpty[] __asm__("s_09574f1c");
extern const char sProcessEvent[] __asm__("s_095757dc");
extern const char sEventFailed[] __asm__("s_0957581c");
extern const char sFileError[] __asm__("s_09575860");
extern const char sSetSdsCallStatus[] __asm__("s_095758a0");
extern const char sFileFromDbId[] __asm__("s_095758c8");
extern const char sScl[] __asm__("s_09575090");
extern const char sSct[] __asm__("s_09575094");
extern const char sTef[] __asm__("s_09575098");
extern const char sSml[] __asm__("s_0957509c");
extern const char sPscl[] __asm__("s_095750c8");
extern const char sOscl[] __asm__("s_095750d0");
extern const char sTypeScl[] __asm__("s_0957591c");
extern const char sTypeTef[] __asm__("s_0957592c");
extern const char sTypeSml[] __asm__("s_0957593c");
extern const char sTypeSct[] __asm__("s_0957594c");
extern const char sTypeUnknown[] __asm__("s_0957595c");
extern const char sStatusAvailable[] __asm__("s_09575974");
extern const char sStatusProviding[] __asm__("s_0957598c");
extern const char sSetCallStatus[] __asm__("s_095759b0");
extern const char sFileStatus[] __asm__("s_095759d8");
extern const char sFileInfoError[] __asm__("s_09575a58");
extern const char sOsct[] __asm__("s_09575a94");
extern const char sPsct[] __asm__("s_09575a9c");
extern const char sFileInfo[] __asm__("s_09575aa4");
extern const char sFileTypeList[] __asm__("s_09575ad0");
extern const char sFileTypeEntry[] __asm__("s_09575af0");
extern const char sLanguageList[] __asm__("s_09575af8");
extern const char sLanguageEntry[] __asm__("s_09575b18");
extern const char sFileSize[] __asm__("s_09575b24");
extern const char sCallResultError[] __asm__("s_09575b34");
extern const char sNaviBusy[] __asm__("s_09575b64");
extern const char sNaviError[] __asm__("s_09575b78");
extern const char sNaviNoDvd[] __asm__("s_09575b8c");
extern const char sNaviOk[] __asm__("s_09575ba0");
extern const char sNaviTimeout[] __asm__("s_09575bb0");
extern const char sNoMatching[] __asm__("s_09575bc4");
extern const char sCallResult[] __asm__("s_09575bd0");
extern const char sNotification[] __asm__("s_09575c04");
extern const char sSetDestinationError[] __asm__("s_09575c4c");
extern const char sAddGeoPos[] __asm__("s_09575c8c");
extern const char sCurrentLDState[] __asm__("s_09575ce8");
extern const char sSetDestination[] __asm__("s_09575d1c");
extern const char sNoNavId[] __asm__("s_09575d80");
extern const char sNoGeoPos[] __asm__("s_09575db0");
extern const char sSetPoiAttribute[] __asm__("s_09575de0");
extern const char sPoiAttributeError[] __asm__("s_09575e0c");
extern const char sItemCheck[] __asm__("s_09575e4c");
extern const char sStopoverError[] __asm__("s_09575e90");
extern const char sStopover[] __asm__("s_09575ec4");
extern const char sEnterApplication[] __asm__("s_09575f58");
extern const char sCurrentLDError[] __asm__("s_09575f9c");
extern const char sCurrentLD[] __asm__("s_09575fc8");
extern const char sLocationReached[] __asm__("s_09575ff0");
extern const char sGetDestination[] __asm__("s_0957600c");
extern const char sGetDestinationError[] __asm__("s_0957604c");
extern const char sDestination[] __asm__("s_0957608c");
extern const char sGetFile[] __asm__("s_0957610c");
extern const char sUnknownEvent[] __asm__("s_09576144");

void CSPHNavSDSCtrl::processEvent(const CSGNavSdsNotificationEvent &event)
{
    int type = event.m_resultType;
    CHBString text;
    CHBTrace trace(&traceSdsEvents);
    switch (type) {
    case NAV_RESULT_OK: text = CHBString(sResultOk); break;
    case NAV_RESULT_INVALID: text = CHBString(sResultInvalid); break;
    case NAV_RESULT_DATA_OK: text = CHBString(sResultDataOk); break;
    case NAV_RESULT_DATA_INVALID: text = CHBString(sResultDataInvalid); break;
    case NAV_RESULT_REQUEST_ERROR: text = CHBString(sResultRequestError); break;
    case NAV_RESULT_REQUEST_BUSY: text = CHBString(sResultRequestBusy); break;
    default: text.format(sUnknownResult, type); break;
    }
    if (trace.isEnabled(64))
        trace.debug(sProcessEvent, text.c_str(), event.m_id);
    if (isFailedResult(type)) {
        if (trace.isEnabled(2))
            trace.critical(sEventFailed);
        return;
    }
    int state;
    switch (event.m_id) {
    case 0x80000001: {
        const CHBString &fileName = m_proxy->getFileName(state);
        int sizeState;
        const int &fileSize = m_proxy->getFileSize(sizeState);
        if (state != NAV_STATE_VALID || sizeState != NAV_STATE_VALID) {
            if (trace.isEnabled(2))
                trace.critical(sFileError);
            return;
        }
        if (trace.isEnabled(64))
            trace.debug(sSetSdsCallStatus, m_operable);
        if (trace.isEnabled(64))
            trace.debug(sFileFromDbId, fileName.c_str(), fileSize);
        m_ctrl->updateSdsCallStatus(m_operable);
        m_ctrl->responseSdsFileFromDBIDGetResult(fileName, fileSize);
        break;
    }
    case 0x80000000: {
        const CHBString &fileName = m_proxy->getFileName(state);
        int typeState;
        const CHBString &type = m_proxy->getFileType(typeState);
        int statusState;
        const int &status = m_proxy->getFileStatus(statusState);
        if (state != NAV_STATE_VALID || typeState != NAV_STATE_VALID || statusState != NAV_STATE_VALID) {
            if (trace.isEnabled(2))
                trace.critical(sFileError);
            return;
        }
        CHBString typeText;
        int fileType;
        if (type.end() != type.find(CHBString(sScl))) {
            typeText = sTypeScl;
            fileType = 0;
        } else if (type.end() != type.find(CHBString(sTef))) {
            typeText = sTypeTef;
            fileType = 3;
        } else if (type.end() != type.find(CHBString(sSml))) {
            typeText = sTypeSml;
            fileType = 2;
        } else if (type.end() != type.find(CHBString(sSct))) {
            typeText = sTypeSct;
            fileType = 1;
        } else {
            typeText = sTypeUnknown;
            fileType = 4;
        }
        CHBString statusText;
        int fileStatus = 1;
        switch (status) {
        case 0:
            statusText = sStatusAvailable;
            fileStatus = 0;
            break;
        case 1:
            statusText = sStatusProviding;
            fileStatus = 1;
            break;
        }
        if (trace.isEnabled(64))
            trace.debug(sSetCallStatus, m_operable);
        if (trace.isEnabled(64))
            trace.debug(sFileStatus, statusText.c_str(), typeText.c_str(), fileName.c_str(), m_220, m_format.c_str());
        m_ctrl->updateSdsCallStatus(m_operable);
        m_ctrl->responseSdsFileStatusResult(fileName, fileStatus, fileType, m_220);
        break;
    }
    case 0x80000005: {
        const CHBList<CHBString> &fileTypes = m_proxy->getFileTypes(state);
        int languagesState;
        const CHBList<CHBString> &languages = m_proxy->getLanguages(languagesState);
        int sizeState;
        const int &fileSize = m_proxy->getFileSize(sizeState);
        if (state != NAV_STATE_VALID || languagesState != NAV_STATE_VALID || sizeState != NAV_STATE_VALID) {
            if (trace.isEnabled(2))
                trace.critical(sFileInfoError);
            return;
        }
        CHBList<CHBString> types;
        for (int i = 0; i < fileTypes.count(); i++) {
            if (fileTypes[i].end() != fileTypes[i].find(CHBString(sOscl)))
                types.append(CHBString(sScl));
            else if (fileTypes[i].end() != fileTypes[i].find(CHBString(sPscl)))
                types.append(CHBString(sScl));
            else if (fileTypes[i].end() != fileTypes[i].find(CHBString(sOsct)))
                types.append(CHBString(sSct));
            else if (fileTypes[i].end() != fileTypes[i].find(CHBString(sPsct)))
                types.append(CHBString(sSct));
            else
                types.append(fileTypes[i]);
        }
        if (trace.isEnabled(8)) {
            if (trace.isEnabled(64))
                trace.debug(sSetCallStatus, m_operable);
            if (trace.isEnabled(64))
                trace.debug(sFileInfo);
            if (trace.isEnabled(64))
                trace.debug(sFileTypeList);
            for (int i = 0; i < fileTypes.count(); i++) {
                if (trace.isEnabled(64))
                    trace.debug(sFileTypeEntry, i, fileTypes[i].c_str());
            }
            if (trace.isEnabled(64))
                trace.debug(sLanguageList);
            for (int i = 0; i < languages.count(); i++) {
                if (trace.isEnabled(64))
                    trace.debug(sLanguageEntry, i, languages[i].c_str());
            }
            if (trace.isEnabled(64))
                trace.debug(sFileSize, fileSize);
        }
        m_ctrl->updateSdsCallStatus(m_operable);
        m_ctrl->responseSdsFileInfoResult(types, languages, fileSize);
        break;
    }
    case 0xc0000001: {
        int result = m_proxy->getCallResult(state);
        if (state != NAV_STATE_VALID) {
            if (trace.isEnabled(2))
                trace.critical(sCallResultError);
            return;
        }
        CHBString resultText;
        int status;
        switch (result) {
        case 0: resultText = sNaviBusy; status = 0; break;
        case 2: resultText = sNaviError; status = 1; break;
        case 4: resultText = sNaviNoDvd; status = 2; break;
        case 6: resultText = sNaviOk; status = 3; break;
        case 7: resultText = sNaviTimeout; status = 4; break;
        default: resultText = sNoMatching; status = 1; break;
        }
        if (trace.isEnabled(64))
            trace.debug(sCallResult, resultText.c_str());
        m_operable = status;
        break;
    }
    case 0xc0000002:
        if (trace.isEnabled(64))
            trace.debug(sNotification, m_operable);
        m_ctrl->updateSdsCallStatus(m_operable);
        break;
    case 0x80000003: {
        CNavLocation location;
        const CHBString &fileName = m_proxy->getFileName(state);
        int resultState;
        const int &result = m_proxy->getDestinationResult(resultState);
        int sizeState;
        int fileSize = m_proxy->getFileSize(sizeState);
        if (state != NAV_STATE_VALID || resultState != NAV_STATE_VALID || sizeState != NAV_STATE_VALID) {
            if (trace.isEnabled(2))
                trace.critical(sSetDestinationError);
            return;
        }
        int destinationSet = 2;
        switch (result) {
        case 0:
            destinationSet = 0;
            break;
        case 1:
            destinationSet = 2;
            break;
        case 2:
            destinationSet = 1;
            if (m_crossingPending && m_crossingRequested) {
                if (trace.isEnabled(64))
                    trace.debug(sAddGeoPos);
                m_location = m_proxy->getCurrentLD(state);
                if (state != NAV_STATE_VALID && trace.isEnabled(2))
                    trace.critical(sCurrentLDState);
                CNavPosition position;
                m_ctrl->m_vehiclePosition.getPosition(position);
                m_location.insert(0, NAV_LD_POI_GEO_POS, position.getCoordinates());
                m_proxy->requestSetCurrentLD(this, m_location, 1);
            }
            m_crossingPending = 0;
            m_crossingRequested = 0;
            break;
        case 3:
            destinationSet = 2;
            break;
        }
        if (trace.isEnabled(64))
            trace.debug(sSetDestination, fileName.c_str(), destinationSet, fileSize);
        m_ctrl->updateSdsCallStatus(m_operable);
        m_ctrl->responseSdsSetDestinationResult(fileName, destinationSet, fileSize);
        m_ctrl->setPoiSearchState(0, 1, 0, 1, 0);
        CNavLocation detail;
        if (m_details.getLocation().containsId(NAV_LD_NAV_ID)) {
            CNavLocationEntry entry;
            m_details.getLocation().get(NAV_LD_NAV_ID, entry);
            detail.set(entry);
            location.set(entry);
        } else if (m_details.getDetails().containsId(NAV_LD_NAV_ID)) {
            CNavLocationEntry entry;
            m_details.getDetails().get(NAV_LD_NAV_ID, entry);
            location.set(entry);
        } else if (trace.isEnabled(64)) {
            trace.debug(sNoNavId);
        }
        if (m_details.getLocation().containsId(NAV_LD_GEO_POS)) {
            CNavLocationEntry entry;
            m_details.getLocation().get(NAV_LD_GEO_POS, entry);
            location.set(entry);
        } else if (m_details.getDetails().containsId(NAV_LD_GEO_POS)) {
            CNavLocationEntry entry;
            m_details.getDetails().get(NAV_LD_GEO_POS, entry);
            location.set(entry);
        } else if (trace.isEnabled(64)) {
            trace.debug(sNoGeoPos);
        }
        CNavLocation origin;
        CNavLocation target(detail);
        m_ctrl->responseLiPoiResult(0, 1, CHBString(sEmpty), 1, origin, target, location);
        break;
    }
    case 0x80000006: {
        if (trace.isEnabled(64))
            trace.debug(sSetPoiAttribute);
        const int &itemCheck = m_proxy->getItemCheck(state);
        if (state != NAV_STATE_VALID) {
            if (trace.isEnabled(2))
                trace.critical(sPoiAttributeError);
            return;
        }
        if (trace.isEnabled(64))
            trace.debug(sItemCheck, itemCheck);
        m_ctrl->updateSdsCallStatus(m_operable);
        m_ctrl->responseSdsSetPoiAttributeResult(int(itemCheck));
        m_fsm->responsePoiAttribute();
        break;
    }
    case 0xc0000003: {
        m_stopoverStatus = m_proxy->getStopoverStatus(state);
        if (state != NAV_STATE_VALID) {
            if (trace.isEnabled(2))
                trace.critical(sStopoverError);
            return;
        }
        if (trace.isEnabled(64))
            trace.debug(sStopover, m_stopoverStatus.m_currentDestinationIndex, m_stopoverStatus.m_finalDestinationIndex, state);
        break;
    }
    case 0x80000007:
        if (trace.isEnabled(64))
            trace.debug(sEnterApplication);
        break;
    case 0xc0000005: {
        m_location = m_proxy->getCurrentLD(state);
        int guidanceState;
        const CNavLocationDetails &guidance = m_ctrl->m_liPoiProxy->getLI_LocationDetails(guidanceState);
        if (state != NAV_STATE_VALID) {
            if (trace.isEnabled(2))
                trace.critical(sCurrentLDError);
            return;
        }
        getCategoryOrder(m_location, m_220, m_format, m_poiShortcutPending);
        if (trace.isEnabled(64))
            trace.debug(sCurrentLD, m_location.toString().c_str());
        if (guidanceState == NAV_STATE_VALID && m_location == guidance.getDescription()) {
            if (trace.isEnabled(64))
                trace.debug(sLocationReached);
            m_fsm->responseLocation();
        }
        break;
    }
    case 0x80000002: {
        if (trace.isEnabled(64))
            trace.debug(sGetDestination);
        const CHBString &destinationValue = m_proxy->getDestinationValue(state);
        int typeState;
        const CHBString &destinationType = m_proxy->getDestinationType(typeState);
        int statusState;
        const int &status = m_proxy->getDestinationStatus(statusState);
        CHBString value;
        if (destinationValue.at(0) == '"' && destinationValue.at(destinationValue.length() - 1) == '"')
            value = destinationValue.mid(destinationValue.begin() + 1, destinationValue.length() - 2);
        else
            value = destinationValue;
        if (state != NAV_STATE_VALID || typeState != NAV_STATE_VALID || statusState != NAV_STATE_VALID) {
            if (trace.isEnabled(2))
                trace.critical(sGetDestinationError);
            m_ctrl->responseSdsGetDestinationResult(1, 3, CHBString(sEmpty), CHBString(sEmpty));
            return;
        }
        if (trace.isEnabled(64))
            trace.debug(sDestination, status, destinationType.c_str(), value.c_str());
        m_ctrl->responseSdsGetDestinationResult(3, int(status), destinationType, value);
        break;
    }
    case 0x80000009:
        if (trace.isEnabled(64))
            trace.debug(sGetFile);
        break;
    default:
        if (trace.isEnabled(2))
            trace.critical(sUnknownEvent);
        break;
    }
}
