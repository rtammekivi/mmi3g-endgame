/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc */
#include "gra_iz.h"

enum { MAXIMUM_JOINED = 20 };

static inline int isSecond(unsigned int flags)
{
    return (flags >> 1) & 1;
}

static inline int isSet(unsigned int flags, int bit)
{
    return (flags >> bit) & 1;
}

int gra_plot_iz(const SGraManeuvers *maneuvers, int index, const SGraSettings *settings, SGraLine *lines, int *amount)
{
    SGraRoute route;
    SGraPlot plot;
    int i;
    *amount = 0;
    vectorAmount = 0;
    wayAmount = 0;
    sideAmount = 0;
    routeAmount = 0;
    short value;
    if (!allocateVectors())
        return 1;
    openRoute(&route);
    if (isInvalidRoute(&route))
        goto done;
    memset(&plot, 0, sizeof(plot));
    for (i = 0; i < WAY_AMOUNT; i++)
        lineFlags[i] = sideFlags[i] = wayFlags[i] = 0;
    if ((value = collectRoute(maneuvers, index, settings, &route, &plot)) != 0)
        return value;
    if ((value = collectWays(&plot, settings)) != 0) {
        *amount = 0;
        return value;
    }
    if ((value = addSideWays(&plot, settings)) != 0) {
        *amount = 0;
        return value;
    }
    for (i = 0; i < vectorAmount; i++) {
        SGraWayInfo info;
        if (readWayLength(lineWays[i], lineDirections[i], &info) == 0) {
            lines[i].m_flags = 0;
            lines[i].m_isTarget = 0;
            lines[i].m_way = lineWays[i];
            char flags = lineFlags[i];
            if (lineDirections[i] == 1)
                lines[i].m_flags |= 1;
            if (lineDirections[i] == 1) {
                lines[i].m_startX = info.m_start.m_x;
                lines[i].m_startY = info.m_start.m_y;
                lines[i].m_endX = info.m_end.m_x;
                lines[i].m_endY = info.m_end.m_y;
            } else {
                lines[i].m_endX = info.m_start.m_x;
                lines[i].m_endY = info.m_start.m_y;
                lines[i].m_startX = info.m_end.m_x;
                lines[i].m_startY = info.m_end.m_y;
            }
            if (isSet(flags, 1))
                lines[i].m_flags |= 24;
            else
                lines[i].m_flags |= ((flags & 1) | (isSet(flags, 2) ? 2 : 0)) << 3;
            lines[i].m_flags |= (info.m_28 & 7) << 5;
            lines[i].m_flags |= ((info.m_28 >> 10) & 7) << 8;
            if (info.m_28 & 0x300)
                lines[i].m_flags |= 0x800;
            int all = lines[i].m_flags;
            if (isSet(flags, 5))
                all |= 0x8000;
            lines[i].m_flags = all | (info.m_28 & 24) << 10;
            lines[i].m_isTarget = flags & 2;
            lines[i].m_part = lineLengths[i];
            lineAngles[i] = info.m_level;
            nextStarts[i] = -1;
            nextEnds[i] = -1;
        }
    }
    *amount = vectorAmount;
    for (i = 0; i < vectorAmount; i++) {
        for (int side = 0; side < 2; side++) {
            int joined[MAXIMUM_JOINED];
            short angles[MAXIMUM_JOINED];
            short directions[MAXIMUM_JOINED];
            int x;
            int y;
            int isJoined;
            int j;
            int count = 0;
            if (side == 0) {
                if (lines[i].m_flags & 1) {
                    x = lines[i].m_startX;
                    y = lines[i].m_startY;
                } else {
                    x = lines[i].m_endX;
                    y = lines[i].m_endY;
                }
                isJoined = nextStarts[i] >= 0;
            } else {
                if (lines[i].m_flags & 1) {
                    x = lines[i].m_endX;
                    y = lines[i].m_endY;
                } else {
                    x = lines[i].m_startX;
                    y = lines[i].m_startY;
                }
                isJoined = nextEnds[i] >= 0;
            }
            short angle = lineAngles[i];
            if (side == 1) {
                angle += 180;
                if (angle > 359)
                    angle -= 360;
            }
            if (!isJoined) {
                for (j = 0; j < vectorAmount; j++) {
                    int fromX, fromY, toX, toY;
                    if (lines[j].m_flags & 1) {
                        fromX = lines[j].m_startX;
                        fromY = lines[j].m_startY;
                        toX = lines[j].m_endX;
                        toY = lines[j].m_endY;
                    } else {
                        fromX = lines[j].m_endX;
                        fromY = lines[j].m_endY;
                        toX = lines[j].m_startX;
                        toY = lines[j].m_startY;
                    }
                    if ((x == fromX) & (y == fromY)) {
                        value = lineAngles[j] - angle;
                        if (value < 0)
                            value += 360;
                        if (count < MAXIMUM_JOINED) {
                            joined[count] = j;
                            angles[count] = value;
                            directions[count] = 0;
                            count++;
                        }
                    } else if ((x == toX) & (y == toY)) {
                        value = lineAngles[j] - angle + 180;
                        if (value < 0)
                            value += 360;
                        if (value > 359)
                            value -= 360;
                        if (count < MAXIMUM_JOINED) {
                            joined[count] = j;
                            angles[count] = value;
                            directions[count] = 1;
                            count++;
                        }
                    }
                }
                if (count > 1) {
                    int isSwapped;
                    do {
                        isSwapped = 0;
                        for (int j = 0; j < count - 1; j++) {
                            if (angles[j] > angles[j + 1]) {
                                short lineAngle = angles[j];
                                int line = joined[j];
                                short direction = directions[j];
                                angles[j] = angles[j + 1];
                                joined[j] = joined[j + 1];
                                directions[j] = directions[j + 1];
                                angles[j + 1] = lineAngle;
                                joined[j + 1] = line;
                                directions[j + 1] = direction;
                                isSwapped = 1;
                            }
                        }
                    } while (isSwapped);
                    for (j = 0; j < count; j++) {
                        int next = 0;
                        if (j != count - 1)
                            next = j + 1;
                        if (side == 0) {
                            if (directions[j] == 0) {
                                nextStarts[joined[j]] = joined[next];
                                if (directions[next] == 1)
                                    lines[joined[j]].m_flags |= 2;
                                else
                                    lines[joined[j]].m_flags &= ~2;
                            } else {
                                nextEnds[joined[j]] = joined[next];
                                if (directions[next] == 1)
                                    lines[joined[j]].m_flags |= 4;
                                else
                                    lines[joined[j]].m_flags &= ~4;
                            }
                        } else {
                            if (directions[j] == 1) {
                                nextEnds[joined[j]] = joined[next];
                                if (directions[next] == 1)
                                    lines[joined[j]].m_flags |= 4;
                                else
                                    lines[joined[j]].m_flags &= ~4;
                            } else {
                                nextStarts[joined[j]] = joined[next];
                                if (directions[next] == 1)
                                    lines[joined[j]].m_flags |= 2;
                                else
                                    lines[joined[j]].m_flags &= ~2;
                            }
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < vectorAmount; i++) {
        SGraWayLinks links;
        char direction = lines[i].m_flags & 1;
        if (nextStarts[i] < 0) {
            lines[i].m_nextStart = i;
            if (lines[i].m_part == 0 && readWayLinks(lines[i].m_way, direction ^ 1, &links) == 0 && links.m_amount == 1)
                lines[i].m_flags |= 0x1000;
        } else {
            lines[i].m_nextStart = nextStarts[i];
        }
        if (nextEnds[i] < 0) {
            lines[i].m_nextEnd = i;
            if (lines[i].m_part == 0 && readWayLinks(lines[i].m_way, direction, &links) == 0 && links.m_amount == 1)
                lines[i].m_flags |= 0x1000;
        } else {
            lines[i].m_nextEnd = nextEnds[i];
        }
    }
    for (i = 0; i < vectorAmount; i++) {
        int steps = 0;
        int ends = 0;
        int isEnd = 1;
        int current = i;
        int next;
        int isBack;
        do {
            if (isEnd) {
                ends++;
                next = lines[current].m_nextEnd;
                isBack = next == i;
                isEnd = isSet(lines[current].m_flags, 2);
                current = next;
            } else {
                next = lines[current].m_nextStart;
                isBack = next == i;
                isEnd = isSecond(lines[current].m_flags);
                current = next;
            }
            steps++;
        } while (!isBack & (steps < 20));
        if (ends > 1) {
            steps = 0;
            isEnd = 0;
            current = i;
            do {
                if (isEnd) {
                    if (((lines[current].m_flags >> 3) & 3) == 0)
                        lines[current].m_part = 0;
                    next = lines[current].m_nextEnd;
                    isBack = next == i;
                    isEnd = isSet(lines[current].m_flags, 2);
                    current = next;
                } else {
                    next = lines[current].m_nextStart;
                    isBack = next == i;
                    isEnd = isSecond(lines[current].m_flags);
                    current = next;
                }
                steps++;
            } while (!isBack & (steps < 20));
        }
    }
done:
    return 0;
}
