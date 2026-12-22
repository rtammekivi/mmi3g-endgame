#ifndef CTRAILTILE_H
#define CTRAILTILE_H

#pragma interface

#include "CHeapManagement.h"
#include "CHeapObjectPointer.h"
#include "CGnTrace.h"

typedef unsigned UInt32;

namespace IsDb {

struct STrailPoint {
    int m_values[6];
};

class CTrailBounds {
public:
    CTrailBounds();

    int m_values[6];
};

class CTrailTile;

class CTrailTilePointer : public CHeapObjectPointerBase {
public:
    CTrailTilePointer();
};

class CTrailTile : public CHeapObject {
public:
    enum { Type = 20 };

    CTrailTile(UInt32 amount);
    virtual ~CTrailTile();
    virtual void getDescription(char *description);
    static void *operator new(unsigned size, CHeapManagement *management, unsigned additional) throw()
        __asm__("FUN_080b7314");
    static CTrailTilePointer create(UInt32 amount, CHeapManagement &heap) __asm__("FUN_08cf0cc4");
    void addUserLock() __asm__("FUN_08cf0d28");
    void releaseUserLock() __asm__("FUN_08cf0d50");
    STrailPoint *getPoints() __asm__("FUN_08ca15d0");

    int m_userLockCounter;
    CTrailBounds m_bounds;
    int m_pointAmount;
    UInt32 m_capacity;
    UInt32 m_dataSize;
    UInt32 m_maximumAmount;
};

}

#endif
