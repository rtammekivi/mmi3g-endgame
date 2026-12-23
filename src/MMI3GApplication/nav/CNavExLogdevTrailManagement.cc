/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN14CNavByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN14CNavByteReaderD1Ev=0x08df0cec _ZN11CMostHandleC1Ev=0x08defd08 _ZN11CMostHandleD1Ev=0x08defd54 _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN18CNavSegmentIdValueC1Ev=0x081b030c _ZN18CNavSegmentIdValueD1Ev=0x081b0388 _ZN20CNavDeviationRequestC1Ev=0x08e3ddb4 _ZN20CNavDeviationRequestD1Ev=0x08e3ddd0 _ZN17CNavDeviationListC1Ev=0x08e3ecec _ZN17CNavDeviationListD1Ev=0x08e3ed6c hbEmptyString=0x09a31390 _ZN33CNavExLogdevTrailManagementClientC1Ev=0x08e28d6c _ZTV27CNavExLogdevTrailManagement=0x098657cc _ZN27CNavExLogdevTrailManagementC1Ei=0x08e28dbc */
#include "CNavExLogdevTrailManagement.h"

extern const CHBTraceInfo requestTrailStoreTrace __asm__("d_09d10b84");
extern const char requestTrailStoreErrorMessage[] __asm__("s_0986581c");
extern const CHBTraceInfo requestTrailStoreMetaInfoTrace __asm__("d_09d10b78");
extern const char requestTrailStoreMetaInfoErrorMessage[] __asm__("s_09865858");
extern const CHBTraceInfo requestTrailVisibilityTrace __asm__("d_09d10b6c");
extern const char requestTrailVisibilityErrorMessage[] __asm__("s_0986589c");
extern const CHBTraceInfo requestTrailDeleteTrace __asm__("d_09d10b60");
extern const char requestTrailDeleteErrorMessage[] __asm__("s_098658dc");

CNavExLogdevTrailManagement::CNavExLogdevTrailManagement(int instance)
    : m_instance(instance), m_device(CNavExLogicalDevice::create(instance, &m_client, 0)), m_buffer(2048)
{
}

void CNavExLogdevTrailManagement::requestWP_TrailStore(const int &start, const int &count, const unsigned short &fields, const CNavWritable &filter, const CNavDataObject &name, const CNavSegmentId &segment)
{
    CHBTrace trace(&requestTrailStoreTrace);
    CNavExTrailStoreLogdevFunction &function = m_device->trailStore();
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    int ok = filter.write(buffer);
    if (ok)
        ok = name.write(buffer);
    if (ok)
        ok = segment.write(buffer);
    if (ok) {
        function.setStart(start);
        function.setCount(count);
        function.setFields(fields);
        ok = function.setTrail(buffer);
    }
    if (ok && function.prepare())
        function.sendRequest();
    else
        trace.info(requestTrailStoreErrorMessage);
}

void CNavExLogdevTrailManagement::requestWP_TrailStore(const int &start, const int &count, const unsigned short &fields, const CNavWritable &filter, const CNavDataBuffer &name, const CNavSegmentId &segment)
{
    CHBTrace trace(&requestTrailStoreTrace);
    CNavDeviationList list;
    int size = name.size();
    list.append(size).store(name.data(), size);
    requestWP_TrailStore(start, count, fields, filter, list, segment);
}

void CNavExLogdevTrailManagement::requestHRI_TrailStoreMetaInfo(const CNavSegmentId &segment, const CNavDataObject &name)
{
    CHBTrace trace(&requestTrailStoreMetaInfoTrace);
    CNavExTrailStoreMetaInfoLogdevFunction &function = m_device->trailStoreMetaInfo();
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    if (segment.write(buffer) && name.write(buffer) && function.setTrail(buffer) && function.prepare())
        function.sendRequest();
    else
        trace.info(requestTrailStoreMetaInfoErrorMessage);
}

void CNavExLogdevTrailManagement::requestHRI_TrailStoreMetaInfo(const CNavSegmentId &segment, const CNavDataBuffer &name)
{
    CHBTrace trace(&requestTrailStoreMetaInfoTrace);
    CNavDeviationList list;
    int size = name.size();
    list.append(size).store(name.data(), size);
    requestHRI_TrailStoreMetaInfo(segment, list);
}

void CNavExLogdevTrailManagement::requestHRI_TrailVisibility(const CNavSegmentId &segment, const int &visible)
{
    CHBTrace trace(&requestTrailVisibilityTrace);
    CNavExTrailVisibilityLogdevFunction &function = m_device->trailVisibility();
    int visibility = visible;
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    if (segment.write(buffer) && function.setVisible(visibility) && function.setSegment(buffer) && function.prepare())
        function.sendRequest();
    else
        trace.info(requestTrailVisibilityErrorMessage);
}

void CNavExLogdevTrailManagement::requestHRI_TrailDelete(const CNavSegmentId &segment)
{
    CHBTrace trace(&requestTrailDeleteTrace);
    CNavExTrailDeleteLogdevFunction &function = m_device->trailDelete();
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    if (segment.write(buffer) && function.setSegment(buffer) && function.prepare())
        function.sendRequest();
    else
        trace.info(requestTrailDeleteErrorMessage);
}
