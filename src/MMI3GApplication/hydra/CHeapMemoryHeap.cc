/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN9CHeapLockC1ER6CMutex=0x080b8bb8 _ZN9CHeapLockD1Ev=0x080b8b88 _ZN15CHeapFreeObjectC1Ev=0x080b8990 _ZN15CHeapMemoryHeapC1EjPS_=0x080b9378 _ZN15CHeapMemoryHeapC1EPvjPS_i=0x080b9444 _ZN15CHeapMemoryHeapD1Ev=0x080b9528 memset=0x0804b7cc __udivdi3_i4=0x0804c428 _Znaj=0x0807e760 _ZdaPv=0x0807e79c */
#include "CHeapMemoryHeap.h"
#include "CHeapObject.h"
#include "CHeapManagement.h"
#include "CGnTrace.h"

extern "C" void *memset(void *, int, unsigned);

enum { MaximumFreeSize = 0x10000, MaximumSizeClass = 15, RecoveredTime = -1 };

extern const CGnTraceContext traceCreate __asm__("d_093e0414");
extern const CGnTraceContext traceCreateExternal __asm__("d_093e0420");
extern const char s_hasMemory[] __asm__("s_093dfd24");
extern const char s_noMemory[] __asm__("s_093dfd34");
extern const char s_noHeap[] __asm__("s_093dfd8c");
extern const CGnTraceContext traceStartRecovery __asm__("d_093e042c");
extern const CGnTraceContext traceFinishRecovery __asm__("d_093e0438");
extern const CGnTraceContext traceAllocate __asm__("d_093e0444");
extern const CGnTraceContext traceDump __asm__("d_093e0450");
extern const CGnTraceContext traceGetAllocatedMemorySize __asm__("d_093e045c");
extern const char s_startingRecovery[] __asm__("s_093dfe38");
extern const char s_memNotInit[] __asm__("s_093dfe6c");
extern const char s_mem[] __asm__("s_093dfe7c");
extern const char s_blockTooSmall[] __asm__("s_093dfe84");
extern const char s_sizeLargeEnough[] __asm__("s_093dfea0");
extern const char s_inconsistentFirst[] __asm__("s_093dfec4");
extern const char s_objectsIsMem[] __asm__("s_093dfee0");
extern const char s_misaligned[] __asm__("s_093dff04");
extern const char s_outsideHeap[] __asm__("s_093dff20");
extern const char s_objectAboveStart[] __asm__("s_093dff3c");
extern const char s_objectBelowEnd[] __asm__("s_093dff50");
extern const char s_illegalSize[] __asm__("s_093dff84");
extern const char s_backwardLink[] __asm__("s_093dffb0");
extern const char s_inconsistentSequence[] __asm__("s_093dffd8");
extern const char s_lastTooShort[] __asm__("s_093e000c");
extern const char s_foundValid[] __asm__("s_093e0048");
extern const char s_finishingRecovery[] __asm__("s_093e0088");
extern const char s_foundReplaced[] __asm__("s_093e00b4");
extern const char s_firstObject[] __asm__("s_093e013c");
extern const char s_firstObjectNotInit[] __asm__("s_093e014c");
extern const char s_objectInHeap[] __asm__("s_093e0164");
extern const char s_objectOutside[] __asm__("s_093e01b4");
extern const char s_isFree[] __asm__("s_093e01e8");
extern const char s_notFree[] __asm__("s_093e01d0");
extern const char s_isInvalid[] __asm__("s_093e0218");
extern const char s_invalidObject[] __asm__("s_093e0200");
extern const char s_heapDump[] __asm__("s_093e02b8");
extern const char s_dumpHeader[] __asm__("s_093e02e0");
extern const char s_dumpObject[] __asm__("s_093e0314");
extern const char s_dumpAllocated[] __asm__("s_093e0330");
extern const char s_dumpDestroyed[] __asm__("s_093e0350");

inline unsigned getMinimum(unsigned first, unsigned second)
{
    if (first < second)
        return first;
    return second;
}

inline unsigned char getSizeClass(unsigned size)
{
    unsigned char sizeClass = 0;
    size >>= 8;
    while ((size != 0 && sizeClass < MaximumSizeClass) != 0) {
        size >>= 1;
        sizeClass++;
    }
    return sizeClass;
}

