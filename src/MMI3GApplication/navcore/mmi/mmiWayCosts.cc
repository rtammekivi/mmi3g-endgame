/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "mmiLibrary.h"

enum { MAX_WAYS = 32, NO_COSTS = 5 };

struct SMmiWaySearch {
    unsigned m_vector;
    unsigned m_ways[MAX_WAYS];
    int m_kinds[MAX_WAYS];
    int m_count;
    int m_index;
    int m_language;
};

struct SMmiWayFilter;

struct SMmiFilter {
    int m_isActive;
    char m_unknown4[24];
    unsigned m_way;
};

struct SMmiCosts {
    SKdvPoint m_point;
    SKdvPoint m_nearest;
    SMmiFilter m_filter;
};

struct SMmiWayCosts {
    char m_unknown0[28];
    SMmiWaySearch m_search;
    char m_unknown300[4];
    char m_filter[4];
};

extern const char s_costsFile[] __asm__("s_098a19d4");

int findWays(unsigned vector, int language, int size, short *count, unsigned *ways, int *kinds)
    __asm__("FUN_08274558");
int firstSearchWay(SMmiWaySearch *search, unsigned *way) __asm__("FUN_08ed76f0");
int nextSearchWay(SMmiWaySearch *search, unsigned *way) __asm__("FUN_08ed775c");
int wayCosts(SMmiWayCosts *costs, const unsigned *way) __asm__("FUN_08ede2e0");
int isMatching(const char *filter, const unsigned *way) __asm__("FUN_08211c60");
int filterDistance(const SMmiFilter *filter, int *distance, int *level) __asm__("FUN_08ed7628");
int findCheapestWay(SMmiWayCosts *costs, unsigned *way, int *cost) __asm__("FUN_08ed7584");
int distanceToWay(SMmiCosts *costs, const unsigned *way) __asm__("FUN_08ed7658");

int findCheapestWay(SMmiWayCosts *costs, unsigned *way, int *cost)
{
    unsigned current = 0;
    unsigned cheapest = 0;
    *cost = NO_COSTS;
    for (int found = firstSearchWay(&costs->m_search, &current); found == 1;
         found = nextSearchWay(&costs->m_search, &current)) {
        int currentCost = wayCosts(costs, &current);
        if (currentCost < *cost && isMatching(costs->m_filter, &current)) {
            *cost = currentCost;
            cheapest = current;
            if (currentCost <= 0) {
                *way = cheapest;
                return 1;
            }
        }
    }
    if (*cost < NO_COSTS) {
        *way = cheapest;
        return 1;
    }
    return 0;
}

int distanceToWay(SMmiCosts *costs, const unsigned *way)
{
    SMmiSegment segment;
    int distance;
    int level;
    SMmiFilter *filter = &costs->m_filter;
    if (costs->m_filter.m_isActive) {
        costs->m_filter.m_way = *way;
        if (!filterDistance(filter, &distance, &level) || level > 2)
            return NO_DISTANCE;
    }
    if (readSegmentShape(*way, 1, &segment)) {
        mmiTrace(&traceMmiError, s_costsFile, 48, -1);
        return NO_DISTANCE;
    }
    return nearestOnSegment(&segment.m_first, &segment.m_last, &costs->m_point, &costs->m_nearest);
}

int firstSearchWay(SMmiWaySearch *search, unsigned *way)
{
    short count;
    search->m_count = 0;
    search->m_index = -1;
    int error = findWays(search->m_vector, (short)search->m_language, MAX_WAYS, &count, search->m_ways,
        search->m_kinds);
    if (error)
        return 0;
    search->m_count = count;
    if (count <= 0)
        return 0;
    search->m_index = 0;
    *way = search->m_ways[0];
    return 1;
}
