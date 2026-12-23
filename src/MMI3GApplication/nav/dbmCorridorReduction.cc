/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: memmove=0x0804929c */
#include "dbmMemory.h"
#include "dbmRouteTable.h"

extern "C" void *memmove(void *to, const void *from, unsigned int size);

enum { LAYER_BLOCK = 44, LAYERS_BLOCK = 45, BLOCK_TRAILER = 20 };

struct SBlockHeader {
    char m_0[16];
    unsigned int m_size;
    char m_20[32];
    char m_id[2];
};

inline unsigned int swapLong(unsigned int value)
{
    unsigned int swapped;
    __asm__("swap.b %0, %0" : "=r"(swapped) : "0"(value));
    __asm__("swap.w %0, %0" : "=r"(swapped) : "0"(swapped));
    __asm__("swap.b %0, %0" : "=r"(swapped) : "0"(swapped));
    return swapped;
}

void lockNdl(const char *name) __asm__("FUN_08ea3cac");
void unlockNdl(const char *name, int line) __asm__("FUN_08ea3d14");
int getScoutKind() __asm__("FUN_08eac484");
int changeViews(int views, unsigned short *used) __asm__("FUN_08ead470");
void setBlockId(SMemoryBlock *block, int kind, int id, int part) __asm__("FUN_08eae508");
char *shrinkBlock(SMemoryBlock *block, int size) __asm__("FUN_08eae910");
int getMinimumCorridorSize(int chunk, int layer) __asm__("FUN_08ea57c4");
int getNormalCorridorSize(int chunk, int layer) __asm__("FUN_08ea58c4");
int reduceChunk(int chunk, int level) __asm__("FUN_08ea5abc");
int reduceChunkToLayer(int chunk, int layer) __asm__("FUN_08ea5f44");

extern const char reduceChunkLock[] __asm__("d_09883264");
extern const char reduceToLayerLock[] __asm__("d_098832a0");
extern SRouteTable *corridorRoute __asm__("d_09d225ac");

extern const char illegalFeNumText[] __asm__("s_09880f0c");
extern const char fatalIllegalTypeInBlocksText[] __asm__("s_09881174");
extern const char illegalTypeText[] __asm__("s_098811fc");
extern const char illegalLevelText[] __asm__("s_0988120c");
extern const char illegalKorridorSizeFeNumText[] __asm__("s_0988127c");
extern const char illegalLayerFeNumText[] __asm__("s_09881304");
extern const char notAllBlocksLoadedText[] __asm__("s_09881380");
extern const char minKorrMaxKorrText[] __asm__("s_09881404");
extern const char feBlockNumAdrSrcText[] __asm__("s_09881484");

int reduceChunk(int chunk, int level)
{
    char *source;
    char *target;
    char *limit;
    char *end;
    int minimum;
    int maximum;
    int layer = 0;
    if (chunk < 0 || getDatabaseChunkCount() <= chunk) {
        XAC_TRACE(illegalFeNumText, -1, 1356, chunk);
        return 0;
    }
    SXacRecord *record = &xacChunks[(short)chunk].m_records[XAC_STREET];
    if (!record->m_data)
        return 0;
    if (record->m_kind == LAYER_BLOCK) {
        if (record->m_part != 1)
            return 0;
    } else if (record->m_kind == LAYERS_BLOCK) {
        if (record->m_part <= level)
            return 0;
    } else {
        XAC_TRACE(fatalIllegalTypeInBlocksText, -1, 1390, chunk);
        dumpMemoryBlock(illegalTypeText, (SMemoryBlock *)record);
        return 0;
    }
    switch (level) {
    case 1:
        layer = getRouteChunkLayer(corridorRoute, chunk);
        minimum = getMinimumCorridorSize(chunk, layer);
        maximum = minimum;
        break;
    case 2:
        minimum = xacChunks[chunk].m_sizes[0].m_minimum;
        maximum = xacChunks[chunk].m_sizes[0].m_minimum;
        break;
    case 3:
        layer = getRouteChunkLayer(corridorRoute, chunk);
        minimum = getNormalCorridorSize(chunk, layer);
        maximum = minimum;
        break;
    case 4:
        minimum = xacChunks[chunk].m_sizes[0].m_normal;
        maximum = xacChunks[chunk].m_sizes[0].m_normal;
        break;
    default:
        XAC_TRACE(illegalLevelText, -1, 1444, level);
        return 0;
    }
    if (maximum < 0) {
        XAC_TRACE(illegalKorridorSizeFeNumText, -1, 1453, maximum, chunk);
        return 0;
    }
    if (__builtin_expect(level == 3 && layer == 2, 0))
        level = 4;
    if (__builtin_expect(level == 1 && layer == 2, 0))
        level = 2;
    if (__builtin_expect(level == 1 && layer <= 1, 0)) {
        XAC_TRACE(illegalLayerFeNumText, -1, 1486, layer, chunk);
        return 0;
    }
    if (record->m_size < maximum) {
        XAC_TRACE(notAllBlocksLoadedText, -1, 1505, minimum, maximum, record->m_size);
        maximum = record->m_size;
    }
    if (maximum < minimum)
        XAC_TRACE(minKorrMaxKorrText, -1, 1510, minimum, maximum, record->m_size);
    lockNdl(reduceChunkLock);
    source = (char *)record->m_data;
    target = source;
    limit = source + maximum;
    end = source + record->m_size;
    while (source < end) {
        const SBlockHeader *header = (const SBlockHeader *)source;
        unsigned short id = header->m_id[0] << 8 | (unsigned char)header->m_id[1];
        int size = swapLong(header->m_size) + BLOCK_TRAILER;
        int isDropped = 1;
        if (source < limit) {
            isDropped = 0;
            if (xacBlocks[id].m_data != (int)source)
                XAC_TRACE(feBlockNumAdrSrcText, -1, 1539, chunk, id, xacBlocks[id].m_data, source);
            if (source != target) {
                dropChecksum((SMemoryBlock *)record);
                memmove(target, source, size);
                xacBlocks[id].m_data = (int)target;
            }
            target += size;
        }
        if (isDropped) {
            xacBlocks[id].m_data = 0;
            changeViews(getScoutKind(), &xacBlocks[id].m_id);
        }
        source += size;
    }
    if (source != target) {
        dropChecksum(&navDatabase->m_restart);
        dropChecksum(&navDatabase->m_37e8);
        dropChecksum((SMemoryBlock *)record);
        setBlockId((SMemoryBlock *)record, LAYERS_BLOCK, chunk, level);
        shrinkBlock((SMemoryBlock *)record, target - (char *)record->m_data);
        restoreChecksum((SMemoryBlock *)record);
        restoreChecksum(&navDatabase->m_37e8);
        restoreChecksum(&navDatabase->m_restart);
    }
    unlockNdl(reduceChunkLock, 1606);
    return source - target;
}

