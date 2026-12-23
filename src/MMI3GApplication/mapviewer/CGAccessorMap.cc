/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 fprintf=0x0804a7f0 _ZN17CGAccessorRequestC1Ev=0x09355d50 _ZN7CHBListI16CGLoadedAccessorEC1Ev=0x09355dc4 _ZN7CHBListI17CGAccessorRequestEixEi=0x09356064 _ZN7CHBListI16CGLoadedAccessorEixEi=0x09356484 _ZN7CHBListIS_I16CGLoadedAccessorEEixEi=0x093563d4 _ZN7CHBListI16CGLoadedAccessorE6insertEiiPKS0_=0x09356a60 _ZN7CHBListI17CGAccessorRequestE6removeEii=0x0935671c _ZN7CHBListI16CGLoadedAccessorE6removeEii=0x093565bc _ZN7CHBListI17CGAccessorRequestE6insertEiiPKS0_=0x09356c90 _Z10hbListCopyI17CGAccessorRequestEvPT_PKS1_i=0x09356c14 _ZN18CGAccessorMapEventC1EP13CGAccessorMapiiP14CGSoarAccessor=0x09357414 _ZN17CGAccessorRequestC1Eyi=0x09355d6c */
#include "CGAccessorMap.h"
#include "CHBTrace.h"

struct FILE;

extern "C" int fprintf(FILE *file, const char *format, ...);
extern FILE _Stderr __asm__("d_09a61720");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbSyslog(int code, int severity, const char *format, ...) __asm__("FUN_08082e60");

extern const char s_CGAccessorMap_cpp[] __asm__("s_09a14fc0");
extern const char msgOpen[] __asm__("s_09a14fd4");
extern const char msgPrefetch[] __asm__("s_09a14fe4");
extern const char msgErrorFailed[] __asm__("s_09a14ff8");
extern const char msgFailed[] __asm__("s_09a15024");
extern const char msgNumberOfContainers[] __asm__("s_09a15048");
extern const char msgBaseIndex[] __asm__("s_09a15060");
extern const char msgPushBack[] __asm__("s_09a150a8");
extern const char msgRequestContainer[] __asm__("s_09a150c8");
extern const CHBTraceInfo traceGetAccessorToLoad __asm__("d_09d8ae00");
extern const CHBTraceInfo traceAddAccessor __asm__("d_09d8ae0c");
extern const CHBTraceInfo traceAccessorLoadingFailed __asm__("d_09d8ae18");
extern const CHBTraceInfo tracePopLastUsedContainer __asm__("d_09d8ae24");
extern const CHBTraceInfo traceGetNumberOfLoadedContainers __asm__("d_09d8ae30");
extern const CHBTraceInfo traceUpdate __asm__("d_09d8ae3c");
extern const CHBTraceInfo traceRequestContainer __asm__("d_09d8ae48");

template <> CGAccessorRequest &CHBList<CGAccessorRequest>::operator[](int index);
template <> CGLoadedAccessor &CHBList<CGLoadedAccessor>::operator[](int index);
template <> CHBList<CGLoadedAccessor> &CHBList<CHBList<CGLoadedAccessor> >::operator[](int index);
template <> void CHBList<CGLoadedAccessor>::insert(int index, int count, const CGLoadedAccessor *values);
template <> void CHBList<CGAccessorRequest>::remove(int first, int last);
template <> void hbListCopy(CGAccessorRequest *to, const CGAccessorRequest *from, int count);

template <> CHBList<CGLoadedAccessor>::CHBList() : m_count(0), m_capacity(0), m_data(0), m_default()
{
}

template void CHBList<CGLoadedAccessor>::remove(int first, int last);
template void CHBList<CGAccessorRequest>::insert(int index, int count, const CGAccessorRequest *values);

CGAccessorRequest::CGAccessorRequest() : m_index(0), m_state(0), m_accessor(0)
{
}

bool CGAccessorRequest::operator==(const CGAccessorRequest &other) const
{
    return m_index == other.m_index;
}

int CGAccessorRequestList::lastIndexOf(const CGAccessorRequest &request) const
{
    int i = -1;
    if (m_count > 0) {
        i = m_count;
        while (--i != -1 && !(request == m_data[i]))
            ;
    }
    return i;
}

