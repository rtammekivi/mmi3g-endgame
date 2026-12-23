/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV11CGRouteData=0x09a11824 _ZdlPv=0x0807e414 _ZN11CGRouteDataD1Ev=0x09342484 _ZN11CGRouteDataD0Ev=0x09342394 _ZN21CGRouteTrafficEntriesD1Ev=0x09342074 _ZN21CGRouteSegmentEntriesD1Ev=0x08d33bc4 _ZN20CGRouteMarkerEntriesD1Ev=0x093422c0 _ZN16CGRoutePlaceListD1Ev=0x09341d60 _ZN15CGRoutePointersD1Ev=0x0805f374 _ZN16CGRouteEntryListD1Ev=0x09341d9c _ZN13CGRouteStylesD1Ev=0x08124b30 _ZN16CGRouteWidthListD1Ev=0x080728e0 _ZN12CGRouteAreasD1Ev=0x08d31d24 _ZN15CGRouteSettingsC1ERKS_=0x09340f3c _ZN19CGRouteSegmentEntryC1Ev=0x08d31374 _ZN18CGRouteMarkerAreasC1Ei=0x09281754 _ZN18CGRouteMarkerAreasD1Ev=0x08123058 _ZN19CGRouteTrafficRangeC1Ev=0x08d313d4 _ZN15CGRouteSettingsC1Ev=0x09341720 _ZN12CGRouteEntryC1Ev=0x09341df8 _ZN18CGRouteMarkerEntryC1Ev=0x09342344 */
#include "CGRouteData.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceStateAndEvent __asm__("d_09d8aa9c");
extern const CHBTraceInfo traceToRouteTileLayer __asm__("d_09d8aaa8");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09d8aad8");
extern const CHBTraceInfo traceFindPoint __asm__("d_09d8ab2c");
extern const CHBTraceInfo traceFindSetting __asm__("d_09d8ab44");
extern const char s_noAccessor[] __asm__("s_09a11abc");
extern const char s_pointOutOfRange[] __asm__("s_09a11b00");
extern const char s_noRouteForSetting[] __asm__("s_09a11b7c");
extern const char s_settingOutdated[] __asm__("s_09a11bac");
extern const char s_layerIsNull[] __asm__("s_09a119a4");
extern const char s_noTileLayer[] __asm__("s_09a119cc");
extern const char s_eventType[] __asm__("s_09a125fc");
extern const char s_unknownEvent[] __asm__("s_09a12638");
extern const char s_unknown[] __asm__("s_09a1265c");
extern const char s_invalidEvent[] __asm__("s_09a1266c");
extern const char s_stateAndEvent[] __asm__("s_09a11988");
extern const char *const routeStateNames[] __asm__("d_09a5f720");
extern const char *const routeEventNames[] __asm__("d_09a5f740");

