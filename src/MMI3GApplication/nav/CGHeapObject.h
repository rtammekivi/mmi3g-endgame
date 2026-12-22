#ifndef CGHEAPOBJECT_H
#define CGHEAPOBJECT_H

#pragma interface

#include "CGHydraScope.h"

class CGHeapObject {
public:
    CGHeapObject();
    CGHeapObject(int kind, int size);
    virtual ~CGHeapObject();
    virtual void object2();
    virtual void object3();
    virtual void object4();
    virtual void object5();
    virtual void object6();
    virtual void object7();
    virtual void object8();
    virtual void object9();
    virtual void object10();
    static void operator delete(void *object) __asm__("FUN_080b6afc");

private:
    char m_object[24];
};

class CGHeapListener {
public:
    virtual void released();
};

class CGHeapReference {
public:
    CGHeapReference(const CGHeapReference &other);
    ~CGHeapReference();

private:
    int m_object;
};

class CGHeapHandle {
public:
    ~CGHeapHandle();
    void clear() __asm__("FUN_080b8e50");

private:
    int m_0[2];
};

#endif
