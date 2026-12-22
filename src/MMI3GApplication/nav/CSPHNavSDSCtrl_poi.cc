/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN15CNavRouteRecordC1Ev=0x08569e24 _ZN15CNavRouteRecordD1Ev=0x08569dd8 _ZN7CHBListIlED2Ev=0x080728e0 _ZN7CHBListIlED1Ev=0x080728e0 _ZN17CNavCriterionListC1Ellllllllll=0x08598eb4 _ZN11CNavPoiAreaC1Ei=0x085984c0 _ZN13CNavPoiOptionC1Ev=0x08597438 _ZN13CNavPoiOptionD1Ev=0x0859746c _ZN19CNavPoiFilterOptionC1ERK13CNavPoiOption=0x085974dc _ZN19CNavPoiFilterOptionD1Ev=0x08597510 _ZN13CNavPoiFilterC1ERK7CHBListIlERK11CNavPoiAreaRK13CNavPoiOptionS9_S9_S9_S9_S9_S9_=0x08599190 _ZN13CNavPoiFilterD1Ev=0x08598e14 _ZN15CNavRouteRecordC1ERKS_=0x08577e08 */
#include "CNavPoiFilter.h"
#include "CSPHNavSDSCtrl.h"

extern const CHBTraceInfo traceSdsCtrl __asm__("d_09ce13b4");
extern const char sEmpty[] __asm__("s_09574f1c");
extern const char sPoiShortcutSet[] __asm__("s_09575618");
extern const char sFlughafen[] __asm__("s_09575664");
extern const char sAudiService[] __asm__("s_09575674");
extern const char sParkplatz[] __asm__("s_09575688");
extern const char sTankstelle[] __asm__("s_09575698");
extern const char sKrankenhaus[] __asm__("s_095756a8");
extern const char sHotel[] __asm__("s_095756bc");
extern const char sRestaurantGerman[] __asm__("s_095756c8");
extern const char sAutobahnservice[] __asm__("s_095756d8");
extern const char sBahnhof[] __asm__("s_095756f0");
extern const char sAccomodation[] __asm__("s_09575700");
extern const char sAtm[] __asm__("s_09575714");
extern const char sAudiDealer[] __asm__("s_09575720");
extern const char sCoffeeShop[] __asm__("s_09575730");
extern const char sHospital[] __asm__("s_09575740");
extern const char sParking[] __asm__("s_09575750");
extern const char sPetrolStationDiesel[] __asm__("s_09575760");
extern const char sPetrolStation[] __asm__("s_0957577c");
extern const char sPolice[] __asm__("s_09575790");
extern const char sRestaurant[] __asm__("s_0957579c");
extern const char sSonderfunktion[] __asm__("s_095757ac");
extern const char sWichtigeSonderziele[] __asm__("s_095757c0");
extern const char sSetPoiMode[] __asm__("s_095762cc");
extern const char sFirst[] __asm__("s_09576300");
extern const char sUnknownPoiMode[] __asm__("s_09576304");

void CSPHNavSDSCtrl::requestSdsPoiShortcutSet(const int &poiMode, const int &poiCategory)
{
    CHBTrace trace(&traceSdsCtrl);
    if (trace.isEnabled(64))
        trace.debug(sPoiShortcutSet, poiMode, poiCategory);
    CHBString category;
    m_poiShortcutPending = 0;
    m_fsm->m_destinationPending = 0;
    switch (poiCategory) {
    case 0: category = CHBString(sFlughafen); break;
    case 1: category = CHBString(sAudiService); break;
    case 2: category = CHBString(sParkplatz); break;
    case 3: category = CHBString(sTankstelle); break;
    case 4: category = CHBString(sKrankenhaus); break;
    case 5: category = CHBString(sHotel); break;
    case 6: category = CHBString(sRestaurantGerman); break;
    case 7: category = CHBString(sAutobahnservice); break;
    case 8: category = CHBString(sBahnhof); break;
    case 9: category = CHBString(sAccomodation); break;
    case 10: category = CHBString(sAtm); break;
    case 11: category = CHBString(sAudiDealer); break;
    case 12: category = CHBString(sCoffeeShop); break;
    case 13: category = CHBString(sHospital); break;
    case 14: category = CHBString(sParking); break;
    case 15: category = CHBString(sPetrolStationDiesel); break;
    case 16: category = CHBString(sPetrolStation); break;
    case 17: category = CHBString(sPolice); break;
    case 18: category = CHBString(sRestaurant); break;
    default: category = CHBString(sEmpty); break;
    }
    if (poiMode == 0) {
        CNavPoiFilter filter(CNavCriterionList(CNavPoiCriterion()(20), CNavPoiCriterion()(2), CNavPoiCriterion()(16), 0, 0, 0, 0, 0, 0, 0),
                             CNavPoiArea(5), CNavPoiFilterOption(CNavPoiRadius()(10000)), CNavPoiFilterOption(CNavPoiResultCriterion()(NAV_LD_POI_GEO_POS)));
        m_proxy->requestPoiFilter(filter);
    }
    m_proxy->requestSetPoiAttribute(this, NAV_LD_CRITERION, CHBString(sSonderfunktion), 0);
    m_proxy->requestSetPoiAttribute(this, NAV_LD_VALUE, CHBString(sWichtigeSonderziele), 0);
    m_proxy->requestSetPoiAttribute(this, NAV_LD_CRITERION, CHBString(sSonderfunktion), 1);
    m_proxy->requestSetPoiAttribute(this, NAV_LD_VALUE, category, 1);
    m_inputLevel = 2;
    m_ctrl->responseSdsPoiShortcutSetResult(3, 0);
}

