#ifndef CHEAPMEMORY_H
#define CHEAPMEMORY_H

#include "CGdbLoader.h"
#include "CHeapManagement.h"
#include "CHeapObjectPointer.h"

#pragma interface

class CHeapMemory : public CHeapObject {
public:
    CHeapMemory(unsigned char type);
    virtual ~CHeapMemory();
    virtual void getDescription(char *description) __asm__("FUN_09253624");
    virtual const void *getMemory() const;
    virtual void *getMemory();
    static int create(unsigned size, CHeapManagement &heap, CHeapObjectPointer &heapMemory) __asm__("FUN_09253578");
};

class CHeapLoadableMemory : public CHeapMemory {
public:
    CHeapLoadableMemory(CGdbLoader *loader, CHeapManagement *heap);
    virtual ~CHeapLoadableMemory();
    virtual void getDescription(char *description) __asm__("FUN_09253938");
    virtual const void *getMemory() const;
    virtual void *getMemory();
    static int create(unsigned size, CHeapManagement &heap, CGdbLoader &loader, CHeapObjectPointer &heapLoadableMemory) __asm__("FUN_092536c4");
    int load(unsigned long long offset, unsigned size) __asm__("FUN_09253780");

private:
    CGdbLoader *m_loader;
    CHeapManagement *m_heap;
};

#endif
