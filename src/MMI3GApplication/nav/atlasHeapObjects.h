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
    CAtlasSurfaceTile(CGHeapHandle *handle);
    static int create(SAtlasSurfaceData *data, unsigned long long key, int limit, int owner, CGHeapHandle *handle, CAtlasSurfaceTile *&tile) __asm__("FUN_08ca7a80");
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
    char m_indexMode;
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
    int isFull() const { return m_capacity >= SLOTS; }

private:
    enum { SLOTS = 32 };

    int m_owner;
    CGHeapReference m_source;
    unsigned m_version;
    unsigned char m_capacity;
    int m_44;
    int m_limit;
    CAtlasLevelSlot m_slots[SLOTS];
};

class CGdbDatabase;
class CGdbLevel;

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
    unsigned short m_blockCount;
    unsigned short m_byteCount;
    CGHeapHandle m_handle;
};

class CGdbLevel : public CGHeapObject, public CGHeapListener {
public:
    CGdbLevel(CGdbDatabase *database, int clusterCount);
    virtual ~CGdbLevel();
    static CGdbLevel *create(CGdbDatabase *database, int clusterCount) __asm__("FUN_08cae4b4");
    void setSize(const int &index, short blockCount, short byteCount) __asm__("FUN_08cae414");
    void releaseClusters() __asm__("FUN_08cae4fc");
    int clusterWidth() const { return m_clusterWidth; }
    int clusterHeight() const { return m_clusterHeight; }
    int width() const { return m_clusterWidth << m_xShift; }
    int height() const { return m_clusterHeight << m_yShift; }
    int columns() const { return m_columns; }
    int rows() const { return m_rows; }
    int hasLayers() const { return m_136[0]; }
    int kind() const { return reinterpret_cast<const char *>(&m_48[18])[0]; }
    int value(int index) const { return m_48[index + 2]; }
    void formatName(char *text) __asm__("FUN_08cae580");
    CGdbClusterPointer getCluster(int index, int isLocked, CGdbDatabase *database, int *state) __asm__("FUN_08cae5a0");
    CGdbClusterPointer getCluster(int x, int y, int isLocked, CGdbDatabase *database, int *state) __asm__("FUN_08cae680");
    void getClusterBounds(int x, int y, CGdbDatabase *database, int &xMin, int &yMin, int &xMax, int &yMax) const __asm__("FUN_08cae7a4");
    virtual int loadObject(CGHeapHandle &handle, unsigned index);
    virtual void table12();

private:
    friend class CGdbCluster;

    int m_number;
    int m_clusterWidth;
    int m_clusterHeight;
    short m_xShift;
    short m_yShift;
    int m_48[19];
    int m_columns;
    int m_rows;
    int m_clusterCount;
    int m_136[217];
    CGdbDatabase *m_database;
    SGdbLevelEntry m_entries[1];
};

struct SGdbTilePosition {
    int m_index;
    const CGdbLevel *m_level;
};

struct SGdbClusterSource;

struct SGdbClusterTile {
    SGdbClusterTile();
    void operator=(const SGdbClusterTile &other) __asm__("FUN_08cb3afc");

    int m_id;
    unsigned char m_widthShift;
    unsigned char m_heightShift;
    unsigned char m_column;
    unsigned char m_row : 7;
    unsigned char m_isLocal : 1;
    int m_position;
    unsigned m_size;
    CGHeapHandle m_handle;
};

class CGdbCluster : public CGHeapObject, public CGHeapListener {
public:
    CGdbCluster(CGdbDatabase *database, SGdbLevelEntry *entry, const CGdbLevel *level, int column, int row, int indexKind, int isComplete);
    virtual ~CGdbCluster();
    static CGdbCluster *create(CGdbDatabase *database, SGdbLevelEntry *entry, const CGdbLevel *level, int position, int column, int row) __asm__("FUN_08caefdc");
    void releaseTiles() __asm__("FUN_08cb072c");
    static int requestHeader(CGdbDatabase *database, const SGdbLevelEntry *entry, const CGdbLevel *level, int position) __asm__("FUN_08caefb8");
    static int requestHeader(CGdbDatabase *database, const SGdbLevelEntry *entry, const CGdbLevel *level, int position, int *indexKind, int *tileCount, int *size) __asm__("FUN_08caef1c");
    SGdbClusterTile *tileHeader(int index) __asm__("FUN_08caee8c");
    int findTile(int x, int y, int isExact) __asm__("FUN_08caf7f8");
    void readTable(SGdbClusterSource *source) __asm__("FUN_08caf3c4");
    void setTileAt(int x, int y, int tile, int isLayer) __asm__("FUN_08caf140");
    void tilePosition(const CGdbLevel *level, int index, int *x, int *y) __asm__("FUN_08cb0088");
    void tileBounds(const CGdbLevel *level, int index, int *left, int *bottom, int *right, int *top) __asm__("FUN_08cafc18");
    CGHeapReference getTile(int index, CGdbDatabase *database, const CGdbLevel *level, int isLocked, int *state) __asm__("FUN_08cb04d8");
    int tileCount() const __asm__("FUN_08caee70");
    int tileAt(int x, int y, const CGdbLevel *level, int isExact) __asm__("FUN_08cafa8c");
    int findTile(int id, int isExact, CGdbDatabase *database) __asm__("FUN_08cafae0");
    int tileId(int x, int y, CGdbDatabase *database, const CGdbLevel *level) __asm__("FUN_08cafb88");
    virtual int loadTile(CGHeapHandle &basePtr, const SGdbTilePosition &position);
    virtual void table12();

private:
    int kind() const { return reinterpret_cast<const char *>(this)[15]; }
    char *data() const { return reinterpret_cast<char *>(m_tiles); }

