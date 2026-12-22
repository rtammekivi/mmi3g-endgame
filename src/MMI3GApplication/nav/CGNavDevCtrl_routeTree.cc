/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN16CGNavDevSegmentsC1Ev=0x080fe408 _ZN16CGNavDevSegmentsD1Ev=0x080fe54c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"

extern const char s_requestRTGetStreetSegmentListCalledMaxSD[] __asm__("s_09843518");
extern const char s_warningIgnoredRTGetStreetSegmentList[] __asm__("s_09843554");
extern const char s_requestRTGetSpecialListCalledMaxSD[] __asm__("s_09844284");
extern const char s_requestRT2GetSegmentationCalledTMaxSD[] __asm__("s_09844248");
extern const char s_requestRRDStartCalculationCalledRoutes[] __asm__("s_098435cc");
extern const char s_warningIgnoredRRDStartCalculation[] __asm__("s_098435fc");
extern const CHBTraceInfo traceInterfaceSGNavRRDIn __asm__("d_09d0f668");
extern const CHBTraceInfo traceInterfaceSGNavRTIn __asm__("d_09d0f674");

void CGNavDevCtrl::requestRT_GetStreetSegmentList(const CGRouteSegment &segment, const int &maximumSegments, const int &maximumDistance)
{
    CHBTrace trace(&traceInterfaceSGNavRTIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestRTGetStreetSegmentListCalledMaxSD, maximumSegments, maximumDistance, segment.toString().c_str());
    if (isReady() && m_routeTree)
        m_routeTree->getStreetSegmentList(segment, maximumSegments, maximumDistance);
    else
        trace.warning(s_warningIgnoredRTGetStreetSegmentList);
}

void CGNavDevCtrl::requestRT_GetSpecialList(const CGRouteSegment &segment, const int &maximumSegments, const int &maximumDistance)
{
    CHBTrace trace(&traceInterfaceSGNavRTIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestRTGetSpecialListCalledMaxSD, maximumSegments, maximumDistance, segment.toString().c_str());
    if (isReady() && m_routeTree)
        m_routeTree->getSpecialList(segment, maximumSegments, maximumDistance);
    else
        responseRT_GetSpecialListResult(1, CGNavDevSegments());
}

void CGNavDevCtrl::requestRT2_GetSegmentation(const CGRouteSegment &segment, const int &type, const int &maximumSegments, const int &maximumDistance, const int &options)
{
    CHBTrace trace(&traceInterfaceSGNavRTIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestRT2GetSegmentationCalledTMaxSD, type, maximumSegments, maximumDistance, segment.toString().c_str());
    int requestHandle = detachRequest();
    if (isReady() && m_routeTree)
        m_routeTree->getSegmentation(segment, type, maximumSegments, maximumDistance, options, requestHandle);
    else
        responseRT2_GetSegmentationResult(1, CGNavDevSegments(), 0, requestHandle);
}

void CGNavDevCtrl::requestRRD_StartCalculation(const CNavRoute &route)
{
    CHBTrace trace(&traceInterfaceSGNavRRDIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestRRDStartCalculationCalledRoutes, route.toString().c_str());
    if (isReady() && m_roadDistance)
        m_roadDistance->startCalculation(route);
    else
        trace.warning(s_warningIgnoredRRDStartCalculation);
}
