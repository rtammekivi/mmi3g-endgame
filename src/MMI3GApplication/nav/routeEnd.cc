/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN9CNavPointC1ERK9SNavPoint=0x082c30bc */
#include "CRGRouteList.h"
#include "segmentPosition.h"

struct SRouteTarget {
    int m_0[7];
    SNavPoint m_point;
};

struct SGuidancePhase {
    int m_phase;
    int m_kind;
};

extern SGuidancePhase guidancePhase __asm__("d_09cb8888");

void resetPoint(SNavPoint *point) __asm__("FUN_082c312c");
int hasNoPoint(const SNavPoint *point) __asm__("FUN_0827c2f0");
int projectOnSegment(const SNavPoint *end, const SSegmentPosition *position, const SNavPoint *point, const SNavPoint *start, int *offset) __asm__("FUN_0827c870");
void pointOnSegment(const SNavPoint *start, const SNavPoint *end, int length, int offset, SNavPoint *point) __asm__("FUN_0827c844");
int pointDistance(const SNavPoint *first, const SNavPoint *second) __asm__("FUN_0827c6ac");
void measure(const SNavPoint *target, const SNavPoint *point, int *distance, short *heading) __asm__("FUN_082c31c8");
int turnAngle(short from, short to) __asm__("FUN_08e80cf8");
void calculateEnd(CRGRouteList *list, const SSegmentPosition *position, int length) __asm__("FUN_08297828");

static inline const SNavPoint *targetPoint(const CRGRouteList *list)
{
    return &((const SRouteTarget *)list->m_1404c)->m_point;
}

void calculateEnd(CRGRouteList *list, const SSegmentPosition *position, int length)
{
    int offset;
    list->m_14014 = -1;
    resetPoint(&list->m_position);
    if (length <= 9) {
        offset = length / 2;
    } else if (hasNoPoint(targetPoint(list)) || guidancePhase.m_kind == 8) {
        offset = length - 5;
    } else {
        offset = projectOnSegment(&position->m_part.m_end, position, targetPoint(list), 0, &list->m_14014);
        if (list->m_14014 < 0)
            list->m_14014 = 0;
        offset += 5;
        if (offset > length - 5)
            offset = length - 5;
        else if (offset <= 4)
            offset = 5;
    }
    if (offset >= length)
        offset = length - 1;
    if (offset < 0)
        offset = 0;
    list->m_14010 = offset;
    pointOnSegment(&position->m_start, &position->m_part.m_end, length, offset, &list->m_position);
    list->m_14024 = 0;
    resetPoint(&list->m_start);
    if (!hasNoPoint(targetPoint(list))) {
        list->m_start = CNavPoint(*targetPoint(list));
        list->m_14024 = pointDistance(&list->m_position, targetPoint(list));
        int distance = 0;
        CNavPoint target(*targetPoint(list));
        measure(&target, &position->m_start, &distance, &list->m_14034);
        if (distance && list->m_14024 > 4)
            list->m_14034 = turnAngle(list->m_14034, position->m_part.m_heading);
        else
            list->m_14034 = 0;
    }
    if (list->m_14014 < 0)
        list->m_14014 = list->m_14024;
}
