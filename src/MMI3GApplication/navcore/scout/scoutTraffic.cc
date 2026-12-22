/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-exceptions -fno-rtti -fno-omit-frame-pointer */
/* asmtree-syms: memset=0x0804b7cc */
#include "scoutTraffic.h"

extern short s_freeCount __asm__("d_09c4265a");
extern short s_freeTraffic[SCOUT_TRAFFICS] __asm__("d_09c4265e");
extern int s_allocations __asm__("d_09c43f5c");
extern ScoutRestrictions s_restrictions __asm__("d_09c4bd20");
extern ScoutTraffic s_traffic[SCOUT_TRAFFICS] __asm__("d_09c808e4");
extern short s_lastTraffic __asm__("d_09c89264");

void *memset(void *target, int value, unsigned size);

void scoutResetTraffic(void)
{
    int i;
    memset(&s_restrictions, 0, sizeof(s_restrictions));
    for (i = 0; i < SCOUT_TRAFFICS; i++)
        s_freeTraffic[i] = i;
    s_freeCount = SCOUT_TRAFFICS;
    s_restrictions.m_count = 0;
    s_restrictions.m_isValid = 1;
}

ScoutTraffic *scoutAllocateTraffic(unsigned target, int segment, int roadClass, int cost, int costOffset, int startCost,
                                   short context, short isReverse, short isActive)
{
    ScoutTraffic *result = 0;
    if (s_freeCount) {
        ScoutTraffic *traffic;
        s_lastTraffic = s_freeTraffic[--s_freeCount];
        traffic = &s_traffic[s_lastTraffic];
        traffic->m_index = s_lastTraffic;
        traffic->m_isUsed = 1;
        s_allocations++;
        traffic->m_target = target;
        traffic->m_segment = segment;
        traffic->m_roadClass = roadClass;
        traffic->m_isActive = isActive != 0;
        traffic->m_cost = cost;
        traffic->m_costOffset = costOffset;
        traffic->m_startCost = startCost;
        traffic->m_context = context;
        traffic->m_mark.m_link = target;
        traffic->m_mark.m_options.m_kind = 2;
        traffic->m_mark.m_options.m_isStart = isReverse == 0;
        traffic->m_mark.m_options.m_isEnd = isReverse;
        scoutInsertMark(&traffic->m_mark);
        result = traffic;
    }
    return result;
}

void scoutFreeTraffic(ScoutTraffic *traffic, int isReverse)
{
    if (!traffic || traffic->m_isUsed != 1)
        longjmp(s_errorContext, SCOUT_ERROR_VISIT);
    scoutRemoveMark(&traffic->m_mark);
    if (s_restrictions.m_count < SCOUT_RESTRICTIONS) {
        ScoutRestriction *const restriction = &s_restrictions.m_entries[s_restrictions.m_count++];
        restriction->m_mark.m_link = traffic->m_target;
        restriction->m_mark.m_options.m_kind = 3;
        restriction->m_mark.m_options.m_isStart = isReverse == 0;
        restriction->m_mark.m_options.m_isEnd = isReverse;
        scoutInsertMark(&restriction->m_mark);
        restriction->m_target = traffic->m_target;
        restriction->m_mark.m_length = traffic->m_cost;
        restriction->m_segment = traffic->m_segment;
        restriction->m_roadClass = traffic->m_roadClass;
        restriction->m_isReverse = isReverse != 0;
        restriction->m_isActive = traffic->m_isActive;
    }
    s_freeTraffic[s_freeCount++] = traffic->m_index;
}

ScoutTraffic *scoutCloseLabel(ScoutLabel *label, int isKept)
{
    if (!label)
        longjmp(s_errorContext, SCOUT_ERROR_VISIT);
    scoutRemoveMark(&label->m_mark);
    if (!label->m_position)
        return 0;
    if (isKept)
        return 0;
    return scoutAllocateTraffic(label->m_target, label->m_segment, label->m_options & 7,
                                label->m_cost + label->m_costOffset, label->m_costOffset, label->m_startCost,
                                label->m_context, (label->m_options >> 21) & 1,
                                ((((label->m_options & SCOUT_LABEL_STATE) == SCOUT_LABEL_LIMITED) |
                                  ((label->m_options & SCOUT_LABEL_STATE) == SCOUT_LABEL_PASSED)) != 0
                                     ? label->m_priority < label->m_limit
                                     : label->m_priority < 0) ||
                                    (label->m_options & SCOUT_LABEL_STATE) == SCOUT_LABEL_CLOSED ||
                                    (label->m_options & SCOUT_LABEL_STATE) == SCOUT_LABEL_DROPPED);
}

ScoutLabel *scoutFindLabel(int isReverse, unsigned target, int segment)
{
    ScoutLabel *found = 0;
    ScoutLabel *label;
    for (label = (ScoutLabel *)scoutFirstMark(isReverse != 0, target); label;
         label = (ScoutLabel *)scoutNextMark(&label->m_mark)) {
        if (label->m_target == target) {
            if (segment == SCOUT_ANY_SEGMENT) {
                if (!found) {
                    found = label;
                } else if (isReverse) {
                    if (label->m_segment < found->m_segment)
                        found = label;
                } else {
                    if (label->m_segment > found->m_segment)
                        found = label;
                }
            } else if (label->m_segment == segment) {
                if (((label->m_flags >> 8) & 1) | (found == 0))
                    found = label;
            }
        }
    }
    return found;
}

int scoutImproveTraffic(short isReverse, unsigned target, int cost, int segment, short roadClass, int costOffset,
                        int startCost, short context, short isActive, ScoutTraffic **result)
{
    int limit = 0;
    ScoutTraffic *traffic;
    for (traffic = (ScoutTraffic *)scoutFirstTraffic(isReverse != 0, target); traffic;
         traffic = scoutNextTraffic(traffic)) {
        if (traffic->m_target == target && (segment == SCOUT_ANY_SEGMENT || traffic->m_segment == segment) &&
            (!isActive || traffic->m_isActive)) {
            if (!limit) {
                if (cost >= traffic->m_cost) {
                    if (!result)
                        return 0;
                    *result = scoutAllocateTraffic(target, segment, roadClass, traffic->m_cost, costOffset, startCost,
                                                   context, isReverse, traffic->m_isActive);
                    return 1;
                }
                traffic->m_cost = cost;
                limit = cost;
            } else {
                traffic->m_cost = limit;
            }
        }
    }
    return 0;
}

int scoutIsRestricted(int isReverse, unsigned target, int cost, int segment, short isActive)
{
    ScoutRestriction *restriction;
    for (restriction = (ScoutRestriction *)scoutFirstRestriction(isReverse != 0, target); restriction;
         restriction = (ScoutRestriction *)scoutNextRestriction(&restriction->m_mark)) {
        if (restriction->m_target == target && restriction->m_segment == segment &&
            (!isActive || restriction->m_isActive) && cost >= restriction->m_mark.m_length)
            return 1;
    }
    return 0;
}
