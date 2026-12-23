#ifndef CGCITYTEXTURES_H
#define CGCITYTEXTURES_H

#include "CGSceneryGeometry.h"
#include "CGSceneryTileLists.h"

class CGCityTextures {
public:
    CGCityTextures(int memoryLimit);
    ~CGCityTextures();
    int isUpdateNeeded() const __asm__("FUN_09367bfc");
    int processImages() __asm__("FUN_09368a48");
    int releaseUnused(const CGHydraTileIdList &images) __asm__("FUN_09368f9c");
    int bind(const CGSceneryTextureId &texture, const int *layout) __asm__("FUN_0936929c");

private:
    int m_0[56];
};

#endif
