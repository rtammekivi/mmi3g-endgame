/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN14CNavByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN14CNavByteReaderD1Ev=0x08df0cec _ZN11CMostHandleC1Ev=0x08defd08 _ZN11CMostHandleD1Ev=0x08defd54 _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN18CNavSegmentIdValueC1Ev=0x081b030c _ZN18CNavSegmentIdValueD1Ev=0x081b0388 _ZN20CNavDeviationRequestC1Ev=0x08e3ddb4 _ZN20CNavDeviationRequestD1Ev=0x08e3ddd0 _ZN17CNavDeviationListC1Ev=0x08e3ecec _ZN17CNavDeviationListD1Ev=0x08e3ed6c hbEmptyString=0x09a31390 _ZN33CNavExDeviceTrailManagementClientC1Ev=0x08e21108 _ZTV27CNavExDeviceTrailManagement=0x0986279c _ZN27CNavExDeviceTrailManagementC1Ei=0x08e21158 */
#include "CNavExDeviceTrailManagement.h"

extern const CHBTraceInfo requestTrailStoreTrace __asm__("d_09d107cc");
extern const char requestTrailStoreAckMessage[] __asm__("s_098627e4");
extern const char requestTrailStoreErrorMessage[] __asm__("s_0986283c");
extern const CHBTraceInfo requestTrailStoreMetaInfoTrace __asm__("d_09d107c0");
extern const char requestTrailStoreMetaInfoAckMessage[] __asm__("s_09862878");
extern const char requestTrailStoreMetaInfoErrorMessage[] __asm__("s_098628d8");
extern const CHBTraceInfo requestTrailVisibilityTrace __asm__("d_09d107b4");
extern const char requestTrailVisibilityAckMessage[] __asm__("s_0986291c");
extern const char requestTrailVisibilityErrorMessage[] __asm__("s_09862978");
extern const CHBTraceInfo requestTrailDeleteTrace __asm__("d_09d107a8");
extern const char requestTrailDeleteAckMessage[] __asm__("s_098629b8");
extern const char requestTrailDeleteErrorMessage[] __asm__("s_09862a10");

CNavExDeviceTrailManagement::CNavExDeviceTrailManagement(int instance)
    : m_instance(instance), m_device(CNavExRemoteDevice::create(instance, &m_client, 0)), m_buffer(2048)
{
    registerClients();
}

int CNavExDeviceTrailManagement::requestWP_TrailStore(const CMostHandle &handle, int &start, int &count, unsigned short &fields, CNavWaypointFilter &filter, CNavTrailName &name, CNavSegmentId &segment)
{
    int ok = 0;
    CHBTrace trace(&requestTrailStoreTrace);
    CNavExTrailStoreFunction &function = m_device->trailStore();
    if (handle.session() != 0xffff) {
        trace.info(requestTrailStoreAckMessage);
    } else {
        start = function.start();
        count = function.count();
        fields = function.fields();
        CMostPayload payload(function.filter());
        ok = filter.parse(payload);
        if (ok)
            ok = name.parse(payload);
        if (ok)
            ok = segment.parse(payload);
    }
    if (!ok)
        trace.info(requestTrailStoreErrorMessage);
    return ok;
}

int CNavExDeviceTrailManagement::requestHRI_TrailStoreMetaInfo(const CMostHandle &handle, CNavSegmentId &segment, CNavTrailName &name)
{
    int ok = 0;
    CHBTrace trace(&requestTrailStoreMetaInfoTrace);
    CNavExTrailStoreMetaInfoFunction &function = m_device->trailStoreMetaInfo();
    if (handle.session() != 0xffff) {
        trace.info(requestTrailStoreMetaInfoAckMessage);
    } else {
        CMostPayload payload(function.trail());
        ok = segment.parse(payload);
        if (ok)
            ok = name.parse(payload);
    }
    if (!ok)
        trace.info(requestTrailStoreMetaInfoErrorMessage);
    return ok;
}

int CNavExDeviceTrailManagement::requestHRI_TrailVisibility(const CMostHandle &handle, CNavSegmentId &segment, int &visible)
{
    int ok = 0;
    CHBTrace trace(&requestTrailVisibilityTrace);
    CNavExTrailVisibilityFunction &function = m_device->trailVisibility();
    if (handle.session() != 0xffff) {
        trace.info(requestTrailVisibilityAckMessage);
    } else {
        visible = function.visible();
        CMostPayload payload(function.segment());
        ok = segment.parse(payload);
    }
    if (!ok)
        trace.info(requestTrailVisibilityErrorMessage);
    return ok;
}

int CNavExDeviceTrailManagement::requestHRI_TrailDelete(const CMostHandle &handle, CNavSegmentId &segment)
{
    int ok = 0;
    CHBTrace trace(&requestTrailDeleteTrace);
    CNavExTrailDeleteFunction &function = m_device->trailDelete();
    if (handle.session() != 0xffff) {
        trace.info(requestTrailDeleteAckMessage);
    } else {
        CMostPayload payload(function.segment());
        ok = segment.parse(payload);
    }
    if (!ok)
        trace.info(requestTrailDeleteErrorMessage);
    return ok;
}
