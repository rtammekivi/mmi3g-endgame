/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "dbmMemory.h"

enum { FIRST_AREA_KIND = 44, LAST_AREA_KIND = 54 };

struct SMemoryRelease {
    int m_0;
    int (*m_release)(SMemoryBlock *block);
    int m_8;
};

int isAreaBlock(const SMemoryBlock *block) __asm__("FUN_08eae3e4");
void calcBlockChecksum(SMemoryBlock *block) __asm__("FUN_08eae6cc");
int releaseBlock(SMemoryBlock *block) __asm__("FUN_08eae890");
char *shrinkBlock(SMemoryBlock *block, int size) __asm__("FUN_08eae910");
int unlinkBlock(SMemoryBlock *block) __asm__("FUN_08eae978");
int clearPoolBlock(SMemoryBlock *block) __asm__("FUN_08eba620");
int releasePoolBlock(SMemoryBlock *block, int size, short id) __asm__("FUN_08eadd70");

extern const SMemoryRelease memoryReleases[] __asm__("d_0989cb30");

extern const char memblkInit1MemPtrIsText[] __asm__("s_098882dc");
extern const char memblkInit2MemPtrIsText[] __asm__("s_0988835c");
extern const char memblkInit3MemPtrIsText[] __asm__("s_098883dc");
extern const char memblkCalcCrcMemPtrText[] __asm__("s_09888784");
extern const char memblkIsFreeMemText[] __asm__("s_09888d84");
extern const char sizeTooGreatNewSizeText[] __asm__("s_09888e04");
extern const char prevOrNextAreNULLText[] __asm__("s_09888e9c");

int releasePoolBlock(SMemoryBlock *block, int size, short id)
{
    int result = -1;
    if (block) {
        if (block->m_kind == 4 && block->m_size == size)
            result = 0;
        if (block->m_kind == 5 && !block->m_size) {
            clearPoolBlock(block);
            block->m_id = id;
            disableMemoryBlock(block);
            dropChecksum(block);
            resetData(block);
            result = 0;
        }
    }
    return result;
}

int isAreaBlock(const SMemoryBlock *block)
{
    if (!block)
        return 0;
    if (!block->m_kind)
        return 0;
    return block->m_kind >= FIRST_AREA_KIND && block->m_kind <= LAST_AREA_KIND;
}

void initMemoryBlock(SMemoryBlock *block, unsigned char kind)
{
    if (!block) {
        navTrace(xacTraceChannel, memblkInit1MemPtrIsText, -1, 119);
        return;
    }
    block->m_memory = 0;
    block->m_data = 0;
    block->m_state = MEMORY_CHANGED;
    block->m_size = 0;
    block->m_checksum = 0;
    block->m_previous = 0;
    block->m_next = 0;
    block->m_kind = kind;
    block->m_id = 0;
    block->m_part = 0;
}

void initMemoryBlock(SMemoryBlock *block, unsigned char kind, short id)
{
    if (!block) {
        navTrace(xacTraceChannel, memblkInit2MemPtrIsText, -1, 147);
        return;
    }
    block->m_memory = 0;
    block->m_data = 0;
    block->m_state = MEMORY_CHANGED;
    block->m_size = 0;
    block->m_checksum = 0;
    block->m_previous = 0;
    block->m_next = 0;
    block->m_kind = kind;
    block->m_id = id;
    block->m_part = 0;
}

void initMemoryBlock(SMemoryBlock *block, unsigned char kind, short id, short part)
{
    if (!block) {
        navTrace(xacTraceChannel, memblkInit3MemPtrIsText, -1, 176);
        return;
    }
    block->m_memory = 0;
    block->m_data = 0;
    block->m_state = MEMORY_CHANGED;
    block->m_size = 0;
    block->m_checksum = 0;
    block->m_previous = 0;
    block->m_next = 0;
    block->m_kind = kind;
    block->m_id = id;
    block->m_part = part;
}

void calcBlockChecksum(SMemoryBlock *block)
{
    if (!block) {
        navTrace(xacTraceChannel, memblkCalcCrcMemPtrText, -1, 374);
        return;
    }
    switch (block->m_state) {
    case MEMORY_UNUSED:
    case MEMORY_DISABLED:
        return;
    }
    if (block->m_memory)
        block->m_checksum = calcChecksum(0, block->m_memory, roundMemorySize(block->m_size));
    else if (block->m_data)
        block->m_checksum = calcChecksum(0, block->m_data, roundMemorySize(block->m_size));
    else
        block->m_checksum = 0;
    block->m_state = MEMORY_UNUSED;
}

int releaseBlock(SMemoryBlock *block)
{
    if (!block)
        return -1;
    if (!block->m_memory && !block->m_data)
        return 0;
    int (*release)(SMemoryBlock *) = memoryReleases[block->m_kind].m_release;
    if (!release)
        return -2;
    return release(block);
}

char *shrinkBlock(SMemoryBlock *block, int size)
{
    if (!block || !block->m_memory) {
        XAC_TRACE(memblkIsFreeMemText, -1, 883, block);
        return 0;
    }
    if (size > block->m_size) {
        XAC_TRACE(sizeTooGreatNewSizeText, -1, 889, size, block->m_size);
        return 0;
    }
    block->m_size = size;
    block->m_state = MEMORY_CHANGED;
    return block->m_memory;
}

int unlinkBlock(SMemoryBlock *block)
{
    if (block) {
        if (!block->m_memory)
            return 0;
        if (!block->m_previous || !block->m_next) {
            XAC_TRACE(prevOrNextAreNULLText, -1, 980, block->m_previous, block->m_next);
            return -1;
        }
        block->m_memory = 0;
        block->m_previous->m_next = block->m_next;
        block->m_next->m_previous = block->m_previous;
        block->m_data = 0;
        block->m_next = 0;
        block->m_previous = 0;
    }
    return 0;
}
