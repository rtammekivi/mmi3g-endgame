/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN12CNavPositionC1Ev=0x0833c870 _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN13CNavValueListC1Ev=0x08141658 _ZN13CNavValueListD1Ev=0x08100ca8  */
#include "LiPoiAh.h"

extern const char sRequestPOI_EnterByCurrentLDWithUpdatedGeoPos[] __asm__("s_09577cf4");
extern const char sRequestPOI_EnterByTopPoi[] __asm__("s_09577d74");
extern const char sRadius[] __asm__("s_09577d98");
extern const char sSpecialFunction[] __asm__("s_09577da0");
extern const char sImportantPois[] __asm__("s_09577db4");
extern const char sRequestPOI_EnterByLDOrSurroundingStartedByCategory[] __asm__("s_09577dd0");
extern const char sPoiCategory[] __asm__("s_09577e10");
extern const char sRequestPOI_EnterByLDOrSurrounding[] __asm__("s_09577e24");
extern const char sMainCategory[] __asm__("s_09577e54");
extern const char sOriginalName[] __asm__("s_09577e68");
extern const char sName[] __asm__("s_09577e7c");
extern const char sCountryTownMissing[] __asm__("s_09577e84");
extern const char sNameValueMissing[] __asm__("s_09577edc");
extern const char sNameTypeMissing[] __asm__("s_09577f2c");
extern const char sCategoryValueMissing[] __asm__("s_09577f78");
extern const char sCategoryTypeMissing[] __asm__("s_09577fcc");
extern const char sEmpty[] __asm__("s_095775bc");


void LiPoiAh::requestPOI_EnterByCurrentLDWithUpdatedGeoPos()
{
    CHBTrace trace(&traceLiPoiAh);
    if (trace.isEnabled(64))
        trace.debug(sRequestPOI_EnterByCurrentLDWithUpdatedGeoPos);
    CNavLocation location;
    CNavPosition position;
    int state;
    location = m_proxy->getPOI_CurrentLD(state);
    if (state == NAV_STATE_VALID) {
        location.remove(NAV_LD_POI_GEO_POS);
        m_ctrl->m_vehiclePosition.getPosition(position);
        location.insert(0, NAV_LD_POI_GEO_POS, position.getCoordinates());
        m_proxy->requestPOI_EnterByLD(m_ctrl->navListener(), location);
    }
}

void LiPoiAh::requestPOI_EnterByTopPoi(const CNavLocation &location, const CNavLocation &)
{
    CHBTrace trace(&traceLiPoiAh);
    if (trace.isEnabled(64))
        trace.debug(sRequestPOI_EnterByTopPoi);
    CNavGeoPos position;
    if (location.size() == 1 && location.get(NAV_LD_GEO_POS, position)) {
        if (position.getLongitude() == 0 && position.getLatitude() == 0) {
            CNavPosition current;
            m_ctrl->m_vehiclePosition.getPosition(current);
            position.setLongitude(current.getCoordinates().getLongitude());
            position.setLatitude(current.getCoordinates().getLatitude());
            if (m_fsm)
                m_fsm->m_positionReplaced = 1;
        }
        CNavLocation poi;
        poi.set(NAV_LD_POI_GEO_POS, position);
        poi.set(NAV_LD_RADIUS, sRadius);
        poi.addCriterion(sSpecialFunction);
        poi.addValue(sImportantPois);
        poi.addCriterion(sSpecialFunction);
        poi.addValue(sEmpty);
        m_proxy->requestPOI_EnterByLD(m_ctrl->navListener(), poi);
    }
}

void LiPoiAh::requestPOI_EnterByLDOrSurroundingStartedByCategory(const CNavLocation &location, const CNavLocation &)
{
    CHBTrace trace(&traceLiPoiAh);
    if (trace.isEnabled(64))
        trace.debug(sRequestPOI_EnterByLDOrSurroundingStartedByCategory);
    CNavGeoPos position;
    CNavLocation filter;
    filter.addCriterion(sPoiCategory);
    if (location.size() == 1 && location.get(NAV_LD_GEO_POS, position)) {
        CNavLocation poi;
        poi.set(NAV_LD_GEO_POS, position);
        poi.addCriterion(sPoiCategory);
        poi.addValue(sEmpty);
        m_proxy->requestPOI_EnterByLD(m_ctrl->navListener(), poi);
    } else {
        m_proxy->requestPOI_EnterBySurrounding(m_ctrl->navListener(), location, filter);
    }
}

