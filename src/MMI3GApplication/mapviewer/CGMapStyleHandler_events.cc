/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __fpscr_values=0x09a61230 */
#include "CGMapStyleHandler.h"
#include "CHBTrace.h"

extern const char s_099fb42c[] __asm__("s_099fb42c");

extern const char s_099fb440[] __asm__("s_099fb440");
extern const char s_099fb464[] __asm__("s_099fb464");

extern const CHBTraceInfo traceSelectEvent __asm__("d_09d85494");
extern const CHBTraceInfo traceEventLine __asm__("d_09d854f4");
extern const CHBTraceInfo traceEvent __asm__("d_09d854c4");
extern const CHBTraceInfo traceMarkerIcon __asm__("d_09d854b8");

int CGMapStyleHandler::selectEvent(const unsigned short *events, int count)
{
    CHBTrace trace(&traceSelectEvent);
    int style = -1;
    switch (m_eventOrder) {
    case 0:
        if (((events != 0) & (count > 0)) != 0) {
            unsigned priority = 255;
            for (int i = 0; i < count; i++, events++) {
                unsigned event = *events;
                unsigned eventsPriority = eventPriority(event);
                if (((eventsPriority != 0) & (eventsPriority < priority)) != 0) {
                    priority = eventsPriority;
                    style = eventStyle(event);
                }
            }
        }
        break;
    case 1:
        if (((events != 0) & (count > 0)) != 0) {
            unsigned priority = 255;
            for (int i = 0; i < count; i++, events++) {
                unsigned event = *events;
                unsigned eventsPriority = eventPriority(event);
                if (((eventsPriority != 0) & (eventsPriority < priority)) != 0) {
                    style = event;
                    priority = eventsPriority;
                    trace.info(s_099fb42c, i, event);
                }
            }
        }
        break;
    }
    trace.info(s_099fb440, style);
    int mapped = -1;
    if (style >= 0 && m_eventMap && style < m_eventMapCount) {
        mapped = m_eventMap[style];
        trace.info(s_099fb464, mapped);
    }
    return mapped;
}

CGMapStyleEventLine *CGMapStyleHandler::eventLine(const unsigned short *events, int count, int isOnRoute, int isOnBothSides)
{
    CHBTrace trace(&traceEventLine);
    CGMapStyleEventLine *line = &m_defaultEventLine;
    int style = selectEvent(events, count);
    if (style >= 0) {
        if (m_eventLines && m_eventLineCount > style)
            line = &m_eventLines[style];
        if (isOnRoute && m_routeEventLines && m_routeEventLineCount > style)
            line = &m_routeEventLines[style];
        if (isOnBothSides && m_bothSidesEventLines && m_bothSidesEventLineCount > style)
            line = &m_bothSidesEventLines[style];
        if (isOnRoute) {
            if (isOnBothSides && m_bothSidesRouteEventLines && m_bothSidesRouteEventLineCount > style)
                line = &m_bothSidesRouteEventLines[style];
        }
    }
    return line;
}

CGMapStyleEvent *CGMapStyleHandler::event(const unsigned short *events, int count, int isOnRoute, int isOnBothSides)
{
    CHBTrace trace(&traceEvent);
    CGMapStyleEvent *result = 0;
    int style = selectEvent(events, count);
    if (style >= 0) {
        if (m_events && style < m_eventCount)
            result = &m_events[style];
        int isShownOnRoute = m_isRouteStyleForced && !m_isMonochrome ? 1 : isOnRoute;
        if (isShownOnRoute && m_routeEvents && style < m_routeEventCount)
            result = &m_routeEvents[style];
        if (isOnBothSides && m_bothSidesEvents && style < m_bothSidesEventCount)
            result = &m_bothSidesEvents[style];
        if (isShownOnRoute) {
            if (isOnBothSides && m_bothSidesRouteEvents && style < m_bothSidesRouteEventCount)
                result = &m_bothSidesRouteEvents[style];
        }
    }
    return result;
}

CGMapNameIcon *CGMapStyleHandler::markerIcon(int marker, SGMapStylePosition &anchor, void *loader)
{
    CHBTrace trace(&traceMarkerIcon);
    CGMapNameIcon *result = 0;
    if (marker < MarkerCount && m_markers[marker]) {
        for (unsigned i = 0; i < m_markerCounts[marker]; i++) {
            if (m_markers[marker] && m_scale >= m_markers[marker]->m_from && m_scale <= m_markers[marker]->m_to) {
                result = m_images->m_cache.find(m_markers[marker]->m_icon, (CGMapNameDevice *)loader, &m_images->m_loader);
                const SGMapStyleMarker *entry = m_markers[marker];
                anchor.m_x = entry->m_anchor.m_x;
                anchor.m_y = entry->m_anchor.m_y;
                break;
            }
        }
    }
    return result;
}
