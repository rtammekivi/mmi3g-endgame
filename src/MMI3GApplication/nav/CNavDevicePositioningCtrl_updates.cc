/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CMostHandleC1Eiii=0x08defd28 _ZN11CMostHandleD1Ev=0x08defd54 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CPositionInfoC1ERKS_=0x081d5b1c _ZN13CPositionInfoD1Ev=0x081d5b30 _ZN15CHBLogdevStreamC1Ei=0x08defe44 _ZN15CHBLogdevStreamD1Ev=0x08defea8 */
#include "CNavDevicePositioningCtrl.h"

extern const CHBTraceInfo sendErrorTrace __asm__("d_09a75f78");
extern const char sendErrorText[] __asm__("s_0940c504");

void CNavDevicePositioningCtrl::updatePosition(const SNCUpdate &)
{
    CPositionProperty &property = m_fblock->position();
    CPositionInfo info(m_proxy->m_position);
    property.setQuality(info.m_quality);
    property.setLongitude(info.m_longitude);
    property.setLatitude(info.m_latitude);
    property.setHeight(info.m_height);
    property.setHeading(info.m_heading);
    property.setCountry(info.m_country);
    property.setState(info.m_state);
    property.setCity(info.m_city);
    property.setDistrict(info.m_district);
    property.setStreet(info.m_street);
    if (property.setCrossing(info.m_crossing))
        property.send();
}

void CNavDevicePositioningCtrl::updateGpsInfo(const SNCUpdate &)
{
    CGpsInfoProperty &property = m_fblock->gpsInfo();
    const CGpsInfo &info = m_proxy->m_gps;
    property.setFix(info.m_fix);
    property.setVisible(info.m_visible);
    property.setUsed(info.m_used);
    property.setHdop(info.m_hdop);
    property.setVdop(info.m_vdop);
    property.setPdop(info.m_pdop);
    if (property.setTime(info.m_time))
        if (!property.send()) {
        }
}

void CNavDevicePositioningCtrl::updatePositionDescription(const SNCUpdate &)
{
    CPositionDescriptionProperty &property = m_fblock->positionDescription();
    const CPositionDescription &description = m_proxy->m_description;
    property.setLongitude(description.m_longitude);
    property.setLatitude(description.m_latitude);
    property.setHeading(description.m_heading);
    property.setCountry(description.m_country);
    property.setState(description.m_state);
    property.setCity(description.m_city);
    property.setDistrict(description.m_district);
    property.setStreet(description.m_street);
    property.setCrossing(description.m_crossing);
    CHBLogdevStream text(16);
    description.m_text.serialize(text);
    if (property.setText(text))
        property.send();
}

void CNavDevicePositioningCtrl::handlePositionSearch(const SNCUpdate &)
{
    CMostHandle handle = m_proxy->m_handle;
    m_device.responsePositionSearch(handle, m_proxy->m_searchResult[0]);
}

void CNavDevicePositioningCtrl::handlePositionConversion(const SNCUpdate &)
{
    CPositionConversionProperty &property = m_fblock->positionConversion();
    if (property.setPosition(m_proxy->m_convertedPosition)) {
        CMostHandle handle = m_proxy->m_handle;
        property.setTarget(handle.target());
        property.send();
    }
}

void CNavDevicePositioningCtrl::handleSendMOSTError(const SNCUpdate &)
{
    CHBTrace trace(&sendErrorTrace);
    CMostHandle handle = m_proxy->m_handle;
    unsigned id = m_proxy->errorId();
    int code = m_proxy->errorCode();
    int info = m_proxy->errorInfo();
    CHBLogdevStream data(4);
    if (info)
        data.appendByte(info);
    CNavFblockProperty *property = 0;
    switch (id) {
    case 0x80000001:
        property = &m_fblock->positionSearch();
        break;
    case 0x80000003:
        property = &m_fblock->positionConversion();
        break;
    }
    if (property) {
        property->sendError(handle, code, data);
        trace.info(sendErrorText, id, code, info);
    }
}
