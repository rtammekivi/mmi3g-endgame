/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CGRouteSettingsC1ERKS_=0x09340f3c _ZN15CGRouteSettingsC1Ev=0x09341720 _ZN15CGRouteSettingsD1Ev=0x09341474 _ZN18CGRouteMarkerEntryC1Ev=0x09342344 _ZN18CGRouteMarkerEntryC1E15CGRouteSettings17CGRouteMarkerArea=0x09342290 _ZTV11CGRouteData=0x09a11824 _ZN11CGRouteDataC1EP15CGRouteListenerP10CGRouteMapiRK12CGRouteAreas=0x093457fc _ZN12CGRouteAreasC1ERKS_=0x09344174 _ZN16CGRouteWidthListC1Ei=0x080728b0 _ZN13CGRouteStylesC1Ev=0x08124b04 _ZN16CGRouteEntryListC1Ei=0x0934256c _ZN16CGRouteEntryListC1Ev=0x09341e44 _ZN16CGRoutePlaceListC1Ei=0x093425dc _ZN20CGRouteMarkerEntriesC1Ev=0x09342374 _ZN21CGRouteSegmentEntriesC1Ev=0x09342658 _ZN21CGRouteTrafficEntriesC1Ev=0x093426a8 */
#include "CGRouteData.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceTargetFlags __asm__("d_09d8aafc");
extern const CHBTraceInfo traceBoundingBox __asm__("d_09d8ab14");
extern const char s_flags[] __asm__("s_09a1237c");
extern const char s_targetFlag[] __asm__("s_09a12394");
extern const char s_flagInvalid[] __asm__("s_09a123d4");
extern const char s_flag[] __asm__("s_09a1240c");
extern const char s_pureBox[] __asm__("s_09a119f4");
extern const char s_car[] __asm__("s_09a11a2c");
extern const char s_endPosition[] __asm__("s_09a11a60");
extern const char s_boxFromCar[] __asm__("s_09a11a88");

CGRouteMarkerEntry::CGRouteMarkerEntry(CGRouteSettings settings, CGRouteMarkerArea area)
    : m_settings(settings), m_area(area)
{
}

void CGRouteData::boundingBoxFromCar(CGRouteBox &box, const CGRouteCar &car, unsigned last,
                                     CGRouteAccessor *accessor) const
{
    CHBTrace trace(&traceBoundingBox);
    if (last && last <= accessor->count()) {
        if (car.m_index < last - 1) {
            CGRouteArea area;
            accessor->area(car.m_index + 1, last - 1, area);
            trace.info(s_pureBox, area.m_min.m_x, area.m_min.m_y, area.m_max.m_x, area.m_max.m_y);
            trace.info(s_car, car.m_position.m_x, car.m_position.m_y, car.m_index, last);
            CGRouteMapPoint corner(area.m_min.m_x, area.m_min.m_y);
            box.add(corner);
            corner.m_x = area.m_max.m_x;
            corner.m_y = area.m_max.m_y;
            box.add(corner);
        }
        CGRouteMapPoint end;
        if (last == accessor->count()) {
            end = destination(accessor);
        } else {
            CGRoutePoint point;
            accessor->point(last, point);
            end.m_x = point.m_x;
            end.m_y = point.m_y;
        }
        trace.info(s_endPosition, end.m_x, end.m_y);
        box.add(end);
    }
    if (box.isValid()) {
        CGRouteMapPoint position(car.m_position.m_x, car.m_position.m_y);
        box.add(position);
        trace.info(s_boxFromCar, box.minX(), box.minY(), box.maxX(), box.maxY());
    }
}

int CGRouteData::projectPosition(CGRouteCursor &cursor, double distance)
{
    CGRouteEntry *entry = 0;
    int found = 0;
    if (!(cursor.m_place == CGRoutePlace())) {
        if (m_current && m_current->isReady() && m_current->hasPoints() && cursor.m_place == m_current->m_place) {
            entry = m_current;
            found = 1;
        } else {
            entry = findEntry(*(const CGRouteId *)&cursor.m_place);
            if (entry && entry->isReady() && entry->m_length != 3) {
                m_current = entry;
                found = 1;
            }
        }
    } else if (m_active) {
        entry = m_active;
        found = 1;
    }
    if (found) {
        if (entry) {
            found = 0;
            if (entry->isReady() && entry->hasPoints()) {
                CGRoutePoint point;
                point.set((int)cursor.m_x, (int)cursor.m_y);
                if (entry->m_accessor->project((int)distance, cursor.m_index, point)) {
                    cursor.m_x = point.m_x;
                    cursor.m_y = point.m_y;
                    found = 1;
                }
            }
        }
    }
    return found;
}

void CGRouteData::collectTargetFlags()
{
    CHBTrace trace(&traceTargetFlags);
    int count = m_targets.count();
    unsigned firstKind = 255;
    int firstIndex = 0x7fffffff;
    int kinds = 0;
    trace.info(s_flags, count);
    m_markers.reserve(count);
    m_markers.resize(0, CGRouteMarkerEntry());
    for (int i = 0; i < count; i++) {
        CGRouteEntry *entry = m_targets.at(i);
        trace.info(s_targetFlag, i, entry->m_id, entry->m_segment, entry->m_length, entry->m_settings.isVisible());
        int isReady = entry->isReady();
        if (!isReady) {
            trace.error(s_flagInvalid, i, entry->m_accessor != 0);
        } else {
            unsigned char kind;
            unsigned char subKind;
            int index;
            int points;
            CGRoutePoint point;
            entry->m_accessor->destination(index, points, point, kind, subKind);
            CGRouteMarkerArea area;
            area.m_first = point.m_x;
            area.m_last = point.m_y;
            area.m_kind = kind;
            if (subKind > kinds)
                kinds = subKind;
            if (kind < firstKind) {
                firstKind = kind;
                firstIndex = i;
            }
            if (kind < subKind - 1)
                area.m_step = 0;
            else
                area.m_step = 1;
            trace.info(s_flag, point.m_x, point.m_y, i, area.m_kind, area.m_step);
            m_markers.append(CGRouteMarkerEntry(entry->m_settings, area));
        }
    }
    if (firstIndex < kinds - 1 && m_markers.entryAt(firstIndex).m_area.m_step != 1)
        m_markers.entryAt(firstIndex).m_area.m_step = 6;
}

CGRouteData::CGRouteData(CGRouteListener *listener, CGRouteMap *map, int priority, const CGRouteAreas &areas)
    : m_state(0), m_8(0), m_listener(listener), m_map(map), m_jobs(0), m_priority(priority), m_areas(areas),
      m_widths(0), m_entries(0), m_next(0), m_active(0), m_current(0), m_places(0), m_isPositioned(0), m_isVisible(0), m_line(0), m_linePoint(0)
{
    int last = -1;
    int i;
    for (i = m_areas.count() - 1; i != -1; i--) {
        if (m_areas.at(i).m_id > last)
            last = m_areas.at(i).m_id;
    }
    last++;
    m_widths.reserve(last);
    for (i = last - 1; i != -1; i--)
        m_widths.append(-2);
    for (i = 0; i < m_areas.count(); i++)
        m_widths.at(m_areas.at(i).m_id) = i;
}
