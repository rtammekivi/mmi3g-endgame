/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 __sdivsi3_i4=0x08048e3c */
#include "gra_iz.h"

static inline int hasFlag(unsigned int flags, int bit)
{
    return (flags >> bit) & 1;
}

static inline void appendRoute(int way)
{
    routeWays[routeAmount++] = way;
}

static inline void appendSide(int way, int direction, int flags)
{
    sideWays[sideAmount] = way;
    sideDirections[sideAmount] = direction;
    sideFlags[sideAmount] = flags;
    sideAmount++;
}

static inline void appendWay(int way, int direction, int flags)
{
    ways[wayAmount] = way;
    wayDirections[wayAmount] = direction;
    wayFlags[wayAmount] = flags;
    wayAmount++;
}

int collectRoute(const SGraManeuvers *maneuvers, int index, const SGraSettings *settings, SGraRoute *route, SGraPlot *plot)
{
    SGraWayInfo info;
    int next = 0;
    int way = firstWay(route);
    if (way) {
    int endWay;
    int gap = 0;
    endWay = maneuvers->m_maneuvers[index + settings->m_amount - 1].m_endWay;
    plot->m_startWay = maneuvers->m_maneuvers[index].m_startWay & WAY_MASK;
    plot->m_endWay = endWay & WAY_MASK;
    if (!plot->m_startWay || !plot->m_endWay)
        return 3;
    if (maneuvers->m_maneuvers[index].m_type == 2 || maneuvers->m_maneuvers[index].m_type == 3) {
        plot->m_targetWay = maneuvers->m_maneuvers[index + settings->m_amount - 1].m_endWay & WAY_MASK;
        plot->m_isRoundabout = 1;
    } else {
        plot->m_targetWay = maneuvers->m_maneuvers[index + settings->m_amount - 1].m_startWay & WAY_MASK;
        plot->m_isRoundabout = 0;
    }
    if ((settings->m_start & KIND_MASK) == 1) {
        plot->m_startWay = way & WAY_MASK;
    } else if ((settings->m_start & KIND_MASK) == 2) {
        int length = 0;
        int startWay = plot->m_startWay;
        while (way && (way & WAY_MASK) != startWay && way != endWay)
            way = nextWay(route);
        if ((way & WAY_MASK) != startWay)
            return 4;
        while (way && length < settings->m_startLength) {
            if (readWay(way & WAY_MASK, way & DIRECTION_MASK, &info))
                return 2;
            length += wayDistance(&info.m_start, &info.m_end);
            if (length < settings->m_startLength) {
                next = previousWay(route);
                if (!next)
                    break;
                way = next;
            }
        }
        plot->m_startWay = way & WAY_MASK;
        if (hasFlag(settings->m_start, 6)) {
            int rest = length - settings->m_startLength;
            if (rest > 0) {
                if (readWay(way & WAY_MASK, way & DIRECTION_MASK, &info))
                    return 2;
                int distance = wayDistance(&info.m_start, &info.m_end);
                if (rest < distance) {
                    gap = distance - rest;
                    plot->m_startPart = -((gap << 7) / distance);
                    if (!plot->m_startPart)
                        plot->m_startPart++;
                }
            }
        }
    }
    if (!next)
        next = nextWay(route);
    while (next && next != endWay && routeAmount < WAY_AMOUNT) {
        appendRoute(next);
        next = nextWay(route);
    }
    if (routeAmount >= WAY_AMOUNT)
        return 1;
    if ((next & WAY_MASK) != plot->m_endWay)
        return 4;
    if ((settings->m_end & KIND_MASK) == 2) {
        int length = 0;
        while (next && length < settings->m_endLength && routeAmount < WAY_AMOUNT) {
            if (readWay(next & WAY_MASK, next & DIRECTION_MASK, &info))
                return 2;
            length += wayDistance(&info.m_start, &info.m_end);
            appendRoute(next);
            if (length < settings->m_endLength)
                next = nextWay(route);
        }
        if (routeAmount >= WAY_AMOUNT)
            return 1;
        plot->m_endWay = next & WAY_MASK;
        if (hasFlag(settings->m_end, 6)) {
            int rest = length - settings->m_endLength;
            if (rest > 0) {
                if (readWay(next & WAY_MASK, next & DIRECTION_MASK, &info))
                    return 2;
                int distance = wayDistance(&info.m_start, &info.m_end);
                if (rest < distance) {
                    plot->m_endPart = ((distance - rest) << 7) / distance;
                    if (!plot->m_endPart)
                        plot->m_endPart++;
                }
            }
        }
    } else {
        if (next && routeAmount + 1 < LINE_AMOUNT)
            appendRoute(next);
        else
            return 5;
    }
    if (routeAmount >= LINE_AMOUNT)
        return 1;
    for (int i = 0; i < routeAmount; i++) {
        int direction = routeWays[i];
        int current = direction & WAY_MASK;
        direction &= DIRECTION_MASK;
        if (readWay(current, direction, &info) == 0) {
        if (readWayLength(current, direction, &info) == 0) {
            routeLengths[i] = info.m_length;
            if (current == plot->m_startWay) {
                plot->m_level = info.m_level;
                if (gap)
                    routeLengths[i] = gap;
            }
        } else {
            routeLengths[i] = 0;
        }
        } else {
            return 2;
        }
    }
    }
    return 0;
}

static inline void setVector(SGraVector *vector, const SGraWayInfo *info)
{
    int x = info->m_end.m_x - info->m_start.m_x;
    int xx = x * x;
    int y = info->m_end.m_y - info->m_start.m_y;
    vector->m_x = x;
    vector->m_y = y;
    vector->m_length = y * y + xx;
}

int addTargetWays(SGraPlot *plot, int length)
{
    SGraWayInfo info;
    SGraRoute route;
    openRoute(&route);
    if (isInvalidRoute(&route))
        return 0;
    int way = firstWay(&route);
    while (way && (way & WAY_MASK) != plot->m_endWay)
        way = nextWay(&route);
    if ((way & WAY_MASK) != plot->m_endWay)
        return 4;
    while (way && length > 0) {
        int direction = way & DIRECTION_MASK;
        int current = way & WAY_MASK;
        if (readWay(current, direction, &info))
            return 2;
        int distance = wayDistance(&info.m_start, &info.m_end);
        if (current != plot->m_endWay && !addVector(current, direction, 0, 1))
            return 1;
        if (distance > length) {
            plot->m_endPart = (length << 7) / distance;
            if (!plot->m_endPart)
                plot->m_endPart++;
            return 0;
        }
        length -= distance;
        way = nextWay(&route);
    }
    return 0;
}
