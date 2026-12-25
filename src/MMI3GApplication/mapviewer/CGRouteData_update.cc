/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CGRouteSettingsC1ERKS_=0x09340f3c _ZN15CGRouteSettingsC1Ev=0x09341720 _ZN15CGRouteSettingsD1Ev=0x09341474 _ZN12CGRouteEntryC1Ev=0x09341df8 _ZN19CGRouteSegmentEntryC1Ev=0x08d31374 _ZN19CGRouteSegmentEntryC1Eiii=0x08d3138c _ZN19CGRouteTrafficRangeC1Ev=0x08d313d4 */
#include "CGRouteData.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceProcess __asm__("d_09d8aacc");
extern const CHBTraceInfo traceContainerReceived __asm__("d_09d8aac0");
extern const CHBTraceInfo traceLogRouteData __asm__("d_09d8aa90");
extern const CHBTraceInfo traceTrailMarkers __asm__("d_09d8aae4");
extern const CHBTraceInfo traceBlockageMarkers __asm__("d_09d8aaf0");
extern const char s_clientCreated[] __asm__("s_09a12448");
extern const char s_layersUpdated[] __asm__("s_09a12474");
extern const char s_loadContainers[] __asm__("s_09a124a0");
extern const char s_receivedContainer[] __asm__("s_09a124cc");
extern const char s_ready[] __asm__("s_09a124fc");
extern const char s_deactivate[] __asm__("s_09a1251c");
extern const char s_unknownEvent[] __asm__("s_09a12544");
extern const char s_unknown[] __asm__("s_09a12564");
extern const char s_noAccessor[] __asm__("s_09a12574");
extern const char s_newRoute[] __asm__("s_09a125a4");
extern const char s_notifyRoute[] __asm__("s_09a125bc");
extern const char s_removeAccessor[] __asm__("s_09a125d8");
extern const char s_blockageMarkers[] __asm__("s_09a11f5c");
extern const char s_blockage[] __asm__("s_09a11f80");
extern const char s_blockageInvalid[] __asm__("s_09a11fac");
extern const char s_blockageStart[] __asm__("s_09a11fe0");
extern const char s_blockageEnd[] __asm__("s_09a12020");
extern const char s_trailInvalid[] __asm__("s_09a1224c");
extern const char s_trailMarker[] __asm__("s_09a12284");
extern const char s_trailCount[] __asm__("s_09a122c8");
extern const char s_trailPoint[] __asm__("s_09a122ec");
extern const char s_trailStart[] __asm__("s_09a1231c");
extern const char s_trailEnd[] __asm__("s_09a1234c");

