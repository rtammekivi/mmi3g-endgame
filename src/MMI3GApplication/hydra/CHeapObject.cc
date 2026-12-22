/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN11CHeapObjectC1EhP22CHeapObjectBasePointer=0x080b6a9c _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZN11CHeapObjectD1Ev=0x080b6c50 _ZN11CHeapObjectD0Ev=0x080b6da0 _ZTV11CHeapObject=0x093debf4 _ZN9CHeapLockC1ER6CMutex=0x080b8bb8 _ZN9CHeapLockD1Ev=0x080b8b88 _ZN15CHeapFreeObjectC1Ev=0x080b8990 */
#include "CHeapObject.h"
#include "CHeapManagement.h"
#include "CHeapObjectBasePointer.h"
#include "CGnSystem.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceDestroy __asm__("d_093df014");
extern const CGnTraceContext traceAddReferenceOwner __asm__("d_093df020");
extern const CGnTraceContext traceAddReferenceCount __asm__("d_093df02c");
extern const CGnTraceContext traceRelease __asm__("d_093df038");
extern const CGnTraceContext traceAddSoftLock __asm__("d_093df044");
extern const CGnTraceContext traceReleaseSoftLock __asm__("d_093df050");
extern const CGnTraceContext traceMove __asm__("d_093df05c");
extern const CGnTraceContext traceShrink __asm__("d_093df068");
extern const char s_noSelfReference[] __asm__("s_093dec7c");
extern const char s_destructReferenced[] __asm__("s_093dec94");
extern const char s_destructSoftLocked[] __asm__("s_093decf4");
extern const char s_noSoftLock[] __asm__("s_093ded1c");
extern const char s_referencesNotZero[] __asm__("s_093ded2c");
extern const char s_noReferences[] __asm__("s_093ded6c");
extern const char s_isOwner[] __asm__("s_093deda0");
extern const char s_initialReference[] __asm__("s_093dedc8");
extern const char s_hasReferences[] __asm__("s_093dedf0");
extern const char s_referencesZero[] __asm__("s_093dedfc");
extern const char s_referencesPositive[] __asm__("s_093dee3c");
extern const char s_referencesNotPositive[] __asm__("s_093dee5c");
extern const char s_hasSoftLock[] __asm__("s_093deef8");
extern const char s_softLockWraparound[] __asm__("s_093def08");
extern const char s_highSoftLocks[] __asm__("s_093def28");
extern const char s_fewSoftLocks[] __asm__("s_093def40");
extern const char s_softLocksZero[] __asm__("s_093def74");
extern const char s_sizeSmaller[] __asm__("s_093defd0");
extern const char s_canNotShrink[] __asm__("s_093defe4");

inline void CHeapObject::operator delete(void *)
{
}

CHeapObject::CHeapObject(unsigned char type, CHeapObjectBasePointer *selfReference) : m_management(0)
{
    CHeapLock lock(heapObjectMutex);
    m_selfReference = selfReference;
    m_type = type;
    m_time = -1;
    m_references = 0;
    m_softLocks = 0;
}

CHeapObject::~CHeapObject()
{
    CGnTraceScope trace(&traceDestroy);
    if (m_selfReference) {
        GN_ASSERT(&traceDestroy, GnWarning, 80, s_noSelfReference,
                  (s_destructReferenced, m_references, m_type, m_size, m_time));
        m_selfReference->checkPointer(this);
        m_selfReference->set(0);
        m_selfReference = 0;
    }
    if (m_softLocks)
        GN_ASSERT(&traceDestroy, GnWarning, 87, s_noSoftLock, (s_destructSoftLocked, m_softLocks));
    if (m_references == 0)
        m_type = CHeapObjectType::Destroyed;
    else if (m_references != 0)
        GN_ASSERT(&traceDestroy, GnError, 95, s_noReferences,
                  (s_referencesNotZero, m_references, m_type, m_size, m_time));
}

