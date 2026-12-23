/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fdefer-pop */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "kdvSort.h"

extern const char s_notInitialized[] __asm__("s_098a0624");
extern const char s_reduced[] __asm__("s_098a0698");
extern const char s_twidsFound[] __asm__("s_098a06c4");
extern const char s_noTwid[] __asm__("s_098a06d8");
extern const char s_addFailed[] __asm__("s_098a06f0");
extern const char s_noSort[] __asm__("s_098a0898");

void clearPosition(SKdvPoint *position) __asm__("FUN_0827c2cc");
int insertSorted(const SSortedTwid *entry, SSortedTwid *entries, int count, int capacity, int size,
    SSortCompare compare) __asm__("FUN_09389040");

static inline int isSameWay(unsigned first, unsigned second)
{
    return (first & 0xffff7ffe) == (second & 0xffff7ffe);
}

static inline int areBoth(int first, int second)
{
    return first & second;
}

void setSortPosition(STwidSort *sort, const SKdvPoint *position)
{
    if (sort)
        sort->m_position = *position;
}

int nearestDistance(const STwidSort *sort, int level)
{
    int distance = -1;
    if (sort && sort->m_isInitialized) {
        for (int i = 0; i < sort->m_count; i++)
            if (sort->m_entries[i].m_level >= level && (distance < 0 || sort->m_entries[i].m_distance < distance))
                distance = sort->m_entries[i].m_distance;
    }
    return distance;
}

void reduceSort(STwidSort *sort, int distance, int level, int limit, int nearCount)
{
    if (!sort || !sort->m_isInitialized)
        return;
    int kept = 0;
    int i;
    int count = sort->m_count;
    for (i = 0; areBoth(kept < limit, i < count); i++) {
        if (sort->m_entries[i].m_level >= level) {
            int isKept = 0;
            for (int j = kept - 1; areBoth(!isKept, j >= 0); j--)
                isKept = (sort->m_entries[j].m_twid & 0xffff7ffe) == (sort->m_entries[i].m_twid & 0xffff7ffe);
            if (areBoth(!isKept, nearCount > 0) && sort->m_entries[i].m_distance <= distance)
                nearCount--;
            else if (!isKept)
                continue;
            sort->m_entries[kept] = sort->m_entries[i];
            kept++;
        }
    }
    sort->m_count = kept;
}

void reduceToNearest(STwidSort *sort, int distance, int level)
{
    if (!sort || !sort->m_isInitialized)
        return;
    reduceSort(sort, distance, level, sort->m_capacity, sort->m_capacity);
}

void closeSort(STwidSort *sort)
{
    if (sort->m_state == SORT_CLOSED)
        return;
    if (sort->m_isInitialized != 1)
        kdvTrace(&traceKdvError, s_notInitialized, -1, 3083);
    int count = sort->m_count;
    if (count > 0 && (sort->m_state == SORT_OPEN || sort->m_state == SORT_REDUCED)) {
        int nearCount = sort->m_capacity;
        if (sort->m_state == SORT_REDUCED)
            nearCount = 1;
        reduceSort(sort, 0x7fffffff, sort->m_entries[0].m_level, sort->m_capacity, nearCount);
        if (count != sort->m_count)
            kdvTrace(&traceKdv, s_reduced, count, sort->m_count);
    }
    setSortState(sort, SORT_CLOSED);
}

int finishSort(STwidSort *sort, SSortCallback callback, void *context)
{
    if (sort->m_isInitialized != 1)
        kdvTrace(&traceKdvError, s_notInitialized, -1, 3136);
    closeSort(sort);
    sort->m_isInitialized = 0;
    kdvTrace(&traceKdv, s_twidsFound, sort->m_count);
    if (sort->m_count <= 0) {
        kdvTrace(&traceKdv, s_noTwid);
    } else if (areBoth(context != 0, callback != 0)) {
        for (short i = 0; i < sort->m_count; i++) {
            int error = callback(context, sort->m_entries[i].m_twid);
            if (error) {
                kdvTrace(&traceKdvError, s_addFailed, error, 3171);
                return error;
            }
        }
    }
    kdvChanged();
    return 0;
}

void initSort(STwidSort *sort, const SKdvPoint *position, int capacity)
{
    if (!sort) {
        kdvTrace(&traceKdv, s_noSort);
        return;
    }
    sort->m_isInitialized = 1;
    sort->m_capacity = SORT_DEFAULT_COUNT;
    if (capacity < sort->m_capacity)
        sort->m_capacity = capacity;
    sort->m_count = 0;
    sort->m_state = SORT_OPEN;
    sort->m_order = SORT_BY_LEVEL;
    sort->m_compare = compareLevel;
    clearPosition(&sort->m_position);
    if (position)
        sort->m_position = *position;
}

void addSortedTwid(STwidSort *sort, unsigned twid, int level, int distance, int rank)
{
    if (sort && sort->m_isInitialized) {
        for (int i = sort->m_count - 1; i >= 0; i--)
            if (twid == sort->m_entries[i].m_twid)
                return;
        SSortedTwid entry;
        entry.m_twid = twid;
        entry.m_distance = distance;
        entry.m_level = level;
        entry.m_rank = rank;
        sort->m_count = insertSorted(&entry, sort->m_entries, sort->m_count, sort->m_capacity, sizeof entry,
            sort->m_compare);
    }
}
