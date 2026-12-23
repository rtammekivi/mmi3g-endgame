/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "dbmMemory.h"

enum { MOVE_LIMIT = 250000 };

void traceTiming(void *timing, const char *text) __asm__("FUN_08e89ac0");
unsigned int getFineTime() __asm__("FUN_08e882d8");
int getScoutTicks() __asm__("FUN_08e8825c");
int getFreeSpace(const SMemoryBlock *block) __asm__("FUN_08eae8d8");
int autoMove(SMemoryBlock *block, char *target) __asm__("FUN_08eaef30");
void lockNdl(const char *name) __asm__("FUN_08ea3cac");
void unlockNdl(const char *name, int line) __asm__("FUN_08ea3d14");
int isPowerDown(int state) __asm__("FUN_08eb463c");
int getLoadError(int error) __asm__("FUN_08ebdc9c");
void collectMemoryGarbage(SMemoryBlock *block, int size, const char *reason) __asm__("FUN_08eb4668");

extern void *const reorderTiming __asm__("d_09874e68");
extern const char joinLock[] __asm__("d_0988d6e4");
extern const char searchLock[] __asm__("d_0988d6f0");
extern const char upperLock[] __asm__("d_0988d6fc");
extern const char lowerLock[] __asm__("d_0988d708");

extern const char startGarbageCollectionText[] __asm__("s_0988d4d8");
extern const char garbageCollectionStoppedPowerDownText[] __asm__("s_0988d590");
extern const char memNotFoundInSpecialText[] __asm__("s_0988d4f4");
extern const char endGarbageCollectionText[] __asm__("s_0988d5b8");
extern const char pROFILEGarbageCollectionMsCpuText[] __asm__("s_0988d5d4");
extern const char emptyText[] __asm__("s_0988d5d0");

void collectMemoryGarbage(SMemoryBlock *block, int size, const char *reason)
{
    int moved = 0;
    unsigned int time;
    int ticks;
    int total = 0;
    SMemoryBlock *current;
    int gap;
    int previous;
    traceTiming(reorderTiming, startGarbageCollectionText);
    time = getFineTime();
    ticks = getScoutTicks();
    if (__builtin_expect(block && size > 0, 1)) {
        previous = getFreeSpace(block->m_previous);
        if (previous > 0) {
            gap = getFreeSpace(block);
            gap += previous;
            if (gap >= size) {
                lockNdl(joinLock);
                int error = autoMove(block, block->m_memory - previous);
                unlockNdl(joinLock, 180);
                total = block->m_size;
                if (error >= 0)
                    goto end;
            }
        }
        size = -1;
    }
    if (__builtin_expect(!block && size, 0)) {
        if (size < 0)
            size = 0;
        for (block = &navDatabase->m_memory.m_head; block; block = block->m_next) {
            gap = getFreeSpace(block);
            if (gap > 0)
                break;
        }
        if (!block)
            goto end;
        if (size > 0) {
            gap = 0;
            current = block;
            do {
                SMemoryBlock *next = current->m_next;
                previous = gap;
                if (next) {
                    gap = getFreeSpace(current);
                    if (previous + gap >= size) {
                        lockNdl(searchLock);
                        int error = autoMove(current, current->m_memory + gap);
                        unlockNdl(searchLock, 232);
                        total += current->m_size;
                        if (error >= 0)
                            goto end;
                    }
                }
                current = next;
            } while (current);
        }
    }
    current = &navDatabase->m_memory.m_tail;
    while (__builtin_expect(current && current != block, 1)) {
        current = current->m_previous;
        if (__builtin_expect(!current || current == block, 0))
            break;
        gap = getFreeSpace(current);
        if (__builtin_expect(size > 0 && gap >= size, 0))
            goto end;
        if (gap > 0) {
            lockNdl(upperLock);
            autoMove(current, current->m_memory + gap);
            unlockNdl(upperLock, 267);
            total += current->m_size;
            moved += current->m_size;
            if (moved > MOVE_LIMIT) {
                moved = 0;
                if (isPowerDown(4) && getLoadError(0)) {
                    navTrace(navInfo, garbageCollectionStoppedPowerDownText);
                    goto end;
                }
            }
        }
    }
    if (__builtin_expect(!block || !size, 0))
        goto end;
    if (!current) {
        XAC_TRACE(memNotFoundInSpecialText, -1, 311);
        goto end;
    }
    current = &navDatabase->m_memory.m_head;
    while (__builtin_expect(current && current != block, 1)) {
        SMemoryBlock *last = current;
        current = current->m_next;
        if (!current)
            break;
        gap = getFreeSpace(last);
        if (__builtin_expect(size > 0 && gap >= size, 0))
            goto end;
        if (gap > 0) {
            lockNdl(lowerLock);
            autoMove(current, current->m_memory - gap);
            unlockNdl(lowerLock, 336);
            total += current->m_size;
            moved += current->m_size;
            if (moved > MOVE_LIMIT) {
                moved = 0;
                if (isPowerDown(4) && getLoadError(0)) {
                    navTrace(navInfo, garbageCollectionStoppedPowerDownText);
                    goto end;
                }
            }
        }
    }
end:
    ticks = getScoutTicks() - ticks;
    time = getFineTime() - time;
    traceTiming(reorderTiming, endGarbageCollectionText);
    navTrace(navInfo, pROFILEGarbageCollectionMsCpuText, time, ticks, total, reason ? reason : emptyText);
}
