/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-exceptions -fno-rtti -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc longjmp=0x08049cac */
#include "scoutLinkMarks.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);
extern "C" void *memset(void *target, int value, unsigned size);
extern "C" void longjmp(int *context, int error);

typedef struct RoadRestrictions {
    unsigned char m_values[4];
} RoadRestrictions;

typedef struct RoadPlace {
    int m_values[3];
} RoadPlace;

typedef struct RoadLink {
    unsigned m_link;
    RoadPlace m_place;
    union {
        unsigned m_options;
        struct {
            unsigned short m_roadClass : 3;
            unsigned short m_direction : 2;
            unsigned short m_speed : 3;
            unsigned short m_closed : 2;
            unsigned short m_lanes : 3;
            unsigned short m_reserved13 : 3;
            unsigned short m_reserved16 : 2;
            unsigned short m_isToll : 1;
            unsigned short m_reserved19 : 2;
            unsigned short m_reserved21 : 2;
            unsigned short m_reserved23 : 1;
            unsigned short m_urban : 2;
            unsigned short m_reserved26 : 6;
        };
    };
    unsigned short m_reservedWay0 : 7;
    unsigned short m_isGuided : 1;
    unsigned short m_reservedWay8 : 8;
    unsigned short m_reservedWay16 : 3;
    unsigned short m_isSeasonal : 1;
    unsigned short m_reservedWay20 : 12;
    int m_reserved24;
    unsigned short m_reservedSurface0 : 9;
    unsigned short m_surface : 2;
    unsigned short m_reservedSurface11 : 5;
    unsigned short m_reservedSurface16 : 16;
    int m_reserved32[3];
    int m_length;
    int m_reserved48;
    short m_angle;
    signed char m_isReverse;
} RoadLink;

typedef struct RoadPart {
    RoadPlace m_place;
    RoadLink m_link;
} RoadPart;

typedef struct ScoutStep {
    int m_costOffset;
    int m_turnCost;
    int m_startCost;
    int m_turnTime;
    unsigned short m_roadClass : 3;
    unsigned short m_lanes : 3;
    unsigned short m_speed : 3;
    unsigned short m_state : 4;
    unsigned short m_isGuided : 1;
    unsigned short m_isSeasonal : 1;
    unsigned short m_isPassed : 1;
    unsigned short m_isWrongWay : 1;
    unsigned short m_isTunnel : 1;
    unsigned short m_isToll : 1;
    unsigned short m_isReverse : 1;
    unsigned short m_reserved20 : 1;
    unsigned short m_isBackward : 1;
    unsigned short m_isMeeting : 1;
    unsigned short m_isJoined : 1;
    unsigned short m_reserved24 : 1;
    unsigned short m_isSpecial : 1;
    unsigned short m_isUrban : 1;
    unsigned short m_turn : 3;
    unsigned short m_reserved30 : 1;
    unsigned short m_isRestricted : 1;
    unsigned short m_wasRestricted : 1;
    unsigned m_isSlow : 1;
    unsigned short m_reservedFlag2 : 1;
    unsigned short m_restriction : 2;
    unsigned short m_isUnpaved : 1;
    unsigned short m_isAvoided : 1;
    unsigned short m_isOnRoute : 1;
    unsigned short m_reservedFlag8 : 1;
    unsigned short m_isKept : 1;
    unsigned short m_reservedFlag10 : 6;
    unsigned short m_reservedFlag16 : 6;
    unsigned short m_side : 2;
    unsigned short m_reservedFlag24 : 8;
} ScoutStep;

