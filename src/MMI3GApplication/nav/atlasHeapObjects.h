#ifndef ATLASHEAPOBJECTS_H
#define ATLASHEAPOBJECTS_H

#pragma interface

#include "CGHeapObject.h"

class CAtlasSurfaceModule;
struct SAtlasSurfaceData;

extern CGHeapMutex atlasHeapMutex __asm__("d_09a6c170") __attribute__((weak));
extern CGHeapMutex gdbHeapMutex __asm__("d_09a6c110");

class CAtlasSurfaceTile : public CGHeapObject {
public:
    CAtlasSurfaceTile(int source);
    static int create(SAtlasSurfaceData *data, unsigned long long key, int limit, int owner, int source, CAtlasSurfaceTile *&tile) __asm__("FUN_08ca7a80");
    virtual ~CAtlasSurfaceTile();
};

class CAtlasModuleSlot {
public:
    void set(CGHeapObject *module) __asm__("FUN_08cc4974");

private:
    CGHeapObject *m_module;
};

struct SSoarSpan {
    void clear()
    {
        m_first = 0;
        m_last = 0;
    }

    int m_first;
    int m_last;
};

class CAtlasSoarTerrainModule : public CGHeapObject {
public:
    CAtlasSoarTerrainModule(int owner, const CGHeapReference &source);
    virtual ~CAtlasSoarTerrainModule();
    static int create(int owner, const CGHeapReference &source, CAtlasModuleSlot &slot) __asm__("FUN_08ca69a0");
    int loadServiceContainer() __asm__("FUN_08ca58c4");

private:
    int m_owner;
    CGHeapReference m_source;
    char m_isLoaded;
    float m_height;
    int m_44;
    int m_48;
    int m_52;
    SSoarSpan m_rows;
    SSoarSpan m_columns;
    int m_72;
};

struct SAtlasSurfaceEntry {
    unsigned long long m_key;
    CGHeapHandle m_handle;
    char m_loadCount;

    int holds(unsigned long long key) const { return m_key == key; }
    int isLoading() const { return m_loadCount; }
    int isPending() const { return m_handle.isPending(); }
    CGHeapObject *object() const { return m_handle.object(); }
    void clear() { m_key = -1; m_loadCount = 0; }
};

class CAtlasSurfaceLevel : public CGHeapObject, public CGHeapListener {
public:
    CAtlasSurfaceLevel(CGHeapReference source, int owner, int index);
    virtual ~CAtlasSurfaceLevel();
    int getTile(unsigned long long key, CGHeapReference &tile) __asm__("FUN_08ca7478");
    virtual int loadObject(CGHeapHandle &handle, unsigned index);
    virtual void table12();

private:
    enum { ENTRIES = 36 };

    CAtlasSurfaceModule *module() const { return reinterpret_cast<CAtlasSurfaceModule *>(m_source.get()); }

    CGHeapReference reference(SAtlasSurfaceEntry &entry, unsigned index)
    {
        return CGHeapReference(entry.m_handle, this, m_owner, index);
    }

    void acquire(CGHeapLock &lock, SAtlasSurfaceEntry &entry, unsigned index, CGHeapReference &tile)
    {
        entry.m_loadCount++;
        lock.unlock();
        tile.assign(reference(entry, index));
        lock.lock(&atlasHeapMutex);
        entry.m_loadCount--;
    }

    int m_owner;
    CGHeapReference m_source;
    unsigned char m_index;
    SAtlasSurfaceEntry m_entries[ENTRIES];
};

class CAtlasLevelSlot {
public:
    CAtlasLevelSlot() {}
    void clear() __asm__("FUN_08cc4954");
    void set(CAtlasSurfaceLevel *level) __asm__("FUN_08cc4974");
    int isUsed() const { return m_level.get() != 0; }
    CAtlasSurfaceLevel *level() const { return reinterpret_cast<CAtlasSurfaceLevel *>(m_level.get()); }

private:
    CGHeapReference m_level;
};

