/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: sscanf=0x0804b4d8 _ZN13CGSNavPoiDataC2Ev=0x08dc1f30 _ZN14CNavStringListC1ERKS_=0x0806c508 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN16CGSNavPoiCommandC1Ei=0x08daf050 _ZN19CGSNavIndexLocationC1ERK12CNavLocation=0x08dc2344 _ZN12CNavLocationD2Ev=0x080ff20c _ZN19CGSNavValueLocationC1ERK12CNavLocation=0x08dc2380 _ZN20CGSNavStreetLocationC1Ev=0x08dc0ae4 _ZN22CSGNavAppEventListenerC2Ev=0x08108aec _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CGSNavPOIC1Ei=0x08dc21e4 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV9CGSNavPOI=0x09850d04 */
#include "CGSNavPOI.h"

extern "C" int sscanf(const char *text, const char *format, ...);

extern const CHBTraceInfo traceInfo __asm__("d_09d0fa0c");
extern const CHBTraceInfo prepareTraceInfo __asm__("d_09d0fa00");
extern const char emptyText[] __asm__("s_09850d30");
extern const char infoRequest[] __asm__("s_09850d34");
extern const GSNavPoiCallback attachCallback __asm__("d_09850d38");
extern const char infoFormat[] __asm__("s_09850d50");
extern const char countFormat[] __asm__("s_09850d68");
extern const char prepareValueFormat[] __asm__("s_09850d70");
extern const char prepareIndexFormat[] __asm__("s_09850d94");

CGSNavPOI::CGSNavPOI(int id) : m_attachCommand(id), m_proxy(0)
{
    m_attachCommand.connect(this, attachCallback, 0, 0);
}

void CGSNavPOI::requestInfo()
{
    CHBTrace trace(&traceInfo);
    m_isLocationSet.set(0);
    m_poiLocation = *m_location.location();
    m_poiLocation.addCriterion(emptyText);
    CHBString filter(emptyText);
    CHBString request(infoRequest);
    if (m_proxy)
        m_proxy->requestLocationTexts(this, m_poiLocation, request, filter);
}

void CGSNavPOI::resetLocation()
{
    m_isLocationSet.set(0);
    m_poiLocation = *m_location.location();
}

void CGSNavPOI::processEvent(const CSGNavAppNotificationEvent &event)
{
    CHBTrace trace(&traceInfo);
    if (event.m_id == 0x8000000e && m_proxy) {
        int state;
        CNavStringList infos(m_proxy->getLI_LocationTexts(state));
        int count = 0;
        if (state == NAV_STATE_VALID) {
            if (infos.count() > 0) {
                trace.info(infoFormat, infos.at(0).c_str());
                sscanf(infos.at(0).c_str(), countFormat, &count);
            }
            m_isAvailable.set(count != 0);
        }
    }
}

void CGSNavPOI::prepareValueLD(int count)
{
    CHBTrace trace(&prepareTraceInfo);
    CGSNavIndexLocation indices(m_poiLocation);
    CGSNavValueLocation values(m_poiLocation);
    for (int i = values.size() - count; i > 0; i--)
        m_poiLocation.removeLast(NAV_LD_VALUE);
    for (int i = indices.size() - count - 1; i > 0; i--)
        m_poiLocation.removeLast(NAV_LD_CRITERION);
    trace.info(prepareValueFormat, m_poiLocation.toString().c_str());
}

void CGSNavPOI::prepareIndexLD(int count)
{
    CHBTrace trace(&prepareTraceInfo);
    CGSNavIndexLocation indices(m_poiLocation);
    CGSNavValueLocation values(m_poiLocation);
    for (int i = indices.size() - count; i > 0; i--)
        m_poiLocation.removeLast(NAV_LD_CRITERION);
    for (int i = values.size() - count; i > 0; i--)
        m_poiLocation.removeLast(NAV_LD_VALUE);
    trace.info(prepareIndexFormat, m_poiLocation.toString().c_str());
}

void CGSNavPOI::setAttribute(int count, int criterion, const CHBString &value)
{
    CHBTrace trace(&traceInfo);
    if (criterion == NAV_LD_CRITERION)
        setIndex(count, value);
    else
        setValue(count, value);
}
