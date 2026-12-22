/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: abs=0x0804cdac memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN11SPassedWaysC1Ev=0x082c9408 _ZN11SPassedWaysD1Ev=0x082c8e1c _ZN6SPointC1ERK9SWayPoint=0x082c30bc _ZN11SRoundaboutC1EP6SCrossPK11SVectorInfoi=0x082ee14c _ZN11SRoundaboutD1Ev=0x082c9280 */
#include "zfCounterWays.h"

extern "C" int abs(int value);

struct SOpenWay {
    int m_way;
    short m_distance;
    short m_turn;
    short m_angleSum;
    short m_rampLength;
    int m_side : 2;
    unsigned int m_isForward : 1;
    unsigned int m_isLeaving : 1;
    unsigned int m_isMarked : 1;
    unsigned int m_isFirstRamp : 1;
    unsigned int m_isSecondRamp : 1;
    unsigned int m_isSingle : 1;
    unsigned int m_isDouble : 1;
    unsigned int m_isTriple : 1;
};
struct SPassedWays {
    SPassedWays();
    ~SPassedWays();
    int m_0[202];
};
struct SVectorInfo {
    int m_0[17];
};
struct SPoint {
    SPoint(const SWayPoint &point);
    int m_0[3];
};
struct SRoundabout {
    SRoundabout(SCross *cross, const SVectorInfo *info, int mode);
    ~SRoundabout();
    int m_0[408];
};
struct SCounterEntry {
    short m_end;
    short m_start;
    short m_turn;
    short m_angleSum;
    SWayPoint m_point;
    SCrossWay m_way;
    short m_distance;
    short m_place;
    unsigned int m_isFirstRamp : 1;
    unsigned int m_isSingle : 1;
    unsigned int m_isDouble : 1;
    unsigned int m_isTriple : 1;
    unsigned int m_isLeft : 1;
    unsigned int m_isLeaving : 1;
    unsigned int m_isMarked : 1;
    unsigned int m_isAgainst : 1;
    unsigned int m_isAlong : 1;
    unsigned int m_isOwn : 1;
};
struct SCounterWayList {
    short m_count;
    char m_2[746];
    int m_isMinorSkipped;
    int m_isPrivateUsed;
    int m_isRampUsed;
    int m_isMinorUsed;
};

static inline int classOf(const SCrossWay *way)
{
    return way->m_flags & 7168;
}

extern int s_databaseTrace[] __asm__("d_09cb7b84");
extern int s_errorTrace[] __asm__("d_09cb7b74");
extern short s_isLeftHand __asm__("d_09cafd40");
extern const char s_isAllowed[4][2] __asm__("d_094329f8");
extern const char zftoolsVectinfo[] __asm__("s_0946864c");
extern const char uCrisMRisCnt[] __asm__("s_09468678");
extern const char uCrisArray[] __asm__("s_09468694");

void initOpenWays(SOpenWay *ways) __asm__("FUN_082c8a6c");
int isOpen(const SOpenWay *way) __asm__("FUN_082c8a84");
void closeWay(SOpenWay *way) __asm__("FUN_082c8a9c");
int readWayTree(int way, int isForward, SCrossTree *tree) __asm__("FUN_0829bb30");
int findWay(void *route, int first, int last, int way) __asm__("FUN_08298150");
short rotateHeading(void *self, short heading, short from, short to) __asm__("FUN_082c8cb8");
int isPassed(SPassedWays *ways, const SCrossWay *way) __asm__("FUN_082c91a0");
short turnBetween(short angle, short heading) __asm__("FUN_08e80cf8");
int readVectorInfo(const SCrossTree *tree, int index, SVectorInfo *info) __asm__("FUN_0829be18");
int isPointEmpty(const SPoint *point) __asm__("FUN_082990e0");
void setRoundaboutPoint(SRoundabout *roundabout, SCross *cross) __asm__("FUN_082ee798");

