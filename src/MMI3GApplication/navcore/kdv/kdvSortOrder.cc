/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "kdvSort.h"

void sortEntries(SSortedTwid *entries, unsigned count, unsigned size, SSortCompare compare) __asm__("FUN_09388e40");

int compareLevel(const SSortedTwid *first, const SSortedTwid *second)
{
    int level = first->m_level;
    int otherLevel = second->m_level;
    if (level < otherLevel)
        return 1;
    if (level > otherLevel)
        return -1;
    int distance = first->m_distance;
    int otherDistance = second->m_distance;
    if (distance > otherDistance)
        return 1;
    return distance < otherDistance ? -1 : 0;
}

int compareDistance(const SSortedTwid *first, const SSortedTwid *second)
{
    if (first->m_distance > second->m_distance)
        return 1;
    if (first->m_distance < second->m_distance)
        return -1;
    int level = first->m_level;
    int otherLevel = second->m_level;
    if (level < otherLevel)
        return 1;
    return level > otherLevel ? -1 : 0;
}

int compareRankLevel(const SSortedTwid *first, const SSortedTwid *second)
{
    int rank = first->m_rank;
    int otherRank = second->m_rank;
    if (rank > otherRank)
        return 1;
    if (rank < otherRank)
        return -1;
    return compareLevel(first, second);
}

int compareRankDistance(const SSortedTwid *first, const SSortedTwid *second)
{
    int rank = first->m_rank;
    int otherRank = second->m_rank;
    if (rank > otherRank)
        return 1;
    if (rank < otherRank)
        return -1;
    return compareDistance(first, second);
}

void setSortOrder(STwidSort *sort, int order)
{
    if (!sort || !sort->m_isInitialized)
        return;
    if (sort->m_order == order)
        return;
    sort->m_order = order;
    switch (order) {
    case SORT_BY_DISTANCE:
        sort->m_compare = compareDistance;
        break;
    case SORT_BY_LEVEL:
        sort->m_compare = compareLevel;
        break;
    case SORT_BY_RANK_LEVEL:
        sort->m_compare = compareRankLevel;
        break;
    case SORT_BY_RANK_DISTANCE:
        sort->m_compare = compareRankDistance;
        break;
    }
    if (sort->m_count)
        sortEntries(sort->m_entries, sort->m_count, sizeof(SSortedTwid), sort->m_compare);
}
