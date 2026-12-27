/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN9CHeapLockC1ER6CMutex=0x080b8bb8 _ZN9CHeapLockD1Ev=0x080b8b88 _ZN13CHeapJobQueueC2Et=0x080b818c _ZN13CHeapJobQueueD2Ev=0x080b81c0 _ZN15CHeapManagementC1Ejti=0x080b75d4 _ZN15CHeapManagementC1EPvjti=0x080b76b4 _ZN15CHeapManagementD1Ev=0x080b7730 _ZN15CHeapMemoryHeapC1EjPS_=0x080b9378 _ZN15CHeapMemoryHeapC1EPvjPS_i=0x080b9444 _ZN15CHeapMemoryHeapD1Ev=0x080b9528 _Znwj=0x0807e738 _ZdlPv=0x0807e414 memset=0x0804b7cc */
#include "CHeapManagement.h"
#include "CHeapLock.h"
#include "CHeapMemoryHeap.h"
#include "CHeapObject.h"
#include "CGnSystem.h"
#include "CGnTrace.h"

extern "C" void *memset(void *destination, int value, unsigned size);

extern CMutex heapStartMutex __asm__("d_09a6c130");
extern CMutex heapReferenceMutex __asm__("d_09a6c150");
extern volatile int heapStopped __asm__("d_09a318f0");
extern volatile int heapUsers __asm__("d_09a318f4");
extern const CGnTraceContext traceCreate __asm__("d_093df258");
extern const CGnTraceContext traceAllocate __asm__("d_093df264");
extern const char s_hasMemory[] __asm__("s_093df118");
extern const char s_noHeapMemory[] __asm__("s_093df124");
extern const char s_failed[] __asm__("s_093df178");
extern const char s_noObjectMemory[] __asm__("s_093df17c");

int CHeapManagement::hasMemory() const
{
    return m_heaps && m_heaps->hasMemory();
}

CHeapManagement::CHeapManagement(unsigned heapSize, unsigned short initialJobId, int allocateNewHeaps)
    : CHeapJobQueue(initialJobId), m_referencedMemory(0), m_monitor(0)
{
    CGnTraceScope trace(&traceCreate);
    m_heaps = new CHeapMemoryHeap(heapSize, 0);
    if (!hasMemory())
        GN_ASSERT(&traceCreate, GnFatal, 51, s_hasMemory, (s_noHeapMemory, heapSize));
    m_growSize = allocateNewHeaps ? heapSize : 0;
    m_order = 1;
    m_observerAmount = 0;
    m_observers[0] = 0;
    m_isAvailable = 1;
    m_160 = 0;
}

CHeapManagement::CHeapManagement(void *memory, unsigned size, unsigned short initialJobId, int initialize)
    : CHeapJobQueue(initialJobId), m_growSize(0), m_order(1), m_referencedMemory(0), m_monitor(0)
{
    m_heaps = new CHeapMemoryHeap(memory, size, 0, initialize);
    m_observerAmount = 0;
    m_observers[0] = 0;
    m_isAvailable = 1;
    m_160 = 0;
}

CHeapManagement::~CHeapManagement()
{
    CHeapLock lock(heapMutex);
    if (m_growSize) {
        while (m_heaps) {
            CHeapMemoryHeap *heap = m_heaps;
            m_heaps = heap->m_next;
            delete heap;
        }
    }
}

bool CHeapManagement::startRecovery(int offset)
{
    bool recovered = true;
    for (CHeapMemoryHeap *heap = m_heaps; heap && recovered; heap = heap->m_next)
        recovered = heap->startRecovery(offset);
    return recovered;
}

bool CHeapManagement::finishRecovery()
{
    bool valid = true;
    for (CHeapMemoryHeap *heap = m_heaps; heap && valid; heap = heap->m_next)
        valid = heap->finishRecovery();
    return valid;
}

