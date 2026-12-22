/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN9CHeapLockC1ER6CMutex=0x080b8bb8 _ZN9CHeapLockD1Ev=0x080b8b88  */
#include "CHeapObjectBasePointer.h"
#include "CHeapJobBase.h"
#include "CHeapManagement.h"
#include "CHeapObject.h"
#include "CGnTrace.h"

void setObjectManagement(CHeapObject *object, CHeapManagement *management) __asm__("FUN_080b753c");

extern const CGnTraceContext traceCheckPointer __asm__("d_093dfc40");
extern const CGnTraceContext traceCheckPointerOr __asm__("d_093dfc4c");
extern const CGnTraceContext traceGetAndAddLoading __asm__("d_093dfc58");
extern const CGnTraceContext traceRecovery __asm__("d_093dfc64");
extern const CGnTraceContext traceStartLoading __asm__("d_093dfc70");
extern const CGnTraceContext traceOnLoaded __asm__("d_093dfc7c");
extern const CGnTraceContext traceWaitForLoading __asm__("d_093dfc88");
extern const CGnTraceContext traceGetAndAddResult __asm__("d_093dfc94");
extern const char s_objectUnchanged[] __asm__("s_093df988");
extern const char s_checkFailed[] __asm__("s_093df998");
extern const char s_objectUnchangedOr[] __asm__("s_093df9e8");
extern const char s_notLoading[] __asm__("s_093dfa3c");
extern const char s_accessError[] __asm__("s_093dfa54");
extern const char s_misaligned[] __asm__("s_093dfa98");
extern const char s_multiplyRecovered[] __asm__("s_093dfabc");
extern const char s_noLoadJob[] __asm__("s_093dfb0c");
extern const char s_duplicateLoad[] __asm__("s_093dfb20");
extern const char s_pointer[] __asm__("s_093dfb74");
extern const char s_sometimes[] __asm__("s_093dfb7c");
extern const char s_neverOccurs[] __asm__("s_093dfb94");
extern const char s_object[] __asm__("s_093dfba8");
extern const char s_jobMatches[] __asm__("s_093dfbb0");
extern const char s_invalidLoadJob[] __asm__("s_093dfbf0");
extern const char s_getError[] __asm__("s_093dfc24");

void CHeapObjectBasePointer::checkPointer(CHeapObject *object)
{
    GN_LIGHT_ASSERT(m_object == object, &traceCheckPointer, GnError, 52, s_objectUnchanged, (s_checkFailed));
}

void CHeapObjectBasePointer::checkPointerOr(CHeapObject *object, CHeapObject *other)
{
    if (!(m_object == object || m_object == other))
        GN_LIGHT_ASSERT(m_object == object || m_object == other, &traceCheckPointerOr, GnError, 64,
                        s_objectUnchangedOr, (s_checkFailed));
}

CHeapObject *CHeapObjectBasePointer::getAndAdd()
{
    lock();
    CHeapObject *object = m_object;
    GN_LIGHT_ASSERT(!isLoading() || !object, &traceGetAndAddLoading, GnError, 80, s_notLoading, (s_accessError));
    if (object)
        object->addReference();
    unlock();
    return object;
}

CHeapObject *CHeapObjectBasePointer::getAndAdd(CHeapObjectLoader *loader, CHeapJobQueue *queue, void *context)
{
    if (loader)
        loader->getManagement()->begin();
    lock();
    CHeapObject *object = m_object;
    if (!object && (loader && queue) != 0) {
        if (isLoading()) {
            CGnTraceScope trace(&traceWaitForLoading);
            int loaded = waitForLoading(queue);
            lock();
            if (loaded)
                object = m_object;
        } else if (loader->load(this, context)) {
            CGnTraceNull trace;
            object = m_object;
            if (object)
                setObjectManagement(object, loader->getManagement());
        }
    }
    if (object)
        object->addReference();
    GN_LIGHT_ASSERT(!isLoading() || !object, &traceGetAndAddResult, GnError, 147, s_notLoading, (s_getError));
    unlock();
    if (loader)
        loader->getManagement()->end();
    return object;
}

