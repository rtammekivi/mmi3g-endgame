/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CGSNavDescriptionC1ERK12CNavLocation=0x08343194 sscanf=0x0804b4d8 _ZN12CGSNavLiDataC2Ev=0x08dc2fc4 _ZN12CGSNavLiDataD2Ev=0x08dc3028 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN12CNavLocationD2Ev=0x080ff20c _ZN14CGSNavLiEventsC1EP8CGSNavLI=0x08dc3798 _ZN14CGSNavLiEventsD1Ev=0x08dc36b0 _ZN14CNavStringListC1ERKS_=0x0806c508 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN15CGSNavLiCommandC1Ei=0x08dc32c8 _ZN15CGSNavLiCommandD1Ev=0x08dc308c _ZN18CGSNavTownLocationC1Ev=0x08dc0acc _ZN19CGSNavStateLocationC1ERK12CNavLocation=0x08dbb924 _ZN20CGSNavDetailLocationC1ERK12CNavLocation=0x08dc3454 _ZN21CGSNavCountryLocationC1ERK12CNavLocation=0x08dc2b8c _ZN8CGSNavLIC1Ei=0x08dc475c _ZN8CGSNavLID1Ev=0x08dc36cc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGSNavLI.h"

extern "C" int sscanf(const char *text, const char *format, ...);

extern const CHBTraceInfo traceInfo __asm__("d_09d0fa3c");
extern const char detailsFormat[] __asm__("s_09850f8c");
extern const char infoFormat[] __asm__("s_09850fac");
extern const char countFormat[] __asm__("s_09850fc4");
extern const char transformationFormat[] __asm__("s_09850fcc");
extern const char emptyText[] __asm__("s_0985102c");
extern const char receiveFileFormat[] __asm__("s_09851058");
extern const char infoRequest[] __asm__("s_09851068");
extern const GSNavLiCallback inputModeCallback __asm__("d_0985106c");
extern const GSNavLiCallback detailsCallback __asm__("d_09851074");
extern const char checkDestinationFormat[] __asm__("s_0985107c");
extern const GSNavLiCallback speakableContentCallback __asm__("d_09851094");
extern const GSNavLiCallback locationTextsCallback __asm__("d_0985109c");
extern const GSNavLiCallback originCallback __asm__("d_098510a4");
extern const GSNavLiCallback transformationCallback __asm__("d_098510ac");
extern const GSNavLiCallback valueListCallback __asm__("d_098510b4");
extern const GSNavLiCallback fullMatchCallback __asm__("d_098510bc");
extern const GSNavLiCallback refinementCallback __asm__("d_098510c4");
extern const GSNavLiCallback invalidCallback __asm__("d_098510cc");
extern const GSNavLiCallback attachCallback __asm__("d_098510d4");


void CGSNavLI::setDestination(int index, const CHBString &name, int criterion, const CHBString &value, int isTownRequested)
{
    CHBTrace trace(&traceInfo);
    m_criterion = criterion;
    m_isTownRequested = isTownRequested;
    m_name = name;
    if (index == 0 && m_proxy) {
        m_isTownMissing = index;
        m_index = index;
        if ((criterion == 279 || criterion == 1) != 0) {
            m_townLocation.clear();
            m_townLocation.set(criterion, value);
            m_mode = NAV_INPUT_MODE_COUNTRY;
            m_events.disconnect(0x80000003);
            m_events.connect(0x80000003, detailsCallback);
            m_proxy->requestLI_GetDetails(m_events.listener(0x80000003), m_townLocation);
            return;
        }
        if (criterion == NAV_LD_GEO_POS) {
            m_mode = NAV_INPUT_MODE_COUNTRY;
            m_townLocation.clear();
            m_townLocation.set(NAV_LD_GEO_POS, value);
            m_proxy->requestLI_GetLocationDescriptionTransform(m_events.listener(0x8000000a), m_townLocation);
            return;
        }
        m_isLocationSet.set(1);
        m_locationInfo.set(m_currentLocation.location(), criterion);
        m_townLocation = *m_location.location();
        m_townLocation.set(criterion, value);
        if (criterion == NAV_LD_STREET && m_townLocation.containsId(NAV_LD_POI_GEO_POS)) {
            m_townLocation.set(NAV_LD_RADIUS, m_radius);
            processFullMatch();
            return;
        }
    } else {
        for (int i = (unsigned short)m_index; i >= index; i--)
            removeLast();
        if (m_isTownMissing) {
            m_townLocation.set(NAV_LD_TOWN, value);
            if (m_townLocation.containsId(NAV_LD_POI_GEO_POS)) {
                m_townLocation.remove(NAV_LD_POI_GEO_POS);
                m_townLocation.remove(NAV_LD_RADIUS);
            }
        } else {
            m_townLocation.set(NAV_LD_DETAIL, value);
        }
    }
    m_index = index;
    if (m_proxy)
        m_proxy->requestOrigin(m_events.listener(0x8000000d), m_townLocation);
    trace.info(checkDestinationFormat, m_townLocation.toString().c_str());
}
