/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-exceptions -fno-rtti -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 */
#include "scoutRoadLink.h"

struct TrainLead {
    union {
        unsigned m_options;
        struct {
            unsigned short m_kind : 3;
            unsigned short m_reserved3 : 6;
            unsigned short m_restriction : 2;
            unsigned short m_level : 3;
            unsigned short m_isMinor : 1;
            unsigned short m_reserved15 : 1;
            unsigned short m_isReverse : 1;
            unsigned short m_reserved17 : 1;
            unsigned short m_ownRestriction : 2;
            unsigned short m_reserved20 : 4;
            unsigned char m_scale;
        };
    };
    int m_reserved4[2];
    int m_length;
    unsigned m_link;
    unsigned short level() const { return m_level; }
};

struct TrainLeads {
    signed char m_count;
    TrainLead m_leads[32];
};

struct ScoutBranch {
    int m_length;
    short m_angle;
    short m_isSeasonal;
    short m_isRestricted;
    short m_isPrivate;
    short m_isGuided;
    unsigned m_link;
    ScoutTurnCosts m_turn;
    int m_change;
    int m_endCost;
    int m_cost;
    int m_lowestCost;
    int m_leadLength;
    char m_priority;
    RoadPart m_part;
    short m_segment;
    int m_viaCost;
    ScoutRestrictionState m_restriction;
    short m_reserved136;
    short m_reserved138;
    short m_reserved140;
    short m_reserved142;
};

struct TrafficDelay {
    int m_reserved0[10];
};

enum { LEAD_TURN = 2, LEAD_TRAIN = 7, NO_LEVEL = 8, REGION_MODE_MINOR = 4, REGION_MODE_CLOSED = 10 };
enum { LABEL_REVERSE = 0x80000, LABEL_BACKWARD = 0x200000, LABEL_JOINS = 0x2000000, LABEL_LOCAL = 0x4000000, LABEL_MINOR = 0x200 };

extern short s_lastLevel __asm__("d_09c8928a");
extern short s_hasTurns __asm__("d_09c89288");
extern short s_highestClass __asm__("d_09c43e66");
extern short s_currentClass __asm__("d_09c43e64");
extern char s_isLocalOpened __asm__("d_09c43e6c");
extern short s_keepsClass __asm__("d_09c454f6");
extern short s_allowsMinor __asm__("d_09c454f8");
extern int s_regionMode __asm__("d_09c454fc");
extern unsigned s_forcedLink __asm__("d_09c454ec");
extern short s_hasTraffic __asm__("d_09c41cd4");
extern int s_economy __asm__("d_09c43f64");
extern ScoutBranch *s_branch __asm__("d_09c45724");
extern const char s_restrictions[][4] __asm__("d_09427c8c");
extern const char s_file[] __asm__("s_09427c94");

int readWay(unsigned link, int isReverse, RoadPart *part) __asm__("FUN_082731d4");
int readRoadPartEnd(unsigned link, signed char isReverse, RoadPart *part) __asm__("FUN_082731bc");
int scoutLinkLevel(unsigned link) __asm__("FUN_08248120");
int trafficDelay(int isBackward, unsigned from, int isFromReverse, int isFirst, unsigned to, int isToReverse, int isUrban,
                 TrafficDelay *delay, const ScoutRestrictionState *state, ScoutRestrictionState *next, int isLead)
    __asm__("FUN_0823a090");
int scoutReadBranch(ScoutLabel *label, const RoadPart *part, const TrainLead *lead, int roadLevel, int isLocal,
                    ScoutBranch *branch) __asm__("FUN_0824a030");
int scoutTrainCost(const TrainLead *lead, RoadAttributes from, RoadAttributes to) __asm__("FUN_082406ac");
int scoutAvoidCost(const RoadLink *link, int length) __asm__("FUN_08240180");
int scoutChangeCost(int *endCost, const ScoutLabel *label, const RoadLink *link, int isStart) __asm__("FUN_08240350");
int scoutLowestConnectionCost(const TrainLead *lead, RoadAttributes from, RoadAttributes to) __asm__("FUN_08240828");
int scoutConnectionCost(const TrainLead *lead, RoadAttributes from, RoadAttributes to, int length) __asm__("FUN_08240710");
int headingDifference(short left, short right) __asm__("FUN_08e80d30");
int scaleTurn(int angle, short roadClass) __asm__("FUN_0827e49c");
int interpolateLength(int first, int second, int weight) __asm__("FUN_0823d558");
void scoutEnterLevel(int step) __asm__("FUN_082423f8");
void scoutReadLeads(int isStart) __asm__("FUN_0824a458");