typedef struct ScoutLabel {
    unsigned m_mark;
    struct ScoutLabel *m_nextMark;
    ScoutMarkOptions m_markOptions;
    struct ScoutLabel *m_sibling;
    char m_kind;
    unsigned char m_targets;
    char m_segment;
    char m_reserved19;
    struct ScoutLabel *m_parent;
    unsigned m_previousLink;
    struct ScoutLabel *m_children;
    int m_reserved32[2];
    int m_cost;
    int m_costLimit;
    int m_driven;
    int m_remaining;
    int m_penalty;
    int m_labelCost;
    ScoutStep m_step;
    int m_reserved88[2];
    unsigned m_links[8];
    short m_angle;
    short m_block;
    int m_reserved132[4];
} ScoutLabel;

typedef struct ScoutQueue ScoutQueue;

enum {
    SCOUT_ERROR_PART = 7,
    SCOUT_FEW_BLOCKS = 10,
    SCOUT_LINKS = 8,
    SCOUT_LABEL_MEETING = 0x400000,
    SCOUT_LABEL_ON_ROUTE = 0x80,
    SCOUT_LABEL_QUEUED = 0x1000
};

extern int s_errorContext[] __asm__("d_09c42608");
extern ScoutLabel *s_blocks __asm__("d_09a32ac4");
extern short s_blockCount __asm__("d_09c43fc4");
extern short s_freeBlockCount __asm__("d_09c4265c");
extern short s_freeBlocks[] __asm__("d_09c42c9e");
extern ScoutLabel *s_rootLabel __asm__("d_09c43e4c");
extern ScoutQueue *s_openQueue __asm__("d_09c43e50");
extern ScoutQueue *s_backwardQueue __asm__("d_09c43e54");
extern ScoutQueue *s_forwardQueue __asm__("d_09c43e58");
extern char s_showsNodes __asm__("d_09c43e7e");
extern char s_isBackward __asm__("d_09c43f38");
extern int s_allocations __asm__("d_09c43f5c");
extern int s_regionMode __asm__("d_09c454fc");
extern int s_viaCount __asm__("d_09c45810");
extern int s_nextCleanup __asm__("d_09c89284");

void scoutUnlinkBranch(ScoutLabel *parent, const ScoutLabel *branch) __asm__("FUN_082494b4");
void scoutFreeBranches(ScoutLabel *label) __asm__("FUN_082496a0");
void *scoutCloseLabel(ScoutLabel *label, int isKept) __asm__("FUN_08248bcc");
void insertMark(ScoutLabel *label) __asm__("FUN_082481f8");
int scoutFindWorst(ScoutQueue *queue, ScoutLabel **label, ScoutLabel ***link, ScoutLabel ***slot) __asm__("FUN_08246128");
void scoutDropLabel(ScoutQueue *queue, ScoutLabel *label, ScoutLabel **link, ScoutLabel **slot) __asm__("FUN_082463e8");
void measureRange(const RoadPlace *from, const RoadPlace *to, int *range, short *angle) __asm__("FUN_0827c708");
int roadIsRestricted(int isClosed, RoadRestrictions way, RoadRestrictions surface) __asm__("FUN_08273c08");
void scoutEnterLink(ScoutLabel *label, const RoadLink *link, int length, int angle, int isFirst, int isKept)
    __asm__("FUN_082409fc");
void scoutCountLabel(int isBackward, int roadClass) __asm__("FUN_0823f488");
ScoutLabel *scoutOpenLabel(RoadPart *part, int turn, int isFirst, int segment, const ScoutLabel *previous)
    __asm__("FUN_08249a08");

static inline unsigned hasOption(const unsigned options, const unsigned mask)
{
    return options & mask;
}

static inline int isUnpaved(const unsigned surface)
{
    return surface != 1;
}

static inline unsigned options(const ScoutLabel *label)
{
    return ((const unsigned *)&label->m_step)[4];
}

static inline unsigned flags(const ScoutLabel *label)
{
    return ((const unsigned *)&label->m_step)[5];
}

static inline ScoutLabel *onlyBranch(const ScoutLabel *label)
{
    ScoutLabel *only = 0;
    ScoutLabel *branch = label->m_children;
    if (branch) {
        ScoutLabel *next;
        do {
            if (branch->m_kind != 1) {
                if (only)
                    return 0;
                only = branch;
            }
            next = branch->m_sibling;
            branch = next;
        } while (next);
    }
    return only;
}

