/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "dbmData.h"
#include "dbmTrace.h"

enum { POWER_DOWN = 4, CHECK_SIZE = 250000 };

extern STraceChannel *s_timingChannel __asm__("d_09874e68");
extern const char s_start[] __asm__("s_09899350");
extern const char s_notFound[] __asm__("s_0989936c");
extern const char s_stopped[] __asm__("s_09899408");
extern const char s_end[] __asm__("s_09899430");
extern const char s_noReason[] __asm__("s_09899448");
extern const char s_collected[] __asm__("s_0989944c");
extern const char s_lockOwn[] __asm__("s_09899558");
extern const char s_lockGap[] __asm__("s_09899564");
extern const char s_lockUp[] __asm__("s_09899570");
extern const char s_lockDown[] __asm__("s_0989957c");

void traceTiming(STraceChannel *channel, const char *text) __asm__("FUN_08e89ac0");
int cpuTime() __asm__("FUN_08e882d8");
int clockTicks() __asm__("FUN_08e8825c");
int getChain(int area, SMemoryChain *chain) __asm__("FUN_08eadee0");
int gapAfter(const SMemoryBlock *block) __asm__("FUN_08eae8d8");
int shiftBlock(SMemoryBlock *block, char *address) __asm__("FUN_08eaef30");
void lockDatabase(const char *name) __asm__("FUN_08ea3cac");
void unlockDatabase(const char *name, int line) __asm__("FUN_08ea3d14");
int isPowerDownRequested(int flags) __asm__("FUN_08ec3b88");
int hasJobError(int error) __asm__("FUN_08ebdc9c");
void collectMemory(int area, SMemoryBlock *block, int size, const char *reason) __asm__("FUN_08ec3bb4");

void collectMemory(int area, SMemoryBlock *block, int size, const char *reason)
{
    SMemoryChain chain;
    int moved = 0;
    int cpu;
    int ticks;
    int total = 0;
    int gap;
    SMemoryBlock *current;
    traceTiming(s_timingChannel, s_start);
    cpu = cpuTime();
    ticks = clockTicks();
    getChain(area, &chain);
    if (areBoth(block != 0, size > 0)) {
        int before = gapAfter(block->m_previous);
        if (before > 0) {
            gap = gapAfter(block);
            gap += before;
            if (gap >= size) {
                lockDatabase(s_lockOwn);
                int status = shiftBlock(block, block->m_address - before);
                unlockDatabase(s_lockOwn, 199);
                total = block->m_size;
                if (status >= 0)
                    goto finished;
            }
        }
        size = -1;
    }
    if (areBoth(block == 0, size != 0)) {
        if (size < 0)
            size = 0;
        for (block = chain.m_first; block; block = block->m_next) {
            if (gapAfter(block) > 0)
                break;
        }
        if (!block)
            goto finished;
        if (size > 0) {
            gap = 0;
            current = block;
            do {
                SMemoryBlock *next = current->m_next;
                int sum = gap;
                if (next) {
                    gap = gapAfter(current);
                    sum += gap;
                    if (sum >= size) {
                        lockDatabase(s_lockGap);
                        int status = shiftBlock(current, current->m_address + gap);
                        unlockDatabase(s_lockGap, 251);
                        total += current->m_size;
                        if (status >= 0)
                            goto finished;
                    }
                }
                current = next;
            } while (current);
        }
    }
    current = chain.m_last;
    while (areBoth(current != 0, current != block)) {
        current = current->m_previous;
        if (isEither(current == 0, current == block))
            break;
        gap = gapAfter(current);
        if (areBoth(size > 0, gap >= size))
            goto finished;
        if (gap > 0) {
            lockDatabase(s_lockUp);
            shiftBlock(current, current->m_address + gap);
            unlockDatabase(s_lockUp, 286);
            total += current->m_size;
            moved += current->m_size;
            if (moved > CHECK_SIZE) {
                moved = 0;
                if (isPowerDownRequested(POWER_DOWN) && hasJobError(0)) {
                    dbmTrace(&traceDbm, s_stopped);
                    goto finished;
                }
            }
        }
    }
    if (isEither(block == 0, size == 0))
        goto finished;
    if (!current) {
        dbmTrace(&traceNavError, s_notFound, -1, 330);
        goto finished;
    }
    current = chain.m_first;
    while (areBoth(current != 0, current != block)) {
        SMemoryBlock *previous = current;
        current = current->m_next;
        if (!current)
            goto finished;
        gap = gapAfter(previous);
        if (areBoth(size > 0, gap >= size))
            goto finished;
        if (gap > 0) {
            lockDatabase(s_lockDown);
            shiftBlock(current, current->m_address - gap);
            unlockDatabase(s_lockDown, 355);
            total += current->m_size;
            moved += current->m_size;
            if (moved > CHECK_SIZE) {
                moved = 0;
                if (isPowerDownRequested(POWER_DOWN) && hasJobError(0)) {
                    dbmTrace(&traceDbm, s_stopped);
                    goto finished;
                }
            }
        }
    }
finished:
    ticks = clockTicks() - ticks;
    cpu = cpuTime() - cpu;
    traceTiming(s_timingChannel, s_end);
    dbmTrace(&traceDbm, s_collected, cpu, ticks, total, reason ? reason : s_noReason);
}
