#ifndef CHEAPOBJECT_H
#define CHEAPOBJECT_H

#pragma interface

#include "CMutex.h"

class CHeapObject;

class CHeapLock {
public:
    CHeapLock(CMutex &mutex);
    ~CHeapLock();

    int m_0[2];
};

class CHeapReference {
public:
    void release(CHeapObject *object) __asm__("FUN_080b8c00");
    void move(CHeapObject *object, int force) __asm__("FUN_080b8c60");
    void set(CHeapObject *object) __asm__("FUN_080b8d88");
};

class CHeapStatisticsUser {
public:
    void addReferencedMemory(unsigned size) __asm__("FUN_080b7c5c");
    void removeReferencedMemory(unsigned size) __asm__("FUN_080b7c98");
};

struct CHeapObjectType {
    enum { Destroyed = 2 };
};

class CHeapObject {
public:
    CHeapObject(unsigned char type, CHeapReference *selfReference);
    virtual ~CHeapObject();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void destroy();
    static void *operator new(unsigned size, void *memory, unsigned memorySize) __asm__("FUN_080b6a18");
    static void operator delete(void *) {}
    void addReference() __asm__("FUN_080b6ef0");
    void release() __asm__("FUN_080b6ffc");
    bool isReferencedBy(CHeapObject *const *reference) const __asm__("FUN_080b70f0");
    void addSoftLock() __asm__("FUN_080b717c");
    void releaseSoftLock() __asm__("FUN_080b7244");
    bool isUnused() const __asm__("FUN_080b72f0");
    void setSelfReference(CHeapReference *selfReference) __asm__("FUN_080b7354");
    void move(CHeapObject *target) __asm__("FUN_080b7390");
    void shrink(unsigned size) __asm__("FUN_080b744c");

    volatile int m_time;
    CHeapReference *m_selfReference;
    volatile short m_references;
    unsigned char m_softLocks;
    unsigned char m_type;
    unsigned m_size;
    CHeapObject *m_next;
    CHeapStatisticsUser *m_user;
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