static inline void replaceBranch(ScoutLabel *label, ScoutLabel *branch)
{
    if (label->m_parent) {
        ScoutLabel **slot = &label->m_parent->m_children;
        while (*slot) {
            if (*slot == label) {
                *slot = branch;
                branch->m_sibling = label->m_sibling;
                break;
            }
            slot = &(*slot)->m_sibling;
        }
    }
}

static inline void mergeLabel(ScoutLabel *label)
{
    if (label->m_block == -1 || label->m_kind || hasOption(flags(label), SCOUT_LABEL_QUEUED) || label == s_rootLabel ||
        hasOption(options(label), SCOUT_LABEL_MEETING))
        return;
    ScoutLabel *branch = onlyBranch(label);
    if (!branch || branch->m_kind || hasOption(flags(branch), SCOUT_LABEL_ON_ROUTE) ||
        hasOption(options(branch), SCOUT_LABEL_MEETING) || hasOption(flags(branch), SCOUT_LABEL_QUEUED) ||
        (options(branch) >> 21 & 1) != (options(label) >> 21 & 1) || label->m_targets + branch->m_targets >= SCOUT_LINKS)
        return;
    scoutUnlinkBranch(label, branch);
    replaceBranch(label, branch);
    branch->m_parent = label->m_parent;
    branch->m_costLimit = label->m_costLimit;
    branch->m_cost += label->m_cost + branch->m_step.m_costOffset;
    branch->m_penalty += label->m_penalty + branch->m_step.m_startCost;
    branch->m_labelCost = label->m_labelCost;
    branch->m_step.m_costOffset = label->m_step.m_costOffset;
    branch->m_step.m_turnCost = label->m_step.m_turnCost;
    branch->m_step.m_startCost = label->m_step.m_startCost;
    branch->m_step.m_turnTime += label->m_step.m_turnTime;
    scoutCloseLabel(branch, 1);
    int i;
    for (i = branch->m_targets - 1; i >= 0; i--)
        branch->m_links[i + label->m_targets] = branch->m_links[i];
    for (i = label->m_targets - 1; i >= 0; i--)
        branch->m_links[i] = label->m_links[i];
    branch->m_targets += label->m_targets;
    insertMark(branch);
    if (label->m_children)
        scoutFreeBranches(label);
    scoutCloseLabel(label, 1);
    s_freeBlocks[s_freeBlockCount++] = label->m_block;
}

static inline void dropWorst()
{
    ScoutLabel *label;
    ScoutLabel **link;
    ScoutLabel **slot;
    ScoutLabel *otherLabel;
    ScoutLabel **otherLink;
    ScoutLabel **otherSlot;
    int steps = scoutFindWorst(s_openQueue, &label, &link, &slot);
    if (s_isBackward) {
        s_isBackward = 0;
        s_openQueue = s_forwardQueue;
        if (scoutFindWorst(s_openQueue, &otherLabel, &otherLink, &otherSlot) > steps) {
            steps = 0;
            scoutDropLabel(s_openQueue, otherLabel, otherLink, otherSlot);
        }
        s_isBackward = 1;
        s_openQueue = s_backwardQueue;
    } else {
        s_isBackward = 1;
        s_openQueue = s_backwardQueue;
        if (scoutFindWorst(s_openQueue, &otherLabel, &otherLink, &otherSlot) > steps) {
            steps = 0;
            scoutDropLabel(s_openQueue, otherLabel, otherLink, otherSlot);
        }
        s_isBackward = 0;
        s_openQueue = s_forwardQueue;
    }
    if (steps > 0)
        scoutDropLabel(s_openQueue, label, link, slot);
}

