#ifndef CGLOADER_H
#define CGLOADER_H

#pragma interface

#include "CGFileResource.h"
#include "CHeapManagement.h"
#include "CHeapObject.h"
#include "CHeapReference.h"

class COrionLoader {
public:
    virtual void load();
};

class CGLoader : public CHeapObject, public COrionLoader {
public:
    CGLoader();
    static bool create(CHeapManagement *heap, CHeapReference &loader) __asm__("FUN_09246200");
    void addResource(CGResource *resource, unsigned index) __asm__("FUN_092462a0");
    bool hasResource(CGResource *resource) __asm__("FUN_09246318");
    int canAddResource(CGResource *resource, unsigned index) __asm__("FUN_09246340");
    CGResource *getResource(unsigned index) __asm__("FUN_092463cc");
    void removeResources() __asm__("FUN_092463de");
    unsigned long long getSize() __asm__("FUN_092463fa");
    void setValid() __asm__("FUN_09246648");
};

#endif