class CAtlasSurfaceModule : public CGHeapObject {
public:
    CAtlasSurfaceModule(int owner, const CGHeapReference &source);
    virtual ~CAtlasSurfaceModule();
    static int create(int owner, const CGHeapReference &source, CAtlasModuleSlot &slot) __asm__("FUN_08ca70f0");
    int loadServiceContainer() __asm__("FUN_08ca6b68");
    int createSurfaceLevels() __asm__("FUN_08ca6e50");
    int destroySurfaceLevels() __asm__("FUN_08ca6a60");
    int loadContainer(int a, int b, long long key) __asm__("FUN_08ca6b48");
    int getTile(unsigned long long key, CGHeapReference &tile) __asm__("FUN_08ca6b0c");
    CGHeapReference container() const { return m_source; }
    int limit() const { return m_limit; }
    int owner() const { return m_owner; }

private:
    enum { SLOTS = 32 };

    int m_owner;
    CGHeapReference m_source;
    int m_count;
    unsigned char m_capacity;
    int m_44;
    int m_limit;
    CAtlasLevelSlot m_slots[SLOTS];
};

class CGdbDatabase;

class CGdbClusterPointer : public CGHeapReference {
public:
    CGdbClusterPointer() {}
    CGdbClusterPointer(CGHeapHandle &handle);
    CGdbClusterPointer(CGHeapHandle &handle, CGHeapListener *listener, int owner, int index);
};

struct SGdbLevelEntry {
    SGdbLevelEntry();

    int m_0;
    int m_4;
    short m_x;
    short m_y;
    CGHeapHandle m_handle;
};

class CGdbLevel : public CGHeapObject, public CGHeapListener {
public:
    CGdbLevel(CGdbDatabase *database, int clusterCount);
    virtual ~CGdbLevel();
    static CGdbLevel *create(CGdbDatabase *database, int clusterCount) __asm__("FUN_08cae4b4");
    void setPosition(const int &index, short x, short y) __asm__("FUN_08cae414");
    void releaseClusters() __asm__("FUN_08cae4fc");
    void formatName(char *text) __asm__("FUN_08cae580");
    CGdbClusterPointer getCluster(int index, int a, int b, int c) __asm__("FUN_08cae5a0");
    CGdbClusterPointer getCluster(int x, int y, int a, int b, int c) __asm__("FUN_08cae680");
    void getClusterBounds(int x, int y, CGdbDatabase *database, int &xMin, int &yMin, int &xMax, int &yMax) __asm__("FUN_08cae7a4");
    virtual void table11();
    virtual void table12();

private:
    int m_number;
    int m_clusterWidth;
    int m_clusterHeight;
    short m_xShift;
    short m_yShift;
    int m_48[19];
    int m_columns;
    int m_128;
    int m_clusterCount;
    int m_136[217];
    CGdbDatabase *m_database;
    SGdbLevelEntry m_entries[1];
};

struct SGdbClusterTile {
    int m_0[4];
    CGHeapHandle m_handle;
};

class CGdbCluster : public CGHeapObject, public CGHeapListener {
public:
    virtual ~CGdbCluster();
    void releaseTiles() __asm__("FUN_08cb072c");
    int requestTile(const void *header, const void *level, CGHeapHandle &handle) __asm__("FUN_08caefb8");
    int requestTile(const void *header, const void *level, CGHeapHandle &handle, int *offsetSize, int *tableSize, int *headerSize) __asm__("FUN_08caef1c");
    virtual void table11();
    virtual void table12();

private:
    int m_32[7];
    SGdbClusterTile *m_tiles;
    short m_64[9];
    unsigned short m_count;
};

class CGdbTileElementBag : public CGHeapObject {
public:
    virtual ~CGdbTileElementBag();
    int state() const __asm__("FUN_08caab24");
    void addUserLock() __asm__("FUN_08caaf74");
    void releaseUserLock() __asm__("FUN_08caafb4");

private:
    int m_28[11];
    int m_isLoaded;
    int m_isIncomplete;
    int m_isBroken;
    int m_84[34];
    int m_userLockCounter;
};

#endif
