#ifndef CGLAYER_H
#define CGLAYER_H

#pragma interface

#include "CGCollector.h"
#include "CGHydraInterface.h"

extern const char s_CGLayer_cpp[] __asm__("s_099f9c4c");

typedef CHBList<SGContainerElement> SGContainerList;

struct CGLayerChange {
    enum { Tile_Added, Tile_Changed, Tile_Removed, Tile_Replaced };

    CGLayerChange() {}
    void clear()
    {
        m_type = Tile_Removed;
        m_layer = -1;
        m_outdated = -1;
        m_tile = -1;
        m_area.clear();
    }

    unsigned m_type;
    int m_layer;
    unsigned long long m_outdated;
    unsigned long long m_tile;
    SGArea m_area;
};

class CGPointerListBase {
public:
    CGPointerListBase();
    ~CGPointerListBase();

    int m_count;
    int m_capacity;
    void **m_data;
};

template <class T> class CGPointerList : public CGPointerListBase {
public:
    CGPointerList() : m_default(0) {}
    T *&operator[](int index) { return reinterpret_cast<T *&>(at(index)); }
    int count() const { return m_count; }
    void append(T *const &object) { insert(m_count, 1, reinterpret_cast<void *const *>(&object)); }
    void clear() { resize(0, 0); }
    void remove(T *object)
    {
        int index = indexOf(reinterpret_cast<void *const &>(object));
        if (index >= 0)
            remove(index, index);
    }

private:
    void *&at(int index) __asm__("FUN_0805f3e4");
    int indexOf(void *const &object) const __asm__("FUN_0807be4c");
    void insert(int index, int count, void *const *objects) __asm__("FUN_0805f480");
    void resize(int count, void *const &fill) __asm__("FUN_080774b0");
    void remove(int first, int last) __asm__("FUN_080772e0");

    void *m_default;
};

class CGLayerUpdateEvents {
public:
    virtual void processEvent(const int *event) = 0;
};

class CGAreaUpdateReceiver {
public:
    CGAreaUpdateReceiver();
    virtual ~CGAreaUpdateReceiver();
    virtual void handleEvent(const class CGAreaUpdateEvent *event) = 0;

private:
    int m_receiver[3];
};

class CGAreaUpdate : public CGLayerUpdateEvents, public CGAreaUpdateReceiver {
public:
    CGAreaUpdate(IGHydraClient *client, IGTileLayer *layer, int configuration);
    virtual ~CGAreaUpdate();
    virtual void processEvent(const int *event);
    virtual void handleEvent(const CGAreaUpdateEvent *event);
    void requestArea(const CHBList<CGSceneryMapPoint> &points) __asm__("FUN_09267e88");
    void repeat() __asm__("FUN_09268094");
    void cancel() __asm__("FUN_09267b5c");
    int isRunning() const { return m_isRunning; }

private:
    IGHydraClient *m_client;
    IGTileLayer *m_layer;
    int m_configuration;
    int m_isRunning;
};

class CGTileUpdate : public CGLayerUpdateEvents {
public:
    CGTileUpdate(IGHydraClient *client, const CGTileLayerPointer &layer, IGCollector *collector, const unsigned long long &tile,
                 const unsigned long long &outdated, const SGArea &area, int isTileUpdate);
    virtual ~CGTileUpdate();
    virtual void processEvent(const int *event);
    void cancel() { m_isRunning = 0; }

private:
    IGHydraClient *m_client;
    IGCollector *m_collector;
    CGTileLayerPointer m_layer;
    unsigned long long m_tile;
    unsigned long long m_outdated;
    SGArea m_area;
    int m_isTileUpdate;
    int m_isRunning;
};

class CGLayer : public IGTileLayer, public IGHydraClientEvents {
public:
    CGLayer(IGHydraClient *client, CGLayerDescription *description, IGCollector *collector, int configuration, int *mutex, int *statistics);
    virtual ~CGLayer();
    virtual void addReference();
    virtual void addObjectReference();
    virtual void release();
    virtual void releaseObject();
    virtual void requestArea(const CGArea &area, const CGArea &drawArea, int scale, int isUpdate);
    virtual void setTilesInArea(const SGContainerList &tiles);
    virtual void setDummyTilesInArea();
    virtual void addTile(const CGTilePointer &tile, const unsigned long long &outdated, int mode);
    virtual int id();
    virtual int isInScale(int scale);
    virtual int dataType();
    virtual const CGLayerDescription *description();
    virtual void cancelUpdate();
    virtual void tileUpdateDone(class CGTileUpdate *update, int isTileUpdate);
    virtual void areaUpdateDone(int isSuccessful);
    virtual int isValid();
    virtual void collectTiles(CGTileList &tiles);
    virtual void removeTiles();
    virtual void setObsolete();
    virtual int isObsolete();
    virtual void setZoomLevel(const int &level);
    virtual unsigned zoomLevel();
    virtual void setPitchAngle(const int &angle);
    virtual int pitchAngle();
    virtual int isDiscarded();
    virtual void processEvent(const int *event);

private:
    int containsRequested(const unsigned long long &id) __asm__("FUN_09264b90");
    CGTilePointer &findTile(const unsigned long long &id, CGTileList &tiles) __asm__("FUN_09264c1c");
    int isTileInDrawArea(const SGContainerElement &tile) __asm__("FUN_09265580");
    void sortTiles(SGContainerList &tiles, SGContainerList &sorted) __asm__("FUN_09265db0");
    void removeTile(const unsigned long long &id) __asm__("FUN_092662bc");
    void collectTilesInArea(const SGContainerList &tiles, int isNewRequest) __asm__("FUN_09266730");

    static void clear(SGContainerList &tiles)
    {
        tiles.resize(0, SGContainerElement());
        tiles.squeeze();
    }
    static void clear(CGTileList &tiles)
    {
        tiles.resize(0, CGTilePointer());
        tiles.squeeze();
    }

    CGLayerDescription *const m_description;
    IGCollector *m_collector;
    IGHydraClient *m_client;
    int *m_mutex;
    CGTileList m_tiles;
    CGTileList m_newTiles;
    SGContainerList m_delayedTiles;
    SGContainerList m_requestedTiles;
    SGContainerList m_tilesInArea;
    CGPointerList<CGTileUpdate> m_updates;
    CGPointerList<CGTileUpdate> m_pendingUpdates;
    int m_configuration;
    CGAreaUpdate m_areaUpdate;
    int m_references;
    int m_objectReferences;
    CGArea m_area;
    CGArea m_drawArea;
    int m_burst;
    int m_isUpdateRequested;
    int m_isObsolete;
    int m_scale;
    int m_zoomLevel;
    int m_pitchAngle;
    int *m_statistics;
};

#endif
