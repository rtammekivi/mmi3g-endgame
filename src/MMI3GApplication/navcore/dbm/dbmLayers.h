#ifndef DBMLAYERS_H
#define DBMLAYERS_H

#include "dbmData.h"

struct SLoadedLayer {
    char *m_data;
    unsigned short m_disc;
};

enum { WALK_IS_SCOUT = 1, WALK_NO_MEMORY = 2 };

extern SLoadedLayer *s_layers __asm__("d_09a5beac");
extern short s_wasLayerFreed __asm__("d_09a5beb4");

void openBlock(SMemoryBlock *block) __asm__("FUN_08eae600");
void closeBlock(SMemoryBlock *block) __asm__("FUN_08eae668");
void getLayerBlocks(int fe, int layer, short *count, short *first) __asm__("FUN_08ea4090");
int scoutEnd() __asm__("FUN_08eac484");
int removeDisc(int disc, unsigned short *blockDisc) __asm__("FUN_08ead470");
int prepareWalkBlock(SMemoryBlock *block, const char *name, int size) __asm__("FUN_08ec8628");
int areLayersConnected(int fe, const SAreaList *fes, int options) __asm__("FUN_08ec913c");
int loadLayer(int fe, int layer, int options) __asm__("FUN_08eafea4");
int loadUpperLayers() __asm__("FUN_08ec8a20");
int finishLayers(int error, int state) __asm__("FUN_08ec8b90");
int removeUnusedFes() __asm__("FUN_08ec8554");
int countFeSteps(int fe, int targetFe) __asm__("FUN_08ec86d8");
int cachedFeSteps(int fe, int targetFe, int limit) __asm__("FUN_08ec8824");

#endif