void hbReportError(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

CGRouteEntry::CGRouteEntry() : m_id(0), m_segment(0), m_length(0), m_state(0), m_accessor(0), m_isDrawn(0)
{
}

void CGRouteData::logStateAndEvent(unsigned event) const
{
    CHBTrace trace(&traceStateAndEvent);
    if (trace.isEnabled(8)) {
        unsigned state = m_state;
        unsigned index = event;
        if (state > 7)
            state = 7;
        if (index > 8)
            index = 8;
        trace.info(s_stateAndEvent, this, routeStateNames[state], routeEventNames[index]);
    }
}

void CGRouteData::redraw()
{
    CGRouteProvider *provider = m_map->m_provider;
    if (provider && m_isVisible)
        provider->redraw();
}

CGRouteData::~CGRouteData()
{
    if (m_jobs)
        m_jobs->detach(m_priority);
    m_jobs = 0;
    m_active = 0;
    m_current = 0;
    m_isPositioned = 0;
}

CGRouteMarkerEntry::CGRouteMarkerEntry()
{
}

void CGRouteData::cancelJobs()
{
    if (!m_jobs)
        hbAssertFailed(1314, s_CGRouteData_cpp);
    for (int i = 0; i < m_entries.count(); i++) {
        CGRouteAccessor *accessor = m_entries.at(i).m_accessor;
        if (!m_entries.at(i).m_isDrawn && accessor && m_jobs)
            m_jobs->cancel(accessor);
    }
}

CGRouteEntry *CGRouteData::findEntry(const CGRoutePlace &place, CGRouteEntryList &entries) const
{
    for (int i = 0; i < entries.count(); i++) {
        if (place == entries.at(i).m_place)
            return &entries.at(i);
    }
    return 0;
}

CGRouteTileLayer *CGRouteData::toRouteTileLayer(CGMapLayer *layer) const
{
    CHBTrace trace(&traceToRouteTileLayer);
    if (!layer) {
        trace.error(s_layerIsNull);
        return 0;
    }
    CGRouteTileLayer *tileLayer = layer->routeTileLayer();
    if (!tileLayer || tileLayer->isEmpty()) {
        if (trace.isEnabled(64))
            trace.debug(s_noTileLayer, layer->m_id);
        return 0;
    }
    return tileLayer;
}

void CGRouteData::processEvent(const CGRouteEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    trace.info(s_eventType, event->m_type, event->m_event);
    switch (event->m_type) {
    case 512:
    case 514:
        switch (event->m_event) {
        case 0xc0000000:
            changeState(2);
            break;
        case 0x80000001:
            changeState(4);
            break;
        default:
            trace.info(s_unknownEvent);
            hbReportError(784, s_CGRouteData_cpp, s_unknown);
            break;
        }
        break;
    default:
        trace.info(s_invalidEvent);
        changeState(7);
        break;
    }
}

void CGRouteData::requestNext()
{
    if (m_next < m_entries.count()) {
        CGRouteEntry &entry = m_entries.at(m_next);
        if (!m_jobs)
            hbAssertFailed(1291, s_CGRouteData_cpp);
        else
            m_jobs->start(m_priority, entry.m_id, entry.m_segment);
    } else {
        collectTargetFlags();
        collectTrailMarkers();
        collectBlockageMarkers();
        redraw();
        logRouteData();
        changeState(5);
    }
}

CGRouteCoordinate CGRouteData::findPoint(const CGRouteId &route, unsigned index) const
{
    CHBTrace trace(&traceFindPoint);
    CGRouteCoordinate point;
    CGRouteEntry *entry = findEntry(route);
    if (!entry || !entry->m_accessor || entry->m_accessor->isEmpty()) {
        char name[36];
        trace.error(s_noAccessor, routeName(route, name), entry, entry ? entry->m_accessor : 0);
    } else if (entry->m_accessor->count() < index)
        trace.error(s_pointOutOfRange, index, entry->m_accessor->count());
    else
        entry->m_accessor->point(index, point);
    return point;
}

CGRouteSettings CGRouteData::findSetting(const CGRouteId &route, int state) const
{
    CHBTrace trace(&traceFindSetting);
    CGRouteEntry *entry = findEntry(route);
    if (!entry) {
        if (trace.isEnabled(32)) {
            char name[36];
            trace.alert(s_noRouteForSetting, routeName(route, name));
        }
        return defaultRouteSettings;
    }
    if (state && state != entry->m_state) {
        if (trace.isEnabled(64)) {
            char name[36];
            trace.debug(s_settingOutdated, routeName(route, name), entry->m_state, state);
        }
        return defaultRouteSettings;
    }
    return entry->m_settings;
}

void CGRouteData::assignWidths()
{
    resetDrawn();
    int count = m_widths.count();
    int i;
    for (i = m_places.count() - 1; i != -1; i--) {
        int width = 2 * i + count + 1;
        CGRouteEntry *entry = findEntry(m_places.at(i), m_entries);
        if (entry) {
            entry->m_settings.setWidth(width);
            entry->m_isDrawn = 1;
        }
    }
    for (i = m_entries.count() - 1; i != -1; i--) {
        CGRouteEntry &entry = m_entries.at(i);
        int length = entry.m_length;
        if (!entry.m_isDrawn && length < m_widths.count()) {
            int width = m_widths.at(length) + 1;
            entry.m_settings.setWidth(width);
        }
    }
}

void CGRouteData::copySegments(CGRouteSegmentEntries &segments, bool all)
{
    if (m_segments.count() <= 1) {
        segments.resize(0, CGRouteSegmentEntry());
        segments.squeeze();
        return;
    }
    if (all) {
        segments = m_segments;
        return;
    }
    segments.resize(0, CGRouteSegmentEntry());
    for (int i = 0; i < m_segments.count(); i++) {
        const CGRouteSegmentEntry &segment = m_segments.at(i);
        if (segment.isShown())
            segments.append(segment);
    }
    if (!segments.count())
        segments.squeeze();
}

bool CGRouteData::copyMarkers(CGRouteMarkerAreas &areas)
{
    CGRouteMarkerAreas visible(4);
    for (int i = 0; i < m_markers.count(); i++) {
        if (m_markers.at(i).m_settings.isVisible())
            visible.append(m_markers.at(i).m_area);
    }
    if ((areas == visible) != 1) {
        areas = visible;
        return true;
    }
    return false;
}

void CGRouteData::copyTraffic(CGRouteTrafficRanges &ranges)
{
    ranges.resize(0, CGRouteTrafficRange());
    for (int i = 0; i < m_traffic.count(); i++) {
        if (m_traffic.at(i).m_settings.isVisible())
            ranges.append(m_traffic.at(i).m_range);
    }
}

void CGRouteData::resetDrawn()
{
    for (int i = m_entries.count() - 1; i != -1; i--)
        m_entries.at(i).m_isDrawn = 0;
}

void CGRouteData::clearSelections()
{
    for (int i = 0; i < m_entries.count(); i++)
        m_entries.at(i).m_settings.clearSelection();
    for (int i = 0; i < m_guides.count(); i++)
        m_guides.at(i).m_settings.clearSelection();
}

void CGRouteData::removeUnknownPlaces()
{
    for (int i = m_places.count() - 1; i != -1; i--) {
        if (!findEntry(m_places.at(i), m_entries))
            m_places.remove(i, i);
    }
}