CHeapMemoryHeap::CHeapMemoryHeap(unsigned size, CHeapMemoryHeap *next)
    : m_size(size), m_isOwner(1), m_next(next), m_first(0)
{
    CGnTraceScope trace(&traceCreate);
    m_memory = new char[size];
    if (m_memory) {
        char *memory = m_memory;
        unsigned rest = m_size;
        CHeapObject *last = 0;
        m_first = (CHeapObject *)memory;
        while (rest) {
            CHeapObject *object = new (memory, getMinimum(rest, (unsigned)MaximumFreeSize)) CHeapFreeObject;
            if (last)
                last->m_next = object;
            last = object;
            memory = (char *)object + object->m_size;
            rest -= object->m_size;
        }
    } else {
        GN_ASSERT(&traceCreate, GnFatal, 128, s_hasMemory, (s_noMemory, size));
    }
}

CHeapMemoryHeap::CHeapMemoryHeap(void *memory, unsigned size, CHeapMemoryHeap *next, int initialize)
    : m_memory((char *)memory), m_size(size), m_isOwner(0), m_next(next), m_first(0)
{
    CGnTraceScope trace(&traceCreateExternal);
    int fill = memory ? initialize : 0;
    if (fill) {
        char *position = (char *)memory;
        m_first = (CHeapObject *)position;
        unsigned rest = size;
        CHeapObject *last = 0;
        while (rest) {
            CHeapObject *object = new (position, getMinimum(rest, (unsigned)MaximumFreeSize)) CHeapFreeObject;
            if (last)
                last->m_next = object;
            last = object;
            position = (char *)object + object->m_size;
            rest -= object->m_size;
        }
    } else if (!m_memory) {
        GN_ASSERT(&traceCreateExternal, GnFatal, 202, s_hasMemory, (s_noHeap, m_size));
    }
}

void CHeapObject::remove(CHeapObject *object)
{
    CGnTraceNull trace;
    delete object;
}

CHeapMemoryHeap::~CHeapMemoryHeap()
{
    CGnTraceNull trace;
    for (CHeapObject *object = m_first; object; object = object->m_next) {
        if ((unsigned char)(object->m_type - 1) > 1 && object->isFree())
            CHeapObject::remove(object);
    }
    if (m_isOwner)
        delete[] m_memory;
}

bool CHeapMemoryHeap::startRecovery(int offset)
{
    CGnTraceScope trace(&traceStartRecovery);
    GN_TRACE(&traceStartRecovery, GnStatus, (s_startingRecovery, m_memory, m_size, offset));
    if (!m_memory || m_size < sizeof(CHeapFreeObject)) {
        if (!m_memory)
            GN_ASSERT(&traceStartRecovery, GnError, 253, s_mem, (s_memNotInit));
        if (!(m_size >= sizeof(CHeapFreeObject)))
            GN_ASSERT(&traceStartRecovery, GnError, 254, s_sizeLargeEnough, (s_blockTooSmall));
        return 0;
    }
    if (m_first && (void *)m_first != (void *)m_memory) {
        GN_ASSERT(&traceStartRecovery, GnError, 260, s_objectsIsMem, (s_inconsistentFirst));
        return 0;
    }
    m_first = (CHeapObject *)m_memory;
    int count = 0;
    for (CHeapObject *object = m_first; object; object = object->m_next) {
        if (alignHeapSize((unsigned)object) != (unsigned)object) {
            GN_TRACE(&traceStartRecovery, GnStatus, (s_misaligned, object));
            return 0;
        }
        if ((char *)object < m_memory || (char *)object + sizeof(CHeapObject) > m_memory + m_size) {
            if (!((char *)object >= m_memory))
                GN_ASSERT(&traceStartRecovery, GnError, 278, s_objectAboveStart, (s_outsideHeap));
            if (!((char *)object + sizeof(CHeapObject) <= m_memory + m_size))
                GN_ASSERT(&traceStartRecovery, GnError, 279, s_objectBelowEnd, (s_outsideHeap));
            return 0;
        }
        if (object->m_size < sizeof(CHeapObject) || object->m_size >= m_size
            || object->m_size != alignHeapSize(object->m_size)) {
            GN_TRACE(&traceStartRecovery, GnStatus, (s_illegalSize, object->m_size, object));
            return 0;
        }
        if (object->m_next) {
            CHeapObject *next = (CHeapObject *)((char *)object->m_next + offset);
            if (next <= object) {
                GN_TRACE(&traceStartRecovery, GnStatus, (s_backwardLink, object, next));
                return 0;
            }
            if ((char *)next != (char *)object + object->m_size) {
                GN_TRACE(&traceStartRecovery, GnStatus, (s_inconsistentSequence, object, object->m_size, next));
                return 0;
            }
            object->m_next = next;
        } else if ((char *)object + object->m_size + 16 < m_memory + m_size) {
            GN_TRACE(&traceStartRecovery, GnStatus, (s_lastTooShort, object, object->m_size, m_memory, m_size));
            return 0;
        }
        object->m_references = 0;
        object->m_softLocks = 0;
        object->m_time = RecoveredTime;
        count++;
    }
    GN_TRACE(&traceStartRecovery, GnStatus, (s_foundValid, count));
    return 1;
}

