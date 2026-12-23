#ifndef CGSURFACETEXMANAGER_H
#define CGSURFACETEXMANAGER_H

#pragma interface

#include "CGGMemTracker.h"
#include "CGSurfaceData.h"

struct CGSurfaceAreaMap {
    ~CGSurfaceAreaMap();

    int m_0[10];
};

class CGSurfaceTexManager {
public:
    virtual ~CGSurfaceTexManager();
    void updateTextures() __asm__("FUN_093601b0");

private:
    void freeTexture(CGSurfaceTexture *texture) __asm__("FUN_0935fe78");
    int freeLeastRecentlyUsedTex() __asm__("FUN_0935feec");
    void createTexture(CGSurfaceTexture *texture) __asm__("FUN_0935ffb0");

    unsigned m_memoryLimit;
    CGSurfaceTextureContainer *m_textures;
    CHBMutex m_mutex;
    CGSurfaceAreaMap m_updatedAreas;
};

#endif
