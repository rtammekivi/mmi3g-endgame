/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: memmove=0x0804929c memcmp=0x0804b44c */
#include "dbmMemory.h"

struct SMemoryKind {
    int (*m_move)(SMemoryBlock *block);
    int (*m_release)(SMemoryBlock *block);
    const char *m_name;
};

int traceLevel(int module) __asm__("FUN_08e854cc");
void dumpMemory(int a, int b, int c, const void *data, int size) __asm__("FUN_093881a0");
void copyMemory(char *target, const char *source, int size) __asm__("FUN_08eba08c");
int updateAreaChecksum(SMemoryBlock *block) __asm__("FUN_08eae064");
int moveMemory(SMemoryBlock *block, char *target) __asm__("FUN_08eaec54");
void separateHead(SMemoryBlock *block, SMemoryBlock *head, int offset, int size) __asm__("FUN_08eaed40");
int autoMove(SMemoryBlock *block) __asm__("FUN_08eaef30");
extern "C" void *memmove(void *target, const void *source, unsigned int size);
extern "C" int memcmp(const void *left, const void *right, unsigned int size);

extern const SMemoryKind memoryKinds[] __asm__("d_0989cb30");

extern const char memNULLText[] __asm__("s_09889014");
extern const char moveMemoryFromToCalledText[] __asm__("s_09889080");
extern const char moveMemoryText[] __asm__("s_0988910c");
extern const char dataNotInBlockText[] __asm__("s_09889118");
extern const char memblkSeparateHeadSourcePtrText[] __asm__("s_0988918c");
extern const char notLongAlignedOffsetSizeText[] __asm__("s_09889218");
extern const char teilIstNichtImAusschnittText[] __asm__("s_098892a4");
extern const char separateHeadDatenSchonDaText[] __asm__("s_09889348");
extern const char datenSchonDaText[] __asm__("s_09889368");
extern const char alteDatenSindFalschText[] __asm__("s_09889378");
extern const char alteDatenSindFalschText2[] __asm__("s_098893f4");
extern const char newDataSizeOldDataText[] __asm__("s_0988940c");
extern const char autoMoveNotAllocatedMemoryText[] __asm__("s_09889448");
extern const char autoMoveText[] __asm__("s_098894cc");
extern const char memblkUpdateCrcMemPtrText[] __asm__("s_098894d8");
extern const char updateCrcCrcStatus1Text[] __asm__("s_09889560");
extern const char updateCrcsInvalidCrcStatusText[] __asm__("s_0988957c");

int moveMemory(SMemoryBlock *block, char *target)
{
    if (!block) {
        navTrace(xacTraceChannel, memNULLText, -1, 908);
        return -1;
    }
    if (block->m_memory == target)
        return 0;
    if (__builtin_expect(!block->m_memory || !target, 0)) {
        XAC_TRACE(moveMemoryFromToCalledText, -1, 921, block->m_memory, target);
        dumpMemoryBlock(moveMemoryText, block);
        return -1;
    }
    if (block->m_data) {
        if (block->m_data >= block->m_memory && block->m_data < block->m_memory + block->m_size) {
            block->m_data += target - block->m_memory;
        } else {
            navTrace(xacTraceChannel, dataNotInBlockText, -1, 938);
            dumpMemoryBlock(moveMemoryText, block);
            return -1;
        }
    }
    int size = roundMemorySize(block->m_size);
    if (size <= 63)
        memmove(target, block->m_memory, size);
    else
        copyMemory(target, block->m_memory, size);
    block->m_memory = target;
    return 0;
}

void separateHead(SMemoryBlock *block, SMemoryBlock *head, int offset, int size)
{
    if (!block) {
        navTrace(xacTraceChannel, memblkSeparateHeadSourcePtrText, -1, 761);
        return;
    }
    if (offset != roundMemorySize(offset) || size != roundMemorySize(size)) {
        XAC_TRACE(notLongAlignedOffsetSizeText, -1, 766, offset, size);
        return;
    }
    char *data = block->m_memory + offset;
    char *end;
    if (data < block->m_memory || (end = data + size) > block->m_memory + block->m_size) {
        XAC_TRACE(teilIstNichtImAusschnittText, -1, 778, offset, size, block->m_size);
        return;
    }
    if (head && head->m_memory) {
        if (head->m_size == size && !memcmp(head->m_memory, data, size)) {
            if (traceLevel(6) > 2) {
                navTrace(*(const CNavTraceChannel *)0, separateHeadDatenSchonDaText);
                dumpMemoryBlock(datenSchonDaText, head);
            }
            head = 0;
        } else {
            navTrace(xacTraceChannel, alteDatenSindFalschText, -1, 804);
            dumpMemoryBlock(alteDatenSindFalschText2, head);
            navTrace(*(const CNavTraceChannel *)0, newDataSizeOldDataText, data, size, head->m_memory, head->m_size);
            dumpMemory(1, 0, 0, data, 512);
            dumpMemory(1, 0, 0, head->m_memory, 512);
            releaseBlock(head);
        }
    }
    navCoreLock();
    block->m_size = block->m_memory + block->m_size - end;
    block->m_memory = end;
    block->m_data = 0;
    if (head) {
        head->m_data = 0;
        head->m_memory = data;
        head->m_previous = block->m_previous;
        block->m_previous = head;
        head->m_size = size;
        head->m_next = block;
        if (head->m_previous)
            head->m_previous->m_next = head;
    }
    navCoreUnlock();
    dropChecksum(block);
    if (head)
        dropChecksum(head);
}

int autoMove(SMemoryBlock *block)
{
    if (!block)
        return -1;
    if (!block->m_memory) {
        navTrace(xacTraceChannel, autoMoveNotAllocatedMemoryText, -1, 706);
        dumpMemoryBlock(autoMoveText, block);
        return -1;
    }
    if (!memoryKinds[block->m_kind].m_move)
        return -2;
    return memoryKinds[block->m_kind].m_move(block);
}

void updateBlockChecksum(SMemoryBlock *block)
{
    if (!block) {
        navTrace(xacTraceChannel, memblkUpdateCrcMemPtrText, -1, 488);
        return;
    }
    switch (block->m_state) {
    case MEMORY_CHANGED:
        dumpMemoryBlock(updateCrcCrcStatus1Text, block);
        restoreChecksum(block);
        calcBlockChecksum(block);
        break;
    case MEMORY_CHECKED:
        calcBlockChecksum(block);
        break;
    case MEMORY_DISABLED:
        if (block->m_kind == 4 || block->m_kind == 5)
            updateAreaChecksum(block);
        break;
    case MEMORY_UNUSED:
        break;
    default:
        dumpMemoryBlock(updateCrcsInvalidCrcStatusText, block);
        break;
    }
}