int CGAccessorMap::getAccessorToLoad(unsigned long long &index)
{
    int i;
    CHBTrace trace(&traceGetAccessorToLoad);
    m_semaphore.wait(-1);
    if (!m_isLoading)
        hbAssertFailed(395, s_CGAccessorMap_cpp);
    for (i = 0; i < m_requests.count(); i++) {
        if (m_requests[i].m_state == ACCESSOR_OPEN) {
            m_requests[i].m_state = ACCESSOR_LOADING;
            index = m_requests[i].m_index;
            m_semaphore.signal();
            trace.info(msgOpen, (unsigned int)(index >> 32), (unsigned int)index);
            return 1;
        }
    }
    if (m_isIdleTaken) {
        m_isIdleTaken = 0;
        m_idle.signal();
    }
    for (i = 0; i < m_requests.count(); i++) {
        if (m_requests[i].m_state == ACCESSOR_PREFETCH) {
            m_requests[i].m_state = ACCESSOR_LOADING;
            index = m_requests[i].m_index;
            m_semaphore.signal();
            trace.info(msgPrefetch, (unsigned int)(index >> 32), (unsigned int)index);
            return 1;
        }
    }
    m_isLoading = 0;
    m_semaphore.signal();
    return 0;
}

void CGAccessorMap::accessorLoadingFailed()
{
    CHBTrace trace(&traceAccessorLoadingFailed);
    m_semaphore.wait(-1);
    for (int i = 0; i < m_requests.count(); i++) {
        if (m_requests[i].m_state == ACCESSOR_LOADING) {
            fprintf(&_Stderr, msgErrorFailed, (unsigned int)(m_requests[i].m_index >> 32),
                    (unsigned int)m_requests[i].m_index);
            trace.warning(msgFailed, (unsigned int)(m_requests[i].m_index >> 32), (unsigned int)m_requests[i].m_index);
            const unsigned int high = (unsigned int)(m_requests[i].m_index >> 32);
            const unsigned int low = (unsigned int)m_requests[i].m_index;
            hbSyslog(0, 3, msgFailed, high, low);
            m_requests[i].m_state = ACCESSOR_FAILED;
            break;
        }
    }
    m_semaphore.signal();
}

void CGAccessorMap::accessorLoaded(CGSoarAccessor *accessor)
{
    if (!accessor) {
        hbAssertFailed(161, s_CGAccessorMap_cpp);
        return;
    }
    CGAccessorRequest request(accessor->getIndex(), ACCESSOR_LOADING);
    m_semaphore.wait(-1);
    int i = m_requests.lastIndexOf(request);
    if (i == -1)
        hbAssertFailed(167, s_CGAccessorMap_cpp);
    if (m_requests[i].m_state != ACCESSOR_LOADING)
        hbAssertFailed(168, s_CGAccessorMap_cpp);
    m_requests[i].m_state = ACCESSOR_LOADED;
    m_requests[i].m_accessor = accessor;
    m_semaphore.signal();
}

unsigned int CGAccessorMap::getNumberOfLoadedContainers()
{
    CHBTrace trace(&traceGetNumberOfLoadedContainers);
    unsigned int number = 0;
    for (unsigned int i = 0; i < (unsigned int)m_buckets.count(); i++)
        number += m_buckets[i].count();
    trace.info(msgNumberOfContainers, number);
    return number;
}

int CGAccessorMap::find(const unsigned long long &index, CGLoadedAccessor &result)
{
    unsigned int bucket = index & 2047;
    result.m_accessor = 0;
    result.m_lastTouchedTime = 0;
    if (bucket >= (unsigned int)m_buckets.count())
        hbAssertFailed(337, s_CGAccessorMap_cpp);
    for (int i = 0; i < m_buckets[bucket].count(); i++) {
        CGLoadedAccessor &loaded = m_buckets[bucket][i];
        CGSoarAccessor *accessor = loaded.m_accessor;
        unsigned long long baseIndex = 0;
        unsigned long long scale = 0;
        if (!accessor) {
            hbAssertFailed(346, s_CGAccessorMap_cpp);
        } else {
            baseIndex = accessor->getBaseIndex();
            scale = accessor->getScale();
        }
        if (baseIndex == index * scale) {
            loaded.m_lastTouchedTime = m_time;
            result = loaded;
            return 1;
        }
    }
    return 0;
}

