/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop -fno-cse-skip-blocks */
#include "dbmLayers.h"
#include "dbmTrace.h"

enum { BLOCK_LAYER = 44, BLOCK_BASE_LAYER = 45, NO_FE = -1, WAYS_LOADED = 4 };

extern const char s_checkFailed[] __asm__("s_0989c7cc");
extern const char s_noLinkBlock[] __asm__("s_0989c8d4");
extern const char s_illegalType[] __asm__("s_0989c968");
extern const char s_freeFailed[] __asm__("s_0989c850");
extern const char s_noBlock[] __asm__("s_0989c9fc");
extern const char s_wrongLayer[] __asm__("s_0989ca8c");
extern const char s_illegalBlock[] __asm__("s_0989c9ec");

int checkBlock(SMemoryBlock *block, int options) __asm__("FUN_08eaec54");
void openFeBlock() __asm__("FUN_08eaae08");
void closeFeBlock() __asm__("FUN_08eaae2c");
void updateFeLinks() __asm__("FUN_08ea476c");
int firstFeOfGroup(int group, SAreaIterator *iterator) __asm__("FUN_0827857c");
int nextFeOfGroup(SAreaIterator *iterator) __asm__("FUN_08278534");
int groupIndex(int group) __asm__("FUN_08ea4918");
int freeMemoryBlock(SMemoryBlock *block) __asm__("FUN_08ec75a0");
int freeCheckedBlock(SMemoryBlock *block, int options) __asm__("FUN_08ec7520");
void updateLayerLinks(SMemoryBlock *block, char *address) __asm__("FUN_08ec760c");
int freeLayerBlock(SMemoryBlock *block) __asm__("FUN_08ec77b0");
int discardFeBlock(SMemoryBlock *block) __asm__("FUN_08ec79fc");
int discardLayerBlock(SMemoryBlock *block) __asm__("FUN_08ec7a60");

int freeCheckedBlock(SMemoryBlock *block, int options)
{
    openBlock(&s_dbmData->m_feBlock);
    int error = checkBlock(block, options);
    if (error) {
        dbmTrace(&traceNavError, s_checkFailed, error, 224);
        error = freeBlock(block);
    }
    closeBlock(&s_dbmData->m_feBlock);
    return error;
}

void updateLayerLinks(SMemoryBlock *block, char *address)
{
    if (!block) {
        dbmTrace(&traceNavError, s_noLinkBlock, -1, 269);
        return;
    }
    char *oldAddress = block->m_address;
    int size = block->m_size;
    int group = block->m_area;
    int layer;
    if (block->m_type == BLOCK_LAYER) {
        layer = block->m_unknown28;
    } else if (block->m_type == BLOCK_BASE_LAYER) {
        layer = 1;
    } else {
        dbmTrace(&traceNavError, s_illegalType, -1, 285);
        traceBlock(s_illegalBlock, block);
        return;
    }
    short count;
    short first;
    getLayerBlocks(group, layer, &count, &first);
    openBlock(&s_dbmData->m_layerBlock);
    for (unsigned short i = first; i < (unsigned short)first + (unsigned short)count; i++) {
        SLoadedLayer *loaded = &s_layers[i];
        if (areBoth(loaded->m_data != 0, loaded->m_data >= oldAddress) && loaded->m_data < oldAddress + size) {
            if (!address) {
                loaded->m_data = 0;
                removeDisc(scoutEnd(), &s_layers[i].m_disc);
            } else {
                loaded->m_data += address - oldAddress;
            }
        }
    }
    closeBlock(&s_dbmData->m_layerBlock);
}

int freeLayerBlock(SMemoryBlock *block)
{
    updateLayerLinks(block, 0);
    int error = freeMemoryBlock(block);
    if (error)
        dbmTrace(&traceNavError, s_freeFailed, error, 339);
    if (!block) {
        dbmTrace(&traceNavError, s_noBlock, -1, 344);
        return -1;
    }
    int layer = 1;
    if (block->m_type == BLOCK_LAYER)
        layer = block->m_unknown28;
    if (block->m_type != BLOCK_BASE_LAYER || block->m_unknown28 > 1) {
        SAreaIterator iterator;
        int fe;
        switch (layer) {
        case 1:
        case 2:
            for (fe = firstFeOfGroup(block->m_area, &iterator); fe != NO_FE; fe = nextFeOfGroup(&iterator))
                s_dbmFes[fe].m_flags &= ~WAYS_LOADED;
        case 3: {
            SGroupLayers *layers = &s_dbmHeader->m_groupLayers[groupIndex(block->m_area)];
            layers->m_layer3 = 0;
        }
        case 4: {
            int index = groupIndex(block->m_area);
            s_dbmHeader->m_groupLayers[index].m_layer4 = 0;
            s_dbmHeader->m_layer4State = 0;
            break;
        }
        default:
            dbmTrace(&traceNavError, s_wrongLayer, -1, 450, layer);
            break;
        }
    }
    s_wasLayerFreed = 1;
    return error;
}

int discardFeBlock(SMemoryBlock *block)
{
    openFeBlock();
    if (block && block->m_data)
        updateFeLinks();
    int error = discardBlock(block);
    if (areBoth(error != 0, block != 0)) {
        block->m_area = -1;
        block->m_unknown28 = -1;
    }
    closeFeBlock();
    return error;
}

int discardLayerBlock(SMemoryBlock *block)
{
    openFeBlock();
    int error = discardBlock(block);
    if (areBoth(error != 0, block != 0)) {
        block->m_area = -1;
        block->m_unknown28 = -1;
    }
    closeFeBlock();
    return error;
}
