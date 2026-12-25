/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "../tmc/tmcJobs.h"
#include "scoutLinkMarks.h"

typedef struct Way Way;

typedef struct WayWalk {
    int m_reserved0[222];
} WayWalk;

typedef struct ScoutLinkEnd {
    unsigned m_link;
    char m_reserved4[12];
    union {
        unsigned m_options;
        struct {
            unsigned short m_roadClass : 3;
            unsigned short m_direction : 2;
        } m_attributes;
    };
    char m_reserved20[34];
    char m_isReverse;
    char m_reserved55;
} ScoutLinkEnd;

typedef struct ScoutLinkEnds {
    int m_reserved0[14];
    int m_length;
    int m_reserved60[2];
    short m_count;
    short m_reserved70;
    ScoutLinkEnd m_ends[12];
} ScoutLinkEnds;

typedef struct ScoutLinkInfo {
    int m_reserved0[7];
    unsigned m_roadClass : 3;
    unsigned m_reserved31 : 29;
    int m_reserved32[6];
    int m_length;
    int m_reserved60[2];
} ScoutLinkInfo;

typedef struct ScoutBlock {
    int m_way;
    int m_kind;
} ScoutBlock;

enum { SCOUT_BLOCKS = 16 };

typedef struct ScoutBlockSettings {
    int m_reserved0[4];
    int m_priorityList;
    int m_urgencyList;
    ScoutBlock m_blocks[SCOUT_BLOCKS];
} ScoutBlockSettings;

enum {
    SCOUT_BLOCK_NONE = 0,
    SCOUT_BLOCK_URGENT = 1,
    SCOUT_BLOCK_CLOSED = 2,
    SCOUT_BLOCK_AVOID = 3,
    SCOUT_BLOCK_SMART = 6
};
enum { SCOUT_NO_LIST = 3, SCOUT_NO_WAY = -1, SCOUT_TRIM_LENGTH = 1000, SCOUT_SMART_LINKS = 100 };
enum { SCOUT_ERROR_ARGUMENT = 25, SCOUT_ERROR_BLOCK = 59, SCOUT_ERROR_SEEK = 74 };

extern ScoutBlockSettings *s_settings __asm__("d_09c452c4");
extern char s_isVerbose __asm__("d_09c43e7b");
extern unsigned s_startPlace __asm__("d_09c43ee4");
extern unsigned s_targetPlace __asm__("d_09c43e8c");
extern short s_isAvoiding __asm__("d_09c4b968");
extern TmcTraceChannel scoutTraceMarks __asm__("d_09bf0114");
extern TmcTraceChannel scoutTraceInfo __asm__("d_09c41614");
extern TmcTraceChannel scoutTraceError __asm__("d_09c41624");
extern const char s_argumentError[] __asm__("s_094279d0");
extern const char s_initLists[] __asm__("s_09427a3c");
extern const char s_initBlocked[] __asm__("s_09427a4c");
extern const char s_avoidStart[] __asm__("s_09427a58");
extern const char s_avoidEnd[] __asm__("s_09427a70");
extern const char s_block[] __asm__("s_09427a88");
extern const char s_trimBlocked[] __asm__("s_09427a9c");

const char *errorText(int error) __asm__("FUN_0823908c");
int readLinkEnds(unsigned link, int isReverse, ScoutLinkEnds *ends) __asm__("FUN_08270110");
int readLinkInfo(unsigned link, int isReverse, ScoutLinkInfo *info) __asm__("FUN_082731d4");
int readLinkShape(unsigned link, int isReverse, ScoutLinkInfo *info) __asm__("FUN_082731a4");
void scoutSkipSection(int *index, WayWalk *walk, int kind, short limit, int isEnd) __asm__("FUN_082475bc");
int scoutAllocateRegions(int isAvoiding) __asm__("FUN_082485f8");
int scoutMarkRegions(unsigned from, unsigned to) __asm__("FUN_08248914");
int scoutIsNearEnd(unsigned link) __asm__("FUN_0824893c");
int getTroubleList(int kind, const int **list, short *count) __asm__("FUN_08ed1fa8");
Way *routeWay(int number) __asm__("FUN_08ecfe04");
int wayState(Way *way) __asm__("FUN_08ecc760");
void openWalk(WayWalk *walk, Way *way) __asm__("FUN_08eccb5c");
void closeWalk(WayWalk *walk) __asm__("FUN_08eccc1c");
int walkLinks(WayWalk *walk) __asm__("FUN_08ecd5f0");
int walkLength(WayWalk *walk) __asm__("FUN_08ecd608");
int walkState(WayWalk *walk) __asm__("FUN_08ecda28");
int walkNumber(WayWalk *walk) __asm__("FUN_08ecd524");
void rewindWalk(WayWalk *walk) __asm__("FUN_08ecccdc");
int seekWalk(WayWalk *walk, int index) __asm__("FUN_08ecccc0");
unsigned firstLink(WayWalk *walk) __asm__("FUN_08ecd0b8");
unsigned lastLink(WayWalk *walk) __asm__("FUN_08ecd164");
unsigned currentLink(WayWalk *walk) __asm__("FUN_08ecd1f8");
unsigned nextLink(WayWalk *walk) __asm__("FUN_08ecd28c");
unsigned previousLink(WayWalk *walk) __asm__("FUN_08ecd320");
unsigned categoryOf(unsigned region) __asm__("FUN_08ea44f4");
int scoutInitBlocks(void) __asm__("FUN_08247788");

