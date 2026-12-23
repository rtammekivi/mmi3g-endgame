/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/nav */
#include "SotTrace.h"
#include "SotWayPointExtractor.h"

extern "C" void *memcpy(void *target, const void *source, unsigned int size) __asm__("FUN_08049910");

extern const char s_nullPointer[] __asm__("s_09925370");
extern const char s_geometric[] __asm__("s_099253f4");

void SotWayPointExtractor::fitLine(int first, int last)
{
    int count = last - first;
    if (count <= 2)
        return;
    SNavPoint point;
    int x;
    int y;
    m_minX = m_minY = 0x7fffffff;
    m_maxX = m_maxY = 0x80000000;
    for (int i = first; i <= last; i++) {
        m_tracer->toPoint(m_source->at(i), &point);
        x = distanceX(&point, &m_origin);
        y = distanceY(&point, &m_origin);
        m_minX = smallerOffset(x, m_minX);
        m_minY = smallerOffset(y, m_minY);
        m_maxX = largerOffset(x, m_maxX);
        m_maxY = largerOffset(y, m_maxY);
    }
    double sumX;
    double sumY;
    double sumXX;
    double startY;
    double startX;
    double sumXY;
    int width = magnitude(m_maxX - m_minX);
    int height = magnitude(m_maxY - m_minY);
    if (width < height) {
        m_isUpright = 1;
        startX = m_endY;
        startY = m_endX;
    } else {
        m_isUpright = 0;
        startX = m_endX;
        startY = m_endY;
    }
    sumX = sumY = sumXX = sumXY = 0.0;
    for (int i = first; i <= last; i++) {
        SotWayPoint *source = m_source->at(i);
        if (!source) {
            sotTrace(&sotError, s_geometric, 132);
            return;
        }
        m_tracer->toPoint(source, &point);
        if (m_isUpright) {
            y = distanceX(&point, &m_origin);
            x = distanceY(&point, &m_origin);
        } else {
            x = distanceX(&point, &m_origin);
            y = distanceY(&point, &m_origin);
        }
        sumX += x;
        sumXX += x * x;
        sumY += y;
        sumXY += x * y;
    }
    count++;
    double divisor = count * startX * startX - 2 * startX * sumX + sumXX;
    if (divisor == 0.0)
        m_slope = 10000.0;
    else
        m_slope = (sumXY + count * startX * startY - sumX * startY - sumY * startX) / divisor;
    m_offset = startY - m_slope * startX;
}

int SotWayPointExtractor::deviation(int first, int last)
{
    int least = 0x7fffffff;
    int most = 0x80000000;
    for (int i = first; i <= last; i++) {
        SotWayPoint *source = m_source->at(i);
        if (!source) {
            sotTrace(&sotError, s_geometric, 186);
            return 0x80000000;
        }
        SNavPoint point;
        m_tracer->toPoint(source, &point);
        int along;
        int across;
        if (m_isUpright) {
            across = distanceX(&point, &m_origin);
            along = distanceY(&point, &m_origin);
        } else {
            along = distanceX(&point, &m_origin);
            across = distanceY(&point, &m_origin);
        }
        int offset = (int)(along * m_slope + m_offset - across + 0.5);
        least = smallerOffset(least, offset);
        most = largerOffset(most, offset);
    }
    return magnitude(most - least);
}

void SotWayPointExtractor::project(int index, SotWayPoint *point)
{
    if (index > m_source->capacity())
        return;
    if (!point)
        return;
    SotWayPoint *source = m_source->at(index);
    if (!source) {
        sotTrace(&sotError, s_nullPointer, 222);
        return;
    }
    if (!m_tracer) {
        sotTrace(&sotError, s_nullPointer, 223);
        return;
    }
    SNavPoint end;
    m_tracer->toPoint(source, &end);
    *point = *source;
    int x = distanceX(&end, &m_origin);
    int y = distanceY(&end, &m_origin);
    if (m_isGeometric) {
        m_endX = x;
        m_endY = y;
        return;
    }
    if (m_isUpright)
        x = (int)(y * m_slope + m_offset);
    else
        y = (int)(x * m_slope + m_offset);
    memcpy(&end, &m_origin, sizeof(end));
    moveX(&end, x);
    moveY(&end, y);
    m_endY = y;
    m_endX = x;
    point->setLongitude(end.m_x);
    point->setLatitude(end.m_y);
}
