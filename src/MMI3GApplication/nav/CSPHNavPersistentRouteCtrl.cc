/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN18CNavDeviceListenerC2Ev=0x08108aec _ZN18CNavDeviceListenerD2Ev=0x08108b10 _ZN15CNavAppListenerC2Ev=0x08178e28 _ZN15CNavAppListenerD2Ev=0x08178e4c _ZN23CNavRouteMemoryListenerC2Ev=0x08dcd274 _ZN23CNavRouteMemoryListenerD2Ev=0x08dcd298 _ZTV26CSPHNavPersistentRouteCtrl=0x0956cf88 _ZThn16_N26CSPHNavPersistentRouteCtrl12processEventERK12CNavAppEvent=0x08585fe4 */
#include "CSPHNavPersistentRouteCtrl.h"
#include "CLocation.h"
#include "CSPHNavAudiNG3Impl.h"

extern const CHBTraceInfo traceCtrl __asm__("d_09ce0ba0");
extern const CHBTraceInfo traceLocations __asm__("d_09ce0bac");
extern const char emptyText[] __asm__("d_0956d278");
extern const char sResultOk[] __asm__("s_0956cfcc");
extern const char sResultInvalid[] __asm__("s_0956cfd8");
extern const char sResultDataOk[] __asm__("s_0956cfe8");
extern const char sResultDataInvalid[] __asm__("s_0956cff8");
extern const char sResultRequestError[] __asm__("s_0956d00c");
extern const char sResultRequestBusy[] __asm__("s_0956d024");
extern const char sUnbekanntI[] __asm__("s_0956d038");
extern const char sCSPHNavPersistentRouteCtrlProcessEventNavAppCtrlResultTypeSIdU[] __asm__("s_0956d048");
extern const char sErrorSGNavAppResponseOrAttributeFromNavAppCtrlFailed[] __asm__("s_0956d094");
extern const char sErrorUpdIdEtcIsOperable[] __asm__("s_0956d0d4");
extern const char sCSPHNavPersistentRouteCtrlUpdateEtcIsOperableI[] __asm__("s_0956d0f4");
extern const char sCSPHNavPersistentRouteCtrlGetNextIndexOfLocationWhichHasNoNavIDFoundIIndexIStartI[] __asm__("s_0956d12c");
extern const char sCSPHNavPersistentRouteCtrlFindCountryTranslationOldCountrySNewLanguageS[] __asm__("s_0956d2d8");
extern const char sCSPHNavPersistentRouteCtrlFindCountryTranslationFoundINewCountryS[] __asm__("s_0956d330");
extern const char sCSPHNavPersistentRouteCtrlGetNextIndexOfLocationWhichHasNoCountryTranslatedFoundIIndexIStartI[] __asm__("s_0956d380");

inline void CSPHNavPersistentRouteCtrl::updateEtcIsOperable()
{
    if (m_isEtcOperable != 0 && m_isRequestPending != 0) {
        CSPHNavPersistentRouteCtrl *self = this;
        CNavRouteMemoryListener *listener = self;
        m_routeMemoryCtrl->requestRoutes(listener, 0);
    }
}

int CSPHNavPersistentRouteCtrl::getNextIndexOfLocationWhichHasNoNavID(const CRoute &route, signed char &index, signed char start)
{
    int isFound = 0;
    index = -1;
    for (signed char i = start; i < route.count() && !isFound; i++) {
        if (!route.location(i).location().contains(121)) {
            index = i;
            isFound = 1;
        }
    }
    CHBTrace trace(&traceLocations);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavPersistentRouteCtrlGetNextIndexOfLocationWhichHasNoNavIDFoundIIndexIStartI, isFound, index, start);
    return isFound;
}

int CSPHNavPersistentRouteCtrl::findCountryTranslation(const CHBString &country, const CHBString &language, CHBString &translation)
{
    CHBTrace trace(&traceLocations);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavPersistentRouteCtrlFindCountryTranslationOldCountrySNewLanguageS, country.c_str(), language.c_str());
    int isFound = 0;
    translation = emptyText;
    for (int i = 0; i < m_countries.count() && !isFound; i++) {
        if (m_countries.at(i).m_country == country && m_countries.at(i).m_language == language) {
            translation = m_countries.at(i).m_translation;
            isFound = 1;
        }
    }
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavPersistentRouteCtrlFindCountryTranslationFoundINewCountryS, isFound, translation.c_str());
    return isFound;
}

int CSPHNavPersistentRouteCtrl::getNextIndexOfLocationWhichHasNoCountryTranslated(const CRoute &route, signed char &index, signed char start)
{
    int isFound = 0;
    index = -1;
    for (signed char i = start; i < route.count() && !isFound; i++) {
        CHBString country;
        if (route.location(i).location().country(country)) {
            CHBString translation;
            if (!country.isEmpty() && !findCountryTranslation(country, m_presenter->m_language.language(), translation)) {
                index = i;
                isFound = 1;
            }
        }
    }
    CHBTrace trace(&traceLocations);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavPersistentRouteCtrlGetNextIndexOfLocationWhichHasNoCountryTranslatedFoundIIndexIStartI, isFound, index, start);
    return isFound;
}

void CSPHNavPersistentRouteCtrl::processEvent(const CNavAppEvent &event)
{
    CHBTrace trace(&traceCtrl);
    int result = event.m_result;
    CHBString name;
    switch (result) {
    case eResultOk:
        name = CHBString(sResultOk);
        break;
    case eResultInvalid:
        name = CHBString(sResultInvalid);
        break;
    case eResultDataOk:
        name = CHBString(sResultDataOk);
        break;
    case eResultDataInvalid:
        name = CHBString(sResultDataInvalid);
        break;
    case eResultRequestError:
        name = CHBString(sResultRequestError);
        break;
    case eResultRequestBusy:
        name = CHBString(sResultRequestBusy);
        break;
    default:
        name.format(sUnbekanntI, result);
    }
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavPersistentRouteCtrlProcessEventNavAppCtrlResultTypeSIdU, name.c_str(), event.m_id);
    int isNotDataOk = result != eResultDataOk;
    int isNotOk = result != eResultOk;
    if (isNotDataOk & isNotOk) {
        if (trace.isEnabled(2))
            trace.critical(sErrorSGNavAppResponseOrAttributeFromNavAppCtrlFailed);
        return;
    }
    if (event.m_id == 0xc0000000) {
        int status = m_appCtrl->m_etcStatus;
        const int &isOperable = m_appCtrl->m_isEtcOperable;
        m_isEtcOperable = isOperable;
        if (!isStatusValid(status)) {
            if (trace.isEnabled(2))
                trace.critical(sErrorUpdIdEtcIsOperable);
        } else {
            updateEtcIsOperable();
            if (trace.isEnabled(64))
                trace.debug(sCSPHNavPersistentRouteCtrlUpdateEtcIsOperableI, m_isEtcOperable);
        }
    }
}
