/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN9CHBStringaSERKS_=0x080641d0 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN10CNavGeoPosC1ERKS_=0x08340424 _ZN12CNavSignpostC1Ev=0x08340e70 _ZN12CNavSignpostD1Ev=0x08052a70 _ZN18CStreetDescriptionC1Ev=0x08da8980 _ZN18CStreetDescriptionD1Ev=0x08da89a0 */
#define CNAVGEOPOS_COPY
#define CSTREETDESCRIPTION_OUT_OF_LINE
#include "CGNavDCHelperObject.h"

CGMapPosition toMapPosition(const CNavGeoPos &position) __asm__("FUN_08d67040");

static inline void setPosition(CGMapPosition &position, CGMapPosition value)
{
    position = value;
}

void CGNavDCHelper::updateGuidanceState()
{
    int state;
    m_guidanceState = m_proxy->getRouteGuidance(state).getState();
    if (state != NAV_STATE_VALID)
        m_guidanceState = 255;
}

void CGNavDCHelper::updateVehiclePosition()
{
    m_isVicinityPending = 1;
}

void CGNavDCHelper::updatePosition()
{
    notify(7);
}

void CGNavDCHelper::updateCountryAbbreviation()
{
    m_countryAbbreviation = m_proxy->getCountryAbbreviation();
    notify(9);
}

void CGNavDCHelper::updateManeuverInfo()
{
    int state;
    m_maneuverInfo = m_proxy->getManeuverInfo(state);
    notify(3);
}

void CGNavDCHelper::updateManeuverDistance()
{
    int state;
    m_maneuverDistance = m_proxy->getManeuverDistance(state);
    if (state == NAV_STATE_VALID)
        notify(4);
}

void CGNavDCHelper::requestVicinityDescription()
{
    if (m_isVicinityPending == 1) {
        {
            CNavLocation location;
            m_proxy->requestVicinityDescription(this, location, 1, 26624);
        }
        m_isVicinityPending = 0;
    }
}

void CGNavDCHelper::updateRoadLocation()
{
    CNavGeoPos position;
    if (m_proxy->getError() == 0)
        m_roadLocation = m_proxy->getLocation();
    else
        m_roadLocation = CNavLocation();
    if (m_roadLocation.get(NAV_LD_GEO_POS, position) == 1)
        setPosition(m_mapPosition, toMapPosition(CNavGeoPos(position)));
    else
        setPosition(m_mapPosition, CGMapPosition(0.0, 0.0));
    notify(2);
}

void CGNavDCHelper::updateVehicleLocation()
{
    if (m_proxy->getError() == 0)
        m_vehicleLocation = m_proxy->getLocation();
    else
        m_vehicleLocation = CNavLocation();
    notify(1);
}

void CGNavDCHelper::updateRoadClass()
{
    int state;
    CStreetDescription description;
    CNavSignpost signpost;
    signpost = m_proxy->getSignpost(state);
    if (state == NAV_STATE_VALID) {
        signpost.getDescription(description);
        if (!description.m_street.isEmpty()) {
            m_roadClass = description.m_roadClass;
            notify(5);
        }
    }
}

void CGNavDCHelper::processEvent(const CHBEventBase &event)
{
    switch (event.m_id) {
    case 0x8000000a:
        updateVehicleLocation();
        break;
    case 0x80000003:
        updateRoadLocation();
        break;
    case 0xc000000a:
        requestVicinityDescription();
        break;
    case 0xc000002b:
        updateGuidanceState();
        break;
    case 0xc0000039:
        updateManeuverInfo();
        break;
    case 0xc0000003:
        updateManeuverDistance();
        break;
    case 0xc0000001:
        updateVehiclePosition();
        break;
    case 0xc0000000:
        updatePosition();
        break;
    case 0x80000009:
        updateRoadClass();
        break;
    case 0x80000005:
        updateCountryAbbreviation();
        break;
    }
}
