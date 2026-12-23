/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

struct SGuidanceTimes {
    int m_0[3];
    int m_last;
    int m_16[11];
    unsigned int m_target;
    unsigned int m_minimum;
    unsigned int m_maximum;
};

struct SMemoryState {
    int m_heap;
    int m_limit;
    int m_used;
    int m_free;
};

struct SDatabaseJob {
    int m_0[9];
    int m_state;
};

extern SGuidanceTimes guidanceTimes __asm__("d_09cb7c9c");
extern SMemoryState memoryState __asm__("d_09cb7e34");
extern SDatabaseJob databaseJob __asm__("d_09cb85e8");

int readProcessSize(int *size, int part) __asm__("FUN_082629ac");
int readHeap(int heap, int *used, int *cached, int *reserved, int *free) __asm__("FUN_08f475dc");

unsigned int nextJobTime(int time) __asm__("FUN_082b0990");
int isIdleJob() __asm__("FUN_082b6e48");
void noteTimes(unsigned int first, unsigned int second) __asm__("FUN_082b0860");
void updateMemoryState() __asm__("FUN_082b19cc");

unsigned int nextJobTime(int time)
{
    int next = time;
    if (time) {
        if (time < guidanceTimes.m_last)
            next = time + 1;
        else
            next = 1;
    }
    return next;
}

int isIdleJob()
{
    int state = databaseJob.m_state;
    if (state == 2)
        return 0;
    if (state == 3)
        return 0;
    if (state == 4)
        return 0;
    if (state == 5)
        return 0;
    return 1;
}

static inline int areBoth(int first, int second)
{
    return first & second;
}

void noteTimes(unsigned int first, unsigned int second)
{
    if (second)
        guidanceTimes.m_target = second;
    if (!first)
        first = second;
    if (!first)
        return;
    unsigned int time = first;
    if (areBoth(second != 0, first > second))
        time = second;
    if (!guidanceTimes.m_minimum || time < guidanceTimes.m_minimum)
        guidanceTimes.m_minimum = time;
    time = first;
    if (areBoth(second != 0, second > first))
        time = second;
    if (!guidanceTimes.m_maximum || time > guidanceTimes.m_maximum)
        guidanceTimes.m_maximum = time;
}

void updateMemoryState()
{
    int used;
    int cached;
    int reserved;
    int free;
    if (readProcessSize(&used, 0))
        memoryState.m_limit = used;
    if (readHeap(memoryState.m_heap, &used, &cached, &reserved, &free)) {
        memoryState.m_free = free;
        memoryState.m_used = used + cached + reserved;
    }
}