void hbReportError(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

CGRouteMapPoint CGRouteData::destination(CGRouteAccessor *accessor) const
{
    unsigned char kind;
    unsigned char subKind;
    int index;
    int count;
    CGRoutePoint point;
    accessor->destination(index, count, point, kind, subKind);
    return CGRouteMapPoint(point.m_x, point.m_y);
}

void CGRouteData::routesReady()
{
    m_listener->routesReady();
}

void CGRouteData::dropReceived()
{
    if (!m_jobs)
        hbAssertFailed(1057, s_CGRouteData_cpp);
    if (m_jobs) {
        CGRouteContainer *container = m_jobs->m_received.take();
        if (container) {
            release(container);
            container = 0;
        }
    }
}

void CGRouteData::dropRoutes()
{
    resetDrawn();
    cancelJobs();
}

void CGRouteData::logRouteData()
{
    CHBTrace trace(&traceLogRouteData);
    if (trace.isEnabled(8))
        reportRouteData();
}

void CGRouteData::collectBlockageMarkers()
{
    CHBTrace trace(&traceBlockageMarkers);
    int count = m_traffic.count();
    trace.info(s_blockageMarkers, count);
    for (int i = 0; i < count; i++) {
        CGRouteEntry *entry = m_traffic.entryAt(i).m_entry;
        trace.info(s_blockage, i, entry->m_id, entry->m_segment, entry->m_length);
        if (!entry->isReady()) {
            trace.error(s_blockageInvalid, i, entry->m_accessor != 0);
        } else {
            unsigned char kind;
            unsigned char subKind;
            CGRouteTrafficRange marker;
            int index;
            CGRoutePoint point;
            int count;
            entry->m_accessor->start(index, point);
            marker.m_x = point.m_x;
            marker.m_y = point.m_y;
            marker.m_kind = 0;
            trace.info(s_blockageStart, marker.m_x, marker.m_y, i, 0);
            m_traffic.entryAt(i).m_settings.assign(entry->m_settings);
            m_traffic.entryAt(i).m_range = marker;
            entry->m_accessor->destination(count, index, point, kind, subKind);
            marker.m_x = point.m_x;
            marker.m_y = point.m_y;
            marker.m_kind = 1;
            trace.info(s_blockageEnd, marker.m_x, marker.m_y, i, 1);
            m_traffic.entryAt(i).m_settings.assign(entry->m_settings);
            m_traffic.entryAt(i).m_range = marker;
        }
    }
}

void CGRouteData::resetSettings()
{
    int i;
    for (i = 0; i < m_entries.count(); i++) {
        if (m_entries.at(i).m_settings.isUsed()) {
            m_entries.at(i).m_settings.clearStyles();
        } else {
            m_entries.at(i).m_settings = CGRouteSettings();
            m_places.remove(m_entries.at(i).m_place);
        }
    }
    for (i = 0; i < m_guides.count(); i++) {
        if (m_guides.at(i).m_settings.isUsed()) {
            m_guides.at(i).m_settings.clearStyles();
        } else {
            m_guides.at(i).m_settings = CGRouteSettings();
            m_places.remove(m_guides.at(i).m_place);
        }
    }
}

void CGRouteData::collectTrailMarkers()
{
    CHBTrace trace(&traceTrailMarkers);
    int count = m_trails.count();
    m_segments.reserve(count);
    m_segments.resize(0, CGRouteSegmentEntry());
    for (int i = 0; i < count; i++) {
        CGRouteEntry *entry = m_trails.at(i);
        if (!entry->m_accessor || entry->m_accessor->isEmpty()) {
            trace.error(s_trailInvalid, i);
            continue;
        }
        if (trace.isEnabled(64))
            trace.debug(s_trailMarker, i, entry->m_id, entry->m_segment, entry->m_length, entry->m_settings.isVisible());
        CGRouteAccessor *accessor = entry->m_accessor;
        int last = accessor->count();
        if (trace.isEnabled(64))
            trace.debug(s_trailCount, last + 1);
        if (last > 0) {
            CGRoutePoint point;
            for (int j = 1; j < last; j++) {
                accessor->point(j, point);
                m_segments.append(CGRouteSegmentEntry(point.m_x, point.m_y, 1));
                if (trace.isEnabled(8))
                    trace.info(s_trailPoint, point.m_x, point.m_y);
            }
            accessor->point(0, point);
            m_segments.append(CGRouteSegmentEntry(point.m_x, point.m_y, 0));
            if (trace.isEnabled(64))
                trace.debug(s_trailStart, point.m_x, point.m_y);
            accessor->point(last, point);
            m_segments.append(CGRouteSegmentEntry(point.m_x, point.m_y, 2));
            if (trace.isEnabled(64))
                trace.debug(s_trailEnd, point.m_x, point.m_y);
        }
    }
    if (!m_segments.count())
        m_segments.squeeze();
}

CGRouteSettings CGRouteData::settingsOf(const CGRoutePlace &place)
{
    for (int i = m_guides.count() - 1; i != -1; i--) {
        if (m_guides.at(i).m_place == place)
            return m_guides.at(i).m_settings;
    }
    CGRouteEntry entry;
    entry.m_place = place;
    m_guides.append(entry);
    return entry.m_settings;
}

void CGRouteData::updateLayers()
{
    updateRouteData();
}

void CGRouteData::requestLayers()
{
    if (!m_jobs) {
        hbAssertFailed(983, s_CGRouteData_cpp);
        return;
    }
    updateRouteData();
    m_jobs->request(0xc0000000, m_priority);
}

void CGRouteData::changeState(int event)
{
    logStateAndEvent(event);
    CHBTrace trace(&traceProcess);
    switch (event) {
    case 1:
        switch (m_state) {
        case 0:
            m_state = 2;
            requestLayers();
            break;
        case 1:
            m_state = 3;
            requestLayers();
            requestFirst();
            break;
        default:
            trace.info(s_clientCreated, m_state);
            break;
        }
        break;
    case 2:
        switch (m_state) {
        case 2:
        case 6:
            updateLayers();
            break;
        case 3:
            m_state = 4;
            break;
        case 4:
            break;
        case 5:
            m_state = 3;
            updateLayers();
            requestFirst();
            break;
        default:
            trace.info(s_layersUpdated, m_state);
            break;
        }
        break;
    case 3:
        switch (m_state) {
        case 0:
            m_state = 1;
            break;
        case 2:
            m_state = 3;
            requestFirst();
            break;
        default:
            trace.info(s_loadContainers, m_state);
            break;
        }
        break;
    case 4:
        switch (m_state) {
        case 3:
            receiveContainer();
            break;
        case 6:
            m_state = 2;
            dropReceived();
            dropRoutes();
            break;
        case 4:
        case 5:
            m_state = 3;
            dropReceived();
            updateLayers();
            requestFirst();
            break;
        default:
            dropReceived();
            trace.info(s_receivedContainer, m_state);
            break;
        }
        break;
    case 5:
        switch (m_state) {
        case 3:
            m_state = 5;
            routesReady();
            break;
        default:
            trace.info(s_ready, m_state);
            break;
        }
        break;
    case 7:
        switch (m_state) {
        case 0:
        case 1:
        case 2:
            break;
        case 3:
        case 4:
        case 5:
            m_state = 3;
            updateLayers();
            requestFirst();
            break;
        case 6:
            m_state = 2;
            break;
        default:
            trace.info(s_receivedContainer, m_state);
            break;
        }
        break;
    case 6:
        switch (m_state) {
        case 1:
            m_state = 0;
            break;
        case 3:
            m_state = 6;
            break;
        case 5:
            m_state = 2;
            dropRoutes();
            break;
        default:
            trace.info(s_deactivate, m_state);
            break;
        }
        break;
    default:
        trace.info(s_unknownEvent, event);
        hbReportError(969, s_CGRouteData_cpp, s_unknown);
        break;
    }
}

void CGRouteData::receiveContainer()
{
    CHBTrace trace(&traceContainerReceived);
    if (!m_jobs)
        hbAssertFailed(1011, s_CGRouteData_cpp);
    CGRouteAccessor *accessor = 0;
    CGRouteEntry &entry = m_entries.at(m_next++);
    if (m_jobs) {
        CGRouteContainer *container = m_jobs->m_received.take();
        if (container) {
            accessor = container->accessor();
            if (!accessor) {
                trace.error(s_noAccessor);
                m_jobs->cancel(container);
            } else if (!entry.m_accessor) {
                trace.info(s_newRoute);
                CGRouteMapPoint point = destination(accessor);
                if (point.x() || point.y()) {
                    trace.info(s_notifyRoute);
                    routeAdded(entry.m_length, entry.m_place, entry.m_state);
                }
            }
        }
        if (entry.m_accessor) {
            trace.info(s_removeAccessor);
            m_jobs->cancel(entry.m_accessor);
        }
        entry.m_accessor = accessor;
    }
    requestNext();
}

void CGRouteData::requestFirst()
{
    m_next = 0;
    requestNext();
}
