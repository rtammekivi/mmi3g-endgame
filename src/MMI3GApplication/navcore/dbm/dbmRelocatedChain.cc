/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "dbmBlockMemory.h"
#include "dbmTrace.h"

enum { TYPE_AREA = 4, TYPE_SUB_AREA = 5 };

struct SRelocationStep {
    int m_count;
    SMemoryBlock *m_current;
    SMemoryBlock *m_last;
    int m_offset;
};

struct SMemoryManager {
    int m_unknown0[3];
    char *m_data;
    char *m_address;
    int m_size;
    int m_unknown24;
    SMemoryBlock *m_next;
    int m_unknown32[2];
    short m_number;
};

extern const char s_managerInvalid[] __asm__("s_0989a9e8");
extern const char s_headNotFirst[] __asm__("s_0989aa88");
extern const char s_noHead[] __asm__("s_0989ab28");
extern const char s_lockRelocation[] __asm__("s_0989bdf0");
extern const char s_headOutside[] __asm__("s_0989bbc8");
extern const char s_badHead[] __asm__("s_0989bc74");
extern const char s_badTail[] __asm__("s_0989bd30");

int getChain(int area, SMemoryChain *chain) __asm__("FUN_08eadee0");
int setChain(int area, SMemoryChain chain) __asm__("FUN_08eae028");
void memoryRange(char **low, char **high) __asm__("FUN_08ebde60");
void lockDatabase(const char *name) __asm__("FUN_08ea3cac");
void unlockDatabase(const char *name, int line) __asm__("FUN_08ea3d14");
void initRelocation(SRelocationStep *step, SMemoryBlock *first, SMemoryBlock *last, int offset)
    __asm__("FUN_08ec56fc");
SMemoryBlock *nextRelocated(SRelocationStep *step) __asm__("FUN_08ec5790");
int openBlock(SMemoryBlock *block) __asm__("FUN_08eae600");
void closeBlock(SMemoryBlock *block) __asm__("FUN_08eae668");
char *relocate(void *address, int offset) __asm__("FUN_08ec5778");
int retrieveRelocated(const SMemoryBlock *manager, int offset) __asm__("FUN_08ec5934");
int relocateTmcMemory(int offset) __asm__("FUN_08ec6448");

int retrieveRelocated(const SMemoryBlock *manager, int offset)
{
    SMemoryChain chain;
    SRelocationStep step;
    if (!manager)
        return -1;
    int status = getChain(manager->m_area, &chain);
    if (status) {
        dbmTrace(&traceNavError, s_managerInvalid, status, 978);
        return status;
    }
    initRelocation(&step, chain.m_first, chain.m_last, offset);
    lockDatabase(s_lockRelocation);
    SMemoryBlock *previous;
    SMemoryBlock *block = nextRelocated(&step);
    if (block) {
        previous = block->m_previous;
        if (previous) {
            dbmTrace(&traceNavError, s_headNotFirst, -1, 993);
            return -1;
        }
    } else {
        dbmTrace(&traceNavError, s_noHead, -1, 1000);
        return -1;
    }
    do {
        openBlock(block);
        if (previous) {
            openBlock(previous);
            previous->m_next = block;
            closeBlock(previous);
        }
        block->m_previous = previous;
        block->m_data = relocate(block->m_data, offset);
        block->m_address = relocate(block->m_address, offset);
        if (block->m_type == TYPE_AREA || block->m_type == TYPE_SUB_AREA) {
            status = retrieveRelocated(block, offset);
            if (status)
                break;
        }
        SMemoryBlock *next = nextRelocated(&step);
        if (next) {
            openBlock(next);
            next->m_previous = block;
            closeBlock(next);
        }
        block->m_next = next;
        closeBlock(block);
        previous = block;
        block = next;
    } while (block);
    unlockDatabase(s_lockRelocation, 1042);
    return status;
}

static inline int isManagerValid(const SMemoryManager *manager)
{
    char *low;
    char *high;
    memoryRange(&low, &high);
    if ((char *)manager < low || (char *)manager > high) {
        dbmTrace(&traceNavError, s_headOutside, -1, 1088, manager);
        return 0;
    }
    if (!manager)
        return 0;
    if (manager->m_next || manager->m_size || manager->m_number != 1) {
        dbmTrace(&traceNavError, s_badHead, -1, 1099, manager, manager->m_next, manager->m_size, manager->m_number);
        return 0;
    }
    return 1;
}

int relocateTmcMemory(int offset)
{
    SMemoryChain chain;
    SMemoryManager *manager = 0;
    int status = 0;
    getChain(1, &chain);
    if (chain.m_first)
        manager = (SMemoryManager *)relocate(chain.m_first->m_address, offset);
    if (isManagerValid(manager) && manager) {
        chain.m_last = (SMemoryBlock *)&manager->m_data;
    } else {
        chain.m_last = 0;
        status = -1;
        dbmTrace(&traceNavError, s_badTail, -1, 1112, chain.m_last);
    }
    setChain(1, chain);
    return status;
}
