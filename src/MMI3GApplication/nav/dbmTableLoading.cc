/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: strlen=0x0804cc08 strnicmp=0x0804c2bc __movstrSI12_i4=0x0804d180 strrchr=0x0804a550 stricmp=0x0804a764 strtol=0x0804a400 strcmp=0x0804bcd4 */
#include "dbmMemory.h"
#include "navLists.h"
#include "tmcPriorityList.h"

struct SFileDirectory {
    int m_data[19];
};

struct STableFileRange {
    int m_offset;
    int m_size;
    int m_parts;
};

struct STableSuffix {
    char m_text[12];
} __attribute__((aligned(4)));

struct STableHeader {
    char m_0[22];
    unsigned char m_language;
};

struct STableManager {
    int m_0[2];
    STmcPriorityList m_list;
    short m_mandatory;
    short m_optional;
};

enum { PART_LOCATIONS = 2, PART_POSITIONS = 4, PART_BORDERS = 8, NAME_LENGTH = 24, GLOBAL_TABLE = 0x800000 };
enum { FILE_HEADER = 28, PAGE_MARGIN = 511, LANGUAGE_LENGTH = 4, TABLE_KIND = 102, MAX_RANGES = 3 };
enum { TABLE_AREA = 1, FIRST_TABLE_MAGIC = 0x12465687, LAST_TABLE_MAGIC = 0x67755665 };

