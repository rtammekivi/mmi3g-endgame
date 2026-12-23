/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
#include "dbmMemory.h"

struct SMemoryKind {
    int m_0[2];
    const char *m_name;
};

struct STraceLine {
    int m_length;
    const CNavTraceChannel *m_channel;
    char m_text[128];
};

enum { AREA_CURSOR_LIMIT = 100, SPARE_LENGTH = 5, LAST_KIND = 55 };

int navTraceEnabled(const CNavTraceChannel &channel) __asm__("FUN_08e8319c");
int formatList(char *text, int size, const char *format, __builtin_va_list list) __asm__("FUN_08e857c8");
void navTraceList(const CNavTraceChannel &channel, const char *format, __builtin_va_list list) __asm__("FUN_08e82f00");
void flushLine(STraceLine *line) __asm__("FUN_08eae9d8");
void printLine(STraceLine *line, const char *format, ...) __asm__("FUN_08eaea04");
SMemoryBlock *getFirstBlock(SMemoryCursor *cursor, SMemoryBlock *first, SMemoryBlock *last, int limit)
    __asm__("FUN_08eadf18");
SMemoryBlock *getNextBlock(SMemoryCursor *cursor) __asm__("FUN_08eadf58");
int checkAreaBlocks(const SMemoryBlock *block) __asm__("FUN_08eae104");
int checkMemoryBlock(const SMemoryBlock *block) __asm__("FUN_08eae764");

extern const SMemoryKind memoryKinds[] __asm__("d_0989cb30");

extern const char dbmMmpPreCheckMemblkText[] __asm__("s_09887e6c");
extern const char dbmMmpPreCheckMemblkText2[] __asm__("s_09887eb4");
extern const char memblockNotInAreaText[] __asm__("s_09887cf0");
extern const char memblockNotAlignedText[] __asm__("s_09887f40");
extern const char memoryNULLText[] __asm__("s_09887fbc");
extern const char memoryNULLText2[] __asm__("s_09888028");
extern const char memoryOutOfAreaText[] __asm__("s_09888034");
extern const char memoryOutOfAreaText2[] __asm__("s_098880a8");
extern const char dataOutOfBoundaryText[] __asm__("s_098880bc");
extern const char dataOutOfBoundaryText2[] __asm__("s_09888138");
extern const char dataNotAlignedText[] __asm__("s_09888150");
extern const char dbmMmpVerifyMemblkPrecheckText[] __asm__("s_098881c8");
extern const char memblkVerifyCrcMemPtrText[] __asm__("s_09888808");
extern const char illegalTypeText[] __asm__("s_09888fa4");
extern const char qPlatformMostdevCollectNavsubsystemText[] __asm__("s_09888f20");
extern const char emptyText[] __asm__("s_09888f74");
extern const char noMemblkText[] __asm__("s_09888f7c");
extern const char workText[] __asm__("s_09888f8c");
extern const char extText[] __asm__("s_09888f94");
extern const char normText[] __asm__("s_09888f9c");
extern const char sizeDataCrcTypText[] __asm__("s_09888fb4");
extern const char unusedTypText[] __asm__("s_09888ff4");
extern const char emptyText2[] __asm__("s_09889010");

inline int checkBlock(const SMemoryBlock *first, const SMemoryBlock *last, const SMemoryBlock *block)
{
    int result;
    if (__builtin_expect(!first || !last, 0)) {
        navTrace(navInfo, dbmMmpPreCheckMemblkText, first, last);
        return -1;
    }
    if (!block) {
        result = -2;
        navTrace(xacTraceChannel, dbmMmpPreCheckMemblkText2, -1, 552);
    } else if (((const char *)block < first->m_data || (const char *)block > last->m_data) && block != first) {
        result = -5;
        XAC_TRACE(memblockNotInAreaText, -5, 557, block);
    } else if ((int)block & 3) {
        result = -6;
        XAC_TRACE(memblockNotAlignedText, -6, 562, block);
    } else if (!block->m_memory) {
        result = -4;
        navTrace(xacTraceChannel, memoryNULLText, -1, 568);
        dumpMemoryBlock(memoryNULLText2, block);
    } else if (block->m_memory < first->m_data || block->m_size < 0
        || block->m_memory + block->m_size > last->m_data) {
        result = -4;
        navTrace(xacTraceChannel, memoryOutOfAreaText, -1, 574);
        dumpMemoryBlock(memoryOutOfAreaText2, block);
    } else if (!block->m_data) {
        result = 0;
    } else if (block->m_data < block->m_memory || block->m_data > block->m_memory + block->m_size) {
        result = -7;
        XAC_TRACE(dataOutOfBoundaryText, -1, 582, block->m_data);
        dumpMemoryBlock(dataOutOfBoundaryText2, block);
    } else if ((int)block->m_data & 3) {
        result = -8;
        XAC_TRACE(dataNotAlignedText, -1, 589, block->m_data);
        dumpMemoryBlock(dataOutOfBoundaryText2, block);
    } else {
        result = 0;
    }
    return result;
}

