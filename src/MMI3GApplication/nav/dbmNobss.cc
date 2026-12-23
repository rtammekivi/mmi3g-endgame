/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "dbmMemory.h"

int navSharedMemory(int id, char **base, unsigned int *size) __asm__("FUN_08e82a30");
void getNobssArea(char **start, char **end) __asm__("FUN_08ebde60");
int checkRelocation(char *head, int *relocation) __asm__("FUN_08ebdf04");
int checkMagic(const int *data) __asm__("FUN_08ebdfe4");
void freeTemporaryMemory(SMemoryBlock *block) __asm__("FUN_08ebe3d0");
int getFreeMemory(int *total) __asm__("FUN_08ebe7b4");
void initGlobalArea() __asm__("FUN_08eaba88");

enum { FIRST_MAGIC = 0x12435687, LAST_MAGIC = 0x67765665, MAGIC_DISTANCE = 0x8bd8, NOBSS_DATABASE = 2 };

extern const char dbmGetDbmNobssAreaText[] __asm__("s_098937b4");
extern const char sysNobssGetAreaDBMText[] __asm__("s_09893844");
extern const char dbmNobssCheckRelocationDbmText[] __asm__("s_098938c4");
extern const char dbmNobssCheckRelocationNULLText[] __asm__("s_09893970");
extern const char dbmNobssCheckRelocationHeadText[] __asm__("s_09893a04");
extern const char dbmNobssCheckRelocationRelocationText[] __asm__("s_09893a38");
extern const char dbmNobssCheckRelocationRelocationText2[] __asm__("s_09893a68");
extern const char dbmNobssCheckMagicMAGICText[] __asm__("s_09893ab4");
extern const char freeTempMemoryMemPtrText[] __asm__("s_09893be4");
extern const char inFreeTempMemoryText[] __asm__("s_09893c68");
extern const char failingFreeTempMemoryText[] __asm__("s_09893c7c");
extern const char coresizeText[] __asm__("s_09894264");


void getNobssArea(char **start, char **end)
{
    if (__builtin_expect(!start || !end, 0)) {
        navTrace(xacTraceChannel, dbmGetDbmNobssAreaText, -1, 480);
        return;
    }
    unsigned int size;
    if (navSharedMemory(NOBSS_DATABASE, start, &size) < 0) {
        *start = 0;
        *end = 0;
        navTrace(xacTraceChannel, sysNobssGetAreaDBMText, -1, 487);
        return;
    }
    *end = *start + size;
}

int checkRelocation(char *head, int *relocation)
{
    char *start;
    char *end;
    int result;
    getNobssArea(&start, &end);
    if (head != start) {
        result = -1;
        XAC_TRACE(dbmNobssCheckRelocationDbmText, -1, 1208, head, start);
    } else if (!head) {
        result = -1;
        navTrace(xacTraceChannel, dbmNobssCheckRelocationNULLText, -1, 1213);
    } else {
        const SMemoryChain *memory = &navDatabase->m_memory;
        if (!memory->m_head.m_data || !memory->m_tail.m_data) {
            navTrace(navInfo, dbmNobssCheckRelocationHeadText, memory->m_head.m_data, memory->m_tail.m_data);
            result = 0;
        } else {
            int first = head - memory->m_head.m_data;
            int last = end - memory->m_tail.m_data;
            if (first == last) {
                result = 1;
                if (relocation) {
                    navTrace(navInfo, dbmNobssCheckRelocationRelocationText, last);
                    *relocation = last;
                }
            } else {
                navTrace(navInfo, dbmNobssCheckRelocationRelocationText2, first, last);
                result = 0;
            }
        }
    }
    return result;
}

int checkMagic(const int *data)
{
    if (!data)
        return -1;
    if (data[0] == FIRST_MAGIC && data[MAGIC_DISTANCE / 4] == LAST_MAGIC)
        return 1;
    navTrace(navInfo, dbmNobssCheckMagicMAGICText);
    return 0;
}

void freeTemporaryMemory(SMemoryBlock *block)
{
    if (!block) {
        navTrace(xacTraceChannel, freeTempMemoryMemPtrText, -1, 767);
        return;
    }
    if (block->m_memory) {
        dumpMemoryBlock(inFreeTempMemoryText, block);
        int result = releaseBlock(block);
        if (result)
            navTrace(xacTraceChannel, failingFreeTempMemoryText, result, 776);
    }
}

int getFreeMemory(int *total)
{
    int sum = 0;
    int largest = 0;
    short count = 0;
    const SMemoryBlock *block = &navDatabase->m_memory.m_head;
    while (block) {
        const SMemoryBlock *next = block->m_next;
        if (!next)
            break;
        int size = next->m_memory - (block->m_memory + roundMemorySize(block->m_size));
        if (size > 0) {
            count++;
            sum += size;
            if (size > largest)
                largest = size;
        }
        block = next;
    }
    do {
        navTrace(*(const CNavTraceChannel *)0, coresizeText, largest, sum, count);
    } while (0);
    if (total)
        *total = sum;
    return largest;
}

void initGlobalArea()
{
    SMemoryArea area;
    area.m_size = (int)&navDatabase->m_3828;
    area.m_first = &navDatabase->m_3808;
    if (area.m_first && area.m_first->m_memory)
        area.m_last = (SMemoryBlock *)(area.m_first->m_memory + 12);
    else
        area.m_last = 0;
    setMemoryArea(1, area);
}