static inline int adaptCost(const int time, const int length)
{
    if (s_economy)
        return interpolateLength(time, length, s_economy);
    return time;
}

static inline unsigned endLink(const ScoutLabel *label)
{
    unsigned link = label->m_previousLink;
    if (hasOption(label->m_options, LABEL_BACKWARD) ? !hasOption(label->m_options, LABEL_REVERSE) : hasOption(label->m_options, LABEL_REVERSE) != 0)
        link |= 1;
    return link;
}

static inline bool isTrainAllowed(const ScoutLabel *label, const TrainLead *lead, ScoutBranch *branch)
{
    if (lead->m_kind != LEAD_TRAIN)
        assertionFailed(0, s_file, 322);
    if (scoutLinkLevel(endLink(label)) >= (int)lead->m_level)
        return 0;
    if (s_allowsMinor) {
        if (!hasOption(branch->m_part.m_road.m_options, 0x80000) || (branch->m_part.m_road.m_options & 7) > 3 || (branch->m_part.m_road.m_options & 7) > 1)
            return 0;
    }
    if (s_hasTraffic) {
        TrafficDelay delay;
        ScoutRestrictionState state;
        state.m_state = (label->m_flags >> 3) & 3;
        state.m_restriction = label->m_reserved92;
        if (readRoadPart(lead->m_link, lead->m_isReverse, &branch->m_part) == -1)
            return 0;
        if (trafficDelay(s_isBackward, label->m_previousLink, (label->m_options >> 19) & 1, 1, branch->m_part.m_road.m_link,
                         branch->m_part.m_road.m_isReverse, (branch->m_part.m_road.m_options >> 26) & 1, &delay, &state,
                         &branch->m_restriction, 1))
            return 0;
    }
    return 1;
}