bool CHeapMemoryHeap::finishRecovery()
{
    CGnTraceScope trace(&traceFinishRecovery);
    GN_TRACE(&traceFinishRecovery, GnStatus, (s_finishingRecovery, m_memory, m_size));
    int valid = 0;
    int invalid = 0;
    int blocks = 0;
    for (CHeapObject *object = m_first; object; object = object->m_next) {
        if (object->m_time == RecoveredTime) {
            invalid++;
            while (object->m_next && object->m_next->m_time == RecoveredTime) {
                CHeapObject *next = object->m_next;
                invalid++;
                object->m_size += next->m_size;
                object->m_next = next->m_next;
            }
            CHeapObject *rest = object->m_next;
            new (object, object->m_size) CHeapFreeObject;
            blocks++;
            object->m_next = rest;
            object->m_time = 0;
        } else {
            valid++;
        }
    }
    GN_TRACE(&traceFinishRecovery, GnStatus, (s_foundReplaced, valid, invalid, blocks));
    return 1;
}

void CHeapMemoryHeap::dump()
{
    CGnTraceScope trace(&traceDump);
    GN_TRACE(&traceDump, GnStatus, (s_heapDump, m_memory, m_size));
    GN_TRACE(&traceDump, GnStatus, (s_dumpHeader));
    for (CHeapObject *object = m_first; object; object = object->m_next) {
        if (object->isValidObject()) {
            char description[80];
            object->getDescription(description);
            GN_TRACE(&traceDump, GnStatus, (s_dumpObject, object, object->m_size, object->m_selfReference,
                                            (unsigned short)object->m_references, object->getTimestamp(), description));
        } else if (object->m_type == CHeapObjectType::Allocated) {
            GN_TRACE(&traceDump, GnStatus, (s_dumpAllocated, object, object->m_size));
        } else {
            GN_TRACE(&traceDump, GnStatus, (s_dumpDestroyed, object, object->m_size, object->m_type));
        }
    }
}

void CHeapMemoryHeap::getAllocatedMemorySize(int amount, const int *times, unsigned *sizes, int *counts)
{
    CGnTraceScope trace(&traceGetAllocatedMemorySize);
    if ((times == 0 || sizes == 0) != 0 || (counts == 0 || amount <= 0) != 0)
        return;
    for (CHeapObject *object = m_first; object; object = object->m_next) {
        if (object->isValidObject()) {
            if (!object->isFree()) {
                sizes[0] += object->m_size;
                counts[0]++;
            } else {
                int time = object->getTimestamp();
                for (int i = 1; i < amount; i++) {
                    if (time > times[i]) {
                        sizes[i] += object->m_size;
                        counts[i]++;
                        break;
                    }
                }
            }
        }
    }
}

void CHeapMemoryHeap::getFreeMemorySize(int *counts, unsigned *sizes)
{
    CHeapObject *object = m_first;
    for (;;) {
        if (!object)
            return;
        while (!object->saveCallIsFree()) {
            object = object->m_next;
            if (!object)
                return;
        }
        unsigned size = 0;
        while (object->saveCallIsFree()) {
            size += object->m_size;
            object = object->m_next;
            if (!object)
                break;
        }
        unsigned char sizeClass = getSizeClass(size);
        counts[sizeClass]++;
        sizes[sizeClass] += size;
    }
}

static inline int isBefore(CHeapObject *object, CHeapObject *end)
{
    return (object != 0) & (object < end);
}

