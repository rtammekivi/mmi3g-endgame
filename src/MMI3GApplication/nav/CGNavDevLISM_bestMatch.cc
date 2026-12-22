/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CNavTripStartC1Ev=0x08e3a9fc _ZN13CNavTripStartD1Ev=0x08e3aab0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevLISM.h"

extern const char s_requestTryBestMatchCalledLdId[] __asm__("s_0984ac78");
extern const char s_requestTryBestMatchPlusCalledMHSIdxCOpt0xMetROpt0xLd[] __asm__("s_0984aca4");
extern const CHBTraceInfo traceNavigationTopicLI __asm__("d_09d0f830");

void CGNavDevLISM::tryBestMatch(unsigned char id, const CNavLocation &location)
{
    CHBTrace trace(&traceNavigationTopicLI);
    if (trace.isEnabled(64))
        trace.debug(s_requestTryBestMatchCalledLdId, location.toString().c_str(), id);
    CNavTripStart start;
    start = navTripStart(start, location);
    m_bestMatchHandle = controller()->device().lists().tryBestMatch(id, start);
}

void CGNavDevLISM::tryBestMatchPlus(int maximumHits, int startIndex, int count, unsigned char options, unsigned char method, const int resultOptions, const CNavLocation &location)
{
    CHBTrace trace(&traceNavigationTopicLI);
    if (trace.isEnabled(64))
        trace.debug(s_requestTryBestMatchPlusCalledMHSIdxCOpt0xMetROpt0xLd, maximumHits, startIndex, count, options, method, resultOptions, location.toString().c_str());
    CNavTripStart start;
    start = navTripStart(start, location);
    m_bestMatchPlusHandle = controller()->device().lists().tryBestMatchPlus(maximumHits, startIndex, count, options, method, resultOptions, start);
}