void scoutReadLeads(int isStart)
{
    TrainLeads leads;
    RoadPart part;
    short i;
    s_lastLevel = -1;
    s_hasTurns = 0;
    if (!hasOption(s_rootLabel->m_options, LABEL_JOINS))
        return;
    if (readWay(s_rootLabel->m_previousLink, (s_rootLabel->m_options >> 19) & 1, &part))
        return;
    if (readRoadLeads(s_rootLabel->m_previousLink, (s_rootLabel->m_options >> 19) & 1, (RoadLeads *)&leads))
        return;
    if (s_highestClass > 3 || part.m_road.m_roadClass > 3)
        s_rootLabel->m_flags |= LABEL_MINOR;
    int limit = hasOption(s_rootLabel->m_flags, LABEL_MINOR) ? 7 : 3;
    int isMinor = 0;
    if (s_rootLabel->m_depth > 2 && s_regionMode != REGION_MODE_CLOSED) {
        int level = (int)s_rootLabel->m_roadClass > s_highestClass ? s_currentClass : s_highestClass;
        int local = 0;
        if (__builtin_expect(s_isLocalOpened && !level, 0) && hasOption(s_rootLabel->m_options, LABEL_LOCAL))
            level = 1;
        if (s_keepsClass && level < (int)s_rootLabel->m_roadClass)
            level = (short)s_rootLabel->m_roadClass;
        if ((s_keepsClass || s_allowsMinor || s_regionMode == REGION_MODE_MINOR) && level < 3) {
            isMinor = 1;
            local = limit;
        }
        int index = -1;
        if (s_forcedLink) {
            for (i = 0; i < leads.m_count; i++) {
                const TrainLead *lead = &leads.m_leads[i];
                if (lead->m_kind == LEAD_TRAIN && lead->m_link == (s_forcedLink & ROAD_LINK_MASK)) {
                    index = i;
                    break;
                }
            }
        } else {
            short highest = local;
            if (local < level)
                highest = level;
            short lowest = highest - 1;
            while (1) {
                short best = NO_LEVEL;
                int train = -1;
                for (i = 0; i < leads.m_count; i++) {
                    const TrainLead *lead = &leads.m_leads[i];
                    if (lead->m_kind == LEAD_TRAIN) {
                        unsigned short level = lead->m_level;
                        if (level > lowest && level < best) {
                            best = lead->m_level;
                            train = i;
                        }
                    }
                }
                if (train == -1)
                    break;
                if (!isMinor || leads.m_leads[train].m_isMinor) {
                    if (isTrainAllowed(s_rootLabel, &leads.m_leads[(short)train], s_branch)) {
                        index = train;
                        break;
                    }
                }
                lowest = best;
            }
        }
        if (index != -1) {
            const TrainLead *lead = &leads.m_leads[(short)index];
            s_lastLevel = lead->m_level;
            if (scoutReadBranch(s_rootLabel, &part, lead, level, local, s_branch)) {
                s_branch->m_cost = scoutTrainCost(lead, s_branch->m_part.m_road.m_attributes, *(RoadAttributes *)&s_branch->m_part.m_road.m_wayOptions);
                s_branch->m_cost += scoutAvoidCost(&part.m_road, lead->m_length);
                s_branch->m_change = scoutChangeCost(&s_branch->m_endCost, s_rootLabel, &s_branch->m_part.m_road, isStart);
                s_branch->m_cost += s_branch->m_change;
                s_branch->m_lowestCost = scoutLowestConnectionCost(lead, s_branch->m_part.m_road.m_attributes, *(RoadAttributes *)&s_branch->m_part.m_road.m_wayOptions);
                s_branch->m_leadLength = lead->m_length;
                scoutEnterLevel(1);
            }
        }
    }
    if (s_lastLevel != -1)
        return;
    int local = 0;
    int level = (int)s_rootLabel->m_roadClass > s_highestClass ? s_currentClass : s_highestClass;
    if (__builtin_expect(s_isLocalOpened && !level, 0) && hasOption(s_rootLabel->m_options, LABEL_LOCAL))
        level = 1;
    if (s_keepsClass && level < (int)s_rootLabel->m_roadClass)
        level = (short)s_rootLabel->m_roadClass;
    if ((s_keepsClass || s_allowsMinor || s_regionMode == REGION_MODE_MINOR) && level < 3)
        level = limit;
    for (i = 0; i < leads.m_count; i++) {
        const TrainLead *lead = &leads.m_leads[i];
        s_branch->m_reserved142 = 0;
        s_branch->m_part.m_road.m_link = 0;
        if (lead->m_kind != LEAD_TURN)
            continue;
        s_hasTurns = 1;
        if (s_forcedLink && lead->m_link != (s_forcedLink & ROAD_LINK_MASK))
            continue;
        if ((s_rootLabel->m_previousLink == lead->m_link && ((s_rootLabel->m_options >> 19) & 1) != lead->m_isReverse
             && (lead->m_options & 0xc0000) != 0xc0000 && (lead->m_options & 0x600) != 0x600)
            || (s_restrictions[s_isBackward ? 1 : 0][lead->m_restriction]
                && s_restrictions[s_isBackward ? 1 : 0][lead->m_ownRestriction])) {
            if (!scoutReadBranch(s_rootLabel, &part, lead, level, local, s_branch))
                continue;
            RoadPart previous;
            unsigned link = s_rootLabel->m_links[s_rootLabel->m_targets - 1];
            unsigned previousLink = link & ROAD_LINK_MASK;
            int isEnd = link & 1;
            if (!readRoadPartEnd(previousLink, s_isBackward ? !isEnd : isEnd, &previous)) {
                int distance = distanceBetween(&previous.m_road.m_place, &s_branch->m_part);
                int length = scaleLength(lead->m_scale & 15, distance);
                s_branch->m_cost = scoutConnectionCost(lead, previous.m_road.m_attributes, s_branch->m_part.m_road.m_attributes, length);
                int angle = headingDifference((&previous.m_road)->m_angle, s_branch->m_part.m_road.m_angle);
                int turn = scaleTurn(angle,
                                     s_isBackward ? previous.m_road.m_roadClass : s_branch->m_part.m_road.m_roadClass);
                turn = adaptCost(turn, 0);
                s_branch->m_cost += turn;
                s_branch->m_lowestCost = scoutLowestCost(length, s_branch->m_part.m_road.m_attributes);
                s_branch->m_leadLength = length;
            } else {
                assertionFailed(0, s_file, 746);
                s_branch->m_lowestCost = 0;
                s_branch->m_cost = 0;
                s_branch->m_leadLength = 0;
            }
            s_branch->m_cost += scoutAvoidCost(&part.m_road, s_branch->m_leadLength);
            s_branch->m_change = scoutChangeCost(&s_branch->m_endCost, s_rootLabel, &s_branch->m_part.m_road, isStart);
            s_branch->m_cost += s_branch->m_change;
            scoutEnterLevel(1);
        } else {
            s_branch->m_part.m_road.m_link = 0;
        }
    }
}
