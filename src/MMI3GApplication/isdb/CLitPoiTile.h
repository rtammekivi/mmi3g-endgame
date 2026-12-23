#ifndef CLITPOITILE_H
#define CLITPOITILE_H

#include "CHeapObject.h"
#include "CHeapObjectPointer.h"

#pragma interface

class CISLitDatabaseIterator;
class CLitPoiTileDb;

struct CLitPoiTileEntry {
    enum { FlagPhone = 2, FlagAddress = 4, FlagBrand = 8 };

    int m_x;
    int m_y;
    unsigned short m_type;
    unsigned short m_value;
    unsigned char m_multiple;
    unsigned char m_flags;
    char m_priority;
    char m_kind;
    short m_amount;
    short m_scale;
    short m_recordNumber;
    int m_brand;
    int m_address;
};

struct CLitPoiTileHeader {
    CLitPoiTileHeader(unsigned poiAmount, int block);

    unsigned m_poiAmount;
    int m_block;
};

class CLitPoiTile : public CHeapObject {
public:
    CLitPoiTile(CISLitDatabaseIterator &parser, unsigned poiAmount, const CLitPoiTileDb &database);
    virtual ~CLitPoiTile();
    virtual void getDescription(char *description) __asm__("FUN_08cdf2b8");

    int addUserLock() __asm__("FUN_08cdf2e8");
    int releaseUserLock() __asm__("FUN_08cdf328");

    CLitPoiTileEntry *getPois() { return (CLitPoiTileEntry *)(this + 1); }

    int m_userLockCounter;
    CLitPoiTileHeader m_header;
};

class CLitPoiTilePointer : public CHeapObjectPointer {
public:
    CLitPoiTilePointer();
    CLitPoiTilePointer(CHeapObjectBasePointer &pointer);
    CLitPoiTilePointer(const CLitPoiTilePointer &other) : CHeapObjectPointer(other) {}

    CLitPoiTilePointer &operator=(const CLitPoiTilePointer &other) __asm__("FUN_08cdeebc");
    CLitPoiTile *getTile() const __asm__("FUN_08cdeed8");
};

CLitPoiTilePointer createLitPoiTile(CISLitDatabaseIterator &parser, CHeapManagement *management, const CLitPoiTileDb &database)
    __asm__("FUN_08cdf1e8");

#endif
