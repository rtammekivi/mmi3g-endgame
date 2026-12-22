#ifndef CGDBROUTETILELIST_H
#define CGDBROUTETILELIST_H

#include "CGdbRouteTile.h"

#pragma interface

struct CGdbRouteTileEntry {
    CGdbRouteTileEntry();

    unsigned m_tileId;
    CHeapObjectBasePointer m_tile;
};

class CGdbRouteTileList : public CHeapObject {
public:
    enum { MaximumTileAmount = 250 };

    CGdbRouteTileList(CHeapObjectBasePointer *selfReference);
    virtual ~CGdbRouteTileList();
    virtual int isFree() __asm__("FUN_08cb73f0");
    virtual int getTimestamp() __asm__("FUN_08cb7438");
    virtual void getDescription(char *description) __asm__("FUN_08cb7444");

    CGdbRouteTilePointer getTile(unsigned tileId) __asm__("FUN_08cb747c");
    void insertTile(const CGdbRouteTilePointer &tilePtr) __asm__("FUN_08cb71d0");
    int removeTiles(int keepFree, int maximumAmount, unsigned *tileIds, TGdbRouteTileHeader *headers)
        __asm__("FUN_08cb732c");

    int m_usedAmount;
    CGdbRouteTileEntry m_tiles[MaximumTileAmount];
};

#endif