void LiPoiAh::requestPOI_EnterByLDOrSurrounding(const CNavLocation &location, const CNavLocation &)
{
    CHBTrace trace(&traceLiPoiAh);
    if (trace.isEnabled(64))
        trace.debug(sRequestPOI_EnterByLDOrSurrounding);
    CNavGeoPos position;
    if (location.size() == 1 && location.get(NAV_LD_GEO_POS, position)) {
        if (position.getLongitude() == 0 && position.getLatitude() == 0) {
            CNavPosition current;
            m_ctrl->m_vehiclePosition.getPosition(current);
            position.setLongitude(current.getCoordinates().getLongitude());
            position.setLatitude(current.getCoordinates().getLatitude());
            if (m_fsm)
                m_fsm->m_positionReplaced = 1;
        }
        CNavLocation poi;
        poi.set(NAV_LD_POI_GEO_POS, position);
        poi.set(NAV_LD_RADIUS, sRadius);
        poi.addCriterion(sMainCategory);
        poi.addValue(sEmpty);
        m_proxy->requestPOI_EnterByLD(m_ctrl->navListener(), poi);
    } else {
        CNavLocation filter;
        m_proxy->requestPOI_EnterBySurrounding(m_ctrl->navListener(), location, filter);
    }
}

void LiPoiAh::requestPOI_EnterByLDForChildByStartCrit(const CHBString &startCriterion, const CNavLocation &location)
{
    CHBTrace trace(&traceLiPoiAh);
    CHBString country;
    CHBString town;
    CHBString detail;
    location.getCountry(country);
    location.getTown(town);
    int hasDetail = location.hasDetail(NAV_LD_TOWN);
    if (hasDetail)
        location.getDetail(NAV_LD_TOWN, detail);
    if (location.containsId(NAV_LD_CRITERION)) {
        int categoryType = location.indexOf(NAV_LD_CRITERION);
        if (parseSelectionCriterion(location.at(categoryType).getValue()) == 2) {
            int categoryValue = location.indexOf(NAV_LD_VALUE);
            if (categoryValue > categoryType) {
                int nameType = location.indexOf(categoryValue + 1, NAV_LD_CRITERION);
                if (nameType > categoryValue && parseSelectionCriterion(location.at(nameType).getValue()) == 1) {
                    int nameValue = location.indexOf(nameType + 1, NAV_LD_VALUE);
                    if (nameValue > nameType) {
                        CNavLocation poi;
                        CHBString name = location.at(nameValue).getValue();
                        if (!country.isEmpty()) {
                            while (0) {}
                            if (town.isEmpty()) {
                                poi.setCountry(country);
                                poi.addCriterion(sOriginalName);
                                poi.addValue(name);
                                poi.addCriterion(startCriterion);
                                poi.addValue(sEmpty);
                            } else if (!town.isEmpty()) {
                                poi.setCountry(country);
                                poi.setTown(town);
                                if (hasDetail)
                                    poi.set(NAV_LD_DETAIL, detail);
                                poi.addCriterion(sName);
                                poi.addValue(name);
                                poi.addCriterion(startCriterion);
                                poi.addValue(sEmpty);
                            }
                        } else if (trace.isEnabled(2)) {
                            trace.critical(sCountryTownMissing);
                        }
                        m_proxy->requestPOI_EnterByLD(m_ctrl->navListener(), poi);
                    } else if (trace.isEnabled(2)) {
                        trace.critical(sNameValueMissing);
                    }
                } else if (trace.isEnabled(2)) {
                    trace.critical(sNameTypeMissing);
                }
            } else if (trace.isEnabled(2)) {
                trace.critical(sCategoryValueMissing);
            }
        } else if (trace.isEnabled(2)) {
            trace.critical(sCategoryTypeMissing);
        }
    } else if (trace.isEnabled(2)) {
        trace.critical(sCategoryTypeMissing);
    }
}
