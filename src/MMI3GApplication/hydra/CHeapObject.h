#ifndef CHEAPOBJECT_H
#define CHEAPOBJECT_H

#pragma interface

#include "CHeapLock.h"

class CHeapJobBase;
class CHeapManagement;
class CHeapObjectBasePointer;

struct CHeapObjectType {
    enum { Allocated = 1, Destroyed = 2 };
};

class CHeapObject {
public:
    CHeapObject(unsigned char type, CHeapObjectBasePointer *selfReference);
    virtual ~CHeapObject();
    virtual int isFree();
    virtual int getTimestamp();
    virtual int isInUse();
    virtual void move(CHeapObject *target) __asm__("FUN_080b7390");
    virtual void onRemove();
    virtual void onLoaded(CHeapJobBase *job);
    virtual void getDescription(char *description);
    virtual void slot9();
    virtual void destroy();
    static void *operator new(unsigned size, void *memory, unsigned memorySize) __asm__("FUN_080b6a18");
    static void *operator new(unsigned size, CHeapManagement *management, unsigned dataSize) __asm__("FUN_080b7314");
    static void operator delete(void *object) __asm__("FUN_080b6afc");
    void addReference() __asm__("FUN_080b6ef0");
    void release() __asm__("FUN_080b6ffc");
    bool isReferencedBy(CHeapObject *const *reference) const __asm__("FUN_080b70f0");
    void addSoftLock() __asm__("FUN_080b717c");
    void releaseSoftLock() __asm__("FUN_080b7244");
    bool isUnused() const __asm__("FUN_080b72f0");
    void setSelfReference(CHeapObjectBasePointer *selfReference) __asm__("FUN_080b7354");
    static void remove(CHeapObject *object) __asm__("FUN_080b9510");
    void shrink(unsigned size) __asm__("FUN_080b744c");

    unsigned getSize() const { return m_size; }
    int isValidObject() const { return (unsigned char)(m_type - 1) > 1; }
    int saveCallIsFree() { return isValidObject() ? isFree() : m_type != CHeapObjectType::Allocated; }

    volatile int m_time;
    CHeapObjectBasePointer *m_selfReference;
    volatile short m_references;
    unsigned char m_softLocks;
    unsigned char m_type;
    unsigned m_size;
    CHeapObject *m_next;
    CHeapManagement *m_management;
};

class CHeapFreeObject : public CHeapObject {
public:
    CHeapFreeObject();
};

extern CMutex heapObjectMutex __asm__("d_09a6c110");
extern CMutex heapMutex __asm__("d_09a6c170");

int getHeapTime() __asm__("FUN_080b6a08");
unsigned alignHeapSize(unsigned size) __asm__("FUN_080b7aa4");

#endif