void CHeapObject::addReference()
{
    heapObjectMutex.lock();
    if (m_references == 0 && m_time != -1)
        GN_LIGHT_ASSERT(heapMutex.isOwner(), &traceAddReferenceOwner, GnError, 123, s_isOwner,
                        (s_initialReference));
    ++m_references;
    GN_LIGHT_ASSERT(m_references != 0, &traceAddReferenceCount, GnError, 128, s_hasReferences, (s_referencesZero));
    if (m_management && m_references == 1)
        m_management->addReferencedMemory(m_size);
    heapObjectMutex.unlock();
}

void CHeapObject::release()
{
    heapObjectMutex.lock();
    if (m_references > 0) {
        --m_references;
        if (m_references == 0) {
            m_time = -1;
            CHeapManagement *management = m_management;
            unsigned size = m_size;
            heapObjectMutex.unlock();
            if (!m_selfReference)
                destroy();
            if (management)
                management->removeReferencedMemory(size);
            m_time = getHeapTime();
            return;
        }
    } else {
        GN_LIGHT_ASSERT(m_references > 0, &traceRelease, GnError, 184, s_referencesPositive,
                        (s_referencesNotPositive, m_references, m_type, m_size, m_time));
    }
    heapObjectMutex.unlock();
}

bool CHeapObject::isReferencedBy(CHeapObject *const *reference) const
{
    if (*reference == this)
        return m_references == 1;
    return m_references == 0;
}

void CHeapObject::addSoftLock()
{
    CGnTraceScope trace(&traceAddSoftLock);
    heapObjectMutex.lock();
    if (++m_softLocks == 0)
        GN_ASSERT(&traceAddSoftLock, GnError, 280, s_hasSoftLock, (s_softLockWraparound));
    if (m_softLocks >= 100)
        GN_ASSERT(&traceAddSoftLock, GnWarning, 281, s_fewSoftLocks, (s_highSoftLocks));
    heapObjectMutex.unlock();
}

void CHeapObject::releaseSoftLock()
{
    CGnTraceScope trace(&traceReleaseSoftLock);
    heapObjectMutex.lock();
    if (m_softLocks == 0)
        GN_ASSERT(&traceReleaseSoftLock, GnError, 296, s_hasSoftLock, (s_softLocksZero));
    if (m_softLocks)
        m_softLocks--;
    heapObjectMutex.unlock();
}

bool CHeapObject::isUnused() const
{
    return m_time == -1 && m_references == 0 && m_softLocks == 0;
}

void CHeapObject::setSelfReference(CHeapObjectBasePointer *selfReference)
{
    if (selfReference) {
        if (m_selfReference)
            m_selfReference->checkPointer(this);
    } else {
        if (m_selfReference)
            m_selfReference->checkPointerOr(this, 0);
    }
    m_selfReference = selfReference;
}

void CHeapObject::move(CHeapObject *target)
{
    CGnTraceScope trace(&traceMove);
    if (m_references != 0)
        GN_ASSERT(&traceMove, GnError, 454, s_noReferences,
                  (s_referencesNotZero, m_references, m_type, m_size, m_time));
    if (m_references == 0 && m_selfReference) {
        m_selfReference->checkPointer(this);
        m_selfReference->set(target);
        if (!target)
            m_selfReference = 0;
    }
}

void CHeapObject::shrink(unsigned size)
{
    CGnTraceScope trace(&traceShrink);
    CHeapLock lock(heapMutex);
    size = alignHeapSize(size);
    if (size > m_size)
        GN_ASSERT(&traceShrink, GnError, 479, s_sizeSmaller, (s_canNotShrink));
    if (size + 28 < m_size) {
        CHeapObject *rest = new ((char *)this + size, m_size - size) CHeapFreeObject;
        if (m_management && m_references) {
            m_management->removeReferencedMemory(m_size);
            m_management->addReferencedMemory(size);
        }
        m_size = size;
        rest->m_next = m_next;
        m_next = rest;
    }
}
