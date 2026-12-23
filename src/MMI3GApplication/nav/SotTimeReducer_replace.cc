/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN17SotWayPointMarkerC1Ei=0x08f35b32 _ZN11SotWayPointC1Ev=0x08f35a2c */
#include "SotTrace.h"
#include "SotTimeReducer.h"

extern const char s_nullPointer[] __asm__("s_09929214");
extern const char s_failedCheck[] __asm__("s_0992929c");
extern const char s_noCorner[] __asm__("s_09929358");
extern const char s_noIndex[] __asm__("s_09929398");
extern const char s_corner[] __asm__("s_099293dc");
extern const char s_end[] __asm__("s_099293e0");
extern const char s_middle[] __asm__("s_099293e4");

int SotTimeReducer::replace(int first, int last)
{
    SotWayPointMarker marker(m_tracer->isMarking());
    SotWayPoint corner;
    int index;
    if (!setRange(first, last))
        return 0;
    if (!m_tracer) {
        sotTrace(&sotError, s_nullPointer, 171);
        return 0;
    }
    SotWayPointList *points = m_tracer->points();
    if (!findCorner()) {
        sotTrace(&sotWarning, s_noCorner);
        return 0;
    }
    if (!findIndex(&index)) {
        sotTrace(&sotWarning, s_noIndex);
        return 0;
    }
    if (index < first || index > last) {
        sotTrace(&sotError, s_failedCheck, 185);
        return 0;
    }
    marker.mark((const SNavPosition *)&m_points[Corner], s_corner, 5);
    marker.mark((const SNavPosition *)&m_points[End], s_end, 5);
    marker.markMatch((const SNavPosition *)&m_points[First], (const SNavPosition *)&m_points[Corner], 5);
    marker.markMatch((const SNavPosition *)&m_points[Last], (const SNavPosition *)&m_points[Corner], 5);
    marker.markMatch((const SNavPosition *)&m_points[Last], (const SNavPosition *)&m_points[First], 5);
    marker.markMatch((const SNavPosition *)&m_points[Corner], (const SNavPosition *)&m_points[End], 5);
    marker.mark((const SNavPosition *)&m_points[Middle], s_middle, 2);
    marker.markPosition((const SNavPosition *)&m_points[First], 2);
    marker.markPosition((const SNavPosition *)&m_points[Last], 2);
    marker.markMatch((const SNavPosition *)&m_points[First], (const SNavPosition *)&m_points[Middle], 2);
    marker.markMatch((const SNavPosition *)&m_points[Last], (const SNavPosition *)&m_points[Middle], 2);
    SotWayPoint *point = points->at(index);
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 205);
        return 0;
    }
    corner = *point;
    int distance = 0;
    for (int i = m_first + 1; i <= index; i++) {
        point = points->at(i);
        if (!point) {
            sotTrace(&sotError, s_nullPointer, 213);
            return 0;
        }
        if (point->isSelected()) {
            sotTrace(&sotError, s_failedCheck, 214);
            return 0;
        }
        distance += point->distance();
        if (point->isMarked()) {
            point->setDistance(distance);
            distance = 0;
        } else {
            point->setSelected();
        }
    }
    corner.setDistance(distance);
    distance = 0;
    for (int i = index + 1; i <= m_last; i++) {
        point = points->at(i);
        if (!point) {
            sotTrace(&sotError, s_nullPointer, 232);
            return 0;
        }
        if (point->isSelected()) {
            sotTrace(&sotError, s_failedCheck, 233);
            return 0;
        }
        distance += point->distance();
        if (point->isMarked()) {
            point->setDistance(distance);
            distance = 0;
        } else if (i != m_last) {
            point->setSelected();
        }
    }
    point->setDistance(distance);
    point = points->at(m_last + 1);
    if (point && point->isSelected()) {
        sotTrace(&sotError, s_failedCheck, 251);
        return 0;
    }
    corner.setLongitude(m_points[Middle].m_x);
    corner.setLatitude(m_points[Middle].m_y);
    corner.setTimeReduced();
    corner.setDirection(0);
    point = points->at(m_first + 1);
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 262);
        return 0;
    }
    if (point->isMarked()) {
        points->insert(m_first + 1, &corner);
        m_first++;
    } else {
        points->set(m_first + 1, &corner);
    }
    point = points->at(m_first);
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 272);
        return 0;
    }
    point->setTimeReduced();
    point = points->at(m_last);
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 275);
        return 0;
    }
    point->setTimeReduced();
    int steps = 0;
    while (1) {
        if (steps++ > points->capacity()) {
            sotTrace(&sotError, s_failedCheck, 281);
            return 0;
        }
        point = points->at(m_first + 2);
        if (!point) {
            sotTrace(&sotError, s_nullPointer, 284);
            return 0;
        }
        if (!point->isSelected())
            break;
        marker.markPoint(point, 6);
        points->remove(m_first + 2);
    }
    m_tracer->extendRemoved(corner.time());
    return 1;
}