    CGdbDatabase *m_database;
    SGdbLevelEntry *m_entry;
    int m_left;
    int m_bottom;
    int m_right;
    int m_top;
    unsigned char m_level;
    unsigned char m_column;
    unsigned char m_row;
    SGdbClusterTile *m_tiles;
    int m_loadedCount;
    char *m_index;
    char *m_layers;
    unsigned char m_xShift;
    unsigned char m_yShift;
    short m_indexKind;
    unsigned short m_capacity;
    unsigned short m_count;
    unsigned short m_baseCount;
    char *m_extra;
    short m_extraSize;
};

struct SGdbBagElement;
struct SGdbBagNaming;

struct SGdbBagTexts {
    int m_paintOrderOffset;
    int m_nameOffset;
    int m_textOffset;
    int m_indexOffset;
    int m_namingOffset;
    int m_databaseTextOffset;
};

class CGdbBagContent {
public:
    CGdbBagContent(int count);
    static int elementsSize(unsigned short count) { return count * 48; }
    void setElements(char *data) __asm__("FUN_0925001c");
    void setStrings(char *data) __asm__("FUN_092500e4");
    void setAdditionalNames(char *data) __asm__("FUN_092501b0");
    void setSections(char *data, int count) __asm__("FUN_0925030c");
    void setEnd(char *data) __asm__("FUN_092503ac");
    SGdbBagElement &getElement(unsigned index) __asm__("FUN_08caabac");
    SGdbBagElement *elements() { return reinterpret_cast<SGdbBagElement *>(reinterpret_cast<char *>(this) + m_elementOffset); }
    unsigned short *paintOrder() { return reinterpret_cast<unsigned short *>(reinterpret_cast<char *>(this) + m_texts.m_paintOrderOffset); }
    unsigned short *names() { return m_texts.m_nameOffset ? reinterpret_cast<unsigned short *>(reinterpret_cast<char *>(this) + m_texts.m_nameOffset) : 0; }
    SGdbBagNaming *namings() { return m_texts.m_namingOffset ? reinterpret_cast<SGdbBagNaming *>(reinterpret_cast<char *>(this) + m_texts.m_namingOffset) : 0; }
    unsigned getNumberOfElements() const { return m_count; }
    unsigned getNumberOfNamings() const { return m_namingCount; }
    int hasIndex() const { return m_texts.m_indexOffset != 0; }
    char *text() { return m_texts.m_textOffset ? reinterpret_cast<char *>(this) + m_texts.m_textOffset : 0; }
    char **index() { return m_texts.m_indexOffset ? reinterpret_cast<char **>(reinterpret_cast<char *>(this) + m_texts.m_indexOffset) : 0; }
    void setText(char *text) __asm__("FUN_0925027c");

private:
    friend class CGdbTileElementBag;

    int m_tileKind;
    char m_contentKind;
    unsigned short m_count;
    short m_namedCount;
    unsigned short m_namingCount;
    unsigned short m_firstArea;
    unsigned short m_firstLine;
    unsigned short m_firstPoint;
    unsigned short m_firstOther;
    unsigned short m_firstRoadSign;
    unsigned short m_lastArea;
    unsigned short m_lastLine;
    unsigned short m_lastPoint;
    unsigned short m_areaCount;
    unsigned short m_lineCount;
    unsigned short m_pointCount;
    unsigned short m_otherCount;
    unsigned short m_roadSignCount;
    int m_isShared;
    int m_isLoaded;
    int m_isIncomplete;
    union {
        int m_isBroken;
        short m_52[4];
    };
    int m_60[4];
    int m_76[4];
    unsigned short m_elementOffset;
    short m_94;
    SGdbBagTexts m_texts;
    int m_levelValues[16];
    CGdbDatabase *m_database;
    int m_id;
};

class CGdbTileElementBag : public CGHeapObject {
public:
    CGdbTileElementBag(const CGHeapReference &tile, unsigned short count, int hasSections, unsigned short sectionCount);
    int readElements(const CGHeapReference &reference) __asm__("FUN_08cab654");
    virtual ~CGdbTileElementBag();
    int state() const __asm__("FUN_08caab24");
    void addUserLock() __asm__("FUN_08caaf74");
    void expandStrings(const CGHeapReference &reference) __asm__("FUN_08cab1b4");
    void releaseUserLock() __asm__("FUN_08caafb4");
    void setBroken() __asm__("FUN_08caac9c");
    void createNames(const CGHeapReference &reference) __asm__("FUN_08cab28c");

private:
    CGdbBagContent m_content;
    int m_userLockCounter;
};

#endif
