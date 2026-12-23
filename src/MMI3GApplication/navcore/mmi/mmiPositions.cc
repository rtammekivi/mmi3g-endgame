/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: malloc=0x0805e5e0 free=0x0805e7a0 __movstrSI12_i4=0x0804d180 */
#include "mmiLibrary.h"

struct SMmiPoi {
    int m_values[6];
};

extern const char s_noPoiPosition[] __asm__("s_098a1cb0");
extern const char s_noVector[] __asm__("s_098a1d04");

int positionOfPoi(SKdvPoint *point, unsigned *way, unsigned poi) __asm__("FUN_08ed8cb8");
int findAnyVector(SKdvPoint *point, unsigned *way, int *kindIndex, int *valueIndex, const int *kinds, int kindCount,
    const int *values, int valueCount) __asm__("FUN_08ed8de4");
extern "C" void *malloc(unsigned size);
extern "C" void free(void *memory);

int segmentDistance(const SKdvPoint *first, const SKdvPoint *last, const SKdvPoint *point) __asm__("FUN_0827cc10");
int readPoi(unsigned poi, SMmiPoi *data) __asm__("FUN_082854bc");
int matchesVector(const SMmiVector *vector, int value, SKdvPoint *point) __asm__("FUN_08ed41ec");
int projectPoint(const SKdvPoint *first, const SKdvPoint *last, const SKdvPoint *point, SKdvPoint *nearest,
    int *distance) __asm__("FUN_0827c870");

int positionInArea(SKdvPoint *point, unsigned *way, const SMmiArea *area)
{
    SMmiSegment segment;
    if (!area) {
        mmiTrace(&traceMmiParameter, s_mmiLibrary, 1397, -1);
        return -1;
    }
    if (point)
        *point = area->m_point;
    if (way) {
        int nearest = NO_DISTANCE;
        unsigned *ways = (unsigned *)malloc(area->m_wayCount * sizeof(unsigned));
        *way = 0;
        if (!ways) {
            mmiTrace(&traceMmiParameter, s_mmiLibrary, 1411, -2);
            return -2;
        }
        int i;
        for (int i = 0; i < area->m_wayCount; i++) {
            if (readSegmentShape(ways[i], 1, &segment)) {
                mmiTrace(&traceMmiError, s_mmiLibrary, 1415, ways[i]);
                continue;
            }
            if (segmentDistance(&segment.m_first, &segment.m_last, &area->m_point) < nearest)
                *way = ways[i];
        }
        free(ways);
    }
    return 0;
}

int positionOfPoi(SKdvPoint *point, unsigned *way, unsigned poi)
{
    SMmiPoi data;
    if (point)
        *point = noPoint;
    if (readPoi(poi, &data) == -1) {
        mmiTrace(&traceMmiError, s_noPoiPosition);
        return -1;
    }
    return positionInArea(point, way, (const SMmiArea *)&data);
}

int findVector(SKdvPoint *point, unsigned *way, int kind, int value)
{
    SMmiVectorIterator iterator;
    SMmiVector vector;
    SKdvPoint position = noPoint;
    if (way)
        *way = 0;
    if (point)
        *point = noPoint;
    else
        point = &position;
    int error = firstVector(&iterator, &vector, kind);
    if (error == -1) {
        mmiTrace(&traceMmiError, s_noVector);
        return -1;
    }
    while (!error) {
        if (matchesVector(&vector, value, point)) {
            if (way)
                *way = vector.m_way;
            return 0;
        }
        error = nextVector(&iterator, &vector);
    }
    return -2;
}

int findAnyVector(SKdvPoint *point, unsigned *way, int *kindIndex, int *valueIndex, const int *kinds, int kindCount,
    const int *values, int valueCount)
{
    for (int i = 0; i < kindCount; i++) {
        for (int j = 0; j < valueCount; j++) {
            if (!findVector(point, way, kinds[i], values[j])) {
                if (kindIndex)
                    *kindIndex = i;
                if (valueIndex)
                    *valueIndex = j;
                return 0;
            }
        }
    }
    return -1;
}

int nearestOnSegment(const SKdvPoint *first, const SKdvPoint *last, const SKdvPoint *point, SKdvPoint *nearest)
{
    int offsetDistance;
    int distance;
    int length = pointDistance(first, last);
    int offset = projectPoint(first, last, point, nearest, &offsetDistance);
    if (offset < 0) {
        distance = pointDistance(first, point);
        if (nearest)
            *nearest = *first;
    } else if (offset > length) {
        distance = pointDistance(last, point);
        if (nearest)
            *nearest = *last;
    } else {
        distance = offsetDistance;
    }
    return distance;
}
