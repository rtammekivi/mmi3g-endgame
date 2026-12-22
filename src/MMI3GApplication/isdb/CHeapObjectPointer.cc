/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN18CHeapObjectPointerC2ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuei=0x08cc48cc */
#include "CHeapObjectPointer.h"

CHeapObjectPointer::CHeapObjectPointer(const CHeapObjectPointer &other) : m_object(other.m_object)
{
    if (m_object)
        m_object->addReference();
}

CHeapObjectPointer::CHeapObjectPointer(CHeapObjectBasePointer &pointer, CHeapObjectLoader *loader, CHeapJobQueue *queue,
                                       int context)
    : m_object(pointer.getAndAdd(loader, queue, (void *)context))
{
}

CHeapObjectPointer &CHeapObjectPointer::operator=(const CHeapObjectPointer &other)
{
    if (&other != this && m_object != other.m_object) {
        if (m_object)
            m_object->release();
        m_object = other.m_object;
        if (m_object)
            m_object->addReference();
    }
    return *this;
}

void CHeapObjectPointer::set(CHeapObject *object)
{
    if (m_object != object) {
        if (m_object)
            m_object->release();
        m_object = object;
        if (object)
            object->addReference();
    }
}
