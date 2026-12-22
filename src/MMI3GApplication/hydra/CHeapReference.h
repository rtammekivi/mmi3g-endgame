#ifndef CHEAPREFERENCE_H
#define CHEAPREFERENCE_H

#pragma interface

#include "CHeapObject.h"

class CHeapReference {
public:
    CHeapReference() : m_object(0) {}
    CHeapReference(const CHeapReference &other);
    ~CHeapReference();
    CHeapReference &operator=(const CHeapReference &other);
    void release() __asm__("FUN_08cc4954");
    void set(CHeapObject *object) __asm__("FUN_08cc4974");
    CHeapObject *get() const { return m_object; }
    CHeapObject *operator->() const { return m_object; }

    CHeapObject *m_object;
};

#endif