int readCrossWays(SCounterWayList *self, void *route, SCross *cross, SCounterEntry *ways, int way, signed char isForward, short from, short to, unsigned int step, int mode) __asm__("FUN_082c9440");

int readCrossWays(SCounterWayList *self, void *route, SCross *cross, SCounterEntry *ways, int way, signed char isForward, short from, short to, unsigned int step, int mode)
{
    SOpenWay open[500];
    SCrossTree tree;
    short openCount;
    short heading;
    short turn;
    short angleSum;
    short total;
    short straightTurn;
    int isFirst;
    int isLeaving;
    int isMarked;
    int side;
    int wasLeaving;
    int wasMarked;
    unsigned char wasFirstRamp;
    unsigned char wasSecondRamp;
    unsigned char wasSingle;
    unsigned char wasDouble;
    unsigned char wasTriple;
    unsigned char isFirstRamp;
    unsigned char isSecondRamp;
    unsigned char isSingle;
    unsigned char isDouble;
    unsigned char isTriple;
    signed char state;
    short rampLength;
    short newRampLength;
    short distance;
    short newDistance;
    const SCrossWay *straight;
    int newSide;
    const SCrossWay *next;
    short i;
    short j;
    SPassedWays passed;
    initOpenWays(open);
    open[0].m_way = way;
    open[0].m_isForward = isForward;
    open[0].m_isLeaving = 1;
    open[0].m_isMarked = 1;
    openCount = 1;
    isFirst = 1;
    state = 2;
    do {
        if (open[openCount - 1].m_distance < 0) {
            openCount--;
            continue;
        }
        short nearest = 32000;
        short best = -1;
        for (i = openCount - 1; i >= 0; i--) {
            if (isOpen(&open[i]) && open[i].m_distance < nearest) {
                best = i;
                nearest = open[i].m_distance;
            }
        }
        if (best < 0)
            break;
        if (state)
            state--;
        way = open[best].m_way;
        isForward = open[best].m_isForward;
        wasLeaving = open[best].m_isLeaving;
        wasMarked = open[best].m_isMarked;
        side = open[best].m_side;
        heading = open[best].m_turn;
        angleSum = open[best].m_angleSum;
        rampLength = open[best].m_rampLength;
        distance = open[best].m_distance;
        wasSingle = open[best].m_isSingle;
        wasDouble = open[best].m_isDouble;
        wasTriple = open[best].m_isTriple;
        wasFirstRamp = open[best].m_isFirstRamp;
        wasSecondRamp = open[best].m_isSecondRamp;
        closeWay(&open[best]);
        if (!isFirst)
            to = from = 0;
        isFirst = 0;
        if (step == 1) {
            if (side)
                continue;
        }
        if (readWayTree(way, isForward, &tree))
            return -1;
        if (state && tree.m_count > 2)
            state = 0;
        straightTurn = 0;
        straight = 0;
        if (!side) {
            next = tree.m_ways;
            for (i = 0; i < tree.m_count; i++, next++) {
                if (findWay(route, cross->m_index, cross->m_wayIndex, next->m_id | (next->m_isForward == 1)) >= 0) {
                    straight = next;
                    straightTurn = rotateHeading(self, heading, tree.m_heading, next->m_heading);
                    if (!state)
                        break;
                } else {
                    if (next->m_id == tree.m_position)
                        continue;
                    if (!state)
                        continue;
                }
                if (isSet(next->m_flags, 768) || isSet(next->m_20, 0x1400000) || next->m_id != cross->m_way.m_id
                    || next->m_isForward != cross->m_way.m_isForward)
                    state = 0;
            }
        } else {
            state = 0;
        }
        next = tree.m_ways;
        for (i = 0; i < tree.m_count; i++, next++) {
            if (next->m_id == tree.m_position)
                continue;
            isLeaving = 0;
            if (wasLeaving && (int)((next->m_flags >> 3) & 3) - next->m_isForward != 1)
                isLeaving = 1;
            isMarked = 0;
            if ((isLeaving && wasMarked) != 0 && (int)next->m_flags < 0)
                isMarked = 1;
            if (step <= 2 && (!isLeaving || !isMarked) != 0)
                continue;
            if (step == 3) {
                if (!isLeaving)
                    continue;
            }
            if (isPassed(&passed, next))
                continue;
            if (self->m_isMinorUsed) {
                if ((next->m_flags & 7) > 4) {
                    cross->m_c3[0] = 1;
                    if (self->m_isMinorSkipped) {
                        if ((next->m_flags & 7) != 6 || s_isAllowed[(next->m_flags >> 3) & 3][next->m_isForward] == 2)
                            continue;
                    }
                }
            } else if (self->m_isMinorSkipped) {
                if ((next->m_flags & 7) > 4) {
                    cross->m_c3[0] = 1;
                    if ((wasFirstRamp ? next->m_flags & 7 : 7) > 6)
                        continue;
                }
            }
            turn = rotateHeading(self, heading, tree.m_heading, next->m_heading);
            total = abs(turnBetween(next->m_heading, tree.m_heading)) + angleSum;
            newDistance = next->m_length + distance;
            isFirstRamp = wasFirstRamp;
            isSecondRamp = wasSecondRamp;
            isSingle = wasSingle;
            isDouble = wasDouble;
            isTriple = wasTriple;
            newSide = side;
            if (((newSide == 0) & (next != straight)) != 0) {
                if (turn < straightTurn) {
                    newSide = -1;
                } else if (turn > straightTurn) {
                    newSide = 1;
                } else if (cross->m_way.m_id != next->m_id && way == cross->m_next.m_id) {
                    if (((next->m_flags & 7168) == 0 || (next->m_flags & 7168) == 1024) != 0
                        && classOf(&cross->m_way) == 5120)
                        newSide = s_isLeftHand ? 1 : -1;
                    else if ((next->m_flags & 7168) == 5120
                        && ((cross->m_way.m_flags & 7168) == 0 || (cross->m_way.m_flags & 7168) == 1024) != 0)
                        newSide = s_isLeftHand ? -1 : 1;
                }
            }
            newRampLength = rampLength;
            if (self->m_isRampUsed) {
                if (isSet(next->m_20, 0x1000000)) {
                    if (!isLeaving)
                        continue;
                    isFirstRamp = 1;
                    if (!newSide)
                        cross->m_isMotorway = 1;
                    cross->m_be[0] = isFirstRamp;
                    newRampLength = next->m_length + rampLength;
                    if (cross->m_total < newRampLength)
                        cross->m_total = newRampLength;
                    SVectorInfo info;
                    if (readVectorInfo(&tree, i, &info)) {
                        rgTrace(s_databaseTrace, zftoolsVectinfo);
                    } else {
                        SPoint point(cross->m_center);
                        if (isPointEmpty(&point)) {
                            SRoundabout roundabout(cross, &info, 3);
                            setRoundaboutPoint(&roundabout, cross);
                        }
                    }
                } else {
                    if (isSet(next->m_20, 0x400000)) {
                        isSecondRamp = 1;
                        if (!newSide)
                            cross->m_isRamp = 1;
                        cross->m_be[1] = isSecondRamp;
                    }
                    if (!step) {
                        if (rampLength > 0)
                            continue;
                    }
                }
            }
            if (!self->m_isPrivateUsed) {
                if (isSet(next->m_20, 0x80000)) {
                    cross->m_c3[0] = 1;
                    if (!self->m_isMinorUsed)
                        continue;
                }
            }
            if (isSet(next->m_flags, 768)) {
                cross->m_isParallel = 1;
                switch ((int)((next->m_flags >> 8) & 3)) {
                case 1:
                    isSingle = 1;
                    if (!newSide)
                        cross->m_isDouble = 1;
                    break;
                case 2:
                    isDouble = 1;
                    if (!newSide)
                        ((char *)&cross->m_doubleCount)[0] = 1;
                    break;
                case 3:
                    isTriple = 1;
                    if (!newSide)
                        ((char *)&cross->m_doubleCount)[1] = 1;
                    break;
                }
                if ((from | to) && s_isAllowed[(next->m_flags >> 3) & 3][next->m_isForward]) {
                    if ((from && to) != 0)
                        continue;
                    if (isSet(cross->m_next.m_28, 256)) {
                        if (cross->m_start < turn)
                            continue;
                    } else if (cross->m_start > turn) {
                        continue;
                    }
                }
            }
            if ((!isSet(next->m_flags, 768) | (mode == 2)) != 0 && !(isSet(next->m_20, 0x1000000) && self->m_isRampUsed)
                && !(isSet(next->m_20, 0x400000) && self->m_isRampUsed)) {
                if (!step && self->m_isRampUsed) {
                    if (!isFirstRamp)
                        continue;
                }
                if ((step == 3 && isMarked) != 0)
                    continue;
                if ((step == 4 && isLeaving) != 0)
                    continue;
                SCounterEntry *entry = ways;
                j = 0;
                if (self->m_count > 0) {
                    do {
                        if (entry->m_way.m_id == next->m_id)
                            goto found;
                        j++;
                        entry++;
                    } while (j < self->m_count);
                }
                goto add;
            found:
                if (entry->m_distance > distance) {
                    if (self->m_isRampUsed && (cross->m_isRamp || cross->m_be[1]))
                        continue;
                    if (step == 4)
                        continue;
                    entry->m_turn = turn;
                    entry->m_angleSum = total;
                    entry->m_isLeft = newSide < 0;
                    entry->m_distance = distance;
                }
                continue;
            add:
                if (self->m_count > 19) {
                    rgTrace(s_errorTrace, uCrisMRisCnt);
                    continue;
                }
                entry = &ways[self->m_count];
                self->m_count++;
                entry->m_end = next->m_heading;
                entry->m_start = next->m_heading;
                entry->m_turn = turn;
                entry->m_angleSum = total;
                entry->m_point = *(const SWayPoint *)tree.m_10;
                entry->m_way = *next;
                entry->m_isLeft = newSide < 0;
                entry->m_isLeaving = isLeaving;
                entry->m_isMarked = isMarked;
                entry->m_isAgainst = (int)((next->m_flags >> 3) & 3) - next->m_isForward == 1;
                entry->m_isAlong = next->m_isForward + (int)((next->m_flags >> 3) & 3) == 2;
                entry->m_distance = distance;
                entry->m_place = rampLength;
                entry->m_isFirstRamp = isFirstRamp;
                entry->m_isSingle = isSingle;
                entry->m_isDouble = isDouble;
                entry->m_isTriple = isTriple;
                entry->m_isOwn = next->m_id == cross->m_way.m_id || next->m_id == cross->m_next.m_id;
                if ((!entry->m_isOwn && state) != 0)
                    state = 0;
                continue;
            }
            for (j = 0; j < openCount; j++) {
                if (open[j].m_distance < 0)
                    break;
            }
            if (j == openCount) {
                if (openCount <= 499)
                    openCount++;
                else
                    rgTrace(s_errorTrace, uCrisArray);
            }
            open[j].m_way = next->m_id;
            open[j].m_isForward = next->m_isForward;
            open[j].m_isLeaving = isLeaving;
            open[j].m_isMarked = isMarked;
            open[j].m_side = newSide;
            open[j].m_turn = turn;
            open[j].m_angleSum = total;
            open[j].m_rampLength = newRampLength;
            open[j].m_distance = newDistance;
            open[j].m_isSingle = isSingle;
            open[j].m_isDouble = isDouble;
            open[j].m_isTriple = isTriple;
            open[j].m_isFirstRamp = isFirstRamp;
            open[j].m_isSecondRamp = isSecondRamp;
        }
    } while (openCount > 0);
    return state == 1;
}
