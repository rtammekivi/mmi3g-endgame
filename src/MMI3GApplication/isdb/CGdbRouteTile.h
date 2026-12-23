#ifndef CGDBROUTETILE_H
#define CGDBROUTETILE_H

#include "CHeapObject.h"
#include "CHeapObjectPointer.h"

#pragma interface

class CGdb;
class CGdbRouteAdministration;
class CGdbRouteMatcher;
class CGdbRouteTilePointer;
class CGdbTilePointer;
class CRouteIdentifier;

struct TGdbRouteTileHeader {
    unsigned m_values[4];
};

class CGdbRouteTile : public CHeapObject {
public:
    CGdbRouteTile(unsigned tileId);
    virtual ~CGdbRouteTile();
    virtual void getDescription(char *description) __asm__("FUN_08cb7680");

    static CGdbRouteTilePointer create(const CRouteIdentifier &identifier, const CGdbTilePointer &tilePtr,
                                       CGdbRouteAdministration &administration, CGdbRouteMatcher &matcher, CGdb *gdb)
        __asm__("FUN_08cb818c");
    int addUserLock() __asm__("FUN_08cb76a0");
    int releaseUserLock() __asm__("FUN_08cb76e4");
    unsigned getTileId() const { return m_tileId; }

    TGdbRouteTileHeader m_header;
    int m_isObsolete;
    int m_48;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    int m_68;
    unsigned m_tileId;
    int m_userLockCounter;
};

class CGdbRouteTilePointer : public CHeapObjectPointer {
public:
    CGdbRouteTilePointer() {}
    CGdbRouteTilePointer(CGdbRouteTile *tile) : CHeapObjectPointer(tile) {}
    CGdbRouteTilePointer(CHeapObjectBasePointer &pointer) : CHeapObjectPointer(pointer) {}
    CGdbRouteTilePointer(const CGdbRouteTilePointer &other) : CHeapObjectPointer(other) {}

    CGdbRouteTile *operator->() const { return (CGdbRouteTile *)m_object; }
};

#endif
