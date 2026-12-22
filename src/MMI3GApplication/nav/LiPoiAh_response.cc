/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN12CNavPositionC1Ev=0x0833c870 _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN13CNavValueListC1Ev=0x08141658 _ZN13CNavValueListD1Ev=0x08100ca8 _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN19CHmiLocationDetailsC1Ev=0x085cfef0 _ZN19CHmiLocationDetailsD1Ev=0x0855e270 */
#include "LiPoiAh.h"

extern const char sResponseLIResultsAfterSetInput[] __asm__("s_09577858");
extern const char sResponsePOIResultsAfterSelectInput[] __asm__("s_09577920");
extern const char sResponseRequestValueList[] __asm__("s_09577950");
extern const char sResponseWithOrigDetail[] __asm__("s_09577b3c");
extern const char sWithOrigDetailNoNavID[] __asm__("s_09577b6c");
extern const char sWithOrigDetailNoGeoPos[] __asm__("s_09577ba8");
extern const char sWithOrigDetailInvalid[] __asm__("s_09577be4");
extern const char sResponseWithAdditionalInfo[] __asm__("s_09577c30");
extern const char sWithAdditionalInfoNoNavID[] __asm__("s_09577c6c");
extern const char sResponsePoiGetDetails[] __asm__("s_09578154");
extern const char sResponseTransform[] __asm__("s_0957817c");
extern const char sTransformNoGeoPos[] __asm__("s_095781b8");
extern const char sLocation[] __asm__("s_09578200");
extern const char sDetails[] __asm__("s_09578208");
extern const char sEmpty[] __asm__("s_095775bc");


void LiPoiAh::responseLIResultsAfterSetInput(const int &available)
{
    CHBTrace trace(&traceLiPoiAhResponse);
    if (trace.isEnabled(64))
        trace.debug(sResponseLIResultsAfterSetInput);
    if (available)
        onLiResultsAfterSetInput(0, 1, 0, 1);
    else
        onLiResultsAfterSetInput(1, 0, 1, 0);
}

void LiPoiAh::responsePOIResultsAfterSelectInput()
{
    CHBTrace trace(&traceLiPoiAhResponse);
    if (trace.isEnabled(64))
        trace.debug(sResponsePOIResultsAfterSelectInput);
    int state;
    int available = m_proxy->getPOI_Available(state);
    if (state == NAV_STATE_VALID) {
        if (available)
            onPoiResultsAfterSelectInput(0, 1, 0, 1);
        else
            onPoiResultsAfterSelectInput(0, 0, 0, 1);
    }
}

void LiPoiAh::responseRequestValueList(const LiPoiMode &mode)
{
    CHBTrace trace(&traceLiPoiAhResponse);
    if (trace.isEnabled(64))
        trace.debug(sResponseRequestValueList, (unsigned short)mode);
    if (mode == LIPOI_MODE_POI) {
        m_ctrl->responseLiResult(m_proxy->getPOI_Result());
        m_ctrl->setPoiListActive(1);
    }
}