inline short verifyBlock(const SMemoryBlock *first, const SMemoryBlock *last, const SMemoryBlock *block)
{
    short result = checkBlock(first, last, block);
    if (result) {
        XAC_TRACE(dbmMmpVerifyMemblkPrecheckText, -1, 493, result);
    } else {
        const char *memory = block->m_memory;
        if (memory && *(const int *)&block->m_state != 0x10003) {
            if (block->m_state)
                result = -1;
            else if (block->m_checksum != calcChecksum(0, memory, roundMemorySize(block->m_size)))
                result = -2;
        }
    }
    return result;
}

int checkAreaBlocks(const SMemoryBlock *block)
{
    SMemoryArea area;
    SMemoryCursor cursor;
    if (!block)
        return -1;
    unsigned int id = block->m_id;
    if (id - 1 > 1)
        return -2;
    getMemoryArea(id, &area);
    if (block != area.m_block)
        return -1;
    if (block != area.m_block || block->m_memory != area.m_first->m_memory || block->m_memory + block->m_size != area.m_last->m_memory)
        return -1;
    const SMemoryBlock *current = getFirstBlock(&cursor, area.m_first, area.m_last, AREA_CURSOR_LIMIT);
    int result;
    do {
        result = verifyBlock(area.m_first, area.m_last, current);
        if (result)
            break;
        current = getNextBlock(&cursor);
    } while (area.m_last != current);
    return result;
}

inline int checkDisabled(const SMemoryBlock *block)
{
    int result = -13;
    if (block->m_kind == 0) {
        if (block->m_id == 0 && block->m_part == 0)
            result = 0;
        else if (block->m_id == 1 && block->m_part >= 0 && block->m_part <= 1)
            result = 0;
    } else if (block->m_kind == 7 && block->m_id == 0) {
        result = 0;
    } else if (block->m_kind == 2 || block->m_kind == 3) {
        result = 0;
    } else if (block->m_kind == 4 || block->m_kind == 5) {
        result = checkAreaBlocks(block);
    } else {
        result = -1;
    }
    return result;
}

int checkMemoryBlock(const SMemoryBlock *block)
{
    if (!block) {
        navTrace(xacTraceChannel, memblkVerifyCrcMemPtrText, -1, 409);
        return -2;
    }
    const char *memory = block->m_memory;
    if (!memory)
        return 0;
    if (block->m_state == MEMORY_DISABLED)
        return checkDisabled(block);
    if (block->m_state)
        return -1;
    if (block->m_checksum != calcChecksum(0, memory, roundMemorySize(block->m_size)))
        return -2;
    return 0;
}

void printLine(STraceLine *line, const char *format, ...)
{
    __builtin_va_list list;
    int space = sizeof(line->m_text) - line->m_length;
    if (space <= SPARE_LENGTH) {
        flushLine(line);
        space = sizeof(line->m_text);
    }
    __builtin_stdarg_start(list, format);
    int length = formatList(line->m_text + line->m_length, space, format, list);
    if (length < 0) {
        flushLine(line);
        __builtin_stdarg_start(list, format);
        navTraceList(*line->m_channel, format, list);
    } else {
        line->m_length += length;
    }
}

inline const char *getKindName(const SMemoryBlock *block)
{
    return block->m_kind <= LAST_KIND ? memoryKinds[block->m_kind].m_name : illegalTypeText;
}

void dumpMemoryBlock(const char *text, const SMemoryBlock *block)
{
    STraceLine line;
    line.m_length = 0;
    line.m_channel = &navInfo;
    if (!navTraceEnabled(navInfo))
        return;
    if (!text)
        navAssert(0, qPlatformMostdevCollectNavsubsystemText, 1062);
    printLine(&line, emptyText, text);
    if (!block) {
        printLine(&line, noMemblkText);
    } else {
        if (block->m_data || block->m_memory) {
            if (!block->m_data)
                printLine(&line, workText);
            else if (!block->m_memory)
                printLine(&line, extText);
            else
                printLine(&line, normText);
            printLine(&line, sizeDataCrcTypText, block->m_memory, block->m_memory + block->m_size, block->m_size,
                block->m_data, block->m_state, block->m_checksum, block->m_kind, getKindName(block),
                block->m_id, block->m_part);
        } else {
            printLine(&line, unusedTypText, block->m_kind, getKindName(block), block->m_id, block->m_part);
        }
        printLine(&line, emptyText2);
    }
    flushLine(&line);
}
