/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 __sdivsi3_i4=0x08048e3c */
#include "gra_iz.h"

static inline int isClear(unsigned int flags, int bit)
{
    return !((flags >> bit) & 1);
}

static inline int isSide(unsigned int flags)
{
    return (flags >> 4) & 1;
}

static inline int isWithin(int distance, int length)
{
    return length >= distance || distance == 0;
}

int addSideWays(SGraPlot *plot, const SGraSettings *settings)
{
    SGraWayLinks links;
    SGraWay link;
    SGraWayInfo info;
    int amount = wayAmount;
    int armLength;
    int total = 0;
    int sides = 0;
    int current;
    int direction;
    int i;
    int j;
    if (plot->m_isRoundabout)
        armLength = plot->m_diameter > 120 ? plot->m_diameter / 3 : 50;
    else
        armLength = settings->m_armLength;
    int entry = plot->m_isRoundabout ? plot->m_entryWay : plot->m_targetWay;
    int index = -1;
    for (i = 0; i < routeAmount; i++) {
        if (entry == (routeWays[i] & WAY_MASK)) {
            index = i;
            if (i + 1 < routeAmount && (routeWays[i + 1] & WAY_MASK) == entry)
                index = i + 1;
            break;
        }
    }
    if (index != -1) {
        if (readWayLinks(routeWays[index] & WAY_MASK, routeWays[index] & DIRECTION_MASK, &links) == 0) {
            const SGraWayLinks *entryLinks = &links;
            for (i = 0; i < entryLinks->m_amount; i++) {
                link = entryLinks->m_ways[i];
                if (link.m_id != (routeWays[index] & WAY_MASK) &&
                    (index >= routeAmount - 1 || link.m_id != (routeWays[index + 1] & WAY_MASK)) && link.m_id != plot->m_endWay) {
                    for (j = 0; j < amount; j++) {
                        if (ways[j] == link.m_id) {
                            j = -1;
                            break;
                        }
                    }
                    if (j != -1) {
                        if (wayAmount < WAY_AMOUNT) {
                            ways[wayAmount] = link.m_id;
                            wayDirections[wayAmount] = link.m_isReverse;
                            if (isPassable(&link, routeWays[index] & WAY_MASK))
                                wayFlags[wayAmount] = 76;
                            else
                                wayFlags[wayAmount] = 8;
                            wayAmount++;
                        }
                        sides++;
                    }
                }
            }
        }
        for (i = index; i > 0; i--) {
            current = routeWays[i];
            direction = (current & DIRECTION_MASK) ? 0 : 1;
            if (readWayLinks(routeWays[i], direction, &links) == 0) {
                total += routeLengths[i];
                if (total > settings->m_distance)
                    break;
                for (int k = 0; k < links.m_amount; k++) {
                    link = links.m_ways[k];
                    if (link.m_id != (current & WAY_MASK) && link.m_id != (routeWays[i - 1] & WAY_MASK)) {
                        int isKnown = 0;
                        int flags = isPassable(&link, current & WAY_MASK) ? 4 : 0;
                        for (j = 0; j < amount; j++) {
                            if (link.m_id == ways[j]) {
                                if (isSide(wayFlags[j]))
                                    wayFlags[j] = flags | wayFlags[j] | 8;
                                isKnown = 1;
                                break;
                            }
                        }
                        if (!isKnown && wayAmount < WAY_AMOUNT) {
                            ways[wayAmount] = link.m_id;
                            wayDirections[wayAmount] = link.m_isReverse;
                            wayFlags[wayAmount] = flags | 8;
                            wayAmount++;
                        }
                        sides++;
                        if (sides == settings->m_armAmount) {
                            i = -1;
                            break;
                        }
                    }
                }
            }
        }
    }
    int n;
    if (!addVector(ways[0], wayDirections[0], plot->m_startPart, wayFlags[0]))
        return 1;
    for (n = 1; n < wayAmount; n++) {
        if (!(wayFlags[n] & 1))
            break;
        if (!addVector(ways[n], wayDirections[n], 0, wayFlags[n]))
            return 1;
    }
    if (plot->m_isRoundabout) {
        int error = addTargetWays(plot, plot->m_diameter > 120 ? plot->m_diameter * 2 / 3 : 100);
        if (error)
            return error;
    }
    lineLengths[vectorAmount - 1] = plot->m_endPart;
    lineFlags[vectorAmount - 1] |= 2;
    for (; n < wayAmount; n++) {
        int way = ways[n];
        direction = wayDirections[n];
        if ((wayFlags[n] & ACCESS_MASK) && isClear(wayFlags[n], 6)) {
            if (readWay(way, direction, &info) == 0) {
                int distance = wayDistance(&info.m_start, &info.m_end);
                int part;
                if (isWithin(distance, armLength)) {
                    part = 0;
                } else {
                    part = (char)((armLength << 7) / distance);
                    if (!part)
                        part = 1;
                }
                if (!addVector(way, direction, part, wayFlags[n]))
                    return 1;
                if (!part) {
                    int error = extendWay(way, amount, direction, armLength - distance, wayFlags[n]);
                    if (error)
                        return error;
                }
            }
        } else if (!addVector(way, direction, 0, wayFlags[n])) {
            return 1;
        }
    }
    return 0;
}
