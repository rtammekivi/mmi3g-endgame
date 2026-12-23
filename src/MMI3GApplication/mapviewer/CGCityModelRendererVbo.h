#ifndef CGCITYMODELRENDERERVBO_H
#define CGCITYMODELRENDERERVBO_H

#pragma interface

#include "CGCityModelRendererBase.h"
#include "CGSceneryTileVbo.h"

class CGCityVertexBuffers {
public:
    CGCityVertexBuffers(int size, int flags, int capacity);
    ~CGCityVertexBuffers();
    void bind(unsigned buffer) __asm__("FUN_093c43fc");
    void unbind() __asm__("FUN_093c3458");
    void releaseAll() __asm__("FUN_093c4e50");
    const void *data(unsigned offset) const { return reinterpret_cast<const void *>(offset + m_buffer->m_data); }

private:
    int m_0[7];
    struct {
        int m_0;
        unsigned m_data;
    } *m_buffer;
    int m_32[26];
};

typedef CHBMapEntry<CGHydraTileId, CGSceneryTileVbo *> CGCityTileEntry;
typedef CHBSortedList<CGCityTileEntry, CHBCompareEntries<CGCityTileEntry, CGCompareTileIds> > CGCityTileMap;
template <> CGCityTileEntry::~CHBMapEntry();
template <> CGCityTileEntry::CHBMapEntry(const CGHydraTileId &key, CGSceneryTileVbo *const &value);
template <> CGCityTileEntry &CGCityTileEntry::operator=(const CGCityTileEntry &other);
template <> CGCityTileEntry &CHBList<CGCityTileEntry>::operator[](int index);
template <> const CGCityTileEntry &CHBList<CGCityTileEntry>::operator[](int index) const;
template <> void CHBList<CGCityTileEntry>::insert(int index, int count, const CGCityTileEntry *values);

struct CGCityTiles : CGCityTileMap {
    CGCityTiles();
    ~CGCityTiles();
    int findKey(const CGHydraTileId &id) const { return find(CGCityTileEntry(id, 0)); }
    int add(const CGHydraTileId &id, CGSceneryTileVbo *const &tile) { return insertSorted(CGCityTileEntry(id, tile)); }
};

class CGCityModelRendererVbo : public CGCityModelRendererBase {
public:
    CGCityModelRendererVbo(int bufferSize, int flags);
    virtual ~CGCityModelRendererVbo();
    virtual int hasFreeMemory() const;
    virtual int isReady() const;
    virtual void newTile(const CGSceneryTilePointer &container);
    virtual void processNewTile();
    virtual void releaseNewTile(const CGHydraTileIdList &ids);
    virtual void removeTile(int index);
    virtual const CGHydraTileId &tileId(int index) const;
    virtual void bindBuffer(int index);
    virtual void unbindBuffer();
    virtual const CGSceneryTile &tile(int index) const;
    virtual CGSceneryTile &editableTile(int index);
    virtual int tileCount() const;
    virtual void setVertexPointer(int index, int array);
    virtual void setNormalPointer(int index, int array);
    virtual void setTextureCoordinatePointer(int index, int array);

private:
    CGCityTileEntry m_newTile;
    CGCityTiles m_tiles;
    CGCityVertexBuffers m_buffers;
    int m_isLoaded;
};

#endif
