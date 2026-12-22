/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN14CNavByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN14CNavByteReaderD1Ev=0x08df0cec _ZN11CMostHandleC1Ev=0x08defd08 _ZN11CMostHandleD1Ev=0x08defd54 _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN18CNavSegmentIdValueC1Ev=0x081b030c _ZN18CNavSegmentIdValueD1Ev=0x081b0388 _ZN20CNavDeviationRequestC1Ev=0x08e3ddb4 _ZN20CNavDeviationRequestD1Ev=0x08e3ddd0 _ZN17CNavDeviationListC1Ev=0x08e3ecec _ZN17CNavDeviationListD1Ev=0x08e3ed6c hbEmptyString=0x09a31390 _ZN31CNavExLogdevRouteGuidanceClientC1Ev=0x08e2b330 _ZTV25CNavExLogdevRouteGuidance=0x09866aec _ZN25CNavExLogdevRouteGuidanceC1Ei=0x08e2b3a8 */
#include "CNavExLogdevRouteGuidance.h"

extern const CHBTraceInfo responseSignPostDescriptionTrace __asm__("d_09d10cd4");
extern const char responseSignPostDescriptionErrorMessage[] __asm__("s_09866b78");
extern const CHBTraceInfo responseLaneDescriptionTrace __asm__("d_09d10cc8");
extern const char responseLaneDescriptionErrorMessage[] __asm__("s_09866bbc");

CNavExLogdevRouteGuidance::CNavExLogdevRouteGuidance(int instance)
    : m_instance(instance), m_device(CNavExLogicalDevice::create(instance, &m_client, 0)), m_buffer(2048), m_session(-1)
{
    registerClients();
}

int CNavExLogdevRouteGuidance::responseRG_SignPostDescription(unsigned short &routeHandle, CNavSignPost &signPost)
{
    int ok = 0;
    CHBTrace trace(&responseSignPostDescriptionTrace);
    signPost.m_entries.clear();
    CNavExSignPostDescriptionLogdevFunction &function = m_device->signPostDescription();
    routeHandle = function.routeHandle().shortValue();
    {
        CMostPayload payload = function.signPost().payload();
        ok = signPost.parse(payload);
    }
    if (!ok) {
        routeHandle = 0;
        trace.info(responseSignPostDescriptionErrorMessage);
    }
    return ok;
}

int CNavExLogdevRouteGuidance::responseLR_LaneDescription(unsigned char &routeHandle, unsigned char &state, CNavLanes &lanes)
{
    int ok = 0;
    CHBTrace trace(&responseLaneDescriptionTrace);
    lanes.m_entries.clear();
    CNavExLaneDescriptionLogdevFunction &function = m_device->laneDescription();
    routeHandle = function.routeHandle().value();
    state = function.state().value();
    {
        CMostPayload payload = function.lanes().payload();
        ok = lanes.parse(payload);
    }
    if (!ok) {
        routeHandle = 0;
        state = 0;
        trace.info(responseLaneDescriptionErrorMessage);
    }
    return ok;
}
