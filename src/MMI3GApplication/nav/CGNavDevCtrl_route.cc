/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"

extern const char s_requestRGCalculateCalledRouteExclusiveFlag[] __asm__("s_09843a58");
extern const char s_warningIgnoredRGCalculate[] __asm__("s_09843a90");
extern const char s_requestRGChangeRouteOptionsCalledHandleDestOptNode[] __asm__("s_09843a0c");
extern const char s_requestRGStartRouteGuidanceCalledRoute[] __asm__("s_098438d8");
extern const char s_warningIgnoredRGStartRouteGuidance[] __asm__("s_09843908");
extern const char s_requestRGStartGuidanceCalledRh[] __asm__("s_098439c0");
extern const char s_warningIgnoredRGStartGuidance[] __asm__("s_098439e8");
extern const char s_requestRGRemoveWayCalledRh[] __asm__("s_0984397c");
extern const char s_warningIgnoredRGRemoveWay[] __asm__("s_098439a0");
extern const char s_requestRGRemoveAllWaysRhCalled[] __asm__("s_09843930");
extern const char s_warningIgnoredRGRemoveAllWays[] __asm__("s_09843958");
extern const char s_requestRGRestartRouteGuidanceCalledHandle[] __asm__("s_09843838");
extern const char s_warningIgnoredRGRestartGuidance[] __asm__("s_09843868");
extern const char s_requestRGRestartRouteGuidanceAfterRebootCalledHRoute[] __asm__("s_098437f4");
extern const char s_requestRGSetStartPositionCalledLd[] __asm__("s_098437a0");
extern const char s_warningIgnoredRGSetStartPosition[] __asm__("s_098437cc");
extern const char s_requestRGBlockRouteAheadCalledWithLength[] __asm__("s_09843724");
extern const char s_requestRGBlockRouteSegmentsCalledFromToFlags0x[] __asm__("s_098436e4");
extern const char s_requestRGClearBlockRouteAheadCalled[] __asm__("s_098436bc");
extern const char s_requestRGClearBlockRouteSegmentCalled[] __asm__("s_09843690");
extern const char s_requestRGGetXACIntersectionDescriptionCalled[] __asm__("s_09843624");
extern const char s_paramMidComTypeFlags0xCorners[] __asm__("s_09843654");
extern const CHBTraceInfo traceInterfaceSGNavRGIn __asm__("d_09d0f680");

void CGNavDevCtrl::requestRG_Calculate(const CNavRoute &route, const int &isExclusive, const unsigned short &options)
{
    CHBTrace trace(&traceInterfaceSGNavRGIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestRGCalculateCalledRouteExclusiveFlag, route.toString().c_str(), isExclusive);
    if (isReady() && m_routeGuidance)
        m_routeGuidance->calculate(route, isExclusive, options);
    else
        trace.warning(s_warningIgnoredRGCalculate);
}

void CGNavDevCtrl::requestRG_ChangeRouteOptions(const int &routeHandle, const unsigned char &destination, const CHBString &node, const CNavRouteOption &options)
{
    CHBTrace trace(&traceInterfaceSGNavRGIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestRGChangeRouteOptionsCalledHandleDestOptNode, routeHandle, destination, options.toString().c_str(), node.c_str());
    if (isReady() && m_routeGuidance)
        m_routeGuidance->changeRouteOptions(routeHandle, destination, node, options);
    else
        responseRG_ChangeRouteOptionsResult(1, 0);
}

void CGNavDevCtrl::requestRG_StartRouteGuidance(const CNavRoute &route)
{
    CHBTrace trace(&traceInterfaceSGNavRGIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestRGStartRouteGuidanceCalledRoute, route.toString().c_str());
    if (isReady() && m_routeGuidance)
        m_routeGuidance->startGuidance(route);
    else
        trace.warning(s_warningIgnoredRGStartRouteGuidance);
}

void CGNavDevCtrl::requestRG_StartGuidance(const int &routeHandle)
{
    CHBTrace trace(&traceInterfaceSGNavRGIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestRGStartGuidanceCalledRh, routeHandle);
    if (isReady() && m_routeGuidance)
        m_routeGuidance->startCalculatedGuidance(routeHandle);
    else
        trace.warning(s_warningIgnoredRGStartGuidance);
}

void CGNavDevCtrl::requestRG_RemoveWay(const int &routeHandle)
{
    CHBTrace trace(&traceInterfaceSGNavRGIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestRGRemoveWayCalledRh, routeHandle);
    if (isReady() && m_routeGuidance)
        m_routeGuidance->removeWay(routeHandle);
    else
        trace.warning(s_warningIgnoredRGRemoveWay);
}

