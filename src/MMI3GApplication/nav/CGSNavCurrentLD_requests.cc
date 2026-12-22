/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CNavLocationD2Ev=0x080ff20c _ZN17CGSNavDescriptionC1ERK12CNavLocation=0x08343194 _ZN17CGSNavGeoLocationC1ERK12CNavLocation=0x08dbb8e8 _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN20CGSNavRegionLocationC1ERK12CNavLocation=0x08dc6a70 _ZN21CGSNavPhonemeLocationC1ERK12CNavLocation=0x08dc6cbc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGSNavCurrentLD.h"

extern const CHBTraceInfo traceInfo __asm__("d_09d0fa60");
extern const char emptyText[] __asm__("s_098514cc");
extern const char currentUpdatedText[] __asm__("s_098514b0");
extern const char distributeText[] __asm__("s_098514d0");
extern const char denotifyRouteText[] __asm__("s_098514e0");
extern const char denotifyPositionText[] __asm__("s_098514f8");
extern const char navigableText[] __asm__("s_09851510");
extern const char countryFormat[] __asm__("s_09851524");
extern const char phonemeFormat[] __asm__("s_09851560");
extern const GSNavCurrentLDCallback detailsCallback __asm__("d_09851570");

void CGSNavCurrentLD::onLI_CurrentLDUpdated()
{
    CHBTrace trace(&traceInfo);
    trace.info(currentUpdatedText);
    if (m_isComplete && m_proxy) {
        CNavLocationDetails details(m_location, CHBString(emptyText));
        m_proxy->requestRI_SetLocation(m_events.listener(0x80000009), details, 1);
    } else {
        m_finishCommand.finish();
    }
}

void CGSNavCurrentLD::attach()
{
    m_proxy = m_proxyReference.proxy();
    m_appProxy = m_appProxyReference.proxy();
    if (m_proxy) {
        m_proxy->requestNotification(0xc000003e, m_events.listener(0xc000003e));
        m_proxy->requestNotification(0xc0000010, m_events.listener(0xc0000010));
        m_proxy->requestNotification(0xc0000033, m_events.listener(0xc0000033));
    }
}

void CGSNavCurrentLD::distributeLD()
{
    CHBTrace trace(&traceInfo);
    trace.info(distributeText);
    if (!m_location.containsId(NAV_LD_CRITERION) && m_proxy)
        m_proxy->requestLI_SetCurrentLD(m_events.listener(0x80000001), m_location, 1, 1);
    else
        onLI_CurrentLDUpdated();
}

void CGSNavCurrentLD::denotifyRG_CurrentRoute()
{
    CHBTrace trace(&traceInfo);
    trace.info(denotifyRouteText);
    m_proxy->cancelNotification(0xc0000009, m_events.listener(0xc0000009));
}

void CGSNavCurrentLD::denotifySO_PosPosition()
{
    CHBTrace trace(&traceInfo);
    trace.info(denotifyPositionText);
    m_proxy->cancelNotification(0xc000001c, m_events.listener(0xc000001c));
}

void CGSNavCurrentLD::checkIfNavigable()
{
    CHBTrace trace(&traceInfo);
    trace.info(navigableText);
    if (m_appProxy)
        m_appProxy->requestLI_GetDetails(m_appEvents.listener(0x80000003), m_location);
    else
        m_finishCommand.finish();
}

void CGSNavCurrentLD::checkCountry()
{
    CHBTrace trace(&traceInfo);
    trace.info(countryFormat, m_detailLocation.toString().c_str());
    if (!m_detailLocation.containsId(279) && m_appProxy) {
        CGSNavRegionLocation region(m_detailLocation);
        CGSNavGeoLocation geo(m_detailLocation);
        if (region.size() > 0)
            m_appProxy->requestLI_GetDetails(m_appEvents.listener(0x80000003), region);
        else if (geo.size() > 0)
            m_appProxy->requestLI_GetLocationDescriptionTransform(m_appEvents.listener(0x8000000a), geo);
        else
            m_appProxy->requestLI_GetDetails(m_appEvents.listener(0x80000003), m_location);
    } else {
        m_finishCommand.finish();
    }
}

void CGSNavCurrentLD::responsePhoneme()
{
    CHBTrace trace(&traceInfo);
    if (!m_appProxy)
        return;
    int state;
    CGSNavDescription details(m_appProxy->getLI_LocationDetails(state));
    if (state == NAV_STATE_VALID) {
        CGSNavPhonemeLocation phoneme(details);
        trace.info(phonemeFormat, phoneme.toString().c_str());
        if (phoneme.size() > 0)
            m_phoneme.set(phoneme.entry(0).getValue());
        else
            m_phoneme.set(CHBString(emptyText));
        m_appEvents.disconnect(0x80000003);
        m_appEvents.connect(0x80000003, detailsCallback);
    }
}
