#ifndef CGGDBHEAPCONTAINERS_H
#define CGGDBHEAPCONTAINERS_H

#pragma interface

#include "CGGdbController.h"
#include "CHeapObject.h"

enum { HeapTileSmall = 9, HeapTileLarge = 10, HeapTileAttributes = 26 };

inline bool isType(int type, int expected)
{
    return type == expected;
}

struct CGGdbTileContainer : CHeapObject {
    CGGdbTileContainer();

    int isInUse() const { return m_usage > 0; }

    int m_28[15];
    int m_usage;
};

struct SGGdbTileAttributes {
    int isInitialized() const { return m_isInitialized; }

    int m_0[12];
    int m_isInitialized;
    int m_52[35];
};

struct CGGdbTileAttributesContainer : CHeapObject {
    CGGdbTileAttributesContainer();

    int isInUse() const { return m_usage > 0; }

    SGGdbTileAttributes m_attributes;
    int m_usage;
};

bool releaseContainer(CGGdbTileContainer *container) __asm__("FUN_08cac130");
void releaseContainer(CGGdbTileAttributesContainer *container) __asm__("FUN_08caafb4");

struct SGGdbContainer {
    enum { Tile = 1, RouteTile = 2, RawRoute = 3 };
};

class CGGdbTileReference : public CHeapReference {
public:
    int isValid() const { return m_object != 0; }
    CGGdbTileContainer *get() const { return static_cast<CGGdbTileContainer *>(m_object); }
};

class CGGdbTileAttributesReference : public CHeapReference {
public:
    int isValid() const { return m_object != 0; }
    CGGdbTileAttributesContainer *get() const { return static_cast<CGGdbTileAttributesContainer *>(m_object); }
};

CGGdbTileReference loadTile(CGGdbDatabase *gdb, unsigned index, int isWaiting, unsigned level) __asm__("FUN_08cb2fc4");
CGGdbTileAttributesReference createTileAttributes(CGGdbTileContainer *tile, int option) __asm__("FUN_08cace90");
void initialize(CGGdbTileAttributesContainer *container, const CGGdbTileReference &tile) __asm__("FUN_08cab28c");
int addReference(CGGdbTileContainer *container) __asm__("FUN_08cac0ec");
void addReference(CGGdbTileAttributesContainer *container) __asm__("FUN_08caaf74");

#endif
