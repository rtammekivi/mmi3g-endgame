#ifndef CLITPOITILE_H
#define CLITPOITILE_H

#include "CHeapObject.h"
#include "CHeapObjectPointer.h"

#pragma interface

class CISLitIterator;

struct CLitPoiTileEntry {
    char m_data[32];
};

class CLitPoiTile : public CHeapObject {
public:
    CLitPoiTile(CISLitIterator &parser, unsigned poiAmount, int tileIndex);
    virtual ~CLitPoiTile();
    virtual void getDescription(char *description) __asm__("FUN_08cdf2b8");

    int addUserLock() __asm__("FUN_08cdf2e8");
    int releaseUserLock() __asm__("FUN_08cdf328");

    int m_userLockCounter;
    unsigned m_poiAmount;
    int m_tileIndex;
};

class CLitPoiTilePointer : public CHeapObjectPointer {
public:
    CLitPoiTilePointer();
    CLitPoiTilePointer(CHeapObjectBasePointer &pointer);
    CLitPoiTilePointer(const CLitPoiTilePointer &other) : CHeapObjectPointer(other) {}

    CLitPoiTilePointer &operator=(const CLitPoiTilePointer &other) __asm__("FUN_08cdeebc");
    CLitPoiTile *getTile() const __asm__("FUN_08cdeed8");
};

CLitPoiTilePointer createLitPoiTile(CISLitIterator &parser, CHeapManagement *management, int tileIndex)
    __asm__("FUN_08cdf1e8");

#endif