CGLoadedAccessor CGAccessorMap::popLastUsedContainer()
{
    CHBTrace trace(&tracePopLastUsedContainer);
    CGLoadedAccessor oldest;
    oldest.m_accessor = 0;
    oldest.m_lastTouchedTime = 0xffffffff;
    int bucket = 0;
    int position = 0;
    for (int i = 0; i < m_buckets.count(); i++) {
        for (int j = 0; j < m_buckets[i].count(); j++) {
            const CGLoadedAccessor loaded = m_buckets[i][j];
            if (oldest.m_lastTouchedTime > loaded.m_lastTouchedTime) {
                oldest.m_accessor = loaded.m_accessor;
                oldest.m_lastTouchedTime = loaded.m_lastTouchedTime;
                bucket = i;
                position = j;
            }
        }
    }
    if (oldest.m_accessor) {
        unsigned long long baseIndex = oldest.m_accessor->getBaseIndex();
        trace.info(msgBaseIndex, (unsigned int)(baseIndex >> 32), (unsigned int)baseIndex, oldest.m_lastTouchedTime, m_time);
        m_buckets[bucket].remove(position, position);
    }
    return oldest;
}

void CGAccessorMap::addAccessor(CGSoarAccessor *accessor)
{
    CHBTrace trace(&traceAddAccessor);
    if (!accessor) {
        hbAssertFailed(372, s_CGAccessorMap_cpp);
    } else {
        const unsigned long long index = accessor->getIndex();
        const unsigned int bucket = index & 2047;
        CGLoadedAccessor loaded;
        loaded.m_accessor = accessor;
        loaded.m_lastTouchedTime = m_time;
        trace.info(msgPushBack, (unsigned int)(index >> 32), (unsigned int)index);
        CHBList<CGLoadedAccessor> &list = m_buckets[bucket];
        list.insert(list.m_count, 1, &loaded);
    }
}

void CGAccessorMap::releaseUnused()
{
    unsigned long long number = getNumberOfLoadedContainers();
    if (number >= 128) {
        CGSoarAccessor *accessor = popLastUsedContainer().m_accessor;
        if (accessor)
            release(accessor);
    }
}

int CGAccessorMap::update()
{
    CHBTrace trace(&traceUpdate);
    m_time++;
    int isOk = 1;
    m_idle.wait(-1);
    m_semaphore.wait(-1);
    for (int i = m_requests.count() - 1; i >= 0; i--) {
        if (m_requests[i].m_state == ACCESSOR_PREFETCH || m_requests[i].m_state == ACCESSOR_LOADING)
            continue;
        if (m_requests[i].m_state == ACCESSOR_LOADED) {
            releaseUnused();
            addAccessor(m_requests[i].m_accessor);
        } else {
            if (m_requests[i].m_state != ACCESSOR_FAILED)
                hbAssertFailed(234, s_CGAccessorMap_cpp);
            isOk = 0;
        }
        m_requests.remove(i, i);
    }
    m_semaphore.signal();
    m_idle.signal();
    return isOk;
}

void CGAccessorMap::requestContainer(const unsigned long long &index)
{
    CHBTrace trace(&traceRequestContainer);
    m_semaphore.wait(-1);
    CGAccessorRequest request(index, m_requestState);
    int i = m_requests.lastIndexOf(request);
    if (i == -1)
        m_requests.insert(m_requests.m_count, 1, &request);
    else if (m_requestState == ACCESSOR_OPEN && m_requests[i].m_state == ACCESSOR_PREFETCH)
        m_requests[i].m_state = ACCESSOR_OPEN;
    int hasToWait = 0;
    int count = m_requests.count();
    if (m_requestState == ACCESSOR_OPEN && !m_isIdleTaken) {
        if (!count)
            hbAssertFailed(120, s_CGAccessorMap_cpp);
        m_isIdleTaken = 1;
        hasToWait = 1;
    }
    m_semaphore.signal();
    if (hasToWait)
        m_idle.wait(-1);
    if (!m_isLoading) {
        if (count) {
            trace.info(msgRequestContainer);
            m_isLoading = 1;
            CGAccessorMapEvent(this, 0, 512, 0).send();
        }
    }
}