static __inline__ int findSmartRange(WayWalk *walk, int *start, int *end, short *limit)
{
    int average = 100;
    const int length = walkLength(walk);
    const int first = length / 5;
    const int rest = length - first;
    int done = 0;
    int links = 0;
    short part;
    rewindWalk(walk);
    for (part = 0; part < 2; part++) {
        const int target = part == 0 ? first : rest;
        int unknown = 0;
        int known = 0;
        short roadClass = 0;
        while (done < target) {
            ScoutLinkInfo info;
            const unsigned link = nextLink(walk);
            if (!link)
                break;
            if (readLinkInfo(link & 0xffff7ffe, link & 1, &info) == 0) {
                done += info.m_length;
                average = (average * 3 + info.m_length) >> 2;
                if (info.m_roadClass > roadClass)
                    roadClass = info.m_roadClass;
                known++;
            } else {
                done += average;
                unknown++;
                average = (average * 3 + 100) >> 2;
            }
            links++;
        }
        if (part == 0) {
            if (unknown > known * 2)
                return 0;
            *start = links;
        } else {
            if (unknown > known * 2)
                return 0;
            if (unknown * 4 > known)
                roadClass++;
            *end = links - 1;
            *limit = roadClass;
        }
    }
    return 1;
}

static __inline__ void findSmartBlock(Way *way, int *from, int *to)
{
    WayWalk walk;
    int kind = 1;
    int isFailed = 0;
    int count;
    if (!way) {
        tmcTrace(&scoutTraceError, s_argumentError, SCOUT_ERROR_ARGUMENT, 959, errorText(SCOUT_ERROR_ARGUMENT));
    } else {
        openWalk(&walk, way);
        count = walkLinks(&walk);
        *from = 0;
        *to = count - 1;
        if (count >= SCOUT_SMART_LINKS) {
            int start;
            int end;
            short limit;
            const int isFound = findSmartRange(&walk, &start, &end, &limit);
            const int firstStart = start;
            const int firstEnd = end;
            if (isFound > 0) {
                ScoutLinkInfo info;
                unsigned link;
                int index = start;
                if (seekWalk(&walk, start))
                    isFailed = 1;
                for (;;) {
                    link = previousLink(&walk);
                    if (!link)
                        break;
                    if (readLinkShape(link & 0xffff7ffe, link & 1, &info) == 0) {
                        if (info.m_roadClass > limit)
                            break;
                        index--;
                        start = index;
                    } else {
                        index--;
                    }
                }
                index = end;
                if (seekWalk(&walk, end - 1))
                    isFailed = 1;
                for (;;) {
                    link = nextLink(&walk);
                    if (!link)
                        break;
                    if (readLinkShape(link & 0xffff7ffe, link & 1, &info) == 0) {
                        if (info.m_roadClass > limit)
                            break;
                        index++;
                        end = index;
                    } else {
                        index--;
                    }
                }
            } else {
                start = *from;
                end = *to;
                kind = 8;
                limit = 4;
            }
            scoutSkipSection(&start, &walk, kind, limit, 0);
            scoutSkipSection(&end, &walk, kind, limit, 1);
            if (start > firstStart)
                start = firstStart;
            if (end < firstEnd)
                end = firstEnd;
            if (seekWalk(&walk, start))
                isFailed = 1;
            tmcTrace(&scoutTraceInfo, s_avoidStart, currentLink(&walk));
            if (seekWalk(&walk, end))
                isFailed = 1;
            tmcTrace(&scoutTraceInfo, s_avoidEnd, currentLink(&walk));
            *from = start;
            *to = end;
        }
        closeWalk(&walk);
        if (isFailed)
            tmcTrace(&scoutTraceError, s_argumentError, SCOUT_ERROR_SEEK, 1131, errorText(SCOUT_ERROR_SEEK));
    }
}

static __inline__ int hasOption(const unsigned options, const unsigned option)
{
    return options & option;
}

static __inline__ unsigned trimBlockedRoute(WayWalk *walk)
{
    ScoutLinkEnds ends;
    int length = 0;
    unsigned trim = 0;
    unsigned previous = 0;
    unsigned link = lastLink(walk);
    while (link && length <= SCOUT_TRIM_LENGTH) {
        if (readLinkEnds(link & 0xffff7ffe, link & 1, &ends))
            return 0;
        if (previous) {
            int isPassable = 0;
            int i;
            if (ends.m_count > 2) {
                for (i = 0; i < ends.m_count; i++) {
                    const ScoutLinkEnd *const end = &ends.m_ends[i];
                    if (end->m_link != (link & 0xffff7ffe) && end->m_link != (previous & 0xffff7ffe)) {
                        if (end->m_attributes.m_direction != 3 && end->m_isReverse + end->m_attributes.m_direction != 2)
                            return trim;
                        if (end->m_attributes.m_direction != 3 && end->m_attributes.m_direction - end->m_isReverse != 1 &&
                            hasOption(end->m_options, 0x80000000))
                            isPassable = 1;
                    }
                }
            }
            if (isPassable)
                trim = previous;
        }
        length += ends.m_length;
        previous = link;
        link = previousLink(walk);
    }
    return trim;
}