int printText(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");
int openDirectory(SFileDirectory *directory, const char *pattern) __asm__("FUN_08eb17b4");
const char *getNextFile(SFileDirectory *directory) __asm__("FUN_08eb17cc");
int loadFile(SMemoryBlock *block, const char *name) __asm__("FUN_08ec0840");
int distributeBlock(int parts, SMemoryBlock *block, int size, short group, short chunk, short layer) __asm__("FUN_08eb9ec0");
void setTablesLoaded(int state) __asm__("FUN_08eaa744");
const char *getLanguageName(int language, int kind) __asm__("FUN_08f48fbc");
void copyText(char *text, const char *source) __asm__("FUN_08e84684");
bool allocateBlock(int area, int size, SMemoryBlock **block, int options) __asm__("FUN_08ec4040");
void freeTables(const STmcPriorityList *list, int parts) __asm__("FUN_08eab2fc");
int getLoadedParts() __asm__("FUN_08eaa3f4");
void lockNdl(const char *name) __asm__("FUN_08ea3cac");
void unlockNdl(const char *name, int line) __asm__("FUN_08ea3d14");
SMemoryBlock *getBorderTables() __asm__("FUN_08eaa930");
SMemoryBlock *getPositionTables() __asm__("FUN_08eaa99c");
SMemoryBlock *getLocationTables() __asm__("FUN_08eaaa08");
SMemoryBlock *findTableBlock(SMemoryBlock *blocks, short country, short table) __asm__("FUN_08eab046");
int getTableMemorySize() __asm__("FUN_08eaaeac");
int releasePoolBlock(SMemoryBlock *block, int size, short id) __asm__("FUN_08eadd70");
void requestFreeMemory(SMemoryBlock *block, int size, const char *text) __asm__("FUN_08eb4668");
void unlinkArea(SMemoryBlock *block) __asm__("FUN_08eadde8");
void getAreaRange(const SMemoryBlock *block, char **start, char **end) __asm__("FUN_08eade00");
int initArea(char *start, char *end, SMemoryBlock *head, SMemoryBlock *tail, int size, int kind)
    __asm__("FUN_08eade4c");
int initTables(STableMemory *memory) __asm__("FUN_08eaaec0");
extern "C" unsigned int strlen(const char *text);
extern "C" char *strrchr(const char *text, int character);
extern "C" int stricmp(const char *first, const char *second);
extern "C" int strcmp(const char *first, const char *second);
extern "C" long strtol(const char *text, char **end, int base);
extern "C" int strnicmp(const char *first, const char *second, unsigned int size);

void dumpPriorityList(const STmcPriorityList *list, int mandatory, int optional, char *buffer, int size, const char *text)
    __asm__("FUN_08eaa1f4");
int getTableFileRange(const char *name, int part, int *offset, int *size) __asm__("FUN_08ec54d8");
void growPageMargins(int size, int offset, int *before, int *after) __asm__("FUN_08eaafe4");
int getTableParts(short table, short country) __asm__("FUN_08eaae50");
int getFileInfo(const char *name, int disc, char *path, int *size, void *info) __asm__("FUN_08eb2454");
char *loadWholeAreaFile(int area, SMemoryBlock *block, const char *file) __asm__("FUN_08ec3b20");
char *loadAreaFile(int area, SMemoryBlock *block, const char *file, int offset, int size) __asm__("FUN_08ec3ab4");
char *allocateMemoryHigh(int area, SMemoryBlock *memory, int size) __asm__("FUN_08ec41f0");
int compareRanges(const void *left, const void *right) __asm__("FUN_08eaafc0");
void sortEntries(void *entries, unsigned int count, unsigned int size, int (*compare)(const void *, const void *)) __asm__("FUN_09388e40");
int getTableLanguage(const STableHeader *header, char *text) __asm__("FUN_08eaa6a0");
void getTableLanguage(char *language) __asm__("FUN_08e84f00");
const STableHeader *getLoadedTable(unsigned char country, unsigned char table) __asm__("FUN_08ea4518");
int tmcHasTable(int kind, int country, int table) __asm__("FUN_082560f0");
int loadGlobalTables() __asm__("FUN_08eaa770");
int removeTable(const STmcPriorityList *list, int limit, int parts) __asm__("FUN_08eab084");
void requestTableMemory(const char *reason, int size) __asm__("FUN_08eab3d0");
int getTableFile(short table, short country, char *name, int size) __asm__("FUN_08ec53ec");
int loadTable(short table, short country, const char *name, int parts) __asm__("FUN_08eab524");
int loadDynamicTables(const STmcPriorityList *list, int mandatory, int optional) __asm__("FUN_08eaa4d8");
int installTables() __asm__("FUN_08eab914");

extern STableManager tableManager __asm__("d_09d22a00");
extern const CNavTraceChannel navError __asm__("d_09a5be58");
extern const STableSuffix globalSuffix __asm__("s_09885a70");
extern const char removeTableLock[] __asm__("d_0988632c");

extern unsigned int tableIndex __asm__("d_09d229c0");
extern int tableParts __asm__("d_09d229c4");

extern const char startOfTMCPrioListText[] __asm__("s_098852a0");
extern const char entryCcLtnTeilText[] __asm__("s_098852d0");
extern const char mText[] __asm__("s_098852c4");
extern const char oText[] __asm__("s_098852c8");
extern const char emptyText[] __asm__("s_098852cc");
extern const char endOfTMCPrioListText[] __asm__("s_09885300");
extern const char acdbmLoadDynTmcLocationText[] __asm__("s_09885540");
extern const char acdbmLoadDynTmcLocationText2[] __asm__("s_09885574");
extern const char acdbmLoadDynTmcLocationText3[] __asm__("s_09885598");
extern const char acdbmLoadDynTmcLocationText4[] __asm__("s_098855e8");
extern const char acdbmLoadDynTmcLocationText5[] __asm__("s_09885618");
extern const char helpShrinkCfgLanguageStrText[] __asm__("s_09885720");
extern const char acdbmGetLanguageOfLocationText[] __asm__("s_09885668");
extern const char tMCHeaderIllegalLanguageText[] __asm__("s_09885700");
extern const char acdbmLoadGlobalTmcTablesText[] __asm__("s_098857ac");
extern const char globalTltText[] __asm__("s_09885944");
extern const char globalTltText2[] __asm__("s_09885954");
extern const char acdbmLoadGlobalTmcTablesText2[] __asm__("s_09885830");
extern const char distributeGlobalTmcHeaderFailedText[] __asm__("s_098858c0");
extern const char dbmTlpUnloadPartUnknownText[] __asm__("s_09885d54");
extern const char dbmTlpUnloadPartFreeText[] __asm__("s_09885dd8");
extern const char helpRemoveDynTmcTablesText[] __asm__("s_09885c68");
extern const char helpRemoveDynTmcTablesText2[] __asm__("s_09885d14");
extern const char dbmTlpRequestMinimumFreeText[] __asm__("s_09886114");
extern const char noFileinfosForOnDiscText[] __asm__("s_098861c8");
extern const char dbmTlpLoadPartListText[] __asm__("s_098861ec");
extern const char dbmTlpLoadPartListText2[] __asm__("s_0988623c");
extern const char dbmTlpInitManagerInitText[] __asm__("s_098862c8");
extern const char dbmTlpInitManagerTlpText[] __asm__("s_098862ec");
extern const char acdbmInstallTmcLocationTablesText[] __asm__("s_09886254");
extern const char acdbmInstallTmcLocationTablesText2[] __asm__("s_09886288");
extern const char tmcAreaGCText[] __asm__("s_098862bc");

void dumpPriorityList(const STmcPriorityList *list, int mandatory, int optional, char *buffer, int size, const char *text)
{
    if (__builtin_expect(!buffer || !size, 0) || __builtin_expect(!list || !buffer, 0) || !buffer)
        return;
    navTrace(navInfo, startOfTMCPrioListText, text);
    for (int i = 0; i < list->m_count; i++) {
        XAC_INFO(entryCcLtnTeilText, i, list->m_requests[i].m_country, list->m_requests[i].m_table, list->m_requests[i].m_parts,
            i <= mandatory ? mText : i <= optional ? oText : emptyText);
    }
    navTrace(navInfo, endOfTMCPrioListText, text, dbmJobCount(list));
}

inline int hasTableParts(const STmcTableRequest &request, const int &parts)
{
    return parts & request.m_parts;
}

int loadDynamicTables(const STmcPriorityList *list, int mandatory, int optional)
{
    char text[40];
    char name[NAME_LENGTH];
    unsigned int index;
    STmcTableRequest request;
    int parts = PART_LOCATIONS | PART_POSITIONS | PART_BORDERS;
    if (!list) {
        navTrace(navInfo, acdbmLoadDynTmcLocationText);
        return -1;
    }
    int limit = (short)(list->m_count - 1);
    dumpPriorityList(list, mandatory, optional, text, sizeof(text), acdbmLoadDynTmcLocationText2);
    int result = getFirstTable(list, &index, &request);
    while (result >= 0) {
        tableIndex = index;
        if (!hasTableParts(request, parts)) {
            result = getNextTable(list, &index, &request);
            continue;
        }
        result = (short)getTableFile(request.m_table, request.m_country, name, sizeof(name));
        if (result) {
            navTrace(navInfo, acdbmLoadDynTmcLocationText3, request.m_country, request.m_table);
            result = getNextTable(list, &index, &request);
            continue;
        }
        tableParts = parts;
        if (limit < getTablePosition(&index)) {
            navTrace(navInfo, acdbmLoadDynTmcLocationText4);
            result = -1;
        } else {
            result = loadTable(request.m_table, request.m_country, name, request.m_parts & parts);
        }
        if (result >= 0) {
            result = getNextTable(list, &index, &request);
            continue;
        }
        if (getTablePosition(&index) > mandatory && parts != PART_BORDERS) {
            parts = PART_BORDERS;
            if (getTablePosition(&index) > optional)
                limit = (short)(list->m_count - 1);
            else
                limit = optional;
            result = 0;
        }
    }
    if (result && mandatory > getTablePosition(&index)) {
        navTrace(navInfo, acdbmLoadDynTmcLocationText5);
        return -1;
    }
    return 0;
}

inline int trimLanguage(char *text)
{
    if (!text) {
        navTrace(xacTraceChannel, helpShrinkCfgLanguageStrText, -1, 989);
        return 0;
    }
    for (unsigned int i = 0; i < 4; i++) {
        if (text[i] == ' ')
            text[i] = 0;
    }
    return 0;
}

int getTableLanguage(const STableHeader *header, char *text)
{
    if (!header) {
        navTrace(xacTraceChannel, acdbmGetLanguageOfLocationText, -1, 781);
        return -1;
    }
    const char *language = getLanguageName(header->m_language, 1);
    if (!language) {
        navTrace(navInfo, tMCHeaderIllegalLanguageText);
        return -1;
    }
    copyText(text, language);
    return trimLanguage(text);
}

int loadGlobalTables()
{
    SFileDirectory directory;
    char pattern[NAME_LENGTH];
    char name[NAME_LENGTH];
    if (!isXacLoaded) {
        navTrace(xacTraceChannel, acdbmLoadGlobalTmcTablesText, -1, 511);
        return -1;
    }
    for (int pass = 0; pass < 2; pass++) {
        if (pass <= 0)
            printText(pattern, sizeof(pattern), globalTltText, xacHeader->m_name);
        else
            printText(pattern, sizeof(pattern), globalTltText2);
        if (openDirectory(&directory, pattern)) {
            navTrace(xacTraceChannel, acdbmLoadGlobalTmcTablesText2, -1, 531);
            return -1;
        }
        const char *file = getNextFile(&directory);
        if (__builtin_expect(!pass && file, 0))
            printText(name, sizeof(name), globalTltText, xacHeader->m_name);
        while (file) {
            if (pass <= 0 || strnicmp(file, name, strlen(name))) {
                SMemoryBlock *block = &navDatabase->m_transfer;
                if (!loadFile(block, file))
                    return -1;
                int result = distributeBlock(GLOBAL_TABLE, block, 0, -1, -1, -1);
                if (result) {
                    navTrace(xacTraceChannel, distributeGlobalTmcHeaderFailedText, result, 565);
                    return -1;
                }
            }
            file = getNextFile(&directory);
        }
    }
    setTablesLoaded(1);
    return 0;
}


inline int unloadParts(short country, short table, int parts)
{
    int result = -1;
    int rest = parts;
    while (rest) {
        int part;
        SMemoryBlock *block = 0;
        part = 0;
        if ((unsigned int)rest >> 1 & 1) {
            block = findTableBlock(getLocationTables(), country, table);
            part = PART_LOCATIONS;
        } else if ((unsigned int)rest >> 2 & 1) {
            block = findTableBlock(getPositionTables(), country, table);
            part = PART_POSITIONS;
        } else if ((unsigned int)rest >> 3 & 1) {
            block = findTableBlock(getBorderTables(), country, table);
            part = PART_BORDERS;
        } else {
            navTrace(xacTraceChannel, dbmTlpUnloadPartUnknownText, -1, 646);
            rest = 0;
        }
        if (block) {
            XAC_INFO(dbmTlpUnloadPartFreeText, block->m_id, block->m_part, part);
            lockNdl(removeTableLock);
            releaseBlock(block);
            unlockNdl(removeTableLock, 655);
            result = 0;
        }
        rest &= ~part;
    }
    return result;
}

int removeTable(const STmcPriorityList *list, int limit, int parts)
{
    unsigned int index;
    STmcTableRequest request;
    int result = getLastTable(list, &index, &request);
    if (result < 0) {
        XAC_TRACE(helpRemoveDynTmcTablesText, -1, 683, result);
        return -1;
    }
    while (getTablePosition(&index) > limit) {
        if (!unloadParts(request.m_country, request.m_table, parts)) {
            navTrace(navInfo, helpRemoveDynTmcTablesText2, request.m_country, request.m_table, request.m_parts);
            return 0;
        }
        getPreviousTable(list, &index, &request);
    }
    return -1;
}

inline short releaseTables(int count)
{
    int mandatory = tableManager.m_mandatory;
    int optional = tableManager.m_optional;
    int limit = count;
    if (optional >= count)
        limit = optional;
    if (!removeTable(&tableManager.m_list, limit, 6))
        return 0;
    if (count > optional)
        return -1;
    if (!removeTable(&tableManager.m_list, limit, 14))
        return 0;
    if (mandatory < count)
        limit = count;
    else
        limit = mandatory;
    if (!removeTable(&tableManager.m_list, limit, 6))
        return 0;
    if (getLoadedParts() != 8)
        return -1;
    if (!removeTable(&tableManager.m_list, mandatory, 6))
        return 0;
    if (!removeTable(&tableManager.m_list, count, 6))
        return 0;
    return -1;
}

void requestTableMemory(const char *reason, int size)
{
    SMemoryBlock *block;
    unsigned int index;
    if (allocateBlock(1, size, &block, 0))
        return;
    freeTables(&tableManager.m_list, -1);
    if (allocateBlock(1, size, &block, 0))
        return;
    freeTables(&tableManager.m_list, 0);
    if (allocateBlock(1, size, &block, 0))
        return;
    initTableIndex(&index);
    int state = 0;
    int count = getTablePosition(&index);
    if (count < 0) {
        XAC_TRACE(dbmTlpRequestMinimumFreeText, -1, 885, count);
        return;
    }
    while (!allocateBlock(1, size, &block, 0)) {
        if (state < 0)
            break;
        state = releaseTables(count);
    }
}

int loadTable(short table, short country, const char *name, int parts)
{
    STableFileRange ranges[MAX_RANGES];
    char path[20];
    int before;
    int after;
    int fileSize;
    int result = 0;
    int count = 0;
    int total;
    int i;
    before = 0;
    after = 0;
    parts &= ~getTableParts(table, country);
    if (!parts)
        return 0;
    total = 0;
    if (NAV_BIT(parts, 3)) {
        ranges[count].m_parts = PART_BORDERS;
        int size = getTableFileRange(name, PART_BORDERS, &ranges[count].m_offset, &ranges[count].m_size);
        if (size > 0) {
            total += size;
            growPageMargins(size, ranges[count].m_offset, &before, &after);
            count++;
        }
    }
    if (NAV_BIT(parts, 1)) {
        ranges[count].m_parts = PART_LOCATIONS;
        int size = getTableFileRange(name, PART_LOCATIONS, &ranges[count].m_offset, &ranges[count].m_size);
        if (size > 0) {
            total += size;
            growPageMargins(size, ranges[count].m_offset, &before, &after);
            count++;
        }
    }
    if (NAV_BIT(parts, 2)) {
        ranges[count].m_parts = PART_POSITIONS;
        int size = getTableFileRange(name, PART_POSITIONS, &ranges[count].m_offset, &ranges[count].m_size);
        if (size > 0) {
            total += size;
            growPageMargins(size, ranges[count].m_offset, &before, &after);
            count++;
        }
    }
    if (__builtin_expect(!count || !total, 1)) {
        if (!(parts & (PART_LOCATIONS | PART_POSITIONS)))
            return 0;
        if (NAV_BIT(parts, 2) && NAV_BIT(getTableParts(table, country), 1)) {
            fileSize = 0;
            result = (short)getFileInfo(name, 1, path, &fileSize, 0);
            if (result) {
                navTrace(navError, noFileinfosForOnDiscText, name, 1);
                return 0;
            }
            SMemoryBlock *block = findTableBlock(getLocationTables(), country, table);
            if (block->m_size >= fileSize - FILE_HEADER) {
                navTrace(navInfo, dbmTlpLoadPartListText, name, getTableParts(table, country));
                return 0;
            }
        }
        dropChecksum(&navDatabase->m_3808);
        if (!loadWholeAreaFile(TABLE_AREA, &navDatabase->m_transfer, name)) {
            restoreChecksum(&navDatabase->m_3808);
            return -1;
        }
        result = distributeBlock(GLOBAL_TABLE, &navDatabase->m_transfer, 0, -1, -1, -1);
        unlinkBlock(&navDatabase->m_transfer);
        restoreChecksum(&navDatabase->m_3808);
        return result;
    }
    dropChecksum(&navDatabase->m_3808);
    total += before + after;
    total += PAGE_MARGIN;
    if (!allocateMemoryHigh(TABLE_AREA, &navDatabase->m_transfer, total)) {
        requestTableMemory(dbmTlpLoadPartListText2, total);
        if (!allocateMemoryHigh(TABLE_AREA, &navDatabase->m_transfer, total)) {
            restoreChecksum(&navDatabase->m_3808);
            return -1;
        }
    }
    unlinkBlock(&navDatabase->m_transfer);
    sortEntries(ranges, count, sizeof(STableFileRange), compareRanges);
    for (i = count - 2; i >= 0; i--) {
        if (ranges[i].m_offset + ranges[i].m_size == ranges[i + 1].m_offset) {
            ranges[i].m_parts |= ranges[i + 1].m_parts;
            ranges[i].m_size += ranges[i + 1].m_size;
            count--;
            for (int j = i + 1; j < count; j++)
                ranges[j] = ranges[j + 1];
        }
    }
    for (i = 0; __builtin_expect(result >= 0 && i < count, 1); i++) {
        const char *data = loadAreaFile(TABLE_AREA, &navDatabase->m_transfer, name, ranges[i].m_offset, ranges[i].m_size);
        if (data) {
            int size = data - navDatabase->m_transfer.m_memory;
            dropChecksum(&navDatabase->m_3808);
            result = distributeBlock(GLOBAL_TABLE, &navDatabase->m_transfer, size, -1, -1, -1);
            restoreChecksum(&navDatabase->m_3808);
        } else {
            result = -1;
        }
    }
    unlinkBlock(&navDatabase->m_transfer);
    restoreChecksum(&navDatabase->m_3808);
    return result;
}

inline void initTableManager(STableMemory *memory, char *const &start, char *const &end, SMemoryBlock *block,
    SMemoryBlock *head)
{
    navTrace(navInfo, dbmTlpInitManagerInitText);
    if (!memory) {
        navTrace(navInfo, dbmTlpInitManagerTlpText);
        return;
    }
    SMemoryArea area;
    memory->m_version = 1;
    area.m_block = block;
    area.m_first = head;
    area.m_last = &memory->m_tail;
    initArea(start, end, head, area.m_last, sizeof(STableMemory), 1);
    disableMemoryBlock(area.m_last);
    initTables(memory);
    resetData(area.m_first);
    memory->m_firstMagic = FIRST_TABLE_MAGIC;
    memory->m_lastMagic = LAST_TABLE_MAGIC;
    setMemoryArea(TABLE_AREA, area);
}

int installTables()
{
    SMemoryArea area;
    char *start;
    char *end;
    getMemoryArea(TABLE_AREA, &area);
    if (area.m_block && area.m_block->m_memory && area.m_first && area.m_last) {
        navTrace(navInfo, acdbmInstallTmcLocationTablesText);
        return 0;
    }
    navTrace(navInfo, acdbmInstallTmcLocationTablesText2);
    SMemoryBlock *block = &navDatabase->m_3828;
    SMemoryBlock *head = &navDatabase->m_3808;
    char *memory = navDatabase->m_3808.m_memory;
    releasePoolBlock(block, getTableMemorySize(), 1);
    requestFreeMemory(block, -1, tmcAreaGCText);
    unlinkArea(block);
    getAreaRange(block, &start, &end);
    if (memory != start)
        memory = start;
    initTableManager((STableMemory *)memory, start, end, block, head);
    return 0;
}
