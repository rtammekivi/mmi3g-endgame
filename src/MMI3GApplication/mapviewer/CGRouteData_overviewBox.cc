/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CGRouteBoxC1Ev=0x09267b1c _ZN10CGRouteBoxD1Ev=0x09267b44 _ZN11CGRouteRectC1ERK15CGRouteMapPointRK13CGRouteExtent=0x080bc2a0 _ZN11CGRouteRectC1Ev=0x080bbd60 */
#include "CGRouteData.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceOverviewBox __asm__("d_09d8ab20");
extern const char s_entryArea[] __asm__("s_09a12060");
extern const char s_entryInvalid[] __asm__("s_09a120a0");
extern const char s_startEnd[] __asm__("s_09a120d4");
extern const char s_completeBox[] __asm__("s_09a120e8");
extern const char s_invalidBox[] __asm__("s_09a12100");
extern const char s_invalidDestination[] __asm__("s_09a12118");
extern const char s_withCurrentRoute[] __asm__("s_09a12130");
extern const char s_part[] __asm__("s_09a12148");
extern const char s_partTooLong[] __asm__("s_09a12170");
extern const char s_entryEmpty[] __asm__("s_09a1219c");
extern const char s_carPosition[] __asm__("s_09a121dc");
extern const char s_invalidCar[] __asm__("s_09a121fc");
extern const char s_overviewBox[] __asm__("s_09a12210");

CGRouteRect CGRouteData::overviewBox(bool isFromCar)
{
    CHBTrace trace(&traceOverviewBox);
    m_isVisible = 1;
    bool hasCurrent = false;
    CGRouteBox box;
    const CGRouteCar &car = m_map->m_car;
    bool isCarValid = false;
    if (car.m_index != ~0u && (car.m_position.m_x || car.m_position.m_y))
        isCarValid = true;
    for (int i = 0; i < m_entries.count(); i++) {
        CGRouteEntry &entry = m_entries.at(i);
        CGRouteAccessor *accessor = entry.m_accessor;
        if (entry.m_settings.isZoomable()) {
            if (trace.isEnabled(64))
                trace.debug(s_entryArea, entry.m_area[0], entry.m_area[1], entry.m_area[2], entry.m_area[3], entry.m_id,
                            entry.m_segment, entry.m_length, accessor);
            int last = 0;
            if (accessor)
                last = accessor->count();
            if (isFromCar && isCarValid && last && entry.m_length == 1) {
                if (!entry.isReady()) {
                    trace.error(s_entryInvalid, i, accessor != 0);
                    continue;
                }
                if (trace.isEnabled(64))
                    trace.debug(s_startEnd, car.m_index, last);
                boundingBoxFromCar(box, car, last, accessor);
            } else {
                trace.info(s_completeBox);
                if (entry.m_area[0] < entry.m_area[2] || entry.m_area[1] < entry.m_area[3]) {
                    box.add(CGRouteMapPoint(entry.m_area[0], entry.m_area[1]));
                    box.add(CGRouteMapPoint(entry.m_area[2], entry.m_area[3]));
                } else if (entry.isReady()) {
                    trace.warning(s_invalidBox);
                    CGRouteMapPoint end = destination(accessor);
                    if (end.m_x || end.m_y)
                        box.add(end);
                    else
                        trace.warning(s_invalidDestination);
                } else {
                    trace.error(s_entryInvalid, i, accessor != 0);
                }
            }
            if (entry.isCurrent()) {
                trace.info(s_withCurrentRoute);
                hasCurrent = true;
            }
        } else if (entry.isReady() && entry.hasPoints()) {
            for (int j = 0, count = entry.m_settings.partCount(); j < count; j++) {
                if (entry.m_settings.part(j).m_isZoomable) {
                    unsigned first = entry.m_settings.part(j).m_first;
                    unsigned last = entry.m_settings.part(j).m_last;
                    if (trace.isEnabled(64))
                        trace.debug(s_part, entry.m_length, entry.m_id, accessor, first, car.m_index, last);
                    bool isCurrent = false;
                    if (entry.m_length == 1 && isCarValid && car.m_index >= first && car.m_index <= last &&
                        last <= accessor->count()) {
                        isCurrent = true;
                        hasCurrent = true;
                    }
                    if (isFromCar && isCurrent) {
                        if (trace.isEnabled(64))
                            trace.debug(s_startEnd, car.m_index, last);
                        boundingBoxFromCar(box, car, last, entry.m_accessor);
                    } else if (last <= accessor->count()) {
                        CGRouteArea area;
                        entry.m_accessor->area(first, last, area);
                        CGRouteMapPoint corner(area.m_min.m_x, area.m_min.m_y);
                        box.add(corner);
                        corner.m_x = area.m_max.m_x;
                        corner.m_y = area.m_max.m_y;
                        box.add(corner);
                    } else if (trace.isEnabled(2)) {
                        trace.critical(s_partTooLong, last, accessor->count() + 1);
                    }
                }
            }
        } else if (entry.m_settings.partCount() && trace.isEnabled(2)) {
            trace.critical(s_entryEmpty, i, accessor && accessor->isEmpty(), accessor && !accessor->count());
        }
    }
    if (hasCurrent && box.isValid()) {
        if (trace.isEnabled(64))
            trace.debug(s_carPosition, car.m_position.m_x, car.m_position.m_y);
        CGRouteMapPoint position(car.m_position.m_x, car.m_position.m_y);
        box.add(position);
    } else if (!isCarValid) {
        trace.warning(s_invalidCar);
    }
    if (trace.isEnabled(64))
        trace.debug(s_overviewBox, box.minX(), box.minY(), box.maxX(), box.maxY(), box.isValid());
    return box.isValid() ? CGRouteRect(CGRouteMapPoint(box.minX(), box.minY()), CGRouteExtent(box.maxX() - box.minX(), box.maxY() - box.minY())) : CGRouteRect();
}
