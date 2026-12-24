/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CGRouteSettingsC1ERKS_=0x09340f3c _ZN15CGRouteSettingsD1Ev=0x09341474 */
#include "CGRouteData.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceLayers __asm__("d_09d8aa84");
extern const CHBTraceInfo traceEntries __asm__("d_09d8aa60");
extern const CHBTraceInfo traceDestinations __asm__("d_09d8aa78");
extern const CHBTraceInfo tracePoints __asm__("d_09d8aa6c");
extern const char s_layersPassed[] __asm__("s_09a11bec");
extern const char s_layerHasNoRoute[] __asm__("s_09a11c0c");
extern const char s_layerArea[] __asm__("s_09a11c34");
extern const char s_layerView[] __asm__("s_09a11c6c");
extern const char s_layersSaved[] __asm__("s_09a11ca8");
extern const char s_entryHandle[] __asm__("s_09a11cdc");
extern const char s_entryType[] __asm__("s_09a11d08");
extern const char s_entrySetting[] __asm__("s_09a11d34");
extern const char s_entryPart[] __asm__("s_09a11d88");
extern const char s_entryAccessor[] __asm__("s_09a11dd4");
extern const char s_routeArea[] __asm__("s_09a11e10");
extern const char s_routeStart[] __asm__("s_09a11e44");
extern const char s_routeEntry[] __asm__("s_09a11e74");
extern const char s_routeExit[] __asm__("s_09a11e9c");
extern const char s_routeDestination[] __asm__("s_09a11ec0");
extern const char s_routeHandle[] __asm__("s_09a11f04");
extern const char s_firstPoint[] __asm__("s_09a11f10");
extern const char s_line[] __asm__("s_09a11f24");
extern const char s_continue[] __asm__("s_09a11f48");
extern const char s_ready[] __asm__("s_09a11f54");

void CGRouteData::reportRouteData()
{
    char name[36];
    int i;
    {
        CHBTrace trace(&traceLayers);
        if (!m_jobs)
            hbAssertFailed(1770, s_CGRouteData_cpp);
        CGRouteLayers &layers = m_jobs->m_layers;
        trace.info(s_layersPassed, layers.count());
        for (i = 0; i < layers.count(); i++) {
            CGRouteTileLayer *layer = toRouteTileLayer(layers.at(i));
            if (!layer) {
                if (trace.isEnabled(64))
                    trace.debug(s_layerHasNoRoute, i);
            } else {
                trace.info(s_layerArea, layer->area()[0], layer->area()[1], layer->area()[2], layer->area()[3], i, layer->length(),
                           layer->layerId(), layer->id());
                const char *text = routeName(*(CGRouteId *)&layer->m_place, name);
                trace.info(s_layerView, m_map, layer, text, layer->minScale(), layer->maxScale());
            }
        }
    }
    {
        CHBTrace trace(&traceEntries);
        trace.info(s_layersSaved, m_entries.count(), m_next);
        for (i = 0; i < m_entries.count(); i++) {
            CGRouteEntry &entry = m_entries.at(i);
            trace.info(s_entryHandle, i, m_map, entry.m_id, entry.m_segment);
            trace.info(s_entryType, entry.m_length, routeName(*(CGRouteId *)&entry.m_place, name), entry.m_state);
            CGRouteSettings settings(m_entries.at(i).m_settings);
            trace.info(s_entrySetting, settings.isVisible(), settings.style(), settings.color(), settings.isZoomable(),
                       settings.updates(), settings.phase());
            for (int j = 0; j < settings.partCount(); j++)
                trace.info(s_entryPart, j, settings.part(j).m_first, settings.part(j).m_last, settings.part(j).m_style,
                           settings.part(j).m_color, settings.part(j).m_isVisible, settings.part(j).m_isZoomable);
            if (entry.isReady()) {
                CGRouteAccessor *accessor = entry.m_accessor;
                int points = accessor->count();
                if (points)
                    points++;
                trace.info(s_entryAccessor, accessor, accessor->kind(), points, accessor->updates());
            }
        }
    }
    {
        CHBTrace trace(&traceDestinations);
        for (i = 0; i < m_entries.count(); i++) {
            CGRouteEntry &entry = m_entries.at(i);
            trace.info(s_routeArea, entry.m_area[0], entry.m_area[1], entry.m_area[2], entry.m_area[3], entry.m_id, entry.m_segment);
            if (entry.isReady()) {
                CGRouteAccessor *accessor = entry.m_accessor;
                int type;
                CGRoutePoint point;
                int index;
                unsigned char kind;
                unsigned char subKind;
                accessor->start(type, point);
                trace.info(s_routeStart, point.m_x, point.m_y, type);
                accessor->entry(point);
                trace.info(s_routeEntry, point.m_x, point.m_y);
                accessor->exit(point);
                trace.info(s_routeExit, point.m_x, point.m_y);
                accessor->destination(index, type, point, kind, subKind);
                trace.info(s_routeDestination, point.m_x, point.m_y, kind, subKind, type, index);
            }
        }
    }
    {
        CHBTrace trace(&tracePoints);
        int lines = 0;
        for (; m_line < m_entries.count(); m_line++) {
            CGRouteEntry &entry = m_entries.at(m_line);
            trace.info(s_routeHandle, entry.m_id, entry.m_segment);
            if (entry.isReady()) {
                CGRouteAccessor *accessor = entry.m_accessor;
                int last = accessor->count();
                if (last) {
                    CGRoutePoint from;
                    accessor->point(m_linePoint, from);
                    if (m_linePoint == 0)
                        trace.info(s_firstPoint, from.m_x, from.m_y);
                    m_linePoint++;
                    while ((m_linePoint <= last) & (lines < 1000)) {
                        CGRoutePoint to;
                        accessor->point(m_linePoint, to);
                        trace.info(s_line, from.m_x, from.m_y, to.m_x, to.m_y, m_linePoint);
                        from = to;
                        lines++;
                        m_linePoint++;
                    }
                    if (lines >= 1000) {
                        m_linePoint--;
                        break;
                    }
                    m_linePoint = 0;
                }
            }
        }
        if (m_line >= m_entries.count())
            m_line = 0;
        if (lines >= 1000)
            trace.info(s_continue);
        else
            trace.info(s_ready);
    }
}