void CSPHNavSDSCtrl::requestSdsSetPoiMode(const int &poiMode)
{
    CNavPoiCriterion country;
    CNavPoiCriterion town;
    CNavPoiCriterion position;
    CNavPoiRadius radius;
    CNavPoiResultCriterion result;
    CNavPoiCorridor corridor;
    CNavPoiCriterion street;
    CNavPoiCriterion crossing;
    CHBTrace trace(&traceSdsCtrl);
    if (trace.isEnabled(64))
        trace.debug(sSetPoiMode, poiMode);
    m_poiShortcutPending = 0;
    m_fsm->m_destinationPending = 0;
    switch (poiMode) {
    case 0: {
        CNavPoiFilter filter(CNavCriterionList(country(20), town(2), position(16), 0, 0, 0, 0, 0, 0, 0),
                             CNavPoiArea(5), CNavPoiFilterOption(radius(10000)), CNavPoiFilterOption(result(NAV_LD_POI_GEO_POS)));
        m_proxy->requestPoiFilter(filter);
        break;
    }
    case 1: {
        CNavPoiFilter filter(CNavCriterionList(country(20), town(2), position(16), 0, 0, 0, 0, 0, 0, 0),
                             CNavPoiArea(5), CNavPoiFilterOption(radius(10000)), CNavPoiFilterOption(result(NAV_LD_POI_GEO_POS)));
        m_poiShortcutPending = 1;
        m_proxy->requestPoiFilter(filter);
        break;
    }
    case 2: {
        CNavPoiFilter filter(CNavCriterionList(country(20), town(2), position(16), 0, 0, 0, 0, 0, 0, 0),
                             CNavPoiArea(5), CNavPoiFilterOption(corridor(10000)), CNavPoiFilterOption(radius(10000)), CNavPoiFilterOption(result(NAV_LD_POI_GEO_POS)));
        m_proxy->requestPoiFilter(filter);
        break;
    }
    case 3: {
        CNavPoiFilter filter(CNavCriterionList(country(20), town(2), street(1), crossing(18), 0, 0, 0, 0, 0, 0),
                             CNavPoiArea(1), CNavPoiFilterOption(result(2)));
        m_crossingPending = 1;
        m_proxy->requestPoiFilter(filter);
        break;
    }
    case 4:
        m_proxy->requestSelectCriterion(1, CHBString(sFirst));
        m_proxy->requestValueList(8, CHBString(sEmpty));
        break;
    case 5: {
        CNavPoiFilter filter(CNavCriterionList(country(20), town(2), position(16), 0, 0, 0, 0, 0, 0, 0),
                             CNavPoiArea(5), CNavPoiFilterOption(radius(10000)), CNavPoiFilterOption(result(NAV_LD_POI_GEO_POS)));
        m_proxy->requestPoiFilter(filter);
        break;
    }
    case 6: {
        CNavRouteRecord record(m_ctrl->m_persistentRoute);
        requestEnterApplicationWithRmPersistentRoute(record.m_status);
        CNavPoiFilter filter(CNavCriterionList(country(20), town(2), position(16), 0, 0, 0, 0, 0, 0, 0),
                             CNavPoiArea(1), CNavPoiFilterOption(radius(10000)), CNavPoiFilterOption(result(NAV_LD_POI_GEO_POS)));
        m_proxy->requestPoiFilter(filter);
        break;
    }
    case 7: {
        requestEnterApplicationWithRmPersistentRoute(0);
        CNavPoiFilter filter(CNavCriterionList(country(20), town(2), position(16), 0, 0, 0, 0, 0, 0, 0),
                             CNavPoiArea(1), CNavPoiFilterOption(radius(10000)), CNavPoiFilterOption(result(NAV_LD_POI_GEO_POS)));
        m_proxy->requestPoiFilter(filter);
        break;
    }
    default:
        if (trace.isEnabled(2))
            trace.critical(sUnknownPoiMode, poiMode);
        break;
    }
    m_inputLevel = 0;
    m_ctrl->responseSdsSetPoiModeResult();
}