void CHeapObjectBasePointer::set(CHeapObject *object)
{
    CHeapLock lock(heapMutex);
    m_object = object;
}

void CHeapObjectBasePointer::assign(CHeapObject *object)
{
    CHeapLock lock(heapMutex);
    CHeapObject *old = m_object;
    if (old) {
        m_object = 0;
        old->setSelfReference(0);
    }
    m_object = object;
    if (object)
        object->setSelfReference(this);
}

void CHeapObjectBasePointer::reset()
{
    CHeapLock lock(heapMutex);
    CHeapObject *old = m_object;
    if (old) {
        m_object = 0;
        old->setSelfReference(0);
    }
}

void CHeapObjectBasePointer::destroy()
{
    CHeapLock lock(heapMutex);
    if (m_object) {
        if (!m_object->isFree())
            m_object->setSelfReference(0);
        else
            delete m_object;
    }
    m_object = 0;
}

bool CHeapObjectBasePointer::recover(int offset)
{
    CGnTraceScope trace(&traceRecovery);
    m_loadJobId = 0;
    if (m_object) {
        m_object = (CHeapObject *)((char *)m_object + offset);
        if ((unsigned)m_object & 3) {
            GN_TRACE(&traceRecovery, GnStatus, (s_misaligned, m_object));
            m_object = 0;
            return false;
        }
        if (m_object->isUnused()) {
            m_object->setSelfReference(this);
            m_object->m_time = getHeapTime();
        } else {
            GN_TRACE(&traceRecovery, GnStatus, (s_multiplyRecovered, m_object));
            m_object = 0;
            return false;
        }
    }
    return true;
}

bool CHeapObjectBasePointer::startLoading(CHeapJobBase *job, CHeapJobQueue *queue, CHeapObject *object)
{
    CGnTraceScope trace(&traceStartLoading);
    if (m_loadJobId != 0) {
        GN_ASSERT(&traceStartLoading, GnError, 302, s_noLoadJob, (s_duplicateLoad));
        job->destroy();
        return false;
    }
    job->m_pointer = this;
    job->m_callback = onLoaded;
    job->m_object = object;
    unsigned short jobId = queue->insertJob(job);
    if (!jobId) {
        job->destroy();
        return false;
    }
    m_loadJobId = jobId;
    job->start();
    return true;
}

static inline int isSameJob(unsigned first, unsigned second)
{
    return first == second;
}

void CHeapObjectBasePointer::onLoaded(CHeapJobBase *const job)
{
    CGnTraceScope trace(&traceOnLoaded);
    CHeapObjectBasePointer *pointer = job->m_pointer;
    CHeapObject *object = job->m_object;
    if ((pointer == 0 || object == 0) != 0) {
        if (!pointer)
            GN_ASSERT(&traceOnLoaded, GnError, 349, s_pointer, (s_sometimes));
        if (!object)
            GN_ASSERT(&traceOnLoaded, GnError, 350, s_object, (s_neverOccurs));
        if (pointer) {
            pointer->m_object = 0;
            pointer->m_loadJobId = 0;
        }
        if (object && !object->isFree()) {
            object->setSelfReference(0);
            object->release();
        }
        return;
    }
    if (job->m_error) {
        object->onLoaded(job);
        if (!(pointer->m_object == 0 && isSameJob(pointer->m_loadJobId, job->m_jobId)))
            GN_ASSERT(&traceOnLoaded, GnError, 371, s_jobMatches, (s_invalidLoadJob));
        pointer->m_object = object;
        pointer->m_loadJobId = 0;
        object->release();
    } else {
        pointer->m_object = 0;
        pointer->m_loadJobId = 0;
        object->setSelfReference(0);
        object->release();
    }
}

int CHeapObjectBasePointer::waitForLoading(CHeapJobQueue *queue)
{
    unsigned short jobId = m_loadJobId;
    if (jobId) {
        unlock();
        return queue->waitForJob(jobId, 0);
    }
    int loaded = m_object != 0;
    unlock();
    return loaded;
}
