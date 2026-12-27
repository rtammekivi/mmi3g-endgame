/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 */
#include "scoutError.h"

extern "C" void *memcpy(void *to, const void *from, unsigned int size);

extern const char s_scoutError[] __asm__("s_09426eec");
extern int cachedWay __asm__("d_09c41cd0");
extern short cachedCount __asm__("d_09c41cd8");
extern int cachedLinks[10] __asm__("d_09c41cdc");

struct CScoutLink {
    int m_way;
    short m_count;
};

int compareWays(int way, int other) __asm__("FUN_08277a30");
int readScoutLinks(int way, int isReverse, int kind, int maximum, short *count, int *links) __asm__("FUN_082757ec");

inline int areBoth(bool first, bool second)
{
    return first & second;
}

inline short limitCount(short count)
{
    return count > 2 ? 2 : count;
}

static inline int readWay(const CScoutLink *current, int way, int id, int isReverse, bool isStart, short *count, int *links)
{
    if (current->m_count != 2) {
        links[0] = current->m_way;
        *count = current->m_count;
    } else if (id == cachedWay || (isReverse == (cachedWay & 1) && compareWays(id, cachedWay) > 0)) {
        memcpy(links, cachedLinks, cachedCount * sizeof(int));
        *count = cachedCount;
    } else {
        if (readScoutLinks(way, isStart ? isReverse == 0 : isReverse, 1, 10, count, links) == -1)
            return -1;
        memcpy(cachedLinks, links, *count * sizeof(int));
        cachedCount = *count;
        cachedWay = id;
    }
    return 0;
}

int matchScoutLinks(int isStart, int way, int isReverse, int hasWay, int nextWay, char isNextReverse, short hasNext,
                    int *links, const CScoutLink *current, CScoutLink *result, char isExact) __asm__("FUN_0823a090");
int matchScoutLinks(int isStart, int way, int isReverse, int hasWay, int nextWay, char isNextReverse, short hasNext,
                    int *links, const CScoutLink *current, CScoutLink *result, char isExact)
{
    int id = way | (isReverse == 1);
    int ways[10];
    int *const wayLinks = ways;
    short count;
    short wayCount;
    if (!current) {
        SCOUT_ERROR(s_scoutError, 25, 71);
        return -2;
    }
    if (!result) {
        SCOUT_ERROR(s_scoutError, 25, 72);
        return -2;
    }
    if (!links) {
        SCOUT_ERROR(s_scoutError, 25, 74);
        return -2;
    }
    ways[0] = current->m_way;
    if (areBoth(hasNext != 0, hasWay != 0)) {
        if (isReverse == isNextReverse && compareWays(way, nextWay) > 0) {
            *result = *current;
            return 0;
        }
    }
    result->m_count = 2;
    count = wayCount = 0;
    if (isStart) {
        if (hasNext) {
            if (readScoutLinks(nextWay, isNextReverse == 0, 1, 10, &count, links) == -1)
                return -1;
        }
        if (hasWay) {
            if (readWay(current, way, id, isReverse, true, &wayCount, wayLinks))
                return -1;
        }
        result->m_way = links[0];
        result->m_count = limitCount(count);
    } else {
        if (hasWay) {
            if (readWay(current, way, id, isReverse, false, &count, links))
                return -1;
        }
        if (hasNext) {
            if (readScoutLinks(nextWay, isNextReverse, 1, 10, &wayCount, ways) == -1)
                return -1;
        }
        result->m_way = ways[0];
        result->m_count = limitCount(wayCount);
    }
    if (isExact && count != wayCount)
        return 1;
    if (count > 0 && wayCount > 0) {
        if (count == 1 && wayCount == 1)
            return (links[0] & 0x3ff7ffff) != (ways[0] & 0x3ff7ffff);
        int *link = links;
        int *lastLink = links + count - 1;
        int *lastWay = ways + wayCount - 1;
        while (link <= lastLink) {
            int *other;
            for (other = ways; other <= lastWay; other++) {
                if ((*link & 0x3ff7ffff) == (*other & 0x3ff7ffff)) {
                    *link = *lastLink;
                    lastLink--;
                    count--;
                    if (count)
                        goto next;
                    return 0;
                }
            }
            if (isExact)
                return 1;
            link++;
        next:;
        }
    }
    return count;
}


