#ifndef CGDBROUTETILE_H
#define CGDBROUTETILE_H

#include "CHeapObject.h"
#include "CHeapObjectPointer.h"

#pragma interface

struct TGdbRouteTileHeader {
    unsigned m_values[4];
};

class CGdbRouteTile : public CHeapObject {
public:
    CGdbRouteTile(CHeapObjectBasePointer *selfReference);
    virtual ~CGdbRouteTile();
    virtual void getDescription(char *description) __asm__("FUN_08cb7680");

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
    CGdbRouteTilePointer(CHeapObjectBasePointer &pointer) : CHeapObjectPointer(pointer) {}
    CGdbRouteTilePointer(const CGdbRouteTilePointer &other) : CHeapObjectPointer(other) {}

    CGdbRouteTile *operator->() const { return (CGdbRouteTile *)m_object; }
};

#endif
