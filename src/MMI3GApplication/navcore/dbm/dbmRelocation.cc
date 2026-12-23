/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: memcpy=0x08049910 */
#include "dbmBlockMemory.h"
#include "dbmTrace.h"

struct SRelocationStep {
    int m_count;
    SMemoryBlock *m_current;
    SMemoryBlock *m_last;
    int m_offset;
};

extern const char s_noStep[] __asm__("s_0989a708");
extern const char s_noTail[] __asm__("s_0989a794");
extern const char s_tailNotLast[] __asm__("s_0989a810");
extern const char s_noMemory[] __asm__("s_0989a95c");

extern "C" void *memcpy(void *to, const void *from, unsigned size);

char *relocate(void *address, int offset) __asm__("FUN_08ec5778");
SMemoryBlock *nextRelocated(SRelocationStep *step) __asm__("FUN_08ec5790");
void traceRelocated(const char *text, const SMemoryBlock *block, int offset) __asm__("FUN_08ec58c0");

SMemoryBlock *nextRelocated(SRelocationStep *step)
{
    if (!step) {
        dbmTrace(&traceNavError, s_noStep, -1, 504);
        return 0;
    }
    SMemoryBlock *block = step->m_current;
    if (!block)
        return 0;
    step->m_count++;
    step->m_current = (SMemoryBlock *)relocate(block->m_next, step->m_offset);
    if (!step->m_current) {
        if (block != step->m_last) {
            dbmTrace(&traceNavError, s_noTail, -1, 527);
            return block;
        }
    } else if (block == step->m_last) {
        dbmTrace(&traceNavError, s_tailNotLast, -1, 534);
    }
    return block;
}

void traceRelocated(const char *text, const SMemoryBlock *block, int offset)
{
    SMemoryBlock copy;
    if (!block) {
        dbmTrace(&traceDbm, s_noMemory);
        return;
    }
    memcpy(&copy, block, sizeof copy);
    copy.m_address = relocate(block->m_address, offset);
    copy.m_data = relocate(block->m_data, offset);
    traceBlock(text, &copy);
}
