/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "dbmTrace.h"
#include "dbmData.h"

enum { TYPE_AREA = 4, TYPE_SUB_AREA = 5 };

struct SRelocationStep {
    int m_count;
    SMemoryBlock *m_current;
    SMemoryBlock *m_last;
    int m_offset;
};

struct SLayerBlock {
    char *m_data;
    unsigned short m_disc;
};

extern const char s_headNotFirst[] __asm__("s_0989abcc");
extern const char s_noHead[] __asm__("s_0989ac6c");
extern const char s_trivial[] __asm__("s_0989ad10");
extern const char s_noDbmData[] __asm__("s_0989ad48");
extern const char s_noData[] __asm__("s_0989adec");
extern const char s_noTable[] __asm__("s_0989ae90");
extern const char s_sizeMismatch[] __asm__("s_0989af38");
extern const char s_relocated[] __asm__("s_0989afe8");
extern const char s_lockData[] __asm__("s_0989be1c");
extern const char s_lockTable[] __asm__("s_0989be50");

void lockDatabase(const char *name) __asm__("FUN_08ea3cac");
void unlockDatabase(const char *name, int line) __asm__("FUN_08ea3d14");
void initRelocation(SRelocationStep *step, SMemoryBlock *first, SMemoryBlock *last, int offset)
    __asm__("FUN_08ec56fc");
SMemoryBlock *nextRelocated(SRelocationStep *step) __asm__("FUN_08ec5790");
void openBlock(SMemoryBlock *block) __asm__("FUN_08eae600");
void closeBlock(SMemoryBlock *block) __asm__("FUN_08eae668");
char *relocate(void *address, int offset) __asm__("FUN_08ec5778") __attribute__((pure));
int retrieveRelocated(const SMemoryBlock *manager, int offset) __asm__("FUN_08ec5934");
int retrieveRelocatedData(SDbmData *data, int offset) __asm__("FUN_08ec5a94");

static inline short retrieveBlockTable(SDbmData *data, int offset)
{
    short status = 0;
    if (!offset) {
        dbmTrace(&traceDbm, s_trivial);
        return 0;
    }
    if (!s_dbmData) {
        dbmTrace(&traceNavError, s_noDbmData, -1, 660);
        return -1;
    }
    if (!data) {
        dbmTrace(&traceNavError, s_noData, -1, 667);
        return -1;
    }
    unsigned short count = s_dbmData->m_header.m_groupCount;
    SLayerBlock *table = (SLayerBlock *)data->m_layerBlock.m_data;
    int size = data->m_layerBlock.m_size;
    if (!table) {
        dbmTrace(&traceNavError, s_noTable, -1, 680);
        return -1;
    }
    if ((int)(count * sizeof(SLayerBlock)) != size) {
        dbmTrace(&traceNavError, s_sizeMismatch, -1, 689, count * sizeof(SLayerBlock), size);
        return -1;
    }
    lockDatabase(s_lockTable);
    openBlock(&data->m_layerBlock);
    unsigned short i = 0;
    while (i < count) {
        table[i].m_data = relocate(table[i].m_data, offset);
        i++;
    }
    closeBlock(&data->m_layerBlock);
    unlockDatabase(s_lockTable, 702);
    dbmTrace(&traceDbm, s_relocated, offset);
    return status;
}

int retrieveRelocatedData(SDbmData *data, int offset)
{
    SRelocationStep step;
    if (!data)
        return -1;
    initRelocation(&step, &data->m_firstBlock, &data->m_lastBlock, offset);
    lockDatabase(s_lockData);
    openBlock(&data->m_feBlock);
    openBlock(&data->m_layerBlock);
    int status;
    SMemoryBlock *previous;
    SMemoryBlock *block = nextRelocated(&step);
    if (block) {
        previous = block->m_previous;
        if (previous) {
            dbmTrace(&traceNavError, s_headNotFirst, -1, 346);
            return -1;
        }
    } else {
        dbmTrace(&traceNavError, s_noHead, -1, 353);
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
    status = retrieveBlockTable(data, offset);
    closeBlock(&data->m_layerBlock);
    closeBlock(&data->m_feBlock);
    unlockDatabase(s_lockData, 401);
    return status;
}
