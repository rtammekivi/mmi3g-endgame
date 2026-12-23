/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "../kdv/kdvWay.h"
#include "dbmData.h"
#include "dbmTrace.h"

enum { MAX_LAYER = 4, NO_BLOCK = 0xffff, PRELOADER_SIZE = 44 };

struct SLoadedLayer {
    char *m_data;
    unsigned short m_disc;
};

extern STraceChannel traceDbmWarning __asm__("d_09a5be58");
extern SLoadedLayer *s_layers __asm__("d_09a5beac");
extern const char s_noRoot[] __asm__("s_09899b18");
extern const char s_virtualFound[] __asm__("s_09899b4c");
extern const char s_findVirtual[] __asm__("s_09899ba0");
extern const char s_noPreload[] __asm__("s_09899c38");
extern const char s_preloadPosition[] __asm__("s_09899c60");
extern const char s_skipPreload[] __asm__("s_09899c88");

unsigned nextTwid(SKdvWayPos *position) __asm__("FUN_08ecd2a8");
int wayPosition(const SKdvWayPos *position) __asm__("FUN_08eccd7c");
void openRoute(SKdvWayPos *position, const void *route) __asm__("FUN_08eccc34");
void splitBlock(int block, short *fe, short *layer) __asm__("FUN_08ea4174");
int isVirtualLoaded(int fe, int layer, short *disc) __asm__("FUN_08ec448c");
const char *feName(int fe) __asm__("FUN_08eb5ba4");
void setVirtualPosition(int position) __asm__("FUN_08ec4474");
int preloadPosition(const void *route) __asm__("FUN_08ec445c");
int feIndex(int fe) __asm__("FUN_08eb5bf4");
void getLayerBlocks(int fe, int layer, short *count, short *first) __asm__("FUN_08ea4090");
int mergeDisc(int disc, int blockDisc) __asm__("FUN_08ead3b0");
unsigned loadedCorridorParts(int fe) __asm__("FUN_08ec3488");
int findFirstVirtual(const void *route, int layers) __asm__("FUN_08ec46d4");
int preloadCorridor(const void *route) __asm__("FUN_08ec4830");
int isBaseLayerOnDisc(int fe, int disc) __asm__("FUN_08ec499c");
int isLayerOnDisc(int fe, short layer, int disc) __asm__("FUN_08ec48a0");

static inline int isLayerSkipped(int layers, int layer)
{
    return (layers >> layer ^ 1) & 1;
}

int findFirstVirtual(const void *route, int layers)
{
    SKdvWayPos position;
    int result = -1;
    short fe = -1;
    int lastFe = -1;
    short layer = -1;
    short disc = -1;
    unsigned block = NO_BLOCK;
    unsigned lastBlock = block;
    if (!route) {
        dbmTrace(&traceDbmWarning, s_noRoot);
        return -1;
    }
    openRoute(&position, route);
    dbmTrace(&traceDbm, s_findVirtual, wayPosition(&position), layers);
    unsigned twid;
    do {
        twid = nextTwid(&position);
        if (twid) {
            block = twid >> 16;
            if (block == lastBlock)
                continue;
            lastBlock = block;
        }
        if (!s_layers[block].m_data) {
            splitBlock(block, &fe, &layer);
            if (fe != lastFe) {
                lastFe = fe;
                if (!isLayerSkipped(layers, layer) && isVirtualLoaded(fe, layer, &disc) <= 0) {
                    result = wayPosition(&position);
                    dbmTrace(&traceDbm, s_virtualFound, result, twid, feName(fe), fe, layer);
                    break;
                }
            }
        }
    } while (twid);
    setVirtualPosition(result);
    return result;
}

int preloadCorridor(const void *route)
{
    SKdvWayPos position;
    char preloader[PRELOADER_SIZE];
    if (!route) {
        dbmTrace(&traceDbmWarning, s_noPreload);
        return -1;
    }
    int start = preloadPosition(route);
    dbmTrace(&traceDbm, s_preloadPosition, start);
    if (start < 0)
        return 0;
    dbmTrace(&traceDbm, s_skipPreload);
    return 0;
}

int isBaseLayerOnDisc(int fe, int disc)
{
    short count;
    short first;
    if (feIndex(fe) < 0)
        return -1;
    if ((loadedCorridorParts(fe) >> 1 ^ 1) & 1)
        return 0;
    getLayerBlocks(fe, 1, &count, &first);
    unsigned short end = first + count;
    for (unsigned short i = first; i < end; i++) {
        if (s_layers[i].m_data && disc != mergeDisc(disc, s_layers[i].m_disc))
            return 0;
    }
    return 1;
}

static inline short areBlocksOnDisc(int fe, short layer, const int disc)
{
    short first;
    short count;
    getLayerBlocks(fe, layer, &count, &first);
    short isOnDisc = 1;
    unsigned short begin = first;
    unsigned short blockCount = count;
    unsigned short end = begin + blockCount;
    if (end >= (unsigned short)s_dbmHeader->m_groupCount)
        return -1;
    if (!blockCount)
        return 1;
    for (unsigned short i = begin; i < end; i++) {
        if (disc != mergeDisc(disc, s_layers[i].m_disc)) {
            isOnDisc = 0;
            break;
        }
    }
    return isOnDisc;
}

static inline short isPartOnDisc(int fe, short layer, int disc)
{
    if (feIndex(fe) < 0)
        return -1;
    if (layer < 1 || layer > MAX_LAYER)
        return -1;
    return areBlocksOnDisc(fe, layer, disc);
}

int isLayerOnDisc(int fe, short layer, int disc)
{
    int result = 1;
    if (feIndex(fe) < 0)
        return -1;
    if (layer < 1 || layer > MAX_LAYER)
        return -1;
    for (short i = layer; i > 0; i--) {
        result = isPartOnDisc(fe, i, disc);
        if (result > 0)
            break;
    }
    return result;
}