static inline ScoutLabel *allocateLabel()
{
    if (s_freeBlockCount < SCOUT_FEW_BLOCKS) {
        if (s_regionMode < 8 && s_allocations > s_nextCleanup) {
            for (int i = 0; i < s_blockCount; i++) {
                char *blocks = (char *)s_blocks;
                int merged = i * sizeof(ScoutLabel);
                merged += (int)blocks;
                mergeLabel((ScoutLabel *)merged);
            }
            s_nextCleanup = s_allocations + 1000;
        }
        if (s_freeBlockCount < SCOUT_FEW_BLOCKS)
            dropWorst();
        if (!s_freeBlockCount)
            return 0;
    }
    const short block = s_freeBlocks[--s_freeBlockCount];
    ScoutLabel *label = &s_blocks[block];
    memset(label, 0, sizeof(*label));
    label->m_kind = 0;
    label->m_block = block;
    s_allocations++;
    label->m_markOptions.m_kind = 1;
    return label;
}

ScoutLabel *scoutOpenLabel(RoadPart *part, int turn, int isFirst, int segment, const ScoutLabel *previous)
{
    if (!part)
        longjmp(s_errorContext, SCOUT_ERROR_PART);
    int isSlow = hasOption(((const unsigned *)&part->m_link)[5], 0x600) != 0;
    ScoutLabel *label = allocateLabel();
    if (!label)
        return 0;
    label->m_step.m_restriction = 2;
    if (!part->m_link.m_length) {
        short *angle = &part->m_link.m_angle;
        __asm__ ("" : "=r" (angle) : "0" (angle));
        measureRange(&part->m_link.m_place, &part->m_place, &part->m_link.m_length, angle);
        if (!part->m_link.m_length) {
            part->m_link.m_length = 1;
            s_showsNodes = 1;
        }
    }
    label->m_step.m_isBackward = s_isBackward;
    label->m_step.m_isKept = 0;
    if (s_isBackward)
        label->m_links[0] = part->m_link.m_link | (part->m_link.m_isReverse == 0);
    else
        label->m_links[0] = part->m_link.m_link | (part->m_link.m_isReverse == 1);
    label->m_mark = label->m_links[0];
    label->m_markOptions.m_isStart = s_isBackward == 0;
    label->m_markOptions.m_isEnd = s_isBackward;
    if (isFirst) {
        if (s_isBackward)
            label->m_segment = s_viaCount + 1;
        else
            label->m_segment = 2;
    } else {
        label->m_segment = segment;
    }
    label->m_step.m_isSlow = isSlow;
    label->m_step.m_turn = turn;
    if (previous) {
        label->m_step.m_roadClass = previous->m_step.m_roadClass;
        label->m_step.m_isUnpaved = previous->m_step.m_isUnpaved;
        label->m_step.m_isAvoided = previous->m_step.m_isAvoided;
        label->m_step.m_isRestricted = previous->m_step.m_isRestricted;
        label->m_angle = previous->m_angle;
        label->m_step.m_turnTime = previous->m_step.m_turnTime;
        label->m_step.m_side = previous->m_step.m_side;
    } else {
        label->m_step.m_roadClass = part->m_link.m_roadClass;
        label->m_step.m_isRestricted = roadIsRestricted(part->m_link.m_closed,
                                                        *(const RoadRestrictions *)((const int *)&part->m_link + 5),
                                                        *(const RoadRestrictions *)((const int *)&part->m_link + 6)) != 0;
        label->m_step.m_isUnpaved = isUnpaved(part->m_link.m_surface);
        label->m_step.m_isAvoided = 0;
        label->m_angle = part->m_link.m_angle;
        label->m_step.m_turnTime = 0;
        label->m_step.m_side = 0;
    }
    label->m_targets = 1;
    label->m_step.m_state = 1;
    scoutEnterLink(label, &part->m_link, part->m_link.m_length, part->m_link.m_angle, isFirst, 0);
    insertMark(label);
    scoutCountLabel(s_isBackward, label->m_step.m_roadClass);
    return label;
}
