/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN16CGNavDevByteListC1Ev=0x08085636 _ZN16CGNavDevByteListD1Ev=0x0808588c _ZN17CGNavDevLocationsD1Ev=0x08106e98 _ZN19CGNavDevBestMatchesC1Ev=0x083357c0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteD1Ev=0x0833edd4 */
#include "CGNavDevCtrl.h"

extern const char s_requestLIGetPrepareRouteCalled[] __asm__("s_09843fd8");
extern const char s_routeL[] __asm__("s_09843ffc");
extern const char s_routeD[] __asm__("s_09844010");
extern const char s_routeG[] __asm__("s_09844024");
extern const char s_requestLITryBestMatchCalled[] __asm__("s_09844190");
extern const char s_lOCID[] __asm__("s_098441b0");
extern const char s_requestLITryBestMatchPlusCalled[] __asm__("s_09844130");
extern const char s_ldMHSIdxCOpt0xMetROpt0x[] __asm__("s_09844154");
extern const CHBTraceInfo traceInterfaceSGNavLIIn __asm__("d_09d0f68c");

void CGNavDevCtrl::requestLI_GetPrepareRoute(const CNavRoute &route)
{
    CHBTrace trace(&traceInterfaceSGNavLIIn);
    CHBString location;
    CHBString destination;
    if (trace.isEnabled(64))
        trace.debug(s_requestLIGetPrepareRouteCalled);
    if (isReady() && m_prepareRoute) {
        for (int i = 0; i < route.size(); i++) {
            if (trace.isEnabled(64))
                trace.debug(s_routeL, i, route.at(i).m_details.getDescription().toString().c_str());
            if (trace.isEnabled(64))
                trace.debug(s_routeD, i, route.at(i).m_details.getLocation().toString().c_str());
            if (trace.isEnabled(64))
                trace.debug(s_routeG, i, route.at(i).m_details.getDetails().toString().c_str());
        }
        m_prepareRoute->prepareRoute(route);
    } else {
        responseLI_GetPrepareRoute(1, CNavRoute());
    }
}

void CGNavDevCtrl::requestLI_TryBestMatch(const CNavLocation &location, const unsigned char &id)
{
    CHBTrace trace(&traceInterfaceSGNavLIIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestLITryBestMatchCalled);
    if (isReady() && m_locationInput) {
        if (trace.isEnabled(64))
            trace.debug(s_lOCID, location.toString().c_str(), id);
        m_locationInput->tryBestMatch(id, location);
    } else {
        CNavLocation empty;
        responseLI_TryBestMatchResult(1, 0, empty, CGNavDevByteList());
    }
}

void CGNavDevCtrl::requestLI_TryBestMatchPlus(const int &maximumHits, const int &startIndex, const int &count, const unsigned char &options, const unsigned char &method, const int &resultOptions, const CNavLocation &location)
{
    CHBTrace trace(&traceInterfaceSGNavLIIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestLITryBestMatchPlusCalled);
    if (isReady() && m_locationInput) {
        if (trace.isEnabled(64))
            trace.debug(s_ldMHSIdxCOpt0xMetROpt0x, location.toString().c_str(), maximumHits, startIndex, count, options, method, resultOptions);
        m_locationInput->tryBestMatchPlus(maximumHits, startIndex, count, options, method, resultOptions, location);
    } else {
        responseLI_TryBestMatchPlusResult(1, CGNavDevBestMatches());
    }
}
