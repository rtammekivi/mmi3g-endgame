#ifndef CLITPOITILESUBDIRECTORY_H
#define CLITPOITILESUBDIRECTORY_H

#include "CLitPoiTile.h"

#pragma interface

class CLitPoiTileSubDirectory : public CHeapObject {
public:
    enum { SizeOfLitTileSubDirectory = 256 };

    CLitPoiTileSubDirectory(CHeapObjectBasePointer *selfReference);
    virtual ~CLitPoiTileSubDirectory();
    virtual int isFree() __asm__("FUN_08cdf5dc");
    virtual void move(CHeapObject *target) __asm__("FUN_08cdf630");
    virtual void getDescription(char *description) __asm__("FUN_08cdf5c0");

    CLitPoiTilePointer getTile(unsigned short index) __asm__("FUN_08cdf4ec");
    void setTile(int index, const CLitPoiTilePointer &tile) __asm__("FUN_08cdf528");

    int m_lowestTile;
    CHeapObjectBasePointer m_tiles[SizeOfLitTileSubDirectory];
};

class CLitPoiTileSubDirectoryPointer : public CHeapObjectPointer {
public:
    CLitPoiTileSubDirectoryPointer(CHeapObjectBasePointer &pointer) : CHeapObjectPointer(pointer) {}

    CLitPoiTileSubDirectory *operator->() const { return (CLitPoiTileSubDirectory *)m_object; }
};

#endif
