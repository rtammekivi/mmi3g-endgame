/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN14CNavByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN14CNavByteReaderD1Ev=0x08df0cec _ZN11CMostHandleC1Ev=0x08defd08 _ZN11CMostHandleD1Ev=0x08defd54 _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN18CNavSegmentIdValueC1Ev=0x081b030c _ZN18CNavSegmentIdValueD1Ev=0x081b0388 _ZN20CNavDeviationRequestC1Ev=0x08e3ddb4 _ZN20CNavDeviationRequestD1Ev=0x08e3ddd0 _ZN17CNavDeviationListC1Ev=0x08e3ecec _ZN17CNavDeviationListD1Ev=0x08e3ed6c hbEmptyString=0x09a31390 _ZN29CNavExLogdevPositioningClientC1Ev=0x08e2d8e8 _ZTV23CNavExLogdevPositioning=0x09867864 _ZN23CNavExLogdevPositioningC1Ei=0x08e2d938 */
#include "CNavExLogdevPositioning.h"

extern const CHBTraceInfo setPositionTrace __asm__("d_09d10e24");
extern const char setPositionErrorMessage[] __asm__("s_098678ac");
extern const CHBTraceInfo responsePositionInfoTrace __asm__("d_09d10e18");
extern const CHBTraceInfo responsePositionTrace __asm__("d_09d10e0c");
extern const CHBTraceInfo responseVicinityDescriptionTrace __asm__("d_09d10df4");
extern const char responseVicinityDescriptionErrorMessage[] __asm__("s_0986791c");

CNavExLogdevPositioning::CNavExLogdevPositioning(int instance)
    : m_instance(instance), m_device(CNavExLogicalDevice::create(instance, &m_client, 0)), m_buffer(2048), m_session(-1)
{
}

void CNavExLogdevPositioning::setPos_Position(const CNavPosition &position)
{
    CHBTrace trace(&setPositionTrace);
    CNavExPositionSettingLogdevFunction &function = m_device->positionSetting();
    if (function.setMask(position.m_mask) && function.setLongitude(position.m_longitude) && function.setLatitude(position.m_latitude) && function.setDirection(position.m_direction) && function.setHeight(position.m_height)) {
        function.prepare();
        function.sendRequest();
    } else {
        trace.info(setPositionErrorMessage);
    }
}

int CNavExLogdevPositioning::responsePos_PositionInfo(CNavPositionInfo &position)
{
    CHBTrace trace(&responsePositionInfoTrace);
    CNavExPositionInfoLogdevFunction &function = m_device->positionInfo();
    position.m_longitude = function.longitude().longValue();
    position.m_latitude = function.latitude().longValue();
    position.m_state = (unsigned char)function.state().value();
    position.m_direction = function.direction().value();
    position.m_quality = function.quality().value();
    position.m_height = function.height().signedShortValue();
    position.m_satellites = function.satellites().value();
    position.m_slope = function.slope().signedValue();
    position.m_speed = function.speed().shortValue();
    position.m_zone = function.zone().value();
    position.m_zoneLetter = function.zoneLetter().value();
    position.m_fix = function.fix().value();
    position.m_source = function.source().value();
    position.m_accuracy = function.accuracy().value();
    return 1;
}

int CNavExLogdevPositioning::responsePos_Position(CNavPosition &position)
{
    CHBTrace trace(&responsePositionTrace);
    CNavExPositionSettingLogdevFunction &function = m_device->positionSetting();
    position.m_mask = function.mask().shortValue();
    position.m_longitude = function.longitude().longValue();
    position.m_latitude = function.latitude().longValue();
    position.m_direction = function.direction().value();
    position.m_height = function.height().signedShortValue();
    return 1;
}

int CNavExLogdevPositioning::responsePos_VicinityDescription(CNavLocationCriteria &country, CNavLocationCriteria &city, CNavLocationCriteria &street)
{
    int ok = 0;
    CHBTrace trace(&responseVicinityDescriptionTrace);
    CNavExVicinityDescriptionLogdevFunction &function = m_device->vicinityDescription();
    country.clear();
    city.clear();
    street.clear();
    {
        CMostPayload payload = function.description().payload();
        ok = country.parse(payload);
        if (ok)
            ok = city.parse(payload);
        if (ok)
            ok = street.parse(payload);
    }
    if (!ok)
        trace.info(responseVicinityDescriptionErrorMessage);
    return ok;
}
