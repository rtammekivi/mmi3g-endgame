#ifndef CGCITYMODELRENDERERBASE_H
#define CGCITYMODELRENDERERBASE_H

#pragma interface

#include "CGCityMaterialColors.h"
#include "CGSceneryImageManager.h"
#include "CGCityVisibleSpots.h"
#include "CGMapStyleCityModel.h"
#include "CGSceneryTile.h"
#include "CGSceneryTileLists.h"

class CGCityModelSemaphore {
public:
    CGCityModelSemaphore(int count, int flags);
    ~CGCityModelSemaphore();
    int wait(int timeout) __asm__("FUN_080804bc");
    void signal() __asm__("FUN_08080678");

private:
    int m_0[8];
};

class CGCityModelLock {
public:
    CGCityModelLock(CGCityModelSemaphore *semaphore) : m_semaphore(semaphore) { m_semaphore->wait(-1); }
    ~CGCityModelLock() { m_semaphore->signal(); }

private:
    CGCityModelSemaphore *m_semaphore;
};

typedef CGSceneryContainerPointer<CGSceneryContainer> CGSceneryTilePointer;
typedef CGSceneryContainerPointer<CGSceneryImageContainer> CGSceneryImagePointer;

class CGCityVertexRanges {
public:
    CGCityVertexRanges(int isSorted);
    ~CGCityVertexRanges();

private:
    int m_0[8];
};

class CGCityTileAreas {
public:
    CGCityTileAreas();
    ~CGCityTileAreas();

private:
    int m_0[7];
};

struct CGCityOrigin {
    CGCityOrigin() : m_x(0), m_y(0) {}

    int m_x;
    int m_y;
};

struct CGCityBuildingSize {
    float m_radius;
    float m_height;
};

class CGCityModelRendererBase {
public:
    CGCityModelRendererBase(int textureLimit, int flags);
    virtual ~CGCityModelRendererBase();
    virtual void setStyle(const CGMapStyleCityModel *style) __asm__("FUN_09366af4");
    virtual void setTiles(const CHBList<CGSceneryTilePointer> &tiles, const CHBList<CGSceneryImagePointer> &images,
                          const CGHydraTileIdList &tileIds, const CGHydraTileIdList &imageIds)
        __asm__("FUN_09363914");
    virtual int processTiles() __asm__("FUN_0936370c");
    virtual int isUpdateNeeded() __asm__("FUN_09362838");
    virtual void setVisibleSpots(const CGCitySpotPositions &positions) __asm__("FUN_09364124");
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void drawSides(const CGSceneryScreenPoint &direction) __asm__("FUN_0936434c");
    virtual void v14();
    virtual int findBuilding(unsigned long long id, CGCityBuildingSize &size) __asm__("FUN_09363424");
    virtual int hasFreeMemory() const = 0;
    virtual void v17();
    virtual int isReady() const = 0;
    virtual void newTile(const CGSceneryTilePointer &container) = 0;
    virtual void processNewTile() = 0;
    virtual void releaseNewTile(const CGHydraTileIdList &ids) = 0;
    virtual void removeTile(int index) = 0;
    virtual const CGHydraTileId &tileId(int index) const = 0;
    virtual void bindBuffer(int index) = 0;
    virtual void unbindBuffer() = 0;
    virtual const CGSceneryTile &tile(int index) const = 0;
    virtual CGSceneryTile &editableTile(int index) = 0;
    virtual int tileCount() const = 0;
    virtual void setVertexPointer(int index, int array) = 0;
    virtual void setNormalPointer(int index, int array) = 0;
    virtual void setTextureCoordinatePointer(int index, int array) = 0;

protected:
    int detailLevel(unsigned levels, unsigned alternateLevels, float distance) const __asm__("FUN_0936478c");
    float visibility(unsigned type, const float *position, float radius, float distance, float fadeLength) const
        __asm__("FUN_09363150");
    int addImage(const CGSceneryImagePointer &image) __asm__("FUN_09362d3c");
    void setScale(const CGSceneryPoint &scale) __asm__("FUN_09362c48");
    void resetState() __asm__("FUN_09362cbc");
    int activateTexture(int index, int array, int isAlphaTested) __asm__("FUN_09362db0");
    void setMaterial(const CGCityMaterialColors &material, float alpha) __asm__("FUN_093628ac");
    void setMaterial(const CGCityMaterialColors &material, int isHighlighted, float alpha) __asm__("FUN_09362b58");
    const CGCityMaterialColors &landUseMaterial(unsigned type) const __asm__("FUN_0936660c");
    void setLandUseMaterial(const CGCityMaterialColors &material, unsigned type) __asm__("FUN_09366680");

    CGCityMaterialColors m_defaultMaterial;
    CGCityMaterialColors m_defaultLandUseMaterial;
    CGCityVertexRanges m_ranges;
    CGSceneryImageManager m_textures;
    float m_292;
    CGSceneryPoint m_scale;
    CGCityOrigin m_origin;
    CGSceneryTextureId m_texture;
    int m_isTextureActive;
    CGCityMaterialColors m_material;
    float m_alpha;
    int m_356;
    CGCityLandUseMaterials m_landUseMaterials;
    CGCityTileAreas m_tileAreas;
    CGCityVisibleSpots m_visibleSpots;
    CGCityVector m_496;
    float m_fadeStart;
    float m_fadeLength;
    CGCityModelSemaphore m_semaphore;
    CHBList<CGSceneryTilePointer> m_containers;
    CHBList<CGSceneryImagePointer> m_imageContainers;
    const CGMapStyleCityModel *m_style;
    int m_isTextureSpaceLeft;
};

#endif
