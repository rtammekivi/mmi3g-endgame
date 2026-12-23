/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-regmove -Isrc/MMI3GApplication/nav */
#include "SotTrace.h"
#include "SotWayPointExtractor.h"

extern const char s_nullPointer[] __asm__("s_099251b4");
extern const char s_failedCheck[] __asm__("s_09925240");

int SotWayPointExtractor::extractRange(int first, int last)
{
    SNavPoint from;
    SNavPoint to;
    int distance = 0;
    int steps = 0;
    SotWayPoint *point;
    int index;
    if (m_source->isEmpty())
        return 0;
    if (last == -1)
        last = m_source->capacity();
    if (first == 0) {
        m_source->rewind();
        do {
            point = m_source->next();
            if (!point)
                return 0;
            if (steps++ >= m_source->capacity()) {
                sotTrace(&sotError, s_failedCheck, 182);
                return 0;
            }
        } while (!point->isSelected());
        index = m_source->position() - 1;
    } else {
        index = first;
        while ((point = m_source->at(index)) != 0) {
            if (point->isSelected())
                break;
            index++;
            if (steps++ >= m_source->capacity()) {
                sotTrace(&sotError, s_failedCheck, 197);
                return 0;
            }
        }
        if (!point)
            return 0;
    }
    if (index > last)
        return 0;
    point = m_source->at(index);
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 207);
        return 0;
    }
    m_target->append(point);
    m_target->last()->setExtracted();
    m_target->last()->setDistance(0);
    if (index == last)
        return 1;
    steps = 0;
    for (;;) {
        if (steps++ >= m_source->capacity()) {
            sotTrace(&sotError, s_failedCheck, 222);
            return 0;
        }
        index++;
        SotWayPoint *next = m_source->at(index);
        if (index == last) {
            m_target->append(next);
            m_target->last()->setExtracted();
            return 1;
        }
        if (!next) {
            next = m_source->last();
            if (!m_tracer->isSamePlace(next, m_target->last())) {
                m_target->append(next);
                m_target->last()->setExtracted();
            }
            return 1;
        }
        distance += next->distance();
        if (!next->isMarked()) {
            int length;
            if (next->isSelected()) {
                m_tracer->toPoint(next, &from);
                m_tracer->toPoint(point, &to);
                int x = distanceX(&from, &to);
                int y = distanceY(&from, &to);
                length = squareRoot(x * x + y * y);
            } else {
                length = 0;
            }
            if (length < m_tolerance)
                continue;
        }
        m_target->append(next);
        point = next;
        m_target->last()->setExtracted();
        m_target->last()->setDistance((unsigned short)distance);
        distance = 0;
    }
}
