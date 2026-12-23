/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "kdvSort.h"

enum { MAX_WAY_NAMES = 32, NAME_KINDS = 7, FIRST_RADIUS = 32, FALLBACK_RADIUS = 1024, NO_RADIUS = 0x7fffffff };
enum { REASON_POSITION = 6, REASON_NEAREST = 5, REASON_SIDE = 13, ENOUGH_TWIDS = 2 };
enum { SKIP_FREE_ACCESS = 1, SKIP_NO_ACCESS = 2, SKIP_LONG_DISTANCE = 4, SKIP_TUNNELS = 8, SKIP_CLOSED = 16, SKIP_ONE_WAY = 32,
    SKIP_MOTORWAYS = 64, SKIP_DEFAULT = 63 };

struct SVectorSearch {
    int m_values[17];
};

struct SVectorLookup {
    int m_values[5];
};

struct STwidFlags {
    unsigned m_value;
};

struct STwidFilter {
    int (*m_isAccepted)(const SKdvTwidInfo *info);
    const SNameList *m_names;
    STwidFlags m_flags;
};

extern STraceChannel traceTwidSearch __asm__("d_09a5bfb4");
extern const char s_noSideTwid[] __asm__("s_098a0900");
extern const char s_noTwidNear[] __asm__("s_098a0924");
extern const char s_bestDistance[] __asm__("s_098a099c");
extern const unsigned short s_nearRadius __asm__("d_098749c0");
extern const char s_removeTwids[] __asm__("s_098a09c8");
extern const char s_kdvCalc[] __asm__("s_098a08b0");
extern const char s_addVectors[] __asm__("s_098a1254");

void openLookup(SVectorLookup *lookup, const char *file, int line, const char *name, SVectorSearch *search)
    __asm__("FUN_082720ac");
void closeLookup(SVectorLookup *lookup) __asm__("FUN_08272068");
int firstVectorInBox(SVectorSearch *search, SKdvTwidInfo *info, const SKdvPoint *from, const SKdvPoint *to)
    __asm__("FUN_08272044");
int nextVector(SVectorSearch *search, SKdvTwidInfo *info) __asm__("FUN_08271dbc");
int readWayNames(unsigned way, int kinds, int size, short *count, unsigned *names, int *types)
    __asm__("FUN_08274558");
int containsName(const SNameList *names, unsigned name) __asm__("FUN_08ea9584");
int wayDirections(const SKdvTwidInfo *info) __asm__("FUN_082754a4");
void clearFlags(STwidFlags *flags) __asm__("FUN_08ed3792");
void setFlags(STwidFlags *flags, const unsigned *value) __asm__("FUN_08ed3de4");
int hasFlag(const STwidFlags *flags, unsigned flag) __asm__("FUN_08ed375e");
int hasFlags(const STwidFlags *flags) __asm__("FUN_08ed3dd4");
int addTwid(STwidSort *sort, const SKdvTwidInfo *info, int distance, int rank) __asm__("FUN_08ed3fc0");
void removeFlag(STwidFlags *flags, unsigned flag) __asm__("FUN_08ed37a4");
int pointDistance(const SKdvPoint *first, const SKdvPoint *second) __asm__("FUN_0827c6ac");
int sortedLevel(const STwidSort *sort) __asm__("FUN_08ed3734");
int sortedCount(const STwidSort *sort) __asm__("FUN_08ed3774");
void clearSort(STwidSort *sort) __asm__("FUN_08ed3802");
int hasNoPoint(const SKdvPoint *point) __asm__("FUN_0827c2f0");
int storeTwid(void *context, unsigned twid) __asm__("FUN_08ed3cc0");
int twidsNear(const SKdvPoint *point, int distance, int bestDistance, unsigned *twids, int size,
              int (*limitDistance)(int count, int nearest, int distance), const STwidFilter *filter) __asm__("FUN_08ed4734");
