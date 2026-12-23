/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 memcpy=0x08049910 memset=0x0804b7cc */
#include "kdvTargets.h"
#include "kdvTrace.h"

struct SKdvNameInfo {
    unsigned m_name;
    int m_values[66];
};

struct SKdvNameIterator {
    int m_values[17];
};

extern const char s_noNumber[] __asm__("s_0989f61c");

extern "C" void *memcpy(void *to, const void *from, unsigned size);
extern "C" void *memset(void *to, int value, unsigned size);

void clearNames(SNameList *names) __asm__("FUN_08ea9454");
void copyNames(SNameList *to, const SNameList *from) __asm__("FUN_08ea94a4");
int containsName(const SNameList *names, unsigned name) __asm__("FUN_08ea9584");
int firstName(SKdvNameIterator *iterator, SKdvNameInfo *info, unsigned segment) __asm__("FUN_082740a4");
int nextName(SKdvNameIterator *iterator, SKdvNameInfo *info) __asm__("FUN_08273dc4");

SKdvNameTarget *nameTargetOf(int number)
{
    SKdvData *data = kdvData();
    number = targetNumber(number);
    if ((unsigned)number >= NAME_TARGET_COUNT)
        return 0;
    return &data->m_nameTargets[number];
}

int writeNameTarget(int number, const SKdvNameTarget *target)
{
    SKdvNameTarget *to = nameTargetOf(number);
    if (!to) {
        kdvTrace(&traceKdvError, s_noNumber, -1, 75, number);
        return -1;
    }
    *to = *target;
    if ((to->m_position.m_x || to->m_position.m_y) && !to->m_position.m_scale)
        setScale(&to->m_position);
    if (to->m_kind == 6 && (to->m_center.m_x || to->m_center.m_y) && !to->m_center.m_scale)
        setScale(&to->m_center);
    kdvChanged();
    return 0;
}

int readNameTarget(int number, SKdvNameTarget *target)
{
    const SKdvNameTarget *from = nameTargetOf(number);
    if (!from) {
        kdvTrace(&traceKdvError, s_noNumber, -1, 106, number);
        return -1;
    }
    *target = *from;
    return 0;
}

int readNames(SNameList *names, int number)
{
    const SKdvNameTarget *target = nameTargetOf(number);
    if (!target) {
        clearNames(names);
        kdvTrace(&traceKdvError, s_noNumber, -1, 128, number);
        return -1;
    }
    copyNames(names, &target->m_names);
    return 0;
}

int hasNameOf(const SNameList *names, unsigned twid)
{
    SKdvNameIterator iterator;
    SKdvNameInfo info;
    int result = firstName(&iterator, &info, twid & ~0x8001);
    while (!result) {
        if (containsName(names, info.m_name))
            return 1;
        result = nextName(&iterator, &info);
    }
    return 0;
}

void clearNameTarget(SKdvNameTarget *target)
{
    if (target) {
        clearNames(&target->m_names);
        clearNames(&target->m_crossings);
        target->m_houseNumber = -1;
        target->m_position = s_noPoint;
        target->m_radius = 0;
        target->m_kind = 0;
        memset(&target->m_center, 0, sizeof(target->m_center));
    }
}

int deleteNameTarget(int number)
{
    SKdvNameTarget *target = nameTargetOf(number);
    if (!target) {
        kdvTrace(&traceKdvError, s_noNumber, -1, 52, number);
        return -1;
    }
    clearNameTarget(target);
    kdvChanged();
    return 0;
}
