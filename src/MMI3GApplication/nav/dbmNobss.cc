/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "dbmMemory.h"

struct SBlockIterator {
    short m_kind;
    short m_index;
    short m_4[3];
    SMemoryBlock *m_first;
    SMemoryBlock *m_block;
    SMemoryBlock *m_last;
};

int navSharedMemory(int id, char **base, unsigned int *size) __asm__("FUN_08e82a30");
void getNobssArea(char **start, char **end) __asm__("FUN_08ebde60");
int checkRelocation(char *head, int *relocation) __asm__("FUN_08ebdf04");
int checkMagic(const int *data) __asm__("FUN_08ebdfe4");
void freeTemporaryMemory(SMemoryBlock *block) __asm__("FUN_08ebe3d0");
int getFreeMemory(int *total) __asm__("FUN_08ebe7b4");
void initGlobalArea() __asm__("FUN_08eaba88");
void initMemoryManager() __asm__("FUN_08ebe030");
int navSleep(int milliseconds) __asm__("FUN_08e880d8");
int relocateTmcMemory(int offset) __asm__("FUN_08ec6448");
int relocateDatabase(SNavDatabase *database, int offset) __asm__("FUN_08ec60c8");
int relocateMemoryBlocks(SNavDatabase *database, int offset) __asm__("FUN_08ec5a94");
int checkRelocatedDatabase(SNavDatabase *database) __asm__("FUN_08ec5820");
void lockNdl(const char *name) __asm__("FUN_08ea3cac");
void unlockNdl(const char *name, int line) __asm__("FUN_08ea3d14");
int initArea(char *start, char *end, SMemoryBlock *head, SMemoryBlock *tail, int offset, int part) __asm__("FUN_08eade4c");
void initDatabase() __asm__("FUN_08ec0b44");
void signalInvalidArea() __asm__("FUN_08ec2084");
void initBlockIterator(SBlockIterator *iterator, int kind, SMemoryBlock *first, SMemoryBlock *last) __asm__("FUN_08ec7ae8");
SMemoryBlock *getNextBlock(SBlockIterator *iterator) __asm__("FUN_08ec7b68");
int checkMemoryBlock(const SMemoryBlock *block) __asm__("FUN_08eae764");
int getTraceLevel(int kind) __asm__("FUN_08e854cc");
void clearDatabaseMemory() __asm__("FUN_08ebe370");
void reportFatalError(const char *text) __asm__("FUN_08e8b9ec");
int loadDatabaseHeader() __asm__("FUN_08ec684c");
int checkMemory(int isFinal, int mode) __asm__("FUN_08ebe448");

enum { FIRST_MAGIC = 0x12435687, LAST_MAGIC = 0x67765665, MAGIC_DISTANCE = 0x8bd8, NOBSS_DATABASE = 2, DATABASE_SIZE = MAGIC_DISTANCE + 4 };

struct SNavCoreConfig {
    char m_isCheckDisabled;
};

enum { REPAIR_MEMORY = 1, REPORT_MEMORY = 2, TRACE_MEMORY = 6 };

struct SDatabaseMagic {
    int m_first;
    char m_4[MAGIC_DISTANCE - 4];
    int m_last;
};

extern const SNavCoreConfig *const navCoreConfig __asm__("d_09874968");
extern const CNavTraceChannel navError __asm__("d_09a5be58");
extern const char initLock[] __asm__("d_09894318");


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
extern const char initNobssMemoryManagerNobssText[] __asm__("s_09893b2c");
extern const char initNobssMemoryManagerRelocationText[] __asm__("s_09893b68");
extern const char initNobssMemoryManagerInitText[] __asm__("s_09893b98");
extern const char checkMemoryCFGNAVCOREDBMText[] __asm__("s_09893cf8");
extern const char checkMemoryCFGNAVCOREDBMText2[] __asm__("s_09893d44");
extern const char checkMemoryIsDisabledText[] __asm__("s_09893d94");
extern const char dbmDataInvalidExpectedText[] __asm__("s_09893db0");
extern const char dbmDataNotCorrectInitializedText[] __asm__("s_09893e3c");
extern const char memblockNotInNobssText[] __asm__("s_09893ec0");
extern const char memblockNotAlignedText[] __asm__("s_098941c8");
extern const char memoryNULLText[] __asm__("s_09894058");
extern const char memoryNULLText2[] __asm__("s_098940c4");
extern const char memoryOutOfOrderText[] __asm__("s_09893f3c");
extern const char memoryOutOfOrderText2[] __asm__("s_09893fb0");
extern const char dataOutOfBoundaryText[] __asm__("s_09893fc4");
extern const char dataOutOfBoundaryText2[] __asm__("s_09894040");
extern const char dataNotAlignedText[] __asm__("s_098940d0");
extern const char crcTestFailedText[] __asm__("s_09894148");
extern const char crcTestFailedText2[] __asm__("s_098941b8");
extern const char acdbmCheckMemoryFailedText[] __asm__("s_09894244");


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
    area.m_block = &navDatabase->m_3828;
    area.m_first = &navDatabase->m_3808;
    if (area.m_first && area.m_first->m_memory)
        area.m_last = (SMemoryBlock *)(area.m_first->m_memory + 12);
    else
        area.m_last = 0;
    setMemoryArea(1, area);
}

