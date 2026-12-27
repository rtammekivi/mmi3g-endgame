/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGMapStyleHandler.h"
#include "CHBTrace.h"

extern const char s_CGMapStyleHandler_cpp[] __asm__("s_099fb2bc");

extern const char s_099fb374[] __asm__("s_099fb374");
extern const char s_099fb39c[] __asm__("s_099fb39c");
extern const char s_099fb3a8[] __asm__("s_099fb3a8");
extern const char s_099fb3cc[] __asm__("s_099fb3cc");

extern const CHBTraceInfo traceCarsorCount __asm__("d_09d854ac");
extern const CHBTraceInfo traceCarsorIcon __asm__("d_09d85530");
extern const CHBTraceInfo traceRouteTraces __asm__("d_09d85524");
extern const CHBTraceInfo traceVcardTarget __asm__("d_09d85518");
extern const CHBTraceInfo traceAlertPoint __asm__("d_09d8550c");
extern const CHBTraceInfo traceCity __asm__("d_09d85500");
extern const CHBTraceInfo traceEventPoint __asm__("d_09d854e8");
extern const CHBTraceInfo traceIntermediateTarget __asm__("d_09d854d0");
extern const CHBTraceInfo traceTarget __asm__("d_09d854dc");

int CGMapStyleHandler::carsorCount()
{
    CHBTrace trace(&traceCarsorCount);
    int count = m_carsorCount;
    if (!m_isCarsorVisible)
        count = 0;
    trace.info(s_099fb374, m_carsorCount, m_isCarsorVisible);
    return count;
}

CGMapNameIcon *CGMapStyleHandler::carsorIcon(unsigned index, SGMapStylePosition &anchor)
{
    CHBTrace trace(&traceCarsorIcon);
    trace.info(s_099fb39c, index);
    CGMapNameIcon *result = 0;
    if (m_carsors && m_isCarsorVisible == 1) {
        if (index > m_carsorCount)
            index = 0;
        const SGMapStyleCarsor *entry = &m_carsors[index];
        anchor.m_x = entry->m_anchor.m_x;
        anchor.m_y = entry->m_anchor.m_y;
        result = m_images->m_cache.find(m_carsors[index].m_icon, m_device, &m_images->m_loader);
    }
    return result;
}

CGMapStyle *CGMapStyleHandler::routeTraces(const SGMapStyleElement *const street)
{
    CHBTrace trace(&traceRouteTraces);
    if (street->m_level != 2)
        hbAssertFailed(1922, s_CGMapStyleHandler_cpp);
    if (!m_routeTracesCount)
        hbAssertFailed(1923, s_CGMapStyleHandler_cpp);
    unsigned cls;
    if (street->m_type == 2 && m_ruleTraces && (cls = street->m_class) < m_routeTracesCount) {
        CGMapStyle *style = m_rules.find((const SGMapStreet *)street, 1);
        if (style)
            return style;
    }
    if ((street->m_type == 8 || street->m_type == 2) + 0) {
        if (m_routeTraces) {
            cls = street->m_class;
            if (cls >= m_routeTracesCount)
                cls = 0;
            return &m_routeTraces[cls];
        }
    }
    return &m_defaultTraces;
}

CGMapStyleTopTarget *CGMapStyleHandler::vcardTarget(unsigned type)
{
    CHBTrace trace(&traceVcardTarget);
    CGMapStyleTopTarget *target = 0;
    if (m_vcardTargets && m_vcardTargetOfType) {
        if (type > m_lastVcardTarget || type < m_firstVcardTarget)
            type = m_firstVcardTarget == 0 ? 0 : 0xffff;
        if (type <= m_lastVcardTarget)
            target = &m_vcardTargets[m_vcardTargetOfType[type]];
    }
    return target;
}

CGMapStyleTopTarget *CGMapStyleHandler::alertPoint(unsigned type)
{
    CHBTrace trace(&traceAlertPoint);
    CGMapStyleTopTarget *target = 0;
    if (m_alertPoints && m_alertPointOfType) {
        if (type > m_lastAlertPoint || type < m_firstAlertPoint)
            type = m_firstAlertPoint == 0 ? 0 : 0xffff;
        if (type <= m_lastAlertPoint)
            target = &m_alertPoints[m_alertPointOfType[type]];
    }
    return target;
}

CGMapStyleCity *CGMapStyleHandler::city(const SGMapStyleElement *const element)
{
    CHBTrace trace(&traceCity);
    CGMapStyleCity *city = 0;
    if (element->m_type != 5)
        hbAssertFailed(2026, s_CGMapStyleHandler_cpp);
    if (m_cities) {
        unsigned index = element->m_class - 67;
        if (element->m_flags >= 0)
            index += 7;
        if (index > 13)
            index = 0;
        city = &m_cities[index];
    }
    return city;
}

CGMapStylePOI *CGMapStyleHandler::eventPoint(unsigned event)
{
    CHBTrace trace(&traceEventPoint);
    CGMapStylePOI *point = 0;
    int style = eventStyle(event);
    if (style >= 0) {
        if (!m_eventPoints)
            hbAssertFailed(2108, s_CGMapStyleHandler_cpp);
        else
            point = &m_eventPoints[style];
    }
    return point;
}

CGMapStyleTopTarget *CGMapStyleHandler::intermediateTarget(unsigned number)
{
    CHBTrace trace(&traceIntermediateTarget);
    CGMapStyleTopTarget *target = 0;
    if (m_intermediateTargets) {
        if (number >= m_intermediateTargetCount) {
            number = 0;
            trace.error(s_099fb3a8, number);
        }
        if (m_intermediateTargets[number].isVisible())
            target = &m_intermediateTargets[number];
    } else {
        trace.error(s_099fb3cc);
    }
    return target;
}

int CGMapStyleHandler::setKindState(int kind, int id, int state)
{
    int isChanged = 0;
    switch (kind) {
    case 1:
    case 54:
        isChanged = m_streets.enableLine(kind, id, state);
        break;
    case 9:
        if (id >= 0 && id < (int)m_routeTracesCount && m_routeTraces)
            isChanged = m_routeTraces[id].enable(state);
        break;
    case 2:
        isChanged = m_areas.setNaming(id, state);
        break;
    case 6:
        if (state != m_isCarsorVisible) {
            m_isCarsorVisible = state;
            isChanged = 1;
        }
        break;
    }
    return isChanged;
}
