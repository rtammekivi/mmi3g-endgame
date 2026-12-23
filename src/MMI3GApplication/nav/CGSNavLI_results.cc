/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CGSNavDescriptionC1ERK12CNavLocation=0x08343194 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN12CNavLocationD2Ev=0x080ff20c _ZN17CGSNavGeoLocationC1ERK12CNavLocation=0x08dbb8e8 _ZN17CNavValueListPageC1ERKS_=0x081018e0 _ZN17CNavValueListPageD1Ev=0x08100ca8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGSNavLI.h"

extern const CHBTraceInfo traceInfo __asm__("d_09d0fa30");
extern const char detailsForCountryText[] __asm__("s_09850fe4");
extern const char transformPositionText[] __asm__("s_09850ff8");
extern const char destinationInvalidText[] __asm__("s_09851010");
extern const char emptyText[] __asm__("s_0985102c");
extern const char refinementText[] __asm__("s_09851030");
extern const char fullMatchText[] __asm__("s_09851044");

static inline int isEmpty(const CHBString &text)
{
    return text.length() == 0;
}

void CGSNavLI::onDetailsForCountry()
{
    CHBTrace trace(&traceInfo);
    trace.info(detailsForCountryText);
    if (!m_proxy)
        return;
    int state;
    CGSNavDescription details(m_proxy->getLI_LocationDetails(state));
    if (state == NAV_STATE_VALID) {
        CGSNavGeoLocation position(details);
        if (position.size() > 0) {
            trace.info(transformPositionText);
            m_proxy->requestLI_GetLocationDescriptionTransform(m_events.listener(0x8000000a), position);
        } else {
            callHandler();
        }
    }
}

void CGSNavLI::processDestinationInvalid()
{
    CHBTrace trace(&traceInfo);
    trace.info(destinationInvalidText);
    m_matchResult = 1;
    if (m_criterion == NAV_LD_CROSSING && m_proxy) {
        m_townLocation = *m_location.location();
        CHBString value(emptyText);
        m_townLocation.set(NAV_LD_CROSSING, value);
        m_proxy->requestLI_GetSpeakableContent(m_events.listener(0x80000006), m_townLocation, m_name);
    } else {
        m_result.set(emptyText, 1, 0, &m_townLocation);
    }
}

void CGSNavLI::processRefinement()
{
    CHBTrace trace(&traceInfo);
    trace.info(refinementText);
    if (!m_proxy)
        return;
    if (isEmpty(m_name)) {
        m_result.set(m_name, m_matchResult, 0, &m_townLocation);
        return;
    }
    m_isTownMissing = 0;
    m_matchResult = 0;
    CHBString value(emptyText);
    m_townLocation.set(NAV_LD_DETAIL, value);
    m_proxy->requestLI_GetSpeakableContent(m_events.listener(0x80000006), m_townLocation, m_name);
}

void CGSNavLI::processFullMatch()
{
    CHBTrace trace(&traceInfo);
    trace.info(fullMatchText);
    m_isTownMissing = (m_criterion == 6 || m_criterion == NAV_LD_STREET || m_criterion == 4) && !m_townLocation.containsId(NAV_LD_TOWN);
    if (m_isTownMissing && m_proxy) {
        CNavLocation location(m_townLocation);
        location.set(NAV_LD_TOWN, CHBString());
        CHBString anchor;
        m_proxy->requestLocationQuery(m_events.listener(0x80000000), location, 1, 0, 0, 1, anchor, 20);
    } else {
        m_result.set(emptyText, 2, 0, &m_townLocation);
    }
}

void CGSNavLI::responseValueList()
{
    if (!m_proxy)
        return;
    int state;
    CNavValueListPage values(m_proxy->getLI_Data(state));
    if (state == NAV_STATE_VALID) {
        switch (values.count()) {
        case 0:
            if (m_townLocation.containsId(NAV_LD_POI_GEO_POS)) {
                m_townLocation.remove(NAV_LD_POI_GEO_POS);
                m_townLocation.remove(NAV_LD_RADIUS);
            }
            m_matchResult = 2;
            m_result.set(emptyText, 2, 0, &m_townLocation);
            break;
        case 1:
            m_matchResult = 2;
            if (m_isTownRequested) {
                m_townLocation.set(NAV_LD_TOWN, values.at(0).m_name);
                if (m_townLocation.containsId(NAV_LD_POI_GEO_POS)) {
                    m_townLocation.remove(NAV_LD_POI_GEO_POS);
                    m_townLocation.remove(NAV_LD_RADIUS);
                }
                if (m_proxy)
                    m_proxy->requestOrigin(m_events.listener(0x8000000d), m_townLocation);
            } else {
                m_result.set(emptyText, 2, 0, &m_townLocation);
            }
            break;
        default:
            if (isEmpty(m_name)) {
                m_result.set(emptyText, 2, 0, &m_townLocation);
                return;
            }
            m_matchResult = 0;
            CHBString value(emptyText);
            m_townLocation.set(NAV_LD_TOWN, value);
            m_proxy->requestLI_GetSpeakableContent(m_events.listener(0x80000006), m_townLocation, m_name);
        }
    }
}