inline void setArea(unsigned int id, const SMemoryArea &area)
{
    setMemoryArea(id, area);
}

void initMemoryManager()
{
    SMemoryArea area;
    char *start = 0;
    char *end = 0;
    int relocation;
    do {
        getNobssArea(&start, &end);
        navTrace(navInfo, initNobssMemoryManagerNobssText, start, end);
        if (!start || !end) {
            navTrace(navError, initNobssMemoryManagerNobssText, start, end);
            navSleep(100);
        }
    } while (!start || !end);
    if ((char *)navDatabase != start)
        navDatabase = (SNavDatabase *)start;
    area.m_block = 0;
    area.m_first = &navDatabase->m_memory.m_head;
    area.m_last = &navDatabase->m_memory.m_tail;
    setArea(0, area);
    initGlobalArea();
    int isRelocated = checkRelocation((char *)navDatabase, &relocation);
    int isValid = checkMagic((const int *)navDatabase);
    if (__builtin_expect(isValid > 0 && isRelocated > 0, 1) && !navCoreConfig->m_isCheckDisabled) {
        if (!relocation)
            return;
        navTrace(navInfo, initNobssMemoryManagerRelocationText, relocation);
        if (!relocateTmcMemory(relocation) && !relocateDatabase(navDatabase, relocation)
            && !relocateMemoryBlocks(navDatabase, relocation) && !checkRelocatedDatabase(navDatabase))
            return;
    }
    navTrace(navInfo, initNobssMemoryManagerInitText);
    lockNdl(initLock);
    getNobssArea(&start, &end);
    navDatabase->m_0[1] = 1;
    initArea(start, end, &navDatabase->m_memory.m_head, &navDatabase->m_memory.m_tail, DATABASE_SIZE, 0);
    area.m_block = 0;
    area.m_first = &navDatabase->m_memory.m_head;
    area.m_last = &navDatabase->m_memory.m_tail;
    setArea(0, area);
    initMemoryBlock(&navDatabase->m_restart, 8);
    initMemoryBlock(&navDatabase->m_37e8, 9);
    for (short i = 0; i < MAX_RESOURCES; i++)
        initMemoryBlock((SMemoryBlock *)&navDatabase->m_resources[i], 41);
    initMemoryBlock(&navDatabase->m_poi.m_index, 42);
    initMemoryBlock(&navDatabase->m_poi.m_block, 43);
    initMemoryBlock(&navDatabase->m_3808, 0, 0, 1);
    initMemoryBlock(&navDatabase->m_3828, 5, 1);
    area.m_block = 0;
    area.m_first = 0;
    area.m_last = 0;
    setArea(1, area);
    initMemoryBlock(&navDatabase->m_3868, 6, 1, 0);
    initMemoryBlock(&navDatabase->m_3888, 6, 2, 0);
    initMemoryBlock(&navDatabase->m_38a8, 6, 3, 0);
    initMemoryBlock(&navDatabase->m_transfer, 6, 4, 0);
    initMemoryBlock(&navDatabase->m_mount, 6, 5, 0);
    initMemoryBlock(&navDatabase->m_38c8, 6, 6, 0);
    initMemoryBlock(&navDatabase->m_fallback, 7, 0, 0);
    disableMemoryBlock(&navDatabase->m_fallback);
    disableMemoryBlock(&navDatabase->m_memory.m_head);
    disableMemoryBlock(&navDatabase->m_memory.m_tail);
    initDatabase();
    ((SDatabaseMagic *)navDatabase)->m_first = FIRST_MAGIC;
    ((SDatabaseMagic *)navDatabase)->m_last = LAST_MAGIC;
    unlockNdl(initLock, 727);
    signalInvalidArea();
}

