/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN12CNavPositionC1Ev=0x0833c870 _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN13CNavValueListC1Ev=0x08141658 _ZN13CNavValueListD1Ev=0x08100ca8 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN15CNavRouteRecordC1Ev=0x08569e24 _ZN15CNavRouteRecordD1Ev=0x08569dd8 _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN14CNavRoutePointC1Ev=0x0833f6c0 _ZN14CNavRoutePointD1Ev=0x0833f620 */
#define CHBSTRING_IMPL
#include "SdsAh.h"

extern const CHBTraceInfo traceSdsAhResponse __asm__("d_09ce142c");
extern const CHBTraceInfo traceSdsAh __asm__("d_09ce1438");
extern const char sResponseSdsNaviDestinationDataTypeGetResult[] __asm__("s_09577214");
extern const char sResponseLI_CurrentState[] __asm__("s_0957724c");
extern const char sLiResultError[] __asm__("s_09577270");
extern const char sResponseLiResult[] __asm__("s_095772c8");
extern const char sNoGeoPos[] __asm__("s_095772fc");
extern const char sNoNavId[] __asm__("s_0957732c");
extern const char sEmpty[] __asm__("s_09577358");
extern const char sRequestLI_SetCurrentLD[] __asm__("s_0957735c");
extern const char sRequestLI_GetLocationDescriptionTransform[] __asm__("s_0957737c");


void SdsAh::responseSdsNaviDestinationDataTypeGetResult(const CNavLocation &location)
{
    CHBTrace trace(&traceSdsAhResponse);
    if (trace.isEnabled(64))
        trace.debug(sResponseSdsNaviDestinationDataTypeGetResult);
    CNavLocationEntry entry;
    if (location.get(NAV_LD_TOWN_CHARACTERS, entry)) {
        CHBString characters = entry.getValue();
        int hasLetters = 0;
        for (unsigned i = 0; i < (unsigned)characters.length(); i++) {
            if ((unsigned)characters.at(i) > 64) {
                hasLetters = 1;
                break;
            }
        }
        if (hasLetters)
            m_ctrl->responseSdsNaviDestinationDataTypeGetResult(0);
        else
            m_ctrl->responseSdsNaviDestinationDataTypeGetResult(1);
    } else {
        m_ctrl->responseSdsNaviDestinationDataTypeGetResult(2);
    }
}

void SdsAh::responseLI_CurrentState()
{
    CHBTrace trace(&traceSdsAhResponse);
    if (trace.isEnabled(64))
        trace.debug(sResponseLI_CurrentState);
    int state;
    int result = m_ctrl->m_liPoiProxy->getLI_Result(state);
    if (state != NAV_STATE_VALID) {
        if (trace.isEnabled(2))
            trace.critical(sLiResultError);
    } else {
        CNavLocation additional;
        m_ctrl->responseLiResult(result);
        if (trace.isEnabled(64))
            trace.debug(sResponseLiResult, result);
        if (m_location.containsId(NAV_LD_GEO_POS)) {
            CNavLocationEntry entry;
            m_location.get(NAV_LD_GEO_POS, entry);
            additional.set(entry);
        } else if (trace.isEnabled(64)) {
            trace.debug(sNoGeoPos);
        }
        if (m_location.containsId(NAV_LD_NAV_ID)) {
            CNavLocationEntry entry;
            m_location.get(NAV_LD_NAV_ID, entry);
            additional.set(entry);
        } else if (trace.isEnabled(64)) {
            trace.debug(sNoNavId);
        }
        CNavLocation empty;
        m_ctrl->responseLiPoiResult(0, 1, sEmpty, 1, m_location, empty, additional);
    }
}

void SdsAh::requestLI_SetCurrentLD()
{
    CHBTrace trace(&traceSdsAh);
    if (trace.isEnabled(64))
        trace.debug(sRequestLI_SetCurrentLD);
    int state;
    CNavLocation address = reduceToAddress(m_ctrl->m_navAppProxy->getLI_TransformResult(state));
    CNavLocation current = reducePoiDetail(m_location, address);
    if (state == NAV_STATE_VALID)
        m_ctrl->liPoiProxy()->requestLI_SetCurrentLD(m_listeners->navListener(), current, 1, 1);
}

void SdsAh::requestLI_GetLocationDescriptionTransform()
{
    CHBTrace trace(&traceSdsAh);
    if (trace.isEnabled(64))
        trace.debug(sRequestLI_GetLocationDescriptionTransform);
    int state;
    CNavLocationDetails details(m_ctrl->m_liPoiProxy->getLI_LocationDetails(state));
    if (state == NAV_STATE_VALID) {
        m_location = details.getLocation();
        CNavLocation position = reduceToGeoPos(m_location);
        m_ctrl->m_navAppProxy->requestLI_GetLocationDescriptionTransform(m_listeners->navAppListener(), position);
    }
}
