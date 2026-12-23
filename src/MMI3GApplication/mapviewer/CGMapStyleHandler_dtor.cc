/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-implicit-templates -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CGMapStyleHandlerD1Ev=0x0926bc78 _ZN17CGMapStyleHandlerD0Ev=0x0926c14c _ZTV17CGMapStyleHandler=0x099fafac _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _ZN19CGMapStyleScrollingD1Ev=0x092688d0 _ZN21CGMapStyleRouteTracesD1Ev=0x0927b9d8 _ZN18CGMapStyleCarsor3DD1Ev=0x09273fb0 _ZN21CGMapStyleCrosshair3DD1Ev=0x09274190 _ZN16CGMapStyleScalesD1Ev=0x0927463c _ZN27CGMapStyleStreetSignHandlerD1Ev=0x09271c10 _ZN19CGMapStyleEventLineD1Ev=0x09275d80 _ZTV19CGMapStyleContainer=0x099fafdc _ZN15CGMapStylePointD2Ev=0x0927ccb8 _ZN13CGMapStylePOID1Ev=0x0927a460 _ZN18CGMapStyleManeuverD1Ev=0x09273770 _ZN23CGMapStyleStreetHandlerD1Ev=0x09268c00 _ZN21CGMapStyleStreetRulesD1Ev=0x092693d0 _ZN21CGMapStyleAreaHandlerD1Ev=0x09271fbc _ZN20CGMapStylePOIHandlerD1Ev=0x092728a0 _ZN7CHBListIPK9CGMapFontED2Ev=0x080bbea8 _ZN17CGMapPointContextD2Ev=0x0926b880 */
#include "CGMapStyleHandler.h"

CGMapStyleHandler::~CGMapStyleHandler()
{
    unsigned i;
    for (i = 0; i < m_intermediateTargetCount; i++)
        m_intermediateTargets[i].~CGMapStyleTopTarget();
    operator delete(m_intermediateTargets);
    for (i = 0; i < m_topTargetCount; i++)
        m_topTargets[i].~CGMapStyleTopTarget();
    operator delete(m_topTargets);
    for (i = 0; i < m_preselectTargetCount; i++)
        m_preselectTargets[i].~CGMapStyleTopTarget();
    operator delete(m_preselectTargets);
    for (i = 0; i < m_vcardTargetCount; i++)
        m_vcardTargets[i].~CGMapStyleTopTarget();
    operator delete(m_vcardTargets);
    for (i = 0; i < m_alertPointCount; i++)
        m_alertPoints[i].~CGMapStyleTopTarget();
    operator delete(m_alertPoints);
    for (i = 0; i < m_cityCount; i++)
        m_cities[i].~CGMapStyleCity();
    operator delete(m_cities);
    for (i = 0; i < (unsigned)m_eventLineCount; i++)
        m_eventLines[i].~CGMapStyleEventLine();
    operator delete(m_eventLines);
    for (i = 0; i < (unsigned)m_routeEventLineCount; i++)
        m_routeEventLines[i].~CGMapStyleEventLine();
    operator delete(m_routeEventLines);
    for (i = 0; i < (unsigned)m_bothSidesEventLineCount; i++)
        m_bothSidesEventLines[i].~CGMapStyleEventLine();
    operator delete(m_bothSidesEventLines);
    for (i = 0; i < (unsigned)m_bothSidesRouteEventLineCount; i++)
        m_bothSidesRouteEventLines[i].~CGMapStyleEventLine();
    operator delete(m_bothSidesRouteEventLines);
    for (i = 0; i < (unsigned)m_eventCount; i++)
        m_events[i].~CGMapStyleEvent();
    operator delete(m_events);
    for (i = 0; i < (unsigned)m_routeEventCount; i++)
        m_routeEvents[i].~CGMapStyleEvent();
    operator delete(m_routeEvents);
    for (i = 0; i < (unsigned)m_bothSidesEventCount; i++)
        m_bothSidesEvents[i].~CGMapStyleEvent();
    operator delete(m_bothSidesEvents);
    for (i = 0; i < (unsigned)m_bothSidesRouteEventCount; i++)
        m_bothSidesRouteEvents[i].~CGMapStyleEvent();
    operator delete(m_bothSidesRouteEvents);
    for (i = 0; i < m_eventPointCount; i++)
        m_eventPoints[i].~CGMapStylePOI();
    operator delete(m_eventPoints);
    for (i = 0; i < m_routeTracesCount; i++)
        m_routeTraces[i].~CGMapStyleRouteTraces();
    operator delete(m_routeTraces);
    for (i = 0; i < m_ruleTracesCount; i++)
        m_ruleTraces[i].~CGMapStyleRouteTraces();
    operator delete(m_ruleTraces);
    operator delete(m_tracesOfRule);
    delete m_finalTarget;
    delete m_1532;
    delete[] m_vcardTargetOfType;
    delete[] m_alertPointOfType;
    m_2340 = 0;
}