int scoutInitBlocks(void)
{
    int isAvoiding;
    int part;
    int i;
    tmcTrace(&scoutTraceMarks, s_initLists);
    scoutInitialiseMarks();
    for (part = 0; part < 2; part++) {
        const int *list;
        short count;
        const int kind = part == 0 ? s_settings->m_urgencyList : s_settings->m_priorityList;
        int j;
        if (kind == SCOUT_NO_LIST)
            continue;
        if (getTroubleList(kind, &list, &count) < 0)
            return 0;
        for (j = 0; j < count; j++) {
            const int link = list[j];
            int level = 1;
            int k;
            for (k = j + 1; k < count; k++) {
                if (list[k] == link) {
                    level = 2;
                    break;
                }
            }
            if (!(part == 0 ? scoutSetUrgency(link, level, 0) : scoutSetPriority(link, level, 0)))
                return 0;
        }
    }
    isAvoiding = 0;
    tmcTrace(&scoutTraceMarks, s_initBlocked);
    for (i = 0; i < SCOUT_BLOCKS; i++) {
        if (s_settings->m_blocks[i].m_kind == SCOUT_BLOCK_SMART && s_settings->m_blocks[i].m_way != SCOUT_NO_WAY) {
            s_isAvoiding = 1;
            isAvoiding = 1;
            break;
        }
    }
    if (!scoutAllocateRegions(isAvoiding))
        tmcTrace(&scoutTraceError, s_argumentError, SCOUT_ERROR_BLOCK, 1226, errorText(SCOUT_ERROR_BLOCK));
    else if (isAvoiding && !scoutMarkRegions(categoryOf(s_startPlace >> 16), categoryOf(s_targetPlace >> 16)))
        tmcTrace(&scoutTraceError, s_argumentError, SCOUT_ERROR_BLOCK, 1233, errorText(SCOUT_ERROR_BLOCK));
    for (i = 0; i < SCOUT_BLOCKS; i++) {
        unsigned trim = 0;
        const int number = s_settings->m_blocks[i].m_way;
        const int kind = s_settings->m_blocks[i].m_kind;
        if (number == SCOUT_NO_WAY)
            continue;
        if (kind != SCOUT_BLOCK_NONE) {
            Way *const way = routeWay(number);
            if (wayState(way) == 1) {
                WayWalk walk;
                int isDone = 1;
                int index = 0;
                int from = 0;
                int to = 0;
                unsigned previous = 0;
                unsigned link;
                if (kind == SCOUT_BLOCK_SMART)
                    findSmartBlock(way, &from, &to);
                openWalk(&walk, way);
                if (s_isVerbose == 1)
                    tmcTrace(&scoutTraceMarks, s_block, kind, walkNumber(&walk));
                if (kind == SCOUT_BLOCK_URGENT || kind == SCOUT_BLOCK_CLOSED) {
                    trim = trimBlockedRoute(&walk);
                    if (trim)
                        tmcTrace(&scoutTraceInfo, s_trimBlocked, trim);
                }
                for (link = firstLink(&walk); link != trim; link = nextLink(&walk)) {
                    switch (kind) {
                    case SCOUT_BLOCK_URGENT:
                        if (!scoutSetUrgency(link, 1, previous))
                            tmcTrace(&scoutTraceError, s_argumentError, SCOUT_ERROR_BLOCK, 1300,
                                     errorText(SCOUT_ERROR_BLOCK));
                        break;
                    case SCOUT_BLOCK_CLOSED:
                        if (!scoutBlockSection(link, previous))
                            tmcTrace(&scoutTraceError, s_argumentError, SCOUT_ERROR_BLOCK, 1306,
                                     errorText(SCOUT_ERROR_BLOCK));
                        break;
                    case SCOUT_BLOCK_SMART:
                        if (index >= from && index <= to && !scoutIsNearEnd(link) && !scoutBlockSection(link, previous))
                            tmcTrace(&scoutTraceError, s_argumentError, SCOUT_ERROR_BLOCK, 1317,
                                     errorText(SCOUT_ERROR_BLOCK));
                        break;
                    case SCOUT_BLOCK_AVOID:
                        if (!scoutAvoidSection(link, previous))
                            tmcTrace(&scoutTraceError, s_argumentError, SCOUT_ERROR_BLOCK, 1325,
                                     errorText(SCOUT_ERROR_BLOCK));
                        break;
                    }
                    index++;
                    previous = link;
                }
                if (walkState(&walk))
                    isDone = 0;
                closeWalk(&walk);
                if (!isDone)
                    return 0;
            }
        }
    }
    return 1;
}