CHeapObject *CHeapManagement::allocate(unsigned size, int grow)
{
    CGnTraceScope trace(&traceAllocate);
    CHeapLock lock(heapMutex);
    GN_DEBUG();
    for (CHeapMemoryHeap *heap = m_heaps; heap; heap = heap->m_next) {
        CHeapObject *best;
        int bestTime;
        int bestInUse;
        if (heap->find(size, m_order, &best, &bestTime, &bestInUse) && best) {
            m_isAvailable = 1;
            return heap->allocate(size, best, this);
        }
    }
    if (grow) {
        if (m_growSize) {
            if (m_growSize >= size) {
                m_heaps = new CHeapMemoryHeap(m_growSize, m_heaps);
                m_isAvailable = 1;
                return allocate(size, 0);
            }
        } else {
            int order = m_order;
            requestMemory();
            if (m_order > order) {
                m_isAvailable = 1;
                return allocate(size, 0);
            }
        }
    }
    GN_ASSERT(&traceAllocate, GnError, 239, s_failed, (s_noObjectMemory, size));
    m_isAvailable = 0;
    return 0;
}

void CHeapManagement::start()
{
    CHeapLock lock(heapStartMutex);
    heapStopped = 0;
    heapUsers++;
}

bool CHeapManagement::stop(int *status)
{
    {
        CHeapLock lock(heapStartMutex);
        if (heapUsers)
            heapUsers--;
    }
    if (!status)
        return false;
    for (;;) {
        {
            CHeapLock lock(heapStartMutex);
            if (heapStopped)
                return false;
            if (!heapUsers) {
                heapMutex.lock();
                heapStopped = 1;
                return true;
            }
        }
        delayThread(100);
    }
}

void CHeapManagement::dump()
{
    for (CHeapMemoryHeap *heap = m_heaps; heap; heap = heap->m_next)
        heap->dump();
}

void CHeapManagement::getAllocatedMemorySize(int amount, const int *times, unsigned *sizes, int *counts)
{
    if ((times == 0 || sizes == 0) != 0 || (counts == 0 || amount <= 0) != 0)
        return;
    for (int i = 0; i < amount; i++) {
        sizes[i] = 0;
        counts[i] = 0;
    }
    CHeapLock lock(heapMutex);
    for (CHeapMemoryHeap *heap = m_heaps; heap; heap = heap->m_next)
        heap->getAllocatedMemorySize(amount, times, sizes, counts);
}

void CHeapManagement::getFreeMemorySize(int *counts, unsigned *sizes)
{
    memset(counts, 0, 64);
    memset(sizes, 0, 64);
    CHeapLock lock(heapMutex);
    for (CHeapMemoryHeap *heap = m_heaps; heap; heap = heap->m_next)
        heap->getFreeMemorySize(counts, sizes);
}

void CHeapManagement::onRemove(CHeapObject *object)
{
    CHeapLock lock(heapMutex);
    for (int i = 0; i < m_observerAmount; i++) {
        if (m_observers[i])
            m_observers[i]->onRemove(object);
    }
}

void CHeapManagement::addReferencedMemory(unsigned size)
{
    CHeapLock lock(heapReferenceMutex);
    m_referencedMemory += size;
}

void CHeapManagement::removeReferencedMemory(unsigned size)
{
    CHeapLock lock(heapReferenceMutex);
    if (size > m_referencedMemory)
        m_referencedMemory = 0;
    else
        m_referencedMemory -= size;
}

void CHeapManagement::begin()
{
    if (m_monitor)
        m_monitor->begin(this);
}

void CHeapManagement::end()
{
    if (m_monitor)
        m_monitor->end(this);
}

void CHeapManagement::report(int value)
{
    if (m_monitor) {
        unsigned size = 0;
        for (CHeapMemoryHeap *heap = m_heaps; heap; heap = heap->m_next)
            size += heap->m_size;
        m_monitor->report(this, size, value);
    }
}
