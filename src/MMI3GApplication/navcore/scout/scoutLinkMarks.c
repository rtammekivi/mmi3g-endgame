/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 */
#include "../tmc/tmcJobs.h"
#include "scoutLinkMarks.h"

typedef struct ScoutLinkEnd {
    unsigned m_link;
    char m_reserved4[50];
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

enum { SCOUT_WALK_STEPS = 1000 };

extern unsigned s_lastCache __asm__("d_09a32bb4");
extern TmcTraceChannel scoutTraceMarks __asm__("d_09bf0114");
extern TmcTraceChannel scoutTraceError __asm__("d_09c41624");
extern int s_errorContext[] __asm__("d_09c42608");
extern int s_markCount __asm__("d_09c45964");
extern ScoutLinkMark s_marks[SCOUT_MARKS] __asm__("d_09c45968");
extern ScoutLinkMark *s_markSlots[SCOUT_MARK_SLOTS] __asm__("d_09c49968");
extern ScoutLinkMark s_noMark __asm__("d_09c4b96c");
extern ScoutMarkCache s_markCaches[SCOUT_MARK_CACHES] __asm__("d_09c4b97c");
extern const char s_clearMarks[] __asm__("s_094279c4");
extern const char s_argumentError[] __asm__("s_094279d0");

void longjmp(int *context, int error) __asm__("FUN_08049cac");
const char *errorText(int error) __asm__("FUN_0823908c");
void showMark(unsigned link) __asm__("FUN_082471bc");
int readLinkEnds(unsigned link, int isReverse, ScoutLinkEnds *ends) __asm__("FUN_08270110");

static __inline__ void checkSteps(const int steps)
{
    if (steps > SCOUT_MARK_STEPS)
        longjmp(s_errorContext, SCOUT_ERROR_MARKS);
}

static __inline__ void clearCaches(void)
{
    unsigned i;
    for (i = 0; i < SCOUT_MARK_CACHES; i++)
        s_markCaches[i].m_link = SCOUT_NO_LINK;
}

ScoutMarkCache *scoutFindMark(unsigned link)
{
    int steps = 0;
    ScoutMarkCache *const cache = &s_markCaches[++s_lastCache & (SCOUT_MARK_CACHES - 1)];
    ScoutLinkMark **slot = &s_markSlots[link & (SCOUT_MARK_SLOTS - 1)];
    ScoutLinkMark *mark = *slot;
    while (mark && mark->m_link < link) {
        checkSteps(++steps);
        slot = &mark->m_next;
        mark = mark->m_next;
    }
    cache->m_slot = slot;
    while (mark && mark->m_link == link && mark->m_options.m_kind) {
        checkSteps(++steps);
        mark = mark->m_next;
    }
    if (mark && mark->m_link == link)
        cache->m_mark = mark;
    else
        cache->m_mark = &s_noMark;
    cache->m_link = link;
    return cache;
}

ScoutLinkMark **scoutMarkSlot(unsigned link)
{
    unsigned i;
    for (i = 0; i < SCOUT_MARK_CACHES; i++) {
        if (s_markCaches[i].m_link == link)
            return s_markCaches[i].m_slot;
    }
    return scoutFindMark(link)->m_slot;
}

ScoutLinkMark *scoutMarkOf(unsigned link)
{
    unsigned i;
    for (i = 0; i < SCOUT_MARK_CACHES; i++) {
        if (s_markCaches[i].m_link == link)
            return s_markCaches[i].m_mark;
    }
    return scoutFindMark(link)->m_mark;
}

void scoutResetMarks(void)
{
    int i;
    for (i = 0; i < SCOUT_MARK_SLOTS; i++)
        s_markSlots[i] = 0;
    s_markCount = 0;
    clearCaches();
}

void scoutInitialiseMarks(void)
{
    s_noMark.m_options.m_kind = 0;
    s_noMark.m_options.m_isStart = 0;
    s_noMark.m_options.m_isEnd = 0;
    s_noMark.m_options.m_limit = 15;
    s_noMark.m_options.m_reserved8 = 0;
    s_noMark.m_options.m_isBlocked = 0;
    s_noMark.m_options.m_urgency = 0;
    s_noMark.m_options.m_priority = 0;
    s_noMark.m_length = 0;
    scoutResetMarks();
}

void scoutClearMarks(void)
{
    int i;
    tmcTrace(&scoutTraceMarks, s_clearMarks);
    for (i = 0; i < SCOUT_MARK_SLOTS; i++) {
        ScoutLinkMark **slot = &s_markSlots[i];
        int steps = 0;
        ScoutLinkMark *mark;
        while ((mark = *slot) != 0) {
            if (++steps > SCOUT_MARK_STEPS) {
                scoutResetMarks();
                longjmp(s_errorContext, SCOUT_ERROR_MARKS);
            }
            if (mark->m_options.m_kind == 0)
                slot = &mark->m_next;
            else
                *slot = mark->m_next;
        }
    }
    clearCaches();
}

ScoutLinkMark *scoutAddMark(unsigned link, int isVisible)
{
    ScoutLinkMark **slot = scoutMarkSlot(link);
    ScoutLinkMark *mark = *slot;
    ScoutLinkMark *result;
    int steps = 0;
    while (mark && mark->m_link == link && mark->m_options.m_kind) {
        checkSteps(++steps);
        slot = &mark->m_next;
        mark = mark->m_next;
    }
    if (mark && mark->m_link == link) {
        result = mark;
    } else {
        if (s_markCount >= SCOUT_MARKS)
            return 0;
        result = &s_marks[s_markCount++];
        *result = s_noMark;
        result->m_link = link;
        result->m_next = *slot;
        *slot = result;
        clearCaches();
        if (isVisible)
            showMark(link);
    }
    return result;
}

unsigned scoutWalkSection(int *length, unsigned link, int isCounted, unsigned end)
{
    ScoutLinkEnds ends;
    int total = 0;
    int steps = 0;
    unsigned id;
    while (readLinkEnds(id = link & 0xffff7ffe, link & 1, &ends) == 0 && ends.m_count == 2) {
        int index;
        if (link == end)
            return 0;
        index = ends.m_ends[0].m_link == id;
        {
            const int isReverse = ends.m_ends[index].m_isReverse == 1;
            link = ends.m_ends[index].m_link | isReverse;
        }
        if (steps > 0 | isCounted != 0)
            total += ends.m_length;
        if (++steps > SCOUT_WALK_STEPS)
            return 0;
    }
    *length = total;
    return link;
}

static __inline__ unsigned opposite(const unsigned link)
{
    unsigned result = link & 0xffff7ffe;
    if (~link & 1)
        result |= 1;
    return result;
}

static __inline__ int findSection(unsigned link, unsigned end, unsigned *from, unsigned *to, int *length)
{
    int before;
    int after;
    unsigned stop;
    unsigned start = link & 0xffff7ffe;
    if (~link & 1)
        start |= 1;
    stop = 0;
    if (end) {
        stop = end & 0xffff7ffe;
        if (~end & 1)
            stop |= 1;
    }
    *from = scoutWalkSection(&before, start, 0, stop);
    if (!*from)
        return 0;
    *from = opposite(*from);
    *to = scoutWalkSection(&after, link, 1, 0);
    *length = before + after;
    return 1;
}

int scoutMarkSection(unsigned link, unsigned **first, unsigned **second, unsigned end)
{
    unsigned from;
    unsigned to;
    int length;
    ScoutLinkMark *mark;
    if (!findSection(link, end, &from, &to, &length))
        return 0;
    mark = scoutAddMark(from, 1);
    if (!mark)
        return 0;
    mark->m_bits |= SCOUT_MARK_START;
    mark->m_length = length;
    *first = &mark->m_bits;
    if (to != from) {
        mark = scoutAddMark(to, 1);
        if (!mark)
            return 0;
        mark->m_bits |= SCOUT_MARK_END;
        mark->m_length = length;
        *second = &mark->m_bits;
    } else {
        *second = 0;
        mark->m_bits |= SCOUT_MARK_END;
    }
    return 1;
}

int scoutLimitMark(unsigned link, int limit)
{
    ScoutLinkMark *const mark = scoutAddMark(link, 0);
    if (!mark)
        return 0;
    if (limit <= (signed char)mark->m_bits >> 4)
        return 0;
    mark->m_options.m_limit = limit;
    return 1;
}

int scoutSetUrgency(unsigned link, unsigned urgency, unsigned end)
{
    ScoutMarkOptions *first;
    ScoutMarkOptions *second;
    if (scoutMarkSection(link, (unsigned **)&first, (unsigned **)&second, end)) {
        if (urgency > first->m_urgency)
            first->m_urgency = urgency;
        if (second && urgency > second->m_urgency)
            second->m_urgency = urgency;
    }
    return 1;
}

int scoutSetPriority(unsigned link, unsigned priority, unsigned end)
{
    ScoutMarkOptions *first;
    ScoutMarkOptions *second;
    if (scoutMarkSection(link, (unsigned **)&first, (unsigned **)&second, end)) {
        if (priority > first->m_priority)
            first->m_priority = priority;
        if (second && priority > second->m_priority)
            second->m_priority = priority;
    }
    return 1;
}

int scoutBlockSection(unsigned link, unsigned end)
{
    ScoutMarkOptions *first;
    ScoutMarkOptions *second;
    if (scoutMarkSection(link, (unsigned **)&first, (unsigned **)&second, end)) {
        first->m_isBlocked = 1;
        if (second)
            second->m_isBlocked = 1;
    }
    return 1;
}

int scoutAvoidSection(unsigned link, unsigned end)
{
    ScoutMarkOptions *first;
    ScoutMarkOptions *second;
    if (scoutMarkSection(link, (unsigned **)&first, (unsigned **)&second, end)) {
        first->m_isAvoided = 1;
        if (second)
            second->m_isAvoided = 1;
    }
    return 1;
}

int scoutBlockedLength(unsigned link)
{
    const ScoutLinkMark *const mark = scoutMarkOf(link);
    if (mark->m_options.m_isEnd && mark->m_options.m_isBlocked)
        return mark->m_length;
    return -1;
}

void scoutInsertMark(ScoutLinkMark *mark)
{
    ScoutLinkMark **const slot = scoutMarkSlot(mark->m_link);
    mark->m_next = *slot;
    *slot = mark;
    clearCaches();
}

static __inline__ void clearCache(const unsigned link)
{
    unsigned i;
    for (i = 0; i < SCOUT_MARK_CACHES; i++) {
        if (s_markCaches[i].m_link == link)
            s_markCaches[i].m_link = SCOUT_NO_LINK;
    }
}

void scoutRemoveMark(ScoutLinkMark *mark)
{
    ScoutLinkMark **slot = scoutMarkSlot(mark->m_link);
    int steps = 0;
    while (*slot && (*slot)->m_link == mark->m_link) {
        checkSteps(++steps);
        if (*slot == mark) {
            clearCache((*slot)->m_link);
            *slot = mark->m_next;
            return;
        }
        slot = &(*slot)->m_next;
    }
}

static __inline__ int hasOption(const ScoutLinkMark *const mark, const unsigned option)
{
    return mark->m_bits & option;
}

ScoutLinkMark *scoutSearchMark(ScoutLinkMark **slot, int kind, unsigned link, int isEnd)
{
    int steps = 0;
    if (!slot) {
        tmcTrace(&scoutTraceError, s_argumentError, 25, 1565, errorText(25));
        return 0;
    }
    while (*slot && (*slot)->m_link == link) {
        ScoutLinkMark *mark;
        checkSteps(++steps);
        mark = *slot;
        if (mark->m_options.m_kind == kind &&
            (isEnd ? hasOption(mark, SCOUT_MARK_END) : hasOption(mark, SCOUT_MARK_START)))
            return mark;
        slot = &mark->m_next;
    }
    return 0;
}

ScoutLinkMark *scoutFirstMark(int direction, unsigned link)
{
    return scoutSearchMark(scoutMarkSlot(link), 1, link, direction == 1);
}

ScoutLinkMark *scoutNextMark(ScoutLinkMark *mark)
{
    return scoutSearchMark(&mark->m_next, 1, mark->m_link, mark->m_options.m_isEnd);
}

ScoutLinkMark *scoutFirstTraffic(int direction, unsigned link)
{
    return scoutSearchMark(scoutMarkSlot(link), 2, link, direction == 1);
}

ScoutLinkMark *scoutFirstRestriction(int direction, unsigned link)
{
    return scoutSearchMark(scoutMarkSlot(link), 3, link, direction == 1);
}

ScoutLinkMark *scoutNextRestriction(ScoutLinkMark *mark)
{
    return scoutSearchMark(&mark->m_next, 3, mark->m_link, mark->m_options.m_isEnd);
}
