/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "mmiLibrary.h"

int readLayerFilter(unsigned char *layer) __asm__("FUN_08272798");
int setLayerFilter(int layer) __asm__("FUN_0827275c");
void movePoint(SKdvPoint *point, int x, int y) __asm__("FUN_0827c5a4");
int firstVectorInBox(SMmiVectorIterator *iterator, SMmiVector *vector, const SKdvPoint *from, const SKdvPoint *to)
    __asm__("FUN_08272044");
unsigned nearestWay(const SKdvPoint *point, int distance) __asm__("FUN_08ed8f84");
int readVectorBox(int kind, SKdvPoint *from, SKdvPoint *to) __asm__("FUN_08ed9abc");

static inline int isEither(int first, int second)
{
    return first | second;
}

unsigned nearestWay(const SKdvPoint *point, int distance)
{
    unsigned char layer = 0;
    int isLayerChanged = 0;
    unsigned nearest = 0;
    unsigned nearestDistance = 0xffffffff;
    SMmiVectorIterator iterator;
    SMmiVector vector;
    SKdvPoint from = *point;
    SKdvPoint to = *point;
    if (!readLayerFilter(&layer)) {
        isLayerChanged = 1;
        setLayerFilter(2);
    }
    movePoint(&from, -distance, -distance);
    movePoint(&to, distance, distance);
    for (int error = firstVectorInBox(&iterator, &vector, &from, &to); !error; error = nextVector(&iterator, &vector)) {
        unsigned way = vector.m_way;
        unsigned current = nearestOnSegment(&vector.m_first, &vector.m_last, point, 0);
        if (current < nearestDistance) {
            nearestDistance = current;
            nearest = way;
        }
    }
    if (isLayerChanged)
        setLayerFilter(layer);
    return nearest;
}

int readVectorBox(int kind, SKdvPoint *from, SKdvPoint *to)
{
    SMmiVectorIterator iterator;
    SMmiVector vector;
    if (isEither(from == 0, to == 0)) {
        mmiTrace(&traceMmiParameter, s_mmiLibrary, 2690, -1);
        return -1;
    }
    *from = noPoint;
    *to = noPoint;
    if (firstVector(&iterator, &vector, kind)) {
        mmiTrace(&traceMmiError, s_mmiLibrary, 2697, -1);
        return -1;
    }
    if (vector.m_last.m_x < vector.m_first.m_x) {
        from->m_x = vector.m_last.m_x;
        to->m_x = vector.m_first.m_x;
    } else {
        from->m_x = vector.m_first.m_x;
        to->m_x = vector.m_last.m_x;
    }
    if (vector.m_last.m_y < vector.m_first.m_y) {
        from->m_y = vector.m_last.m_y;
        to->m_y = vector.m_first.m_y;
    } else {
        from->m_y = vector.m_first.m_y;
        to->m_y = vector.m_last.m_y;
    }
    do {
        if (vector.m_last.m_x < from->m_x)
            from->m_x = vector.m_last.m_x;
        if (vector.m_last.m_y < from->m_y)
            from->m_y = vector.m_last.m_y;
        if (vector.m_last.m_x > to->m_x)
            to->m_x = vector.m_last.m_x;
        if (vector.m_last.m_y > to->m_y)
            to->m_y = vector.m_last.m_y;
        if (vector.m_first.m_x < from->m_x)
            from->m_x = vector.m_first.m_x;
        if (vector.m_first.m_y < from->m_y)
            from->m_y = vector.m_first.m_y;
        if (vector.m_first.m_x > to->m_x)
            to->m_x = vector.m_first.m_x;
        if (vector.m_first.m_y > to->m_y)
            to->m_y = vector.m_first.m_y;
    } while (!nextVector(&iterator, &vector));
    return 0;
}
