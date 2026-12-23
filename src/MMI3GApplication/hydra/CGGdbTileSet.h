#ifndef CGGDBTILESET_H
#define CGGDBTILESET_H

#pragma interface

#include "CGGdbHeapContainers.h"

class CGGdbCoordinateRectSet;

struct SGGdbClusterTile {
    int m_0[3];
    int m_size;
};

class CGGdbCluster : public CHeapObject {
public:
    CGGdbCluster();
    SGGdbClusterTile *getTileHeader(int index) __asm__("FUN_08caee8c");
    int findTile(int id, int isExact, CGGdbDatabase *gdb) __asm__("FUN_08cafae0");
    void getTileArea(CGGdbLevel *level, int index, int &left, int &bottom, int &right, int &top)
        __asm__("FUN_08cafc18");
    CGGdbTileReference getTile(int index, CGGdbDatabase *gdb, CGGdbLevel *level, int *isLoaded, int option)
        __asm__("FUN_08cb04d8");
};

class CGGdbClusterReference : public CHeapReference {
public:
    int isValid() const { return m_object != 0; }
    CGGdbCluster *operator->() const { return static_cast<CGGdbCluster *>(m_object); }
};

class CGGdbTileSetIterator {
public:
    enum { Base = 1, Replacement = 2, Strict = 8 };
    enum { NoTile = -1 };

    CGGdbTileSetIterator(CGGdbDatabase *gdb, unsigned flags, CGGdbCoordinateRectSet *missing);
    void init(short level, int left, int bottom, int right, int top, int isStarted) __asm__("FUN_08caa870");
    int isClusterValid() __asm__("FUN_08caa088");
    int nextCluster() __asm__("FUN_08caa0ba");
    CGGdbClusterReference getCluster(int isUnlocked, int isBoundsOnly) __asm__("FUN_08caa0ec");
    int openCluster(int isRestart) __asm__("FUN_08caa79c");
    int nextClusterTile(int isRestart) __asm__("FUN_08caa41c");
    int getTileId() __asm__("FUN_08caa9f4");
    int getState() __asm__("FUN_08caab24");

    int m_0[33];
};

int getAttributesSize(unsigned short amount, int hasFlags, const CGGdbTileReference &tile, unsigned short *offset)
    __asm__("FUN_08cab064");

#endif