int reduceChunkToLayer(int chunk, int layer)
{
    char *source;
    char *target;
    char *limit;
    char *end;
    int minimum;
    int maximum;
    int level = 1;
    if (chunk < 0 || getDatabaseChunkCount() <= chunk) {
        XAC_TRACE(illegalFeNumText, -1, 5537, chunk);
        return 0;
    }
    SXacRecord *record = &xacChunks[(short)chunk].m_records[XAC_STREET];
    if (!record->m_data)
        return 0;
    if (record->m_kind == LAYER_BLOCK) {
        if (record->m_part != 1)
            return 0;
    } else if (record->m_kind == LAYERS_BLOCK) {
        if (record->m_part <= level)
            return 0;
    } else {
        XAC_TRACE(fatalIllegalTypeInBlocksText, -1, 5571, chunk);
        dumpMemoryBlock(illegalTypeText, (SMemoryBlock *)record);
        return 0;
    }
    switch (level) {
    case 1:
        minimum = getMinimumCorridorSize(chunk, layer);
        maximum = minimum;
        break;
    case 2:
        minimum = xacChunks[chunk].m_sizes[0].m_minimum;
        maximum = xacChunks[chunk].m_sizes[0].m_minimum;
        break;
    case 3:
        minimum = getNormalCorridorSize(chunk, layer);
        maximum = minimum;
        break;
    case 4:
        minimum = xacChunks[chunk].m_sizes[0].m_normal;
        maximum = xacChunks[chunk].m_sizes[0].m_normal;
        break;
    default:
        XAC_TRACE(illegalLevelText, -1, 5618, level);
        return 0;
    }
    if (maximum < 0) {
        XAC_TRACE(illegalKorridorSizeFeNumText, -1, 5627, maximum, chunk);
        return 0;
    }
    if (__builtin_expect(level == 3 && layer == 2, 0))
        level = 4;
    if (__builtin_expect(level == 1 && layer == 2, 0))
        level = 2;
    if (__builtin_expect(level == 1 && layer <= 1, 0)) {
        XAC_TRACE(illegalLayerFeNumText, -1, 5660, layer, chunk);
        return 0;
    }
    if (record->m_size < maximum) {
        XAC_TRACE(notAllBlocksLoadedText, -1, 5679, minimum, maximum, record->m_size);
        maximum = record->m_size;
    }
    if (maximum < minimum)
        XAC_TRACE(minKorrMaxKorrText, -1, 5684, minimum, maximum, record->m_size);
    lockNdl(reduceToLayerLock);
    source = (char *)record->m_data;
    target = source;
    limit = source + maximum;
    end = source + record->m_size;
    while (source < end) {
        const SBlockHeader *header = (const SBlockHeader *)source;
        unsigned short id = header->m_id[0] << 8 | (unsigned char)header->m_id[1];
        int size = swapLong(header->m_size) + BLOCK_TRAILER;
        int isDropped = 1;
        if (source < limit) {
            isDropped = 0;
            if (xacBlocks[id].m_data != (int)source)
                XAC_TRACE(feBlockNumAdrSrcText, -1, 5713, chunk, id, xacBlocks[id].m_data, source);
            if (source != target) {
                dropChecksum((SMemoryBlock *)record);
                memmove(target, source, size);
                xacBlocks[id].m_data = (int)target;
            }
            target += size;
        }
        if (isDropped) {
            xacBlocks[id].m_data = 0;
            changeViews(getScoutKind(), &xacBlocks[id].m_id);
        }
        source += size;
    }
    if (source != target) {
        dropChecksum(&navDatabase->m_restart);
        dropChecksum(&navDatabase->m_37e8);
        dropChecksum((SMemoryBlock *)record);
        setBlockId((SMemoryBlock *)record, LAYERS_BLOCK, chunk, level);
        shrinkBlock((SMemoryBlock *)record, target - (char *)record->m_data);
        restoreChecksum((SMemoryBlock *)record);
        restoreChecksum(&navDatabase->m_37e8);
        restoreChecksum(&navDatabase->m_restart);
    }
    unlockNdl(reduceToLayerLock, 5780);
    return source - target;
}
