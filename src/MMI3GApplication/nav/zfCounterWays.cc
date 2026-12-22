/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "zfCounterWays.h"

short oppositeOf(short heading) __asm__("FUN_08e80d5c");
short addHeadings(short left, short right) __asm__("FUN_08e80db4");
void turnCross(short *count, SCross *cross, SCounterWay *ways) __asm__("FUN_082c8efc");
int readWayTree(int way, int isForward, SCrossTree *tree) __asm__("FUN_0829bb30");
int searchCounterWay(short *count, SCross *cross, int mode, int depth, int way, int isBackward, int *result) __asm__("FUN_082ca098");

int takeCounterWay(short *count, SCross *cross, SCounterWay *ways, int way, const int *start, short *heading) __asm__("FUN_082c8f8c");
void dropDoubleWays(short *count, void *route, SCross *cross, SCounterWay *ways) __asm__("FUN_082ca8e8");
int findCounterWay(short *count, SCross *cross, const SCrossWay *way, int isPair, int attempt) __asm__("FUN_082ca558");

int takeCounterWay(short *count, SCross *cross, SCounterWay *ways, int way, const int *start, short *heading)
{
    short i;
    if (cross->m_next.m_id == way) {
        for (i = 0; i < *count; i++) {
            if (!isSet(ways[i].m_flags, 512) && ways[i].m_way.m_id == *start) {
                if (ways[i].m_way.m_length > 34)
                    cross->m_heading = addHeadings(cross->m_heading, oppositeOf(ways[i].m_end));
                ways[i].m_flags |= 512;
                turnCross(count, cross, ways);
                return 1;
            }
        }
        return 0;
    } else {
        for (i = 0; i < *count; i++) {
            if (!isSet(ways[i].m_flags, 512) && ways[i].m_way.m_id == way) {
                if (heading)
                    *heading = addHeadings(*heading, ways[i].m_end);
                ways[i].m_flags |= 512;
                return 1;
            }
        }
    }
    return 0;
}
void dropDoubleWays(short *count, void *route, SCross *cross, SCounterWay *ways)
{
    SCrossTree tree;
    if (!readWayTree(cross->m_way.m_id, cross->m_way.m_isForward, &tree)) {
        const SCrossWay *other = tree.m_ways;
        for (short i = 0; i < tree.m_count; i++, other++) {
            for (short j = 0; j < *count; j++) {
                if (!isSet(ways[j].m_flags, 512) && ways[j].m_way.m_id == other->m_id)
                    ways[j].m_flags |= 512;
            }
        }
    }
    dropCounterWays(count, route, cross, ways);
}
static inline int isRampKind(int kind)
{
    return kind == 1024 || kind == 3072;
}
int findCounterWay(short *count, SCross *cross, const SCrossWay *way, int isPair, int attempt)
{
    int result;
    if (!isPair)
        goto none;
    int kind = way->m_flags & 7168;
    if (isRampKind(kind) || kind == 0) {
        if (!searchCounterWay(count, cross, 0, 1, way->m_id, way->m_isForward == 0, &result))
            return result;
    } else if (kind == 5120 && (cross->m_next.m_flags & 7168) != kind) {
        if (!searchCounterWay(count, cross, 1, 2, way->m_id, way->m_isForward == 0, &result))
            return result;
    }
    if (!searchCounterWay(count, cross, 2, 2, way->m_id, way->m_isForward == 0, &result))
        return result;
    if (attempt == 1) {
        if (!searchCounterWay(count, cross, 2, 1, way->m_id, way->m_isForward == 0, &result))
            return result;
    } else if (attempt == 2) {
        if (!searchCounterWay(count, cross, 3, 1, way->m_id, way->m_isForward == 0, &result))
            return result;
    }
none:
    return 0;
}
