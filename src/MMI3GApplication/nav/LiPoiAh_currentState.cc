/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN12CNavPositionC1Ev=0x0833c870 _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN13CNavValueListC1Ev=0x08141658 _ZN13CNavValueListD1Ev=0x08100ca8 */
#include "LiPoiAh.h"

extern const char sResponseLIResultsAfterSetInputWithTown[] __asm__("s_095779cc");
extern const char sTownNoNavIDOrGeoPos[] __asm__("s_09577a1c");
extern const char sResponseLiCurrentStateWithOrigDetailAndPOIValueList[] __asm__("s_09577a64");
extern const char sOrigDetailNoNavID[] __asm__("s_09577aa4");
extern const char sOrigDetailNoGeoPos[] __asm__("s_09577af0");
extern const char sEmpty[] __asm__("s_095775bc");


void LiPoiAh::responseLIResultsAfterSetInputWithTown(const int &addNavID, const CNavLocationEntry &navID, const int &hasName,
                                                     const CHBString &name, const int &addGeoPos,
                                                     const CNavLocationEntry &geoPos)
{
    CHBTrace trace(&traceLiPoiAhResponse);
    if (trace.isEnabled(64))
        trace.debug(sResponseLIResultsAfterSetInputWithTown, addNavID, addGeoPos);
    CNavLocation additional;
    m_ctrl->updateLiValueList(m_proxy->getLiDetailValueList());
    CNavLocation detail;
    if (addNavID)
        detail.set(navID);
    if (addNavID && addGeoPos) {
        additional.set(navID);
        additional.set(geoPos);
    } else if (trace.isEnabled(64)) {
        trace.debug(sTownNoNavIDOrGeoPos);
    }
    CHBString text(name);
    if (!hasName)
        text = sEmpty;
    CNavLocation origin;
    CNavLocation reported(detail);
    m_ctrl->responseLiPoiResult(0, 1, text, 1, origin, reported, additional);
}

void LiPoiAh::responseLiCurrentStateWithOrigDetailAndPOIValueList(const CNavLocation &detail)
{
    CHBTrace trace(&traceLiPoiAhResponse);
    if (trace.isEnabled(64))
        trace.debug(sResponseLiCurrentStateWithOrigDetailAndPOIValueList);
    CNavLocation additional;
    if (detail.containsId(NAV_LD_NAV_ID)) {
        CNavLocationEntry entry;
        detail.get(NAV_LD_NAV_ID, entry);
        additional.set(entry);
    } else if (trace.isEnabled(64)) {
        trace.debug(sOrigDetailNoNavID);
    }
    if (detail.containsId(NAV_LD_GEO_POS)) {
        CNavLocationEntry entry;
        detail.get(NAV_LD_GEO_POS, entry);
        additional.set(entry);
    } else if (trace.isEnabled(64)) {
        trace.debug(sOrigDetailNoGeoPos);
    }
    m_ctrl->resetPoiValueList();
    CNavLocation empty;
    m_ctrl->responseLiPoiResult(0, 1, sEmpty, 1, detail, empty, additional);
}
