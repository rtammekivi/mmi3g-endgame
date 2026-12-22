#ifndef CHEAPOBJECTPOINTER_H
#define CHEAPOBJECTPOINTER_H

#pragma interface

#include "CHeapObject.h"
#include "CHeapObjectBasePointer.h"

typedef int Bool;

class CHeapObjectPointerBase {
public:
    CHeapObjectPointerBase() : m_object(0) {}
    CHeapObjectPointerBase(const CHeapObjectPointerBase &other);
    CHeapObjectPointerBase(CHeapObjectBasePointer *pointer);
    CHeapObjectPointerBase(CHeapObjectBasePointer *pointer, CHeapObjectLoader *loader, CHeapJobQueue *queue,
                           void *context);
    ~CHeapObjectPointerBase();
    void assign(const CHeapObjectPointerBase &other) __asm__("FUN_08cc4914");
    void assign(CHeapObject *object) __asm__("FUN_08cc4974");

    CHeapObject *m_object;
};

template <class TObject>
class CHeapObjectPointer : public CHeapObjectPointerBase {
public:
    CHeapObjectPointer() {}
    CHeapObjectPointer(const CHeapObjectPointer &other) : CHeapObjectPointerBase(other) {}
    CHeapObjectPointer(CHeapObjectBasePointer *pointer) : CHeapObjectPointerBase(pointer) {}
    CHeapObjectPointer(CHeapObjectBasePointer *pointer, CHeapObjectLoader *loader, CHeapJobQueue *queue,
                       void *context)
        : CHeapObjectPointerBase(pointer, loader, queue, context)
    {
    }
    CHeapObjectPointer &operator=(const CHeapObjectPointer &other)
    {
        assign(other);
        return *this;
    }
    TObject *operator->() const { return static_cast<TObject *>(m_object); }
    TObject *get() const { return static_cast<TObject *>(m_object); }
    Bool isNull() const { return m_object == 0; }
};

#endif