CHeapObject *CHeapMemoryHeap::allocate(unsigned size, CHeapObject *object, CHeapManagement *const management)
{
    CGnTraceScope trace(&traceAllocate);
    if (!object || !m_memory) {
        if (!object)
            GN_ASSERT(&traceAllocate, GnError, 561, s_firstObject, (s_firstObjectNotInit));
        if (!m_memory)
            GN_ASSERT(&traceAllocate, GnError, 562, s_mem, (s_memNotInit));
        return 0;
    }
    size = alignHeapSize(size);
    if (!((char *)object >= m_memory && (char *)object + size <= m_memory + m_size))
        GN_ASSERT(&traceAllocate, GnError, 573, s_objectInHeap, (s_objectOutside));
    CHeapObject *end = (CHeapObject *)((char *)object + size);
    CHeapObject *current = object;
    while (isBefore(current, end)) {
        if (!current->saveCallIsFree())
            GN_ASSERT(&traceAllocate, GnError, 581, s_isFree, (s_notFree));
        CHeapObject *next = current->m_next;
        if (current->isValidObject()) {
            if (current->isInUse()) {
                char description[80];
                current->getDescription(description);
                GN_DISABLED_TRACE(&traceAllocate);
            }
            current->onRemove();
            management->onRemove(current);
            CHeapObject::remove(current);
            if (current->isValidObject())
                GN_ASSERT(&traceAllocate, GnError, 618, s_isInvalid, (s_invalidObject));
            current->m_type = CHeapObjectType::Allocated;
        }
        current = next;
    }
    if (!(size >= 0))
        GN_ASSERT(&traceAllocate, GnError, 630, s_sizeLargeEnough, (s_blockTooSmall));
    char *limit = (char *)current;
    if (!limit)
        limit = m_memory + m_size;
    if (object) {
        if ((char *)end + sizeof(CHeapFreeObject) < limit) {
            CHeapObject *rest = new (end, limit - (char *)end) CHeapFreeObject;
            object->m_next = rest;
            object->m_size = size;
            rest->m_next = current;
        } else {
            size = limit - (char *)object;
            object->m_size = size;
            object->m_next = current;
        }
        object->m_references = 9999;
        size -= sizeof(CHeapFreeObject);
        if (size > 0x100000)
            size = 0x100000;
        if (size)
            memset(object + 1, 204, size);
    }
    return object;
}

static inline int isMissing(CHeapObject *object, unsigned found, unsigned size)
{
    return (found < size) & (object != 0);
}

static inline int getHigherClass(int first, int second)
{
    if (first > second)
        return first;
    return second;
}

static inline int getLowerClass(int first, int second)
{
    if (first < second)
        return first;
    return second;
}

int CHeapMemoryHeap::find(const unsigned size, int time, CHeapObject **const best, int *const bestTime,
                          int *const bestInUse)
{
    CGnTraceNull trace;
    unsigned sizes[17];
    memset(sizes, 0, sizeof(sizes));
    unsigned used = 0;
    for (CHeapObject *object = m_first;; object = object->m_next) {
        if (!object)
            break;
        unsigned objectSize = object->getSize();
        if (!object->saveCallIsFree()) {
            unsigned char sizeClass = getSizeClass(objectSize);
            sizes[sizeClass + 1] += objectSize;
        } else {
            used += objectSize;
        }
    }
    unsigned char i = 0;
    do {
        unsigned char last = i++;
        unsigned sum = sizes[last] + (used >> 4);
        sizes[i] += sum;
    } while (i <= MaximumSizeClass);
    int sizeClass = getSizeClass(size);
    char *start = (char *)m_first + (unsigned long long)sizes[getHigherClass(sizeClass - 6, 0)] * m_size / sizes[16];
    char *end = (char *)m_first + (unsigned long long)sizes[getLowerClass(sizeClass + 2, 16)] * m_size / sizes[16];
    if (m_size <= 0xffffff) {
        start = (char *)m_first;
        end = (char *)m_first + m_size;
    }
    *best = 0;
    *bestTime = time + 1;
    *bestInUse = 1;
    unsigned available = 0;
    for (CHeapObject *object = m_first; object; object = object->m_next) {
        if (((char *)object + object->m_size >= start) & ((char *)object <= end)) {
            if (object->saveCallIsFree()) {
                int objectTime = 0;
                int inUse = 0;
                if (object->isValidObject()) {
                    objectTime = object->getTimestamp();
                    inUse = object->isInUse();
                }
                if (objectTime < time) {
                    int anyInUse = inUse;
                    available += object->m_size;
                    unsigned found = object->m_size;
                    int newest = objectTime;
                    for (CHeapObject *next = object->m_next;
                         isMissing(next, found, size) && next->saveCallIsFree() && next->getTimestamp() < time;
                         next = next->m_next) {
                        int nextTime = next->getTimestamp();
                        if (!(newest >= nextTime))
                            newest = nextTime;
                        if (next->isInUse())
                            anyInUse = 1;
                        found += next->m_size;
                    }
                    if (found >= size && (anyInUse == *bestInUse ? newest < *bestTime : anyInUse < *bestInUse)) {
                        *bestTime = newest;
                        *bestInUse = anyInUse;
                        *best = object;
                        if (newest == 0)
                            break;
                    }
                }
            }
        }
    }
    if (*best)
        return 1;
    if (available < size)
        return 0;
    unsigned largest = 0;
    for (CHeapObject *object = m_first; object; object = object->m_next) {
        unsigned found = 0;
        for (CHeapObject *next = object; isMissing(next, found, size) && next->saveCallIsFree(); next = next->m_next)
            found += next->m_size;
        if (largest < found)
            largest = found;
    }
    return largest <= size;
}