int addTwidsNear(STwidSort *sort, const SKdvPoint *point, int distance, const STwidFilter *filter) __asm__("FUN_08ed420c");

static inline int areBoth(int first, int second)
{
    return first & second;
}

static inline int isWayAllowed(const SKdvTwidInfo *info, const SKdvAttributes *way, const STwidFlags *flags)
{
    if ((way->m_traffic >> 9 & 3) != 1)
        return 0;
    if (hasFlag(flags, SKIP_FREE_ACCESS) && !(way->m_class & 0x1c00))
        return 0;
    if (hasFlag(flags, SKIP_NO_ACCESS) && (way->m_class & 0x1c00) == 0x1400)
        return 0;
    if (hasFlag(flags, SKIP_CLOSED) && (way->m_class & 0x18) == 0x18)
        return 0;
    if (hasFlag(flags, SKIP_LONG_DISTANCE) && areBoth(way->m_kind, 0x400))
        return 0;
    if (hasFlag(flags, SKIP_TUNNELS) && areBoth(way->m_kind, 0x200))
        return 0;
    if (hasFlag(flags, SKIP_MOTORWAYS) && (way->m_class & 7) > 1)
        return 0;
    if (hasFlag(flags, SKIP_ONE_WAY) && wayDirections(info) == 1)
        return 0;
    return 1;
}

static inline int hasListedName(const SKdvTwidInfo *info, const SNameList *list)
{
    unsigned names[MAX_WAY_NAMES];
    short count;
    short i;
    if (list && !readWayNames(info->m_attributes.m_twid, NAME_KINDS, MAX_WAY_NAMES, &count, names, 0)) {
        for (i = 0; i < count; i++) {
            if (containsName(list, names[i]))
                return 1;
        }
    }
    return 0;
}

static inline int isTwidAccepted(const SKdvTwidInfo *info, const STwidFilter *filter)
{
    STwidFlags flags;
    clearFlags(&flags);
    if (filter) {
        if (filter->m_isAccepted && !filter->m_isAccepted(info))
            return 0;
        if (hasListedName(info, filter->m_names))
            return 1;
        flags = filter->m_flags;
        if (!hasFlags(&flags))
            return 1;
    } else {
        unsigned value = SKIP_DEFAULT;
        setFlags(&flags, &value);
    }
    return isWayAllowed(info, &info->m_attributes, &flags);
}

int findTwids(STwidSort *sort, int *result, const SKdvPoint *start, const SKdvPoint *side, const SKdvPoint *end, int distance,
              int bestDistance, const STwidFilter *filter) __asm__("FUN_08ed44a4");

int addTwidsNear(STwidSort *sort, const SKdvPoint *point, int distance, const STwidFilter *filter)
{
    SVectorSearch search;
    SKdvTwidInfo info;
    SKdvPoint from;
    SKdvPoint to;
    SVectorLookup lookup;
    if (!sort || !sort->m_isInitialized)
        return 0;
    if (!point)
        return 0;
    openLookup(&lookup, s_kdvCalc, 2529, s_addVectors, &search);
    int count = 0;
    from.m_x = point->m_x - distance;
    from.m_y = point->m_y - distance;
    to.m_x = point->m_x + distance;
    to.m_y = point->m_y + distance;
    for (int error = firstVectorInBox(&search, &info, &from, &to); !error; error = nextVector(&search, &info)) {
        if (!isTwidAccepted(&info, filter))
            continue;
        count += addTwid(sort, &info, distance + distance / 8, 3);
    }
    closeLookup(&lookup);
    return count;
}

static inline int isPointSet(const SKdvPoint *point)
{
    return point && (point->m_x || point->m_y);
}

static inline int isEither(int first, int second)
{
    return first | second;
}

