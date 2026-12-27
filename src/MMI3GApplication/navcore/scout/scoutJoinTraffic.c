/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 */
#include "scoutRoadLink.h"
#include "scoutTraffic.h"

enum { SCOUT_SPARE_LABELS = 10, SCOUT_ERROR_LABELS = 5, SCOUT_ERROR_CROSSING = 51, SCOUT_OPTION_LEADS = 0x2000000 };

extern short s_freeBlockCount __asm__("d_09c4265c");
extern int s_searchError __asm__("d_09c4528c");
extern short s_crossingReads __asm__("d_09c43e3a");
extern const char s_costsError[] __asm__("s_09427750");

int scoutLowestPackedCost(int length, int attributes) __asm__("FUN_082405e0");
ScoutLabel *scoutJoinTraffic(ScoutLabel *label, const ScoutTraffic *traffic) __asm__("FUN_08241b3c");

ScoutLabel *scoutJoinTraffic(ScoutLabel *label, const ScoutTraffic *traffic)
{
    RoadPart part;
    int viaCost;
    ScoutLabel *node;
    short angle;
    unsigned link;
    int isReverse;
    int isSeasonal;
    short isPrivate;
    short isRoundabout;
    short isRestricted;
    const unsigned entry = traffic->m_target;
    link = entry & ROAD_LINK_MASK;
    isReverse = entry & 1;
    if (s_freeBlockCount < SCOUT_SPARE_LABELS)
        return 0;
    unsigned target = entry;
    if (s_isBackward) {
        isReverse ^= 1;
        target = link | !isReverse;
    }
    if (readRoadPart(link, isReverse, &part) == -1)
        return 0;
    isSeasonal = part.m_road.m_isSeasonal;
    isRestricted = part.m_road.m_restriction != 0;
    isPrivate = part.m_road.m_isPrivate;
    isRoundabout = part.m_road.m_isRoundabout;
    angle = !part.m_road.m_length ? label->m_angle : part.m_road.m_angle;
    const int via = scoutNextVia(label->m_segment, &part, s_isBackward, &viaCost);
    const int priority = (signed char)scoutMarkPriority(target);
    node = scoutCreateLabel(&part, priority, 0, via, label);
    if (!node) {
        if (s_searchError != 1)
            return 0;
        longjmp(s_errorContext, SCOUT_ERROR_LABELS);
    }
    node->m_options = (node->m_options & ~SCOUT_LABEL_STATE) | SCOUT_LABEL_NEW;
    node->m_turnTime += viaCost;
    node->m_costOffset = traffic->m_costOffset;
    node->m_context = traffic->m_context;
    int cost = 0;
    if (hasOption(label->m_options, SCOUT_OPTION_LEADS)) {
        RoadLeads leads;
        if (!readRoadLeads(label->m_previousLink, (label->m_options >> 19) & 1, &leads)) {
            int i;
            int isFound = 0;
            for (i = 0; i < leads.m_count; i++) {
                RoadAttributes road;
                if (leads.m_leads[i].m_link != link || leads.m_leads[i].m_isReverse != isReverse)
                    continue;
                switch ((&leads.m_leads[i])->m_kind) {
                case ROAD_LEAD_TRAIN:
                    road = *(const RoadAttributes *)&part.m_road.m_attributes;
                    cost = scoutLowestPackedCost(leads.m_leads[i].m_length, *(int *)&road);
                    isFound = 1;
                    break;
                case ROAD_LEAD_TURN: {
                    if (label->m_previousLink == link) {
                        if (leads.m_leads[i].m_restriction == 3 || leads.m_leads[i].m_ownRestriction == 3)
                            continue;
                    } else {
                        if (leads.m_leads[i].m_restriction == 3)
                            continue;
                        if (s_isBackward) {
                            if (leads.m_leads[i].m_restriction == 1)
                                continue;
                        } else {
                            if (leads.m_leads[i].m_restriction == 2)
                                continue;
                        }
                        if (leads.m_leads[i].m_ownRestriction == 3)
                            continue;
                        if (s_isBackward) {
                            if (leads.m_leads[i].m_ownRestriction == 1)
                                continue;
                        } else {
                            if (leads.m_leads[i].m_ownRestriction == 2)
                                continue;
                        }
                    }
                    RoadEnds to;
                    RoadEnds from;
                    const unsigned last = label->m_links[label->m_targets - 1];
                    const unsigned lastLink = last & ROAD_LINK_MASK;
                    int end = s_isBackward;
                    if (end)
                        end = 1 ^ (last & 1);
                    else
                        end = last & 1;
                    if (!readRoadEnds(lastLink, end, &from) &&
                        !readRoadEnds(leads.m_leads[i].m_link, leads.m_leads[i].m_isReverse, &to)) {
                        const int distance = distanceBetween(&from.m_place, to.m_from);
                        const int length = scaleLength(leads.m_leads[i].m_scale & 15, distance);
                        road = *(const RoadAttributes *)&to.m_attributes;
                        cost = scoutLowestPackedCost(length, *(int *)&road);
                    }
                    isFound = 1;
                    break;
                }
                default:
                    break;
                }
                if (isFound)
                    break;
            }
        }
    }
    if (cost) {
        cost += scoutTurnCost(&s_currentLevel->m_blockedCost, label, &part.m_road, 0, angle, isSeasonal, isRestricted,
                              isPrivate, isRoundabout, 0, 0, s_currentLevel->m_target, 1, 0)
                    .m_penalty;
        node->m_startCost = cost;
    } else {
        s_crossingReads++;
        RoadCrossing crossing;
        if (readRoadCrossing(label->m_previousLink, (label->m_options >> 19) & 1, &crossing) == -1) {
            tmcTrace(&scoutTraceError, s_costsError, SCOUT_ERROR_CROSSING, 1935, errorText(SCOUT_ERROR_CROSSING));
            scoutFreeLabel(node, 2);
            return 0;
        }
        int i;
        for (i = 0; i < crossing.m_count; i++) {
            if (crossing.m_links[i].m_link == link && crossing.m_links[i].m_isReverse == isReverse)
                break;
        }
        if (i == crossing.m_count) {
            tmcTrace(&scoutTraceError, s_costsError, SCOUT_ERROR_CROSSING, 1945, errorText(SCOUT_ERROR_CROSSING));
            scoutFreeLabel(node, 2);
            return 0;
        }
        ScoutRestrictionState from;
        ScoutRestrictionState to;
        from.m_state = (label->m_flags >> 3) & 3;
        from.m_restriction = label->m_reserved92;
        node->m_startCost =
            scoutTurnCost(&s_currentLevel->m_blockedCost, label, &part.m_road, 0, angle, isSeasonal, isRestricted,
                          isPrivate, isRoundabout, &from, &to, s_currentLevel->m_target, 0, 0)
                .m_penalty;
        node->m_reserved92 = to.m_restriction;
        node->m_restrictionState = to.m_state;
    }
    return node;
}
