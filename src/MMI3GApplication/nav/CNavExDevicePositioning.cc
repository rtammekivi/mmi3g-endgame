/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN14CNavByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN14CNavByteReaderD1Ev=0x08df0cec _ZN11CMostHandleC1Ev=0x08defd08 _ZN11CMostHandleD1Ev=0x08defd54 _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN18CNavSegmentIdValueC1Ev=0x081b030c _ZN18CNavSegmentIdValueD1Ev=0x081b0388 _ZN20CNavDeviationRequestC1Ev=0x08e3ddb4 _ZN20CNavDeviationRequestD1Ev=0x08e3ddd0 _ZN17CNavDeviationListC1Ev=0x08e3ecec _ZN17CNavDeviationListD1Ev=0x08e3ed6c hbEmptyString=0x09a31390 _ZN29CNavExDevicePositioningClientC1Ev=0x08e24574 _ZTV23CNavExDevicePositioning=0x09864064 _ZN23CNavExDevicePositioningC1Ei=0x08e245c4 */
#include "CNavExDevicePositioning.h"

extern const CHBTraceInfo setPositionTrace __asm__("d_09d10964");

CNavExDevicePositioning::CNavExDevicePositioning(int instance)
    : m_instance(instance), m_device(CNavExRemoteDevice::create(instance, &m_client, 0)), m_buffer(2048)
{
    registerClients();
}

int CNavExDevicePositioning::setPos_Position(CNavPosition &position)
{
    CHBTrace trace(&setPositionTrace);
    CNavExPositionSettingFunction &function = m_device->positionSetting();
    position.m_mask = function.mask();
    position.m_longitude = function.longitude();
    position.m_latitude = function.latitude();
    position.m_direction = function.direction();
    position.m_height = function.height();
    return 1;
}
