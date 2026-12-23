#ifndef CGDBCLUSTER_H
#define CGDBCLUSTER_H

#include "CHeapObject.h"
#include "CHeapObjectPointer.h"

#pragma interface

class CGdb;
class CGdbElementBagPointer;
class CGdbLevel;
class CGdbTile;

struct CGdbTileEntry {
    CGdbTileEntry();

    void set(const CGdbTileEntry &other) __asm__("FUN_08cb3afc");

    int m_id;
    char m_level;
    char m_x;
    char m_y;
    unsigned m_layer : 7;
    unsigned m_isExternal : 1;
    unsigned m_offset;
    int m_size;
    CHeapObjectBasePointer m_tile;
};

class CGdbTilePointer : public CHeapObjectPointer {
public:
    CGdbTilePointer() {}
    CGdbTilePointer(CHeapObjectBasePointer &pointer) : CHeapObjectPointer(pointer) {}
    CGdbTilePointer(CHeapObjectBasePointer &pointer, CHeapObjectLoader *loader, CHeapJobQueue *queue, int context)
        : CHeapObjectPointer(pointer, loader, queue, context)
    {
    }
    CGdbTilePointer(const CGdbTilePointer &other) : CHeapObjectPointer(other) {}

    CGdbTile *operator->() const { return (CGdbTile *)m_object; }
};

class CGdbCluster;

class CGdbClusterPointer : public CHeapObjectPointer {
public:
    CGdbClusterPointer() {}
    CGdbClusterPointer(const CGdbClusterPointer &other) : CHeapObjectPointer(other) {}

    CGdbCluster *operator->() const { return (CGdbCluster *)m_object; }
};

class CGdbLevel : public CHeapObject {
public:
    CGdbLevel(int number, CGdb *gdb);
    virtual ~CGdbLevel();

    int m_28;
    int m_number;
    int m_tileWidth;
    int m_tileHeight;
    short m_clusterWidthShift;
    short m_clusterHeightShift;
    int m_48;
    unsigned m_scale;
    unsigned m_values[16];
    char m_minimumLevel;
    char m_resolution;
    int m_clusterColumns;
    int m_clusterRows;
    int m_clusterAmount;
    int m_isExtended;
    int m_parameterAmount;
    int m_parameters[213];
    int m_headerOffset;
    int m_headerSize;

    static CGdbLevel *create(CGdb *gdb, unsigned clusterAmount) __asm__("FUN_08cae4b4");
    void freeAll() __asm__("FUN_08cae4fc");
    void setClusterBlock(const int &cluster, unsigned offset, int size) __asm__("FUN_08cae3f4");
    void setClusterSizes(const int &cluster, int first, int second) __asm__("FUN_08cae414");
    CGdbClusterPointer getCluster(int x, int y, int loadAndWait, CGdb *gdb, int *isAvailable) __asm__("FUN_08cae680");
    unsigned *getClusterEnd(int cluster) __asm__("FUN_08cae818");
};

struct CGdbTileRequest {
    CGdbTileRequest(int index, CGdbLevel *level) : m_index(index), m_level(level) {}

    int m_index;
    CGdbLevel *m_level;
};

struct CGdbExtraBlocks {
    const void *find(char type, const CGdb *gdb, int *size) const;

    int m_reserved[6];
    const char *m_data;
    int m_size;
};

static inline void splitTileId(int id, int &x, int &y, int &level)
{
    level = 0;
    x = (unsigned short)id;
    y = (unsigned)id >> 16;
    if (id < 0) {
        if ((unsigned)id >> 30 & 1) {
            level = x >> 8;
            x = (unsigned char)x;
            y = (unsigned char)y;
        } else {
            level = x >> 12;
            x &= 0xfff;
            y &= 0xfff;
        }
    } else if ((unsigned)id >> 15 & 1) {
        level = 1;
        x &= 0x7fff;
    }
}

class CGdbCluster : public CHeapObject, public CHeapObjectLoader {
public:
    CGdbCluster(int tileAmount);
    virtual ~CGdbCluster();
    virtual int isFree() __asm__("FUN_08cb03a4");
    virtual void move(CHeapObject *target) __asm__("FUN_08cb041c");
    virtual void getDescription(char *description) __asm__("FUN_08cb0358");
    virtual int load(CHeapObjectBasePointer *pointer, void *request);
    virtual CHeapManagement *getManagement();

    int findTile(int x, int y, int isRelative) __asm__("FUN_08caf7f8");
    CGdbTilePointer getTile(int index, CGdb *gdb, CGdbLevel *level, int loadAndWait, int *isAvailable)
        __asm__("FUN_08cb04d8");
    CGdbTilePointer getTile(int x, int y, CGdb *gdb, CGdbLevel *level, int loadAndWait, int isRelative)
        __asm__("FUN_08cb0648");
    CGdbTilePointer getTileAtPosition(int x, int y, CGdb *gdb, CGdbLevel *level, int loadAndWait)
        __asm__("FUN_08cb06cc");
    const void *getExtraBlock(char type, const CGdb *gdb, int *size) const __asm__("FUN_08cb0264");
    void freeAll() __asm__("FUN_08cb072c");
    int findTileAtPosition(int x, int y, const CGdbLevel *level, int isRelative) const __asm__("FUN_08cafa8c");
    int findTileIndex(int tile, int isExternal, CGdb *gdb) const __asm__("FUN_08cafae0");
    void getTileIndices(const CGdbLevel &level, int index, int &indexX, int &indexY) __asm__("FUN_08cb0088");
    void getTileBounds(const CGdbLevel *level, int index, int *left, int *bottom, int *right, int *top) const
        __asm__("FUN_08cafc18");

private:
    int m_32;
    int m_36;
    int m_left;
    int m_bottom;
    int m_48;
    int m_52;
    unsigned char m_level;
    unsigned char m_x;
    unsigned char m_y;
    CGdbTileEntry *m_tiles;
    union {
        struct {
            int m_firstLoaded;
            char *m_68;
            char *m_72;
            int m_76;
            short m_80;
            unsigned short m_tileAmount;
            int m_84;
            char *m_88;
            int m_92;
        };
        CGdbExtraBlocks m_extraBlocks;
    };
};

class CGdbTileData {
public:
    int getLeft() const { return m_left; }
    int getBottom() const { return m_bottom; }
    int getRight() const { return m_right; }
    int getTop() const { return m_top; }

private:
    int m_0[5];
    int m_left;
    int m_bottom;
    int m_right;
    int m_top;
    int m_36[2];
};

class CGdbTile : public CHeapObject {
public:
    CGdbTile(CHeapObjectBasePointer *pointer);
    virtual ~CGdbTile();

    void freeAll() __asm__("FUN_08cace54");
    int getId() const __asm__("FUN_08cabf98");
    int getLevel() const __asm__("FUN_08cac020");
    int hasExternalData() const __asm__("FUN_08cac004");
    CGdbElementBagPointer getElementBag(int loadAndWait) __asm__("FUN_08cace90");

    CGdbTileData m_data;
    CGdb *m_gdb;
};

#endif
