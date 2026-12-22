/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"

extern const char s_responseLIGetSpellerDataResultCodeValidCharactersUniqueChara[] __asm__("s_09842dcc");
extern const char s_responseLIGetDetailsResultResultCodeLd[] __asm__("s_09842e40");
extern const char s_responseLIGetLocationDescriptionTransformResultResultCodeLd[] __asm__("s_09842e78");
extern const char s_responseLIExpandZipCodeResultResultCodeLdIsNavigableIsExtend[] __asm__("s_09842ec4");
extern const char s_responseLIGetPrepareRouteCalledRc[] __asm__("s_09843f8c");
extern const char s_l[] __asm__("s_09843fb4");
extern const char s_d[] __asm__("s_09843fc0");
extern const char s_g[] __asm__("s_09843fcc");
extern const char s_responseLIGetAvailableSelectionCriteriaResultCodeList[] __asm__("s_09844068");
extern const char s_format[] __asm__("s_098440a8");
extern const char s_responseLIGetValueListResultCodeHasNextPageHasPrevPageHandle[] __asm__("s_09844644");
extern const char s_element[] __asm__("s_09844698");
extern const char s_responseLITryBestMatchResultCalledRc[] __asm__("s_09844798");
extern const char s_iDLOCSTATE[] __asm__("s_098447c4");
extern const char s_format2[] __asm__("s_098447dc");
extern const char s_tBMPData[] __asm__("s_098447e4");
extern const char s_format3[] __asm__("s_098447f4");
extern const CHBTraceInfo traceInterfaceSGNavLIOut __asm__("d_09d0f5fc");

void CGNavDevCtrl::responseLI_GetSpellerDataResult(const int &result, const CHBString &validCharacters, const CHBString &uniqueCharacters, const int &isFullMatch, const int requestHandle)
{
    CHBTrace trace(&traceInterfaceSGNavLIOut);
    if (trace.isEnabled(64))
        trace.debug(s_responseLIGetSpellerDataResultCodeValidCharactersUniqueChara, navResultName(result), validCharacters.c_str(), uniqueCharacters.c_str(), isFullMatch, requestHandle);
    selectRequest(requestHandle);
    CGNavDevStub::responseLI_GetSpellerDataResult(result, validCharacters, uniqueCharacters, isFullMatch);
}

void CGNavDevCtrl::responseLI_GetDetailsResult(const int &result, const CNavLocation &location, int requestHandle)
{
    CHBTrace trace(&traceInterfaceSGNavLIOut);
    if (trace.isEnabled(64))
        trace.debug(s_responseLIGetDetailsResultResultCodeLd, navResultName(result), location.toString().c_str());
    selectRequest(requestHandle);
    CGNavDevStub::responseLI_GetDetailsResult(result, location);
}

void CGNavDevCtrl::responseLI_GetLocationDescriptionTransformResult(const int &result, const CNavLocation &location, int requestHandle)
{
    CHBTrace trace(&traceInterfaceSGNavLIOut);
    if (trace.isEnabled(64))
        trace.debug(s_responseLIGetLocationDescriptionTransformResultResultCodeLd, navResultName(result), location.toString().c_str());
    selectRequest(requestHandle);
    CGNavDevStub::responseLI_GetLocationDescriptionTransformResult(result, location);
}

void CGNavDevCtrl::responseLI_ExpandZipCodeResult(const int &result, const CNavLocation &location, const int &isNavigable, const int &isExtendableByStreet, const int &isExtendableByTown)
{
    CHBTrace trace(&traceInterfaceSGNavLIOut);
    if (trace.isEnabled(64))
        trace.debug(s_responseLIExpandZipCodeResultResultCodeLdIsNavigableIsExtend, navResultName(result), location.toString().c_str(), isNavigable, isExtendableByStreet, isExtendableByTown);
    CGNavDevStub::responseLI_ExpandZipCodeResult(result, location, isNavigable, isExtendableByStreet, isExtendableByTown);
}

void CGNavDevCtrl::responseLI_GetPrepareRoute(const int &result, const CNavRoute &route)
{
    CHBTrace trace(&traceInterfaceSGNavLIOut);
    if (trace.isEnabled(64))
        trace.debug(s_responseLIGetPrepareRouteCalledRc, result);
    for (int i = 0; i < route.size(); i++) {
        if (trace.isEnabled(64))
            trace.debug(s_l, i, route.at(i).m_details.getDescription().toString().c_str());
        if (trace.isEnabled(64))
            trace.debug(s_d, i, route.at(i).m_details.getLocation().toString().c_str());
        if (trace.isEnabled(64))
            trace.debug(s_g, i, route.at(i).m_details.getDetails().toString().c_str());
    }
    CGNavDevStub::responseLI_GetPrepareRoute(result, route);
}

void CGNavDevCtrl::responseLI_GetAvailableSelectionCriteriaResult(const int &result, const CGNavDevIntList &criteria, int requestHandle)
{
    CHBTrace trace(&traceInterfaceSGNavLIOut);
    if (trace.isEnabled(64))
        trace.debug(s_responseLIGetAvailableSelectionCriteriaResultCodeList, navResultName(result));
    for (int i = 0; i < criteria.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(s_format, navCriterionName(criteria.at(i)), criteria.at(i));
    }
    selectRequest(requestHandle);
    CGNavDevStub::responseLI_GetAvailableSelectionCriteriaResult(result, criteria);
}

void CGNavDevCtrl::responseLI_GetValueListResult(const int &result, const CGNavDevValues &values, const int &hasNextPage, const int &hasPreviousPage, const int requestHandle)
{
    CHBTrace trace(&traceInterfaceSGNavLIOut);
    if (trace.isEnabled(64))
        trace.debug(s_responseLIGetValueListResultCodeHasNextPageHasPrevPageHandle, navResultName(result), hasNextPage, hasPreviousPage, requestHandle);
    for (int i = 0; i < values.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(s_element, i, values.at(i).toString().c_str());
    }
    selectRequest(requestHandle);
    CGNavDevStub::responseLI_GetValueListResult(result, values, hasNextPage, hasPreviousPage);
}

void CGNavDevCtrl::responseLI_TryBestMatchResult(const int &result, const unsigned char &id, const CNavLocation &location, const CGNavDevByteList &states)
{
    CHBTrace trace(&traceInterfaceSGNavLIOut);
    if (trace.isEnabled(64))
        trace.debug(s_responseLITryBestMatchResultCalledRc, result);
    if (trace.isEnabled(64))
        trace.debug(s_iDLOCSTATE, id, location.toString().c_str());
    for (int i = 0; i < states.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(s_format2, states.at(i));
    }
    CGNavDevStub::responseLI_TryBestMatchResult(result, id, location, states);
}

void CGNavDevCtrl::responseLI_TryBestMatchPlusResult(const int &result, const CGNavDevBestMatches &matches)
{
    CHBTrace trace(&traceInterfaceSGNavLIOut);
    if (trace.isEnabled(64))
        trace.debug(s_responseLITryBestMatchResultCalledRc, result);
    if (trace.isEnabled(64))
        trace.debug(s_tBMPData, matches.toString().c_str());
    for (int i = 0; i < matches.locations().count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(s_format3, matches.locations().at(i).toString().c_str());
    }
    CGNavDevStub::responseLI_TryBestMatchPlusResult(result, matches);
}
