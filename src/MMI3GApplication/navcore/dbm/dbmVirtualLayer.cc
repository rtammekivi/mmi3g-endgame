/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "dbmData.h"
#include "dbmTrace.h"

enum { BASE_LAYER = 1, MAX_LAYER = 4 };

struct SLoadedLayer {
    char *m_data;
    unsigned short m_views;
};

extern SLoadedLayer *s_layers __asm__("d_09a5beac");
extern short s_currentFe __asm__("d_09d22b98");
extern const char s_addVirtualLayer[] __asm__("s_09899d2c");
extern const char s_blockOutOfRange[] __asm__("s_09899d68");
extern const char s_addBaseName[] __asm__("d_0989a1e8");
extern const char s_addName[] __asm__("d_0989a214");

int feIndex(int fe) __asm__("FUN_08eb5bf4");
void getLayerBlocks(int fe, int layer, short *count, short *first) __asm__("FUN_08ea4090");
int areNeighbours(int first, int second) __asm__("FUN_08278248");
int isBaseLayerOnDisc(int fe, int views) __asm__("FUN_08ec499c");
int isLayerOnDisc(int fe, short layer, int views) __asm__("FUN_08ec48a0");
int hasViews(int views, unsigned short wanted) __asm__("FUN_08ead3b0");
int removeViews(int views, unsigned short *current) __asm__("FUN_08ead470");
int addViews(int views, unsigned short *current) __asm__("FUN_08ead4b0");
void lockNdl(const char *name) __asm__("FUN_08ea3cac");
void unlockNdl(const char *name, int line) __asm__("FUN_08ea3d14");
void dropChecksum(SMemoryBlock *block) __asm__("FUN_08eae600");
void updateChecksum(SMemoryBlock *block) __asm__("FUN_08eae668");
int addVirtualLayer(int fe, short layer, int views, int loadedViews) __asm__("FUN_08ec4a44");

static inline void addBaseLayer(int fe, int views)
{
    short count;
    short first;
    short last;
    if (feIndex(fe) < 0)
        return;
    getLayerBlocks(fe, BASE_LAYER, &count, &first);
    unsigned short end = first + count;
    lockNdl(s_addBaseName);
    dropChecksum(&s_dbmData->m_layerBlock);
    unsigned short i;
    for (i = first; i < end; i++) {
        if (s_layers[i].m_data)
            addViews(views, &s_layers[i].m_views);
        else
            removeViews(views, &s_layers[i].m_views);
    }
    getLayerBlocks(fe, MAX_LAYER, &count, &last);
    last += count;
    for (i = end; i < (unsigned short)last; i++)
        removeViews(views, &s_layers[i].m_views);
    updateChecksum(&s_dbmData->m_layerBlock);
    unlockNdl(s_addBaseName, 828);
}

static inline short addFromNeighbour(int fe, short layer, int views, int loadedViews)
{
    if (feIndex(fe) < 0)
        return -1;
    if (layer < BASE_LAYER || layer > MAX_LAYER)
        return -1;
    if (layer == BASE_LAYER)
        return -1;
    if (areNeighbours(fe, s_currentFe) > 0) {
        if (isBaseLayerOnDisc(fe, views) > 0)
            return 0;
        if (isBaseLayerOnDisc(fe, loadedViews) > 0) {
            addBaseLayer(fe, views);
            return 0;
        }
    }
    return -1;
}

static inline void addLayer(int fe, short layer, int views)
{
    short first;
    short count;
    short baseFirst;
    short lastFirst;
    short lastCount;
    dbmTrace(0, s_addVirtualLayer, fe, layer, views);
    if (feIndex(fe) < 0)
        return;
    if (layer < BASE_LAYER || layer > MAX_LAYER)
        return;
    getLayerBlocks(fe, layer, &count, &first);
    getLayerBlocks(fe, BASE_LAYER, 0, &baseFirst);
    getLayerBlocks(fe, MAX_LAYER, &lastCount, &lastFirst);
    unsigned short total = lastFirst + lastCount - baseFirst;
    unsigned short begin = first;
    unsigned short blockCount = count;
    unsigned short base = baseFirst;
    unsigned short end = blockCount + begin;
    unsigned short last = base + total;
    if (end > (unsigned short)s_dbmHeader->m_groupCount || last > (unsigned short)s_dbmHeader->m_groupCount) {
        dbmTrace(&traceNavError, s_blockOutOfRange, -1, 606, end, last, (unsigned short)s_dbmHeader->m_groupCount);
        return;
    }
    lockNdl(s_addName);
    dropChecksum(&s_dbmData->m_layerBlock);
    if (begin > base) {
        for (unsigned short i = base; i < begin; i++) {
            if (hasViews(views, s_layers[i].m_views))
                removeViews(views, &s_layers[i].m_views);
        }
    }
    if (blockCount) {
        for (unsigned short i = begin; i < end; i++) {
            if (views != hasViews(views, s_layers[i].m_views))
                addViews(views, &s_layers[i].m_views);
        }
    }
    if (last > end) {
        for (unsigned short i = end; i < last; i++) {
            if (hasViews(views, s_layers[i].m_views))
                removeViews(views, &s_layers[i].m_views);
        }
    }
    updateChecksum(&s_dbmData->m_layerBlock);
    unlockNdl(s_addName, 647);
}

int addVirtualLayer(int fe, short layer, int views, int loadedViews)
{
    if (feIndex(fe) < 0)
        return -1;
    if (layer < BASE_LAYER || layer > MAX_LAYER)
        return -1;
    if (isLayerOnDisc(fe, layer, views) > 0)
        return 0;
    short found = layer;
    for (short i = BASE_LAYER; i < layer; i++) {
        if (isLayerOnDisc(fe, i, loadedViews) > 0) {
            found = i;
            break;
        }
    }
    if (!addFromNeighbour(fe, found, views, loadedViews))
        return 0;
    addLayer(fe, found, views);
    return 0;
}