int checkMemory(int isFinal, int mode)
{
    SBlockIterator iterator;
    char *start;
    char *end;
    int result;
    if (navCoreConfig->m_isCheckDisabled) {
        if (isFinal != 0 || mode != 0) {
            navTrace(navInfo, checkMemoryCFGNAVCOREDBMText, isFinal, mode);
            result = -1;
            goto failed;
        }
        navTrace(navInfo, checkMemoryCFGNAVCOREDBMText2, isFinal, mode);
        return 0;
    }
    if (!mode && getTraceLevel(TRACE_MEMORY) <= 1) {
        navTrace(navInfo, checkMemoryIsDisabledText);
        return 0;
    }
    if (isFinal)
        navCoreLock();
    getNobssArea(&start, &end);
    if ((char *)navDatabase != start) {
        result = -1;
        XAC_TRACE(dbmDataInvalidExpectedText, -1, 858, navDatabase, start);
        goto failed;
    }
    if (((SDatabaseMagic *)navDatabase)->m_first != FIRST_MAGIC || ((SDatabaseMagic *)navDatabase)->m_last != LAST_MAGIC
        || navDatabase->m_memory.m_head.m_data != (char *)navDatabase || navDatabase->m_memory.m_tail.m_data != end) {
        result = -2;
        navTrace(xacTraceChannel, dbmDataNotCorrectInitializedText, -2, 868);
        goto failed;
    }
    {
        const char *previous = navDatabase->m_memory.m_head.m_data;
        SMemoryBlock *block;
        initBlockIterator(&iterator, 2, &navDatabase->m_memory.m_head, &navDatabase->m_memory.m_tail);
        while ((block = getNextBlock(&iterator)) != 0) {
            if ((char *)block < navDatabase->m_memory.m_head.m_data || (char *)block > navDatabase->m_memory.m_tail.m_data) {
                result = -5;
                XAC_TRACE(memblockNotInNobssText, -5, 962, block);
                goto failed;
            }
            if ((int)block & 3) {
                result = -6;
                XAC_TRACE(memblockNotAlignedText, -6, 969, block);
                goto failed;
            }
            if (!block->m_memory) {
                result = -4;
                navTrace(xacTraceChannel, memoryNULLText, -1, 977);
                dumpMemoryBlock(memoryNULLText2, block);
                goto failed;
            }
            if (block->m_memory < previous || block->m_size < 0
                || block->m_memory + block->m_size > navDatabase->m_memory.m_tail.m_data) {
                result = -4;
                navTrace(xacTraceChannel, memoryOutOfOrderText, -1, 984);
                dumpMemoryBlock(memoryOutOfOrderText2, block);
                goto failed;
            }
            if (block->m_data) {
                if (block->m_data < block->m_memory || block->m_data > block->m_memory + block->m_size) {
                    result = -7;
                    XAC_TRACE(dataOutOfBoundaryText, -1, 993, block->m_data);
                    dumpMemoryBlock(dataOutOfBoundaryText2, block);
                    goto failed;
                }
                if ((int)block->m_data & 3) {
                    result = -8;
                    XAC_TRACE(dataNotAlignedText, -1, 1001, block->m_data);
                    dumpMemoryBlock(dataOutOfBoundaryText2, block);
                    goto failed;
                }
            }
            int error = checkMemoryBlock(block);
            if (error) {
                result = -4;
                navTrace(xacTraceChannel, crcTestFailedText, error, 1010);
                dumpMemoryBlock(crcTestFailedText2, block);
                goto failed;
            }
            previous = block->m_memory + block->m_size;
        }
    }
    if (isFinal) {
        freeTemporaryMemory(&navDatabase->m_transfer);
        freeTemporaryMemory(&navDatabase->m_3868);
        freeTemporaryMemory(&navDatabase->m_3888);
        freeTemporaryMemory(&navDatabase->m_38a8);
        freeTemporaryMemory(&navDatabase->m_mount);
        navCoreUnlock();
    }
    return 0;
failed:
    if (mode == REPAIR_MEMORY) {
        clearDatabaseMemory();
        initMemoryManager();
    } else if (mode == REPORT_MEMORY) {
        reportFatalError(acdbmCheckMemoryFailedText);
    }
    if (isFinal)
        navCoreUnlock();
    if (__builtin_expect(mode == REPAIR_MEMORY && !isFinal, 0))
        loadDatabaseHeader();
    return result;
}
