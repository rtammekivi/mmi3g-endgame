#ifndef CGCITYMODELRENDERERBASE_H
#define CGCITYMODELRENDERERBASE_H

#pragma interface

#include "CGSceneryTile.h"
#include "CGSceneryTileLists.h"

class CGCityModelSemaphore {
public:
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

struct CGCityModelTerrain {
    int m_0[14];
    float m_height;
};

typedef CGSceneryContainerPointer<CGSceneryContainer> CGSceneryTilePointer;

class CGCityModelRendererBase {
public:
    CGCityModelRendererBase(int textureLimit, int flags);
    virtual ~CGCityModelRendererBase();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int isUpdateNeeded();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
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
    virtual CGSceneryTile &tile(int index) = 0;
    virtual int tileCount() const = 0;
    virtual void setVertexPointer(int index, int array) = 0;
    virtual void setNormalPointer(int index, int array) = 0;
    virtual void setTextureCoordinatePointer(int index, int array) = 0;

protected:
    int m_4[73];
    CGSceneryPoint m_scale;
    int m_308[53];
    CGCityModelSemaphore m_semaphore;
    int m_552[8];
    CGCityModelTerrain *m_terrain;
    int m_588;
};

#endif
