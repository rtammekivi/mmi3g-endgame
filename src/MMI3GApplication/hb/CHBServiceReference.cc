/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN19CHBServiceReferenceC1EP16CHBServiceObject=0x08c74eec _ZN19CHBServiceReferenceD1Ev=0x08c74f10 */
#include "CHBServiceReference.h"

void CHBServiceObject::release()
{
    if (m_references > 1)
        m_references--;
    else
        delete this;
}

CHBServiceReference::CHBServiceReference(CHBServiceObject *object) : m_object(object)
{
    if (!object)
        m_object = &emptyService;
    else
        object->retain();
}

CHBServiceReference::~CHBServiceReference()
{
    if (m_object != &emptyService)
        m_object->release();
}

CHBServiceReference &CHBServiceReference::operator=(const CHBServiceReference &other)
{
    if (this != &other) {
        if (m_object != &emptyService)
            m_object->release();
        m_object = other.m_object;
        if (m_object != &emptyService)
            m_object->retain();
    }
    return *this;
}
