/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "dbmData.h"
#include "dbmBlockMemory.h"
#include "dbmTrace.h"

enum { BLOCK_OPEN = 0, BLOCK_MANAGED = 3 };
enum { TYPE_NONE, TYPE_TWO = 2, TYPE_THREE, TYPE_AREA, TYPE_SUB_AREA, TYPE_FREE = 7 };
enum { ALIGNMENT_MASK = 3, FIRST_AREA = 1 };

struct SRelocationStep {
    int m_count;
    SMemoryBlock *m_current;
    SMemoryBlock *m_last;
    int m_offset;
};

struct SAreaChain {
    const SMemoryBlock *m_owner;
    SMemoryBlock *m_first;
    SMemoryBlock *m_last;
};

extern const char s_noBlock[] __asm__("s_0989b024");
extern const char s_wrongOwner[] __asm__("s_0989b0b4");
extern const char s_wrongRange[] __asm__("s_0989b158");
extern const char s_checkFailed[] __asm__("s_0989b208");
extern const char s_verifyCrc[] __asm__("s_0989b2a0");
extern const char s_noEnds[] __asm__("s_0989b2bc");
extern const char s_blockOutside[] __asm__("s_0989b30c");
extern const char s_blockNotAligned[] __asm__("s_0989b394");
extern const char s_noMemory[] __asm__("s_0989b41c");
extern const char s_memoryNull[] __asm__("s_0989b494");
extern const char s_memoryOutside[] __asm__("s_0989b4a0");
extern const char s_outOfArea[] __asm__("s_0989b520");
extern const char s_dataOutside[] __asm__("s_0989b534");
extern const char s_outOfBoundary[] __asm__("s_0989b5bc");
extern const char s_dataNotAligned[] __asm__("s_0989b5d4");

int areaChain(int area, SAreaChain *chain) __asm__("FUN_08eadee0");
unsigned roundedSize(int size) __asm__("FUN_08ebdee4");
unsigned updateCrc(unsigned crc, const char *data, unsigned size) __asm__("FUN_08e83524");
void initRelocation(SRelocationStep *step, SMemoryBlock *first, SMemoryBlock *last, int offset)
    __asm__("FUN_08ec56fc");
SMemoryBlock *nextRelocated(SRelocationStep *step) __asm__("FUN_08ec5790");
char *relocate(const void *address, int offset) __asm__("FUN_08ec5778") __attribute__((const));
void traceRelocated(const char *text, const SMemoryBlock *block, int offset) __asm__("FUN_08ec58c0");
short checkRelocatedCrc(const SMemoryBlock *block, int offset) __asm__("FUN_08ec5d2c");

static inline short checkChainBlock(const SMemoryBlock *block, const SMemoryBlock *first, const SMemoryBlock *last, int offset)
{
    if (isEither(first == 0, last == 0)) {
        dbmTrace(&traceDbm, s_noEnds, first, last);
        return -1;
    }
    short error = 0;
    if (((char *)block < relocate(first->m_data, offset) || (char *)block > relocate(last->m_data, offset)) && block != first) {
        error = -5;
        dbmTrace(&traceNavError, s_blockOutside, error, 904, block);
    } else if ((int)block & ALIGNMENT_MASK) {
        error = -6;
        dbmTrace(&traceNavError, s_blockNotAligned, error, 909, block);
    } else {
        char *begin = relocate(block->m_address, offset);
        if (!begin) {
            error = -4;
            dbmTrace(&traceNavError, s_noMemory, -1, 914);
            traceRelocated(s_memoryNull, block, offset);
        } else if (begin < relocate(first->m_data, offset) || block->m_size < 0 || begin + block->m_size > relocate(last->m_data, offset)) {
            error = -4;
            dbmTrace(&traceNavError, s_memoryOutside, -1, 922);
            traceRelocated(s_outOfArea, block, offset);
        } else {
            char *data = relocate(block->m_data, offset);
            if (data) {
                if (data < begin || data > begin + block->m_size) {
                    error = -7;
                    dbmTrace(&traceNavError, s_dataOutside, -1, 931, data);
                    traceRelocated(s_outOfBoundary, block, offset);
                } else if ((int)data & ALIGNMENT_MASK) {
                    error = -8;
                    dbmTrace(&traceNavError, s_dataNotAligned, -1, 937, data);
                    traceRelocated(s_outOfBoundary, block, offset);
                } else {
                    error = 0;
                }
            } else {
                error = 0;
            }
        }
    }
    return error;
}

static inline short checkNextBlock(const SMemoryBlock *block, const SMemoryBlock *first, const SMemoryBlock *last, int offset)
{
    short error = checkChainBlock(block, first, last, offset);
    if (error)
        return error;
    return (short)checkRelocatedCrc(block, offset);
}

static inline int checkAreaChain(const SMemoryBlock *block, int offset)
{
    SAreaChain chain;
    SRelocationStep step;
    if (block->m_area != FIRST_AREA)
        return -2;
    int error = areaChain(FIRST_AREA, &chain);
    if (error)
        return error;
    if (block != chain.m_owner) {
        dbmTrace(&traceNavError, s_wrongOwner, -1, 821, block, chain.m_owner);
        return -1;
    }
    char *begin = relocate(block->m_address, offset);
    if (begin != relocate(chain.m_first->m_address, offset) || begin + block->m_size != relocate(chain.m_last->m_address, offset)) {
        dbmTrace(&traceNavError, s_wrongRange, -1, 836, begin, relocate(chain.m_first->m_address, offset), block->m_size,
            relocate(chain.m_last->m_address, offset));
        return -1;
    }
    initRelocation(&step, chain.m_first, chain.m_last, offset);
    const SMemoryBlock *next;
    while ((next = nextRelocated(&step)) != 0) {
        error = checkNextBlock(next, chain.m_first, chain.m_last, offset);
        if (error) {
            dbmTrace(&traceNavError, s_checkFailed, error, 852);
            traceRelocated(s_verifyCrc, next, offset);
            break;
        }
    }
    return error;
}

static inline short checkManagedBlock(const SMemoryBlock *block, int offset)
{
    int result = -13;
    if (block->m_type == TYPE_NONE) {
        if (block->m_area == 0 && block->m_unknown28 == 0)
            result = 0;
        else if (block->m_area == 1 && block->m_unknown28 >= 0 && block->m_unknown28 <= 1)
            result = 0;
    } else if (block->m_type == TYPE_FREE && block->m_area == 0) {
        result = 0;
    } else if (block->m_type == TYPE_TWO || block->m_type == TYPE_THREE) {
        result = 0;
    } else if (block->m_type == TYPE_AREA || block->m_type == TYPE_SUB_AREA) {
        result = (short)checkAreaChain(block, offset);
    } else {
        result = -1;
    }
    return result;
}

short checkRelocatedCrc(const SMemoryBlock *block, int offset)
{
    if (!block) {
        dbmTrace(&traceNavError, s_noBlock, -1, 562);
        return -2;
    }
    if (!block->m_address)
        return 0;
    if ((unsigned char)block->m_isLocked == BLOCK_MANAGED)
        return checkManagedBlock(block, offset);
    if ((unsigned char)block->m_isLocked != BLOCK_OPEN)
        return -1;
    if (block->m_unknown20 != updateCrc(0, block->m_address + offset, roundedSize(block->m_size)))
        return -2;
    return 0;
}
