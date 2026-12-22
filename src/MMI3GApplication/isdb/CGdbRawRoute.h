#ifndef CGDBRAWROUTE_H
#define CGDBRAWROUTE_H

#include "CHeapObject.h"
#include "CHeapObjectPointer.h"

#pragma interface

class CGdb;

class CGdbRawRoute : public CHeapObject {
public:
    CGdbRawRoute(unsigned numberOfVectors, unsigned short numberOfLevels);
    virtual ~CGdbRawRoute();

    static CGdbRawRoute *create(unsigned numberOfVectors, CGdb *gdb) __asm__("FUN_08cbbef4");
    void freeAllConvRoutes() __asm__("FUN_08cbc1a8");
    void checkEntryAndExitConsistency() __asm__("FUN_08cbc5c8");

    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_isObsolete;
};

class CGdbRawRoutePointer : public CHeapObjectPointer {
public:
    CGdbRawRoutePointer();
    CGdbRawRoutePointer(const CGdbRawRoutePointer &other);

    CGdbRawRoutePointer &operator=(const CGdbRawRoutePointer &other) __asm__("FUN_08cbbe0c");
    CGdbRawRoute *operator->() const { return (CGdbRawRoute *)m_object; }
};

#endif
