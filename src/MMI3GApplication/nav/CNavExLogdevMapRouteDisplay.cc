/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN14CNavByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN14CNavByteReaderD1Ev=0x08df0cec _ZN11CMostHandleC1Ev=0x08defd08 _ZN11CMostHandleD1Ev=0x08defd54 _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN18CNavSegmentIdValueC1Ev=0x081b030c _ZN18CNavSegmentIdValueD1Ev=0x081b0388 _ZN20CNavDeviationRequestC1Ev=0x08e3ddb4 _ZN20CNavDeviationRequestD1Ev=0x08e3ddd0 _ZN17CNavDeviationListC1Ev=0x08e3ecec _ZN17CNavDeviationListD1Ev=0x08e3ed6c hbEmptyString=0x09a31390 _ZN33CNavExLogdevMapRouteDisplayClientC1Ev=0x08e2de38 _ZTV27CNavExLogdevMapRouteDisplay=0x09867ae4 _ZN27CNavExLogdevMapRouteDisplayC1Ei=0x08e2e00c */
#include "CNavExLogdevMapRouteDisplay.h"

extern const CHBTraceInfo responseGetSegmentsTrace __asm__("d_09d10e40");
extern const char responseGetSegmentsErrorMessage[] __asm__("s_09867b20");
extern const CHBTraceInfo responseSegmentChangedTrace __asm__("d_09d10e34");
extern const char responseSegmentChangedErrorMessage[] __asm__("s_09867b5c");
extern const CHBTraceInfo requestGetSegmentsTrace __asm__("d_09d10e4c");
extern const char requestGetSegmentsErrorMessage[] __asm__("s_09867b9c");

CNavExLogdevMapRouteDisplay::CNavExLogdevMapRouteDisplay(int instance)
    : m_instance(instance), m_device(CNavExLogicalDevice::create(instance, &m_client, 0)), m_buffer(2048), m_session(-1)
{
    registerClients();
}

void CNavExLogdevMapRouteDisplay::responseMRD_GetSegments(int session, int &state, CNavMapSegments &segments)
{
    int ok = 0;
    CHBTrace trace(&responseGetSegmentsTrace);
    unsigned id = (unsigned short)session;
    state = 0;
    segments.clear();
    CNavExMapRouteSegmentsLogdevFunction &function = m_device->mapRouteSegments();
    state = function.state(id);

    {
        CMostPayload payload = function.segments(id);
        ok = segments.parse(payload);
    }
    if (!ok)
        trace.info(responseGetSegmentsErrorMessage);
}

void CNavExLogdevMapRouteDisplay::responseMRD_GetSegments(int session, int &state, CNavDataBuffer &segments)
{
    CHBTrace trace(&responseGetSegmentsTrace);
    unsigned id = (unsigned short)session;
    int ok = 0;
    state = 0;
    segments.clear();
    CNavExMapRouteSegmentsLogdevFunction &function = m_device->mapRouteSegments();
    state = function.state(id);
    ok = segments.assignPayload(function.segments(id));
    if (!ok)
        trace.info(responseGetSegmentsErrorMessage);
}

void CNavExLogdevMapRouteDisplay::responseMRD_SegmentChanged(CNavDataBuffer &segments)
{
    CHBTrace trace(&responseSegmentChangedTrace);
    segments.reset(0);
    CNavExMapRouteSegmentChangedLogdevFunction &function = m_device->mapRouteSegmentChanged();
    if (!segments.assignPayload(function.segments().payload()))
        trace.info(responseSegmentChangedErrorMessage);
}

int CNavExLogdevMapRouteDisplay::requestMRD_GetSegments(const CNavSegmentId &from, int routeHandle, int count, int mode, const CNavByteList &types, int includeScope, const CNavSegmentId &scope)
{
    CHBTrace trace(&requestGetSegmentsTrace);
    m_session = -1;
    CNavExMapRouteSegmentsLogdevFunction &function = m_device->mapRouteSegments();
    unsigned session = function.createSession();
    m_buffer.reset(0);
    int ok = from.write(m_buffer);
    if (ok)
        ok = function.setFrom(session, m_buffer);
    if (ok) {
        function.setRouteHandle(session, routeHandle);
        function.setCount(session, count);
        function.setMode(session, mode);
        m_buffer.reset(0);
        m_buffer.writeCount(types.size());
        for (int i = 0; i < types.size(); i++)
            m_buffer.writeByte(types.at(i));
        m_buffer.writeByte(includeScope);
        if (ok)
            ok = scope.write(m_buffer);
        if (ok)
            ok = function.setTypes(session, m_buffer);
    }
    if (ok) {
        m_session = session;
        function.sendAck(session);
    } else {
        function.removeSession(session);
        trace.info(requestGetSegmentsErrorMessage);
    }
    return m_session;
}
