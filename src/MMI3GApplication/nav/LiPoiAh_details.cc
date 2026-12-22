/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN12CNavPositionC1Ev=0x0833c870 _ZN12CNavPositionD1Ev=0x0834043a _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN13CNavValueListC1Ev=0x08141658 _ZN13CNavValueListD1Ev=0x08100ca8 */
#include "LiPoiAh.h"

extern const char sPrepareLdforGetDetails[] __asm__("s_09577590");
extern const char sRequestLiSetCurrentLDWithReducedPOIDetail[] __asm__("s_09577cbc");
extern const char sRequestLI_SetCurrentLDWithGetDetailsResult[] __asm__("s_0957808c");
extern const char sLd[] __asm__("s_095780c4");
extern const char sRequestLI_GetLocationDescriptionTransform[] __asm__("s_095780cc");
extern const char sRequestLI_GetDetailsForCurrentLD[] __asm__("s_09578108");
extern const char sRequestLI_GetDetails[] __asm__("s_09578134");
extern const char sEmpty[] __asm__("s_095775bc");


void LiPoiAh::prepareLdforGetDetails(CNavLocation &location)
{
    CHBTrace trace(&traceLiPoiAh);
    if (trace.isEnabled(64))
        trace.debug(sPrepareLdforGetDetails, location.toString().c_str());
    if (location.contains(NAV_LD_GEO_POS) && location.contains(NAV_LD_STREET) && !location.contains(NAV_LD_CROSSING))
        location.addDetail(sEmpty);
    if (location.contains(NAV_LD_GEO_POS) && location.contains(NAV_LD_TOWN) && !location.contains(NAV_LD_STREET)) {
        location.remove(NAV_LD_TOWN);
        location.remove(NAV_LD_DETAIL);
    }
}

void LiPoiAh::requestLiSetCurrentLDWithReducedPOIDetail(const CNavLocation &location, const CNavLocation &detail)
{
    CHBTrace trace(&traceLiPoiAh);
    if (trace.isEnabled(64))
        trace.debug(sRequestLiSetCurrentLDWithReducedPOIDetail);
    CNavLocation reduced = removePosition(detail);
    CNavLocation current = reducePoiDetail(location, reduced);
    m_proxy->requestLI_SetCurrentLD(m_ctrl->navListener(), current, 1, 1);
}

void LiPoiAh::requestLI_SetCurrentLDWithGetDetailsResult(const CNavLocation &location)
{
    CHBTrace trace(&traceLiPoiAh);
    if (trace.isEnabled(64))
        trace.debug(sRequestLI_SetCurrentLDWithGetDetailsResult);
    if (trace.isEnabled(64))
        trace.debug(sLd, location.toString().c_str());
    CNavLocation current = removePosition(location);
    m_proxy->requestLI_SetCurrentLD(m_ctrl->navListener(), current, 1, 1);
}

void LiPoiAh::requestLI_GetLocationDescriptionTransform(const CNavLocation &location, const int &reduce)
{
    CHBTrace trace(&traceLiPoiAh);
    if (trace.isEnabled(64))
        trace.debug(sRequestLI_GetLocationDescriptionTransform, location.toString().c_str());
    if (m_fsm) {
        CNavLocation transform(location);
        m_fsm->m_transformLocation = transform;
        if (reduce) {
            transform = prepareTransform(transform);
            transform.set(NAV_LD_DETAIL, sEmpty);
        }
        m_navApp->requestLI_GetLocationDescriptionTransform(m_ctrl->navAppListener(), transform);
    }
}

void LiPoiAh::requestLI_GetDetailsForCurrentLD(const int &addGeoPos, const CNavLocation &source)
{
    CHBTrace trace(&traceLiPoiAh);
    if (trace.isEnabled(64))
        trace.debug(sRequestLI_GetDetailsForCurrentLD);
    int state;
    CNavLocation current(m_proxy->getLI_CurrentLD(state));
    if (state == NAV_STATE_VALID) {
        CNavGeoPos position;
        if (addGeoPos && source.get(NAV_LD_GEO_POS, position))
            current.set(NAV_LD_GEO_POS, position);
        prepareLdforGetDetails(current);
        m_navApp->requestLI_GetDetails(m_ctrl->navAppListener(), current);
    }
}

void LiPoiAh::requestLI_GetDetails(const CNavLocation &location)
{
    CHBTrace trace(&traceLiPoiAh);
    if (trace.isEnabled(64))
        trace.debug(sRequestLI_GetDetails);
    if (m_fsm) {
        CNavLocation details(location);
        m_fsm->m_detailLocation = details;
        prepareLdforGetDetails(details);
        m_navApp->requestLI_GetDetails(m_ctrl->navAppListener(), details);
    }
}
