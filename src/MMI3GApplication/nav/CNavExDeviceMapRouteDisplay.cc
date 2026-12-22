/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN14CNavByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN14CNavByteReaderD1Ev=0x08df0cec _ZN11CMostHandleC1Ev=0x08defd08 _ZN11CMostHandleD1Ev=0x08defd54 _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN18CNavSegmentIdValueC1Ev=0x081b030c _ZN18CNavSegmentIdValueD1Ev=0x081b0388 _ZN20CNavDeviationRequestC1Ev=0x08e3ddb4 _ZN20CNavDeviationRequestD1Ev=0x08e3ddd0 _ZN17CNavDeviationListC1Ev=0x08e3ecec _ZN17CNavDeviationListD1Ev=0x08e3ed6c hbEmptyString=0x09a31390 _ZN33CNavExDeviceMapRouteDisplayClientC1Ev=0x08e24a08 _ZTV27CNavExDeviceMapRouteDisplay=0x0986418c _ZN27CNavExDeviceMapRouteDisplayC1Ei=0x08e24a58 */
#include "CNavExDeviceMapRouteDisplay.h"

extern const CHBTraceInfo requestGetSegmentsTrace __asm__("d_09d10988");
extern const char requestGetSegmentsMessage0[] __asm__("s_09864260");
extern const char requestGetSegmentsMessage1[] __asm__("s_0986429c");
extern const char requestGetSegmentsMessage2[] __asm__("s_098642cc");
extern const CHBTraceInfo responseGetSegmentsTrace __asm__("d_09d1097c");
extern const char responseGetSegmentsErrorMessage[] __asm__("s_098641e4");

CNavExDeviceMapRouteDisplay::CNavExDeviceMapRouteDisplay(int instance)
    : m_instance(instance), m_device(CNavExRemoteDevice::create(instance, &m_client, 0)), m_buffer(2048)
{
    m_device->mapRouteSegments().setBuffered(1);
    m_device->mapRouteSegmentChanged().setBuffered(1);
    registerClients();
}

int CNavExDeviceMapRouteDisplay::requestMRD_GetSegments(const CMostHandle &handle, CNavSegmentId &from, int &routeHandle, int &count, int &mode, CNavByteList &types, int &includeScope, CNavSegmentId &scope)
{
    int ok = 0;
    CHBTrace trace(&requestGetSegmentsTrace);
    CNavExMapRouteSegmentsFunction &function = m_device->mapRouteSegments();
    long long key = handle.key();
    routeHandle = function.routeHandle(key);
    count = function.count(key);
    mode = function.mode(key);
    types.resize(0, 0);
    includeScope = 0;
    {
        CMostPayload payload(function.from(key));
        ok = from.parse(payload);
    }
    if (ok) {
        CMostPayload payload(function.segments(key));
        CNavByteReader reader(payload);
        unsigned size = 0;
        reader.readUnsigned(size);
        if (size > 1024) {
            trace.info(requestGetSegmentsMessage0, size);
            size = 0;
        }
        types.reserve(size);
        for (int i = 0; !reader.hasError() && i < (int)size; i++) {
            unsigned char type = 0;
            reader.readByte(type);
            types.append(type);
        }
        unsigned char scoped = 0;
        reader.readByte(scoped);
        includeScope = scoped;
        if (ok) {
            ok = scope.parse(payload);
            if (!ok)
                trace.info(requestGetSegmentsMessage1);
        }
    }
    if (!ok)
        trace.info(requestGetSegmentsMessage2);
    return ok;
}

void CNavExDeviceMapRouteDisplay::responseMRD_GetSegments(const CMostHandle &handle, int state, const CNavWritable &segments)
{
    CHBTrace trace(&responseGetSegmentsTrace);
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    CNavExMapRouteSegmentsFunction &function = m_device->mapRouteSegments();
    long long key = handle.key();
    function.setState(key, state);
    if (segments.write(buffer) && function.setSegments(key, buffer))
        function.endSession(key);
    else
        trace.info(responseGetSegmentsErrorMessage);
}

void CNavExDeviceMapRouteDisplay::responseMRD_GetSegments(const CMostHandle &handle, int state, const CNavDataBuffer &segments)
{
    CHBTrace trace(&responseGetSegmentsTrace);
    CNavExMapRouteSegmentsFunction &function = m_device->mapRouteSegments();
    long long key = handle.key();
    function.setState(key, state);
    if (function.setSegments(key, segments))
        function.endSession(key);
    else
        trace.info(responseGetSegmentsErrorMessage);
}
