/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-cse-skip-blocks -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CLocationC1Ev=0x08343ed8 _ZN9CLocationD1Ev=0x080ff20c _ZN16CNavRouteOptionsC1Ev=0x0833d098 _ZN16CNavRouteOptionsD1Ev=0x0833d48c */
#include "CSPHNavAudiNG3Impl.h"

extern const CHBTraceInfo traceLanguage __asm__("d_09ce0a14");
extern const CHBTraceInfo traceSpeller __asm__("d_09ce09fc");
extern const CHBTraceInfo traceRouteOptions __asm__("d_09ce09cc");
extern const CHBTraceInfo tracePoi __asm__("d_09ce09e4");
extern const CHBTraceInfo traceRouteCalculation __asm__("d_09ce0930");
extern const char defaultCharacters[] __asm__("d_09564c30");
extern const char sCSPHNavAudiNG3ImplRequestLiGetState[] __asm__("s_095647f0");
extern const char sCSPHNavAudiNG3ImplSetUpdateLiCurrentStateUpdateI[] __asm__("s_09564818");
extern const char sMPrevUpdateLiCurrentStateI[] __asm__("s_09564854");
extern const char sCSPHNavAudiNG3ImplRequestLispCancelSpeller[] __asm__("s_095648b0");
extern const char sCSPHNavAudiNG3ImplRequestLispRequestValueListAnchorItemSNextPageI[] __asm__("s_09564918");
extern const char sCSPHNavAudiNG3ImplRequestRgSetDefaultRouteOptionsRouteOptionsS[] __asm__("s_09564a04");
extern const char sCSPHNavAudiNG3ImplRequestRgSetRouteOptionsRouteOptionsS[] __asm__("s_09564a4c");
extern const char sCSPHNavAudiNG3ImplRequestPoiSetSortOrderSortOrderI[] __asm__("s_09564d98");
extern const char sCSPHNavAudiNG3ImplRequestPoiSetSortOrderSortOrderNatural[] __asm__("s_09564dd4");
extern const char sCSPHNavAudiNG3ImplRequestPoiSetSortOrderSortOrderAlphabetically[] __asm__("s_09564e14");
extern const char sCSPHNavAudiNG3ImplRequestPoiSetSortOrderSortOrderByDistance[] __asm__("s_09564e5c");
extern const char sCSPHNavAudiNG3ImplStartRouteCalculationNowStartCalculationOfDRoutes[] __asm__("s_0956535c");
extern const char sCSPHNavAudiNG3ImplRequestLanguageSpellableCharactersCountryAbbreviationS[] __asm__("s_0956546c");
extern const char sCSPHNavAudiNG3ImplRequestPoiStartSpellerAlongRouteCorridorILengthI[] __asm__("s_095657e0");

void CSPHNavAudiNG3Impl::requestLiGetState()
{
    CSPHNavAudiNG3Impl *self = this;
    if (m_speller->m_query.m_state) {
        CNavDevListener *listener = self;
        m_device->getLiState(listener, 0);
    } else {
        CNavDevListener *listener = self;
        m_device->getSpellerState(listener, 0);
    }
    CHBTrace trace(&traceLanguage);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplRequestLiGetState);
}

void CSPHNavAudiNG3Impl::setUpdateLiCurrentState(int isUpdated)
{
    CHBTrace trace(&traceSpeller);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplSetUpdateLiCurrentStateUpdateI, isUpdated);
    if (trace.isEnabled(64))
        trace.debug(sMPrevUpdateLiCurrentStateI, m_previousLiUpdate);
    m_previousLiUpdate = m_speller->isLiUpdated();
    m_speller->m_isLiUpdated = isUpdated;
    if (trace.isEnabled(64))
        trace.debug(sMPrevUpdateLiCurrentStateI, m_previousLiUpdate);
}

void CSPHNavAudiNG3Impl::requestLispCancelSpeller()
{
    CHBTrace trace(&traceSpeller);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplRequestLispCancelSpeller);
    m_speller->m_isLiUpdated = m_previousLiUpdate;
    m_speller->reset();
    m_speller->cancel();
}

