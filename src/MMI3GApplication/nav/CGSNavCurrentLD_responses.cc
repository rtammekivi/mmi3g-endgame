/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CNavGeoPosD2Ev=0x0834043a _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN12CNavLocationD2Ev=0x080ff20c _ZN17CGSNavDescriptionC1ERK12CNavLocation=0x08343194 _ZN17CGSNavGeoPositionC1ERK10CNavGeoPos=0x08340424 _ZN20CGSNavDetailLocationC1ERK12CNavLocation=0x08dc3454 _ZN20CGSNavRegionLocationC1ERK12CNavLocation=0x08dc6a70 _ZN23CGSNavSatellitePositionC1ERK12CNavPosition=0x0833c894 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CNavRouteC1ERKS_=0x0833ee94 _ZN9CNavRouteD1Ev=0x0833edd4 */
#include "CGSNavCurrentLD.h"

extern const CHBTraceInfo traceInfo __asm__("d_09d0fa60");
extern const char completeText[] __asm__("s_09851318");
extern const char incompleteText[] __asm__("s_09851324");
extern const char getFormat[] __asm__("s_09851348");
extern const char workingText[] __asm__("s_09851360");
extern const char detailText[] __asm__("s_09851374");
extern const char updateFormat[] __asm__("s_09851388");
extern const char routeText[] __asm__("s_098513ec");
extern const char textFormat[] __asm__("s_09851404");
extern const char poiFormat[] __asm__("s_09851408");
extern const char entryFormat[] __asm__("s_09851420");
extern const char separatorText[] __asm__("s_09851428");
extern const char enterFormat[] __asm__("s_0985142c");
extern const char liFormat[] __asm__("s_09851458");
extern const char riFormat[] __asm__("s_09851470");
extern const char detailsFormat[] __asm__("s_09851488");
extern const char positionText[] __asm__("s_09851498");
extern const char transformationFormat[] __asm__("s_09851548");

void CGSNavCurrentLD::onCurrentAppLDGet()
{
    CHBTrace trace(&traceInfo);
    trace.info(getFormat, m_isComplete ? completeText : incompleteText);
    m_isAppLDComplete.set(m_isComplete);
}

void CGSNavCurrentLD::getLocation(int isDetail)
{
    CHBTrace trace(&traceInfo);
    if (!isDetail) {
        trace.info(workingText);
        m_locationAttribute.set(&m_location);
    } else {
        trace.info(detailText);
        m_locationAttribute.set(&m_detailLocation);
    }
}

void CGSNavCurrentLD::onCurrentAppLDUpdate()
{
    CHBTrace trace(&traceInfo);
    trace.info(updateFormat, m_isComplete ? completeText : incompleteText);
    m_isAppLDUpdated.set(m_isComplete);
}

void CGSNavCurrentLD::responseRG_CurrentRoute()
{
    CHBTrace trace(&traceInfo);
    trace.info(routeText);
    if (!m_proxy)
        return;
    int state;
    CNavRoute route(m_proxy->getRG_CurrentRoute(state));
    if (state == NAV_STATE_VALID) {
        m_isComplete = 1;
        const CNavLocation &location = route.getDetails(m_index).getDescription();
        m_location = location;
        const CNavLocation &detailLocation = route.getDetails(m_index).getLocation();
        m_detailLocation = detailLocation;
        trace.info(textFormat, m_location.toString().c_str());
        m_countryCommand.start();
        m_command.start();
    }
}

void CGSNavCurrentLD::responsePOI_CurrentLD()
{
    CHBTrace trace(&traceInfo);
    if (!m_proxy)
        return;
    int state;
    m_location = m_proxy->getPOI_CurrentLD(state);
    if (state == NAV_STATE_VALID) {
        trace.info(poiFormat, m_location.toString().c_str());
        if (m_finishCommand.id() != 2) {
            m_detailLocation = m_location;
            {
                CNavLocation location(m_location);
                m_locationValue.set(location);
            }
            CHBString text;
            for (int i = 0; i < m_location.size(); i++) {
                CHBString item;
                item.format(entryFormat, m_location.entry(i).getCriterion(), m_location.entry(i).getValue().c_str());
                if (i > 0)
                    text.append(separatorText);
                text.append(item);
            }
            trace.info(enterFormat, text.c_str());
        }
    }
}