int findTwids(STwidSort *sort, int *result, const SKdvPoint *start, const SKdvPoint *side, const SKdvPoint *end, int distance,
              int bestDistance, const STwidFilter *filter)
{
    int reason = 0;
    int radius;
    if (isPointSet(start)) {
        setSortPosition(sort, start);
        reason = REASON_POSITION;
        if (isPointSet(end)) {
            radius = pointDistance(end, start);
            if (radius < distance)
                distance = radius;
        }
        radius = distance >> 10;
        if (radius < FIRST_RADIUS)
            radius = FIRST_RADIUS;
        int sideRadius = NO_RADIUS;
        if (isPointSet(side))
            sideRadius = FIRST_RADIUS;
        for (;;) {
            if (areBoth(radius > 50, sideRadius <= 99) && sideRadius <= distance) {
                if (addTwidsNear(sort, side, sideRadius, filter) > 0 && sortedLevel(sort) > ENOUGH_TWIDS) {
                    reason = REASON_SIDE;
                    break;
                }
                sideRadius *= 2;
                if (side && isEither(sideRadius > distance, sideRadius > 128))
                    kdvTrace(&traceTwidSearch, s_noSideTwid, side->m_x, side->m_y);
                continue;
            }
            if (addTwidsNear(sort, start, radius, filter) > 0 && sortedLevel(sort) > ENOUGH_TWIDS)
                break;
            radius *= 2;
            if (radius > distance) {
                kdvTrace(&traceKdvError, s_noTwidNear, -1, 516);
                break;
            }
            radius *= 2;
            if (radius > distance)
                radius = distance;
        }
        if (filter && hasFlag(&filter->m_flags, SKIP_CLOSED) && sortedCount(sort) <= 0) {
            STwidFilter open;
            clearFlags(&open.m_flags);
            open = *filter;
            removeFlag(&open.m_flags, SKIP_CLOSED);
            radius = FALLBACK_RADIUS;
            if (radius > distance)
                radius = distance;
            addTwidsNear(sort, start, radius, &open);
        }
    }
    if (sortedCount(sort) > 0) {
        int nearest;
        int level;
        for (level = 4; level > 1; level--) {
            nearest = nearestDistance(sort, level);
            if (areBoth(level > 2, nearest >= 0) && nearest <= bestDistance) {
                kdvTrace(&traceKdv, s_bestDistance, nearest);
                int limit = s_nearRadius / 2;
                if (nearest < limit)
                    nearest = limit;
                reduceToNearest(sort, nearest, level);
                reason = REASON_NEAREST;
                break;
            }
        }
        if (areBoth(level <= 2, nearest > distance)) {
            kdvTrace(&traceKdv, s_removeTwids, nearest, distance);
            clearSort(sort);
        }
    }
    if (result)
        *result = reason;
    return reason != 0;
}

struct STwidSortBuffer {
    STwidSort m_sort;
    SSortedTwid m_moreEntries[SORT_DEFAULT_COUNT - 1];
};

struct STwidStore {
    int m_size;
    int m_count;
    unsigned *m_twids;
};

int twidsNear(const SKdvPoint *point, int distance, int bestDistance, unsigned *twids, int size,
              int (*limitDistance)(int count, int nearest, int distance), const STwidFilter *filter)
{
    STwidSortBuffer buffer;
    STwidStore store;
    int reason;
    STwidSort *sort = &buffer.m_sort;
    if (isEither(!twids, !point) || hasNoPoint(point) || !size)
        return -1;
    initSort(sort, point, size);
    findTwids(sort, &reason, point, 0, 0, distance, bestDistance, filter);
    if (limitDistance && sort->m_count) {
        int nearest = nearestDistance(sort, ENOUGH_TWIDS);
        int limit = limitDistance(sort->m_count, nearest, distance);
        if (limit < distance)
            reduceToNearest(sort, limit, ENOUGH_TWIDS);
    }
    store.m_count = 0;
    store.m_size = size;
    store.m_twids = twids;
    int error = finishSort(sort, storeTwid, &store);
    if (error < 0)
        return error;
    return store.m_count;
}
