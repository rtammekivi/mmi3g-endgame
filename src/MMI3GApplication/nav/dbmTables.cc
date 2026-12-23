/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "dbmMemory.h"

struct STmcPriorityList;

enum { PART_LOCATIONS = 2, PART_POSITIONS = 4, PART_BORDERS = 8, PAGE_SIZE = 2048 };

void lockNdl(const char *name) __asm__("FUN_08ea3cac");
void unlockNdl(const char *name, int line) __asm__("FUN_08ea3d14");
int hasTable(const STmcPriorityList *list, short country, short table, int parts) __asm__("FUN_08eaa124");
SMemoryBlock *getBorderTables() __asm__("FUN_08eaa930");
SMemoryBlock *getPositionTables() __asm__("FUN_08eaa99c");
SMemoryBlock *getLocationTables() __asm__("FUN_08eaaa08");
int initTables(STableMemory *memory) __asm__("FUN_08eaaec0");
void growPageMargins(int size, int offset, int *before, int *after) __asm__("FUN_08eaafe4");
SMemoryBlock *findTableBlock(SMemoryBlock *blocks, short country, short table) __asm__("FUN_08eab046");
int freeUnlistedTables(const STmcPriorityList *list, SMemoryBlock *blocks, int parts) __asm__("FUN_08eab230");
void freeTables(const STmcPriorityList *list, int isComplete) __asm__("FUN_08eab2fc");

extern const char freeTableLock[] __asm__("d_09886358");

extern const char dbmTlpInitHeaderDataText[] __asm__("s_09885bd8");
extern const char helpSearchAndFreeTmcText[] __asm__("s_09885e10");
extern const char helpSearchAndFreeTmcText2[] __asm__("s_09885eb4");
extern const char dbmRemoveDynTmcTablesText[] __asm__("s_09885ef8");
extern const char dbmRemoveDynTmcTablesText2[] __asm__("s_09885fac");
extern const char dbmRemoveDynTmcTablesText3[] __asm__("s_09886060");

int initTables(STableMemory *memory)
{
    if (!memory) {
        navTrace(navInfo, dbmTlpInitHeaderDataText);
        return -1;
    }
    for (int i = 0; i < MAX_TABLES; i++) {
        initMemoryBlock(&memory->m_locations[i], 33, -1, -1);
        initMemoryBlock(&memory->m_positions[i], 34, -1, -1);
        initMemoryBlock(&memory->m_borders[i], 35, -1, -1);
    }
    return 0;
}

void growPageMargins(int size, int offset, int *before, int *after)
{
    int start = 0;
    int rest = 0;
    if (size > 0) {
        start = offset - offset / PAGE_SIZE * PAGE_SIZE;
        int end = offset + size;
        rest = (end - 1) / PAGE_SIZE * PAGE_SIZE + PAGE_SIZE - end;
    }
    if (before && *before < start)
        *before = start;
    if (after && *after < rest)
        *after = rest;
}

SMemoryBlock *findTableBlock(SMemoryBlock *blocks, short country, short table)
{
    if (blocks) {
        for (int i = 0; i < MAX_TABLES; i++) {
            if (blocks[i].m_data && blocks[i].m_id == country && blocks[i].m_part == table)
                return &blocks[i];
        }
    }
    return 0;
}

int freeUnlistedTables(const STmcPriorityList *list, SMemoryBlock *blocks, int parts)
{
    if (!blocks) {
        navTrace(xacTraceChannel, helpSearchAndFreeTmcText, -1, 787);
        return -1;
    }
    for (int i = 0; i < MAX_TABLES; i++) {
        if (blocks[i].m_id != -1 || blocks[i].m_part != -1) {
            if (!hasTable(list, blocks[i].m_id, blocks[i].m_part, parts)) {
                XAC_INFO(helpSearchAndFreeTmcText2, blocks[i].m_id, blocks[i].m_part, parts);
                lockNdl(freeTableLock);
                releaseBlock(&blocks[i]);
                unlockNdl(freeTableLock, 803);
            }
        }
    }
    return 0;
}

void freeTables(const STmcPriorityList *list, int parts)
{
    if (freeUnlistedTables(list, getLocationTables(), parts == -1 ? -1 : PART_LOCATIONS) < 0)
        navTrace(xacTraceChannel, dbmRemoveDynTmcTablesText, -1, 824);
    if (freeUnlistedTables(list, getPositionTables(), parts == -1 ? -1 : PART_POSITIONS) < 0)
        navTrace(xacTraceChannel, dbmRemoveDynTmcTablesText2, -1, 830);
    if (freeUnlistedTables(list, getBorderTables(), parts == -1 ? -1 : PART_BORDERS) < 0)
        navTrace(xacTraceChannel, dbmRemoveDynTmcTablesText3, -1, 836);
}