void LiPoiAh::responseLiCurrentStateWithOrigDetail(const CNavLocation &detail, const CNavLocation &origin,
                                                   const CNavLocation &additionalInfo)
{
    CHBTrace trace(&traceLiPoiAhResponse);
    if (trace.isEnabled(64))
        trace.debug(sResponseWithOrigDetail);
    CNavLocation additional;
    CNavLocation current;
    int state;
    current = m_proxy->getLI_CurrentLD(state);
    if (state == NAV_STATE_VALID) {
        if (additionalInfo.containsId(NAV_LD_NAV_ID)) {
            CNavLocationEntry entry;
            additionalInfo.get(NAV_LD_NAV_ID, entry);
            additional.set(entry);
        } else if (detail.containsId(NAV_LD_NAV_ID)) {
            CNavLocationEntry entry;
            detail.get(NAV_LD_NAV_ID, entry);
            additional.set(entry);
        } else if (origin.containsId(NAV_LD_NAV_ID)) {
            CNavLocationEntry entry;
            origin.get(NAV_LD_NAV_ID, entry);
            additional.set(entry);
        } else if (current.containsId(NAV_LD_NAV_ID)) {
            CNavLocationEntry entry;
            current.get(NAV_LD_NAV_ID, entry);
            additional.set(entry);
        } else if (trace.isEnabled(64)) {
            trace.debug(sWithOrigDetailNoNavID);
        }
        if (additionalInfo.containsId(NAV_LD_GEO_POS)) {
            CNavLocationEntry entry;
            additionalInfo.get(NAV_LD_GEO_POS, entry);
            additional.set(entry);
        } else if (origin.containsId(NAV_LD_GEO_POS)) {
            CNavLocationEntry entry;
            origin.get(NAV_LD_GEO_POS, entry);
            additional.set(entry);
        } else if (current.containsId(NAV_LD_GEO_POS)) {
            CNavLocationEntry entry;
            current.get(NAV_LD_GEO_POS, entry);
            additional.set(entry);
        } else if (trace.isEnabled(64)) {
            trace.debug(sWithOrigDetailNoGeoPos);
        }
    } else if (trace.isEnabled(2)) {
        trace.critical(sWithOrigDetailInvalid);
    }
    CNavLocation location(detail);
    m_ctrl->responseLiPoiResult(0, 0, CHBString(sEmpty), 1, origin, location, additional);
}

void LiPoiAh::responseLiCurrentStateWithAdditionalInfoAndNavID(const CNavLocation &detail, const int &addNavID,
                                                               const CNavLocationEntry &navID, const CNavLocation &origin,
                                                               const int &addGeoPos, const CNavLocationEntry &geoPos)
{
    CHBTrace trace(&traceLiPoiAhResponse);
    if (trace.isEnabled(64))
        trace.debug(sResponseWithAdditionalInfo);
    CNavLocation location(detail);
    CNavLocation additional;
    if (addNavID && !detail.containsId(NAV_LD_NAV_ID))
        location.set(navID);
    if (addNavID && addGeoPos) {
        additional.set(navID);
        additional.set(geoPos);
    } else if (trace.isEnabled(64)) {
        trace.debug(sWithAdditionalInfoNoNavID);
    }
    CNavLocation result(location);
    m_ctrl->responseLiPoiResult(0, 0, CHBString(sEmpty), 1, origin, result, additional);
}

void LiPoiAh::responsePoiGetDetailsResult(const CNavLocation &location, const CNavLocation &details)
{
    CHBTrace trace(&traceLiPoiAhResponse);
    if (trace.isEnabled(64))
        trace.debug(sResponsePoiGetDetails);
    CNavLocation poi(location);
    CNavLocation poiDetails(details);
    CNavLocation description;
    CNavLocationDetails navDetails;
    CHmiLocationDetails result;
    completeLocation(poi, poiDetails);
    mergeLocationDetails(description, poiDetails);
    completeLocation(description, poiDetails);
    poiDetails.remove(NAV_LD_NAV_ID);
    navDetails.setLocation(poi);
    navDetails.setDetails(poiDetails);
    navDetails.setDescription(description);
    result = navDetails;
    m_ctrl->responsePoiGetDetailsResult(result);
}

void LiPoiAh::responseLiGetLocationDescriptionTransformResult(const CNavLocation &location, const int &hasPosition,
                                                              const CNavGeoPos &position, const CNavLocation &details)
{
    CHBTrace trace(&traceLiPoiAhResponse);
    if (trace.isEnabled(64))
        trace.debug(sResponseTransform);
    CNavLocation transformed(location);
    if (hasPosition) {
        int index = transformed.indexOf(NAV_LD_GEO_POS);
        if (index >= 0) {
            transformed.removeAt(index);
            transformed.insert(index, NAV_LD_GEO_POS, position);
        } else {
            if (trace.isEnabled(2))
                trace.critical(sTransformNoGeoPos);
            transformed.set(NAV_LD_GEO_POS, position);
        }
    }
    CHmiLocationDetails result;
    convertLocation(transformed, result.m_location);
    convertLocation(details, result.m_details);
    if (trace.isEnabled(64))
        trace.debug(sLocation, transformed.toString().c_str());
    if (trace.isEnabled(64))
        trace.debug(sDetails, details.toString().c_str());
    m_ctrl->responseLiTransformResult(result);
}