void CSPHNavAudiNG3Impl::requestLispRequestValueList(const CHBString &anchorItem, const int &isNextPage)
{
    CHBTrace trace(&traceSpeller);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplRequestLispRequestValueListAnchorItemSNextPageI,
                    anchorItem.c_str(), isNextPage);
    m_speller->m_anchorItem = anchorItem;
    m_speller->m_isNextPage = isNextPage;
    m_speller->requestValueList();
}

void CSPHNavAudiNG3Impl::requestRgSetDefaultRouteOptions(const CRouteOptionsDescription &description)
{
    CNavRouteOptions options;
    description.read(options);
    CHBTrace trace(&traceRouteOptions);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplRequestRgSetDefaultRouteOptionsRouteOptionsS,
                    options.toString().c_str());
    m_device->setDefaultRouteOptions(options);
}

void CSPHNavAudiNG3Impl::requestRgSetRouteOptions(const CRouteOptionsDescription &description)
{
    CNavRouteOptions options;
    description.read(options);
    CHBTrace trace(&traceRouteOptions);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplRequestRgSetRouteOptionsRouteOptionsS, options.toString().c_str());
    m_routeOptionsState = 3;
    m_routeOptions = options.toString();
    m_device->setRouteOptions(options);
}

void CSPHNavAudiNG3Impl::stopSpellerTask()
{
    int state = 0;
    m_speller->m_query.m_state = state;
    m_spellerTask.stop();
}

void CSPHNavAudiNG3Impl::requestPoiSetSortOrder(const int &sortOrder)
{
    CHBTrace trace(&tracePoi);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplRequestPoiSetSortOrderSortOrderI, sortOrder);
    m_speller->stop();
    m_speller->m_sortOrder = sortOrder;
    m_speller->sort();
}

void CSPHNavAudiNG3Impl::requestPoiSetSortCriterion(const int &sortOrder)
{
    int isSortedByDistance = 0;
    CHBTrace trace(&tracePoi);
    switch (sortOrder) {
    case 0:
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavAudiNG3ImplRequestPoiSetSortOrderSortOrderNatural);
        isSortedByDistance = 1;
        break;
    case 1:
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavAudiNG3ImplRequestPoiSetSortOrderSortOrderAlphabetically);
        isSortedByDistance = 0;
        break;
    case 2:
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavAudiNG3ImplRequestPoiSetSortOrderSortOrderByDistance);
        isSortedByDistance = 1;
        break;
    }
    m_speller->stop();
    m_speller->m_sortOrder = isSortedByDistance;
    m_speller->sort();
}

void CSPHNavAudiNG3Impl::startRouteCalculationNow()
{
    CHBTrace trace(&traceRouteCalculation);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplStartRouteCalculationNowStartCalculationOfDRoutes, m_routeCount);
    m_device->calculateRoute(this, m_requestedRoute);
    for (int i = 1; i < m_routeCount; i++)
        m_device->calculateNextRoute(this);
}

void CSPHNavAudiNG3Impl::requestLanguageSpellableCharacters(const CHBString &country)
{
    CHBTrace trace(&traceLanguage);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplRequestLanguageSpellableCharactersCountryAbbreviationS,
                    country.c_str());
    CLocation location;
    location.set(263, country);
    location.set(518, defaultCharacters);
    m_speller->m_language = location;
    m_speller->showLanguageCharacters();
}

void CSPHNavAudiNG3Impl::requestPoiStartSpellerAlongRoute(const unsigned int &category, const int &corridor,
                                                          const int &length)
{
    CHBTrace trace(&tracePoi);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplRequestPoiStartSpellerAlongRouteCorridorILengthI, corridor,
                    length);
    setUpdateLiCurrentState(0);
    m_speller->setLocation(CLocation());
    int state = 0;
    m_speller->m_query.m_state = state;
    m_speller->m_corridor = corridor;
    m_speller->m_length = length;
    m_speller->reset();
    m_speller->start(category);
}
