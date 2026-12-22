#ifndef CHEAPOBJECTPOINTER_H
#define CHEAPOBJECTPOINTER_H

#include "CHeapObject.h"
#include "CHeapObjectBasePointer.h"

#pragma interface

class CHeapObjectPointer {
public:
    CHeapObjectPointer() : m_object(0) {}
    CHeapObjectPointer(const CHeapObjectPointer &other);
    CHeapObjectPointer(CHeapObject *object);
    CHeapObjectPointer(CHeapObjectBasePointer &pointer);
    CHeapObjectPointer(CHeapObjectBasePointer &pointer, CHeapObjectLoader *loader, CHeapJobQueue *queue, int context);
    ~CHeapObjectPointer();

    CHeapObjectPointer &operator=(const CHeapObjectPointer &other) __asm__("FUN_08cc4914");
    void clear() __asm__("FUN_08cc4954");
    void set(CHeapObject *object) __asm__("FUN_08cc4974");
    int isNull() const { return m_object == 0; }
    int isValid() const { return m_object != 0; }

protected:
    CHeapObject *m_object;
};

#endif