void CGSNavCurrentLD::responseLI_CurrentLD()
{
    CHBTrace trace(&traceInfo);
    if (!m_proxy)
        return;
    int state;
    m_location = m_proxy->getLI_CurrentLD(state);
    if (state == NAV_STATE_VALID) {
        trace.info(liFormat, m_location.toString().c_str());
        if (m_finishCommand.id() != 2) {
            m_detailLocation = m_location;
            {
                CNavLocation location(m_location);
                m_locationValue.set(location);
            }
            CHBString text;
            for (int i = 0; i < m_location.size(); i++) {
                CHBString item;
                item.format(entryFormat, m_location.entry(i).getCriterion(), m_location.entry(i).getValue().c_str());
                if (i > 0)
                    text.append(separatorText);
                text.append(item);
            }
            trace.info(enterFormat, text.c_str());
        }
    }
}

void CGSNavCurrentLD::responseRI_LocationDetails()
{
    CHBTrace trace(&traceInfo);
    if (!m_proxy)
        return;
    int state;
    const CNavLocationDetails &details = m_proxy->getLI_LocationDetails(state);
    if (state == NAV_STATE_VALID) {
        trace.info(riFormat, details.getDescription().toString().c_str());
        if (m_finishCommand.id() != 2) {
            m_location = details.getDescription();
            m_detailLocation = details.getLocation();
            {
                CNavLocation location(m_location);
                m_locationValue.set(location);
            }
            CHBString text;
            for (int i = 0; i < m_location.size(); i++) {
                CHBString item;
                item.format(entryFormat, m_location.entry(i).getCriterion(), m_location.entry(i).getValue().c_str());
                if (i > 0)
                    text.append(separatorText);
                text.append(item);
            }
            trace.info(enterFormat, text.c_str());
        }
    }
}

void CGSNavCurrentLD::responseLI_GetDetails()
{
    CHBTrace trace(&traceInfo);
    if (!m_appProxy)
        return;
    int state;
    CGSNavDescription details(m_appProxy->getLI_LocationDetails(state));
    if (state == NAV_STATE_VALID) {
        if (m_finishCommand.id() == 1) {
            if (details.size() > 0) {
                m_isComplete = details.containsId(NAV_LD_NAV_ID);
                CGSNavRegionLocation region(m_detailLocation);
                CGSNavDetailLocation detail(details);
                m_detailLocation = CGSNavDescription(region);
                m_detailLocation += CGSNavDescription(detail);
            } else {
                int isComplete = 0;
                m_isComplete = isComplete;
            }
        } else {
            CGSNavRegionLocation region(details);
            CGSNavDetailLocation detail(m_detailLocation);
            m_detailLocation = CGSNavDescription(region);
            m_detailLocation += CGSNavDescription(detail);
        }
        trace.info(detailsFormat, m_detailLocation.toString().c_str());
        m_finishCommand.finish();
    }
}

void CGSNavCurrentLD::responseSO_Position()
{
    CHBTrace trace(&traceInfo);
    if (!m_proxy)
        return;
    int state;
    CGSNavSatellitePosition position(m_proxy->getSO_Position(state));
    if (state == NAV_STATE_VALID) {
        trace.info(positionText);
        CGSNavGeoPosition coordinates(position.getCoordinates());
        m_location.clear();
        m_location.set(NAV_LD_GEO_POS, coordinates);
        m_detailLocation = m_location;
        m_proxy->cancelNotification(0xc000001c, m_events.listener(0xc000001c));
        trace.info(textFormat, m_location.toString().c_str());
        m_countryCommand.start();
        m_command.start();
    }
}

void CGSNavCurrentLD::responseTransformation()
{
    CHBTrace trace(&traceInfo);
    if (!m_appProxy)
        return;
    int state;
    CGSNavDescription transformation(m_appProxy->getLI_LocationDetails(state));
    if (state == NAV_STATE_VALID) {
        trace.info(transformationFormat, transformation.toString().c_str());
        CGSNavRegionLocation region(transformation);
        CGSNavDetailLocation detail(m_detailLocation);
        int isCountryMissing = 0;
        if (!region.isEmpty() && !region.containsId(279))
            isCountryMissing = 1;
        m_detailLocation = CGSNavDescription(region);
        m_detailLocation += CGSNavDescription(detail);
        if (isCountryMissing) {
            m_group.setStep(1);
            m_countryCommand.start();
            m_group.resetStep();
        }
        m_finishCommand.finish();
    }
}