void CGNavDevCtrl::requestRG_RemoveAllWays(const int &routeHandle)
{
    CHBTrace trace(&traceInterfaceSGNavRGIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestRGRemoveAllWaysRhCalled, routeHandle);
    if (isReady() && m_routeGuidance)
        m_routeGuidance->removeAllWays(routeHandle);
    else
        trace.warning(s_warningIgnoredRGRemoveAllWays);
}

void CGNavDevCtrl::requestRG_RestartRouteGuidance(const int &routeHandle)
{
    CHBTrace trace(&traceInterfaceSGNavRGIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestRGRestartRouteGuidanceCalledHandle, routeHandle);
    if (isReady() && m_routeGuidance)
        m_routeGuidance->restartGuidance(routeHandle);
    else
        trace.warning(s_warningIgnoredRGRestartGuidance);
}

void CGNavDevCtrl::requestRG_RestartRouteGuidanceAfterReboot(const CNavRoute &route, const int &routeHandle)
{
    CHBTrace trace(&traceInterfaceSGNavRGIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestRGRestartRouteGuidanceAfterRebootCalledHRoute, routeHandle, route.toString().c_str());
    if (isReady() && m_routeGuidance)
        m_routeGuidance->restartGuidanceAfterReboot(route, routeHandle);
    else
        responseRG_RestartRouteGuidanceAfterRebootResult(1, 0);
}

void CGNavDevCtrl::requestRG_SetStartPosition(const CNavLocation &location)
{
    CHBTrace trace(&traceInterfaceSGNavRGIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestRGSetStartPositionCalledLd, location.toString().c_str());
    if (isReady() && m_routeGuidance)
        m_routeGuidance->setStartPosition(location);
    else
        trace.warning(s_warningIgnoredRGSetStartPosition);
}

void CGNavDevCtrl::requestRG_BlockRouteAhead(const int &length)
{
    CHBTrace trace(&traceInterfaceSGNavRGIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestRGBlockRouteAheadCalledWithLength, length);
    if (isReady() && m_routeGuidance)
        m_routeGuidance->setBlock(length);
    else
        responseRG_BlockRouteAccepted(0);
}

void CGNavDevCtrl::requestRG_BlockRouteSegments(const CGRouteSegment &from, const CGRouteSegment &to, const int &flags)
{
    CHBTrace trace(&traceInterfaceSGNavRGIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestRGBlockRouteSegmentsCalledFromToFlags0x, from.toString().c_str(), to.toString().c_str(), flags);
    if (isReady() && m_routeGuidance)
        m_routeGuidance->setBlock(from.segmentId(), to.segmentId(), flags);
    else
        responseRG_BlockRouteAccepted(0);
}

void CGNavDevCtrl::requestRG_ClearBlockRouteAhead()
{
    CHBTrace trace(&traceInterfaceSGNavRGIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestRGClearBlockRouteAheadCalled);
    if (isReady() && m_routeGuidance)
        m_routeGuidance->clearBlock();
    else
        responseRG_BlockRouteAccepted(0);
}

void CGNavDevCtrl::requestRG_ClearBlockRouteSegment(const CGRouteSegment &segment)
{
    CHBTrace trace(&traceInterfaceSGNavRGIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestRGClearBlockRouteSegmentCalled, segment.toString().c_str());
    if (isReady() && m_routeGuidance)
        m_routeGuidance->clearBlock(segment.segmentId());
    else
        responseRG_BlockRouteAccepted(0);
}

void CGNavDevCtrl::requestRG_GetXACIntersectionDescription(const int &messageId, const int &command, const int &type, const int &flags, const CNavGeoPos &corner1, const CNavGeoPos &corner2, const CNavGeoPos &corner3, const CNavGeoPos &corner4)
{
    CHBTrace trace(&traceInterfaceSGNavRGIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestRGGetXACIntersectionDescriptionCalled);
    if (trace.isEnabled(64))
        trace.debug(s_paramMidComTypeFlags0xCorners, messageId, command, type, flags, corner1.toString().c_str(), corner2.toString().c_str(), corner3.toString().c_str(), corner4.toString().c_str());
    if (isReady() && m_intersection)
        m_intersection->getIntersectionDescription(messageId, command, type, flags, corner1, corner2, corner3, corner4);
    else
        responseRG_GetXACIntersectionDescription(1, 0, CHBMemoryStream());
}
