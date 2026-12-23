/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop -fno-if-conversion */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 memcpy=0x08049910 memset=0x0804b7cc */
#include "kdvTargets.h"
#include "kdvAreas.h"
#include "kdvTrace.h"


extern const char s_illegalNumber[] __asm__("s_0989f39c");
extern const char s_noNumber[] __asm__("s_0989f414");
extern const char s_tooManyTwids[] __asm__("s_0989f484");
extern const char s_listIsFull[] __asm__("s_0989f4a0");
extern const char s_noTwid[] __asm__("s_0989f520");
extern const char s_noArea[] __asm__("s_0989f598");

extern "C" void *memcpy(void *to, const void *from, unsigned size);
extern "C" void *memset(void *to, int value, unsigned size);

int firstAttribute(unsigned segment, unsigned direction, SKdvTwidInfo *info) __asm__("FUN_082731a4");
int pointDistance(const SKdvPoint *first, const SKdvPoint *second) __asm__("FUN_0827c6ac");

SKdvTarget *targetOf(int number)
{
    SKdvData *data = kdvData();
    number = targetNumber(number);
    if ((unsigned)number >= TARGET_COUNT)
        return 0;
    return &data->m_targets[number];
}

int writeReference(int number, unsigned twid)
{
    SKdvData *data = kdvData();
    number = targetNumber(number);
    if ((unsigned)number < TARGET_COUNT) {
        data->m_references[number] = twid;
        return 0;
    }
    kdvTrace(&traceKdvError, s_illegalNumber, -1, 249, number);
    return -1;
}

int readReference(int number, unsigned *twid)
{
    SKdvData *data = kdvData();
    number = targetNumber(number);
    if ((unsigned)number < TARGET_COUNT) {
        *twid = data->m_references[number];
        return 0;
    }
    kdvTrace(&traceKdvError, s_illegalNumber, -1, 268, number);
    *twid = 0;
    return -1;
}

int writeTarget(int number, const SKdvTarget *target)
{
    SKdvTarget *to = targetOf(number);
    if (!to) {
        kdvTrace(&traceKdvError, s_noNumber, -1, 101, number);
        return -1;
    }
    to->m_kind = target->m_kind;
    to->m_center = target->m_center;
    to->m_areas = target->m_areas;
    to->m_position = target->m_position;
    to->m_count = target->m_count;
    if (to->m_count > to->m_capacity) {
        kdvTrace(&traceKdvWay, s_tooManyTwids, to->m_count);
        to->m_count = to->m_capacity;
    }
    memcpy(to->m_twids, target->m_twids, to->m_count * sizeof(unsigned));
    if ((to->m_position.m_x || to->m_position.m_y) && !to->m_position.m_scale)
        setScale(&to->m_position);
    if (to->m_kind == 6 && (to->m_center.m_x || to->m_center.m_y) && !to->m_center.m_scale)
        setScale(&to->m_center);
    writeReference(number, 0);
    touchTarget(to);
    kdvChanged();
    return 0;
}

int readTarget(int number, SKdvTarget *target)
{
    const SKdvTarget *from = targetOf(number);
    if (!from) {
        kdvTrace(&traceKdvError, s_noNumber, -1, 149, number);
        return -1;
    }
    *target = *from;
    return 0;
}

void clearTarget(SKdvTarget *target)
{
    if (target) {
        target->m_kind = 0;
        target->m_count = 0;
        target->m_position = s_noPoint;
        memset(&target->m_center, 0, sizeof(target->m_center));
        clearAreas(&target->m_areas);
    }
}

int deleteTarget(int number)
{
    SKdvTarget *target = targetOf(number);
    if (!target) {
        kdvTrace(&traceKdvError, s_noNumber, -1, 72, number);
        return -1;
    }
    clearTarget(target);
    writeReference(number, 0);
    touchTarget(target);
    kdvChanged();
    return 0;
}

int addTwid(SKdvTarget *target, unsigned twid)
{
    if (target->m_count >= target->m_capacity) {
        kdvTrace(&traceKdvError, s_listIsFull, -1, 371, target->m_capacity);
        return -1;
    }
    if (!twid) {
        kdvTrace(&traceKdvError, s_noTwid, -1, 376);
        return -1;
    }
    int area = areaOfTwid(twid >> 16);
    if (!containsArea(&target->m_areas, area))
        addArea(&target->m_areas, area);
    target->m_twids[target->m_count++] = twid;
    return 0;
}

int containsAny(int count, const unsigned *twids, int otherCount, const unsigned *others)
{
    for (int i = 0; i < count; i++) {
        unsigned twid = *twids++;
        for (int j = 0; j < otherCount; j++)
            if (twid == others[j])
                return 1;
    }
    return 0;
}

unsigned nearestTwid(const SKdvTarget *target, const SKdvPoint *point)
{
    SKdvTwidInfo info;
    if (isTargetEmpty(target))
        return 0;
    if (!point || (!point->m_x && !point->m_y))
        return 0;
    unsigned nearest = 0;
    int minimum = 0x7fffffff;
    for (short i = 0; i < target->m_count; i++) {
        unsigned twid = target->m_twids[i];
        if (firstAttribute(twid & ~0x8001, twid & 1, &info))
            continue;
        int distance = pointDistance(&info.m_point, point);
        if (distance < minimum) {
            minimum = distance;
            nearest = twid;
        }
    }
    return nearest;
}

unsigned nearestTwidOf(int number, const SKdvPoint *point)
{
    const SKdvTarget *target = targetOf(number);
    if (target)
        return nearestTwid(target, point);
    kdvTrace(&traceKdvError, s_noNumber, -1, 218, number);
    return 0;
}

int firstArea(int number)
{
    const SKdvTarget *target = targetOf(number);
    if (!target) {
        kdvTrace(&traceKdvError, s_noNumber, -1, 530, number);
        return -1;
    }
    int index = 0;
    if (index < target->m_areas.m_count)
        return target->m_areas.m_areas[index];
    kdvTrace(&traceKdvError, s_noArea, -1, 543, number);
    return -1;
}

void readAreas(int number, SAreaList *areas)
{
    const SKdvTarget *target = targetOf(number);
    if (!target) {
        kdvTrace(&traceKdvError, s_noNumber, -1, 559, number);
        clearAreas(areas);
    } else
        copyAreas(areas, &target->m_areas);
}

int isTargetEmpty(const SKdvTarget *target)
{
    int result = 1;
    if (target && target->m_twids) {
        result = 0;
        if (!target->m_kind && !target->m_count && !target->m_position.m_x) {
            result = 1;
            if (target->m_position.m_y)
                result = 0;
        }
    }
    return result;
}
