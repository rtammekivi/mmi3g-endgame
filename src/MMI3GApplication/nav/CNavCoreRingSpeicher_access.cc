/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CNavCoreRingSpeicher.h"
#include "navDataQueue.h"

extern const CHBTraceInfo storeTrace __asm__("d_09d11240");
extern const CHBTraceInfo peekTrace __asm__("d_09d11228");
extern const CHBTraceInfo dropTrace __asm__("d_09d1121c");
extern const char ringStoreError[] __asm__("s_0986be4c");
extern const char queueStoreError[] __asm__("s_0986be88");
extern const char ringPeekError[] __asm__("s_0986bf34");
extern const char queuePeekError[] __asm__("s_0986bf70");
extern const char ringDropError[] __asm__("s_0986bfa8");
extern const char queueDropError[] __asm__("s_0986bfe4");

int navProcessId() __asm__("FUN_08df1770");
int navRing_isFree(SNavRing *ring) __asm__("FUN_08ea1cb4");
int navRing_store(SNavRing *ring, const void *data, unsigned size, int process) __asm__("FUN_08ea1938");
int navRing_copy(SNavRing *ring, void *data, unsigned size, int *length, int *source) __asm__("FUN_08ea1b88");
int navRing_drop(SNavRing *ring) __asm__("FUN_08ea1958");
int navQueue_remaining(SNavDataQueue *queue) __asm__("FUN_081fb74a");
int navQueue_store(SNavDataQueue *queue, const void *data, unsigned size) __asm__("FUN_081fc020");

inline int isRingInit(const SNavRing *ring)
{
    return ring && ring->m_count;
}

inline int areValid(const void *channel, const void *data)
{
    return (channel != 0) & (data != 0);
}

int CNavCoreRingSpeicher::isReadInit()
{
    int isInit = false;
    if (m_readRing)
        isInit = isRingInit(m_readRing());
    else if (m_readQueue) {
        if (m_readQueue()->m_isInitialized)
            isInit = true;
    }
    return isInit;
}

int CNavCoreRingSpeicher::isInit()
{
    int isInit = 0;
    if (m_writeRing)
        isInit = isRingInit(m_writeRing());
    else if (m_writeQueue) {
        SNavDataQueue *queue = m_writeQueue();
        if (queue && queue->m_isInitialized)
            isInit = 1;
    }
    if (isInit)
        isInit = isReadInit();
    return isInit;
}

int CNavCoreRingSpeicher::isInitAndStoreIsOk(unsigned size)
{
    int isOk = false;
    if (m_writeRing) {
        SNavRing *ring = m_writeRing();
        if (ring) {
            isOk = isRingInit(ring);
            if (isOk)
                isOk = navRing_isFree(ring) != 0;
        }
    } else if (m_writeQueue) {
        SNavDataQueue *queue = m_writeQueue();
        if (queue && size <= navQueue_freeSize(queue))
            isOk = true;
    }
    return isOk;
}

int CNavCoreRingSpeicher::isReadOk()
{
    int isOk = false;
    if (m_readRing) {
        SNavRing *ring = m_readRing();
        isOk = isRingInit(ring);
        if (isOk) {
            isOk = 0;
            if (ring && ring->m_first != ring->m_last)
                isOk = 1;
        }
    } else if (m_readQueue) {
        SNavDataQueue *queue = m_readQueue();
        if (queue && navQueue_remaining(queue))
            isOk = true;
    }
    return isOk;
}

int CNavCoreRingSpeicher::store(const void *data, unsigned size)
{
    int result = 1;
    CHBTrace trace(&storeTrace);
    if (m_writeRing) {
        SNavRing *ring = m_writeRing();
        if (areValid(ring, data)) {
            if (!navRing_store(ring, data, size, navProcessId()))
                result = 0;
            else
                trace.info(ringStoreError);
        }
    } else if (m_writeQueue) {
        SNavDataQueue *queue = m_writeQueue();
        if (areValid(queue, data)) {
            if (!navQueue_store(queue, data, size))
                result = 0;
            else
                trace.info(queueStoreError);
        }
    }
    return result;
}

int CNavCoreRingSpeicher::copy(void *data, unsigned size, int *length)
{
    int result = 1;
    CHBTrace trace(&peekTrace);
    if (m_readRing) {
        SNavRing *ring = m_readRing();
        if (areValid(ring, data)) {
            int source = 0;
            if (!navRing_copy(ring, data, size, length, &source))
                result = 0;
            else
                trace.info(ringPeekError);
        }
    } else if (m_readQueue) {
        SNavDataQueue *queue = m_readQueue();
        if (areValid(queue, data)) {
            if (!navQueue_copy(queue, data, size, (unsigned *)length))
                result = 0;
            else
                trace.info(queuePeekError);
        }
    }
    return result;
}

int CNavCoreRingSpeicher::readDone()
{
    int result = 1;
    CHBTrace trace(&dropTrace);
    if (m_readRing) {
        SNavRing *ring = m_readRing();
        if (ring) {
            if (!navRing_drop(ring))
                result = 0;
            else
                trace.info(ringDropError);
        }
    } else if (m_readQueue) {
        SNavDataQueue *queue = m_readQueue();
        if (queue) {
            if (!navQueue_release(queue))
                result = 0;
            else
                trace.info(queueDropError);
        }
    }
    return result;
}

const SNavCoreMessage *CNavCoreRingSpeicher::peekData(int *size, int *source)
{
    const char *message = 0;
    if (m_readRing) {
        SNavRing *ring = m_readRing();
        if (ring) {
            int first = ring->m_first;
            int length = ring->m_slotSize;
            if (first != ring->m_last) {
                if (ring->m_sizes)
                    length = ring->m_sizes[first];
                if (size)
                    *size = length;
                if (source) {
                    if (ring->m_sources)
                        *source = ring->m_sources[first];
                    else
                        *source = 0;
                }
                if (length)
                    message = ring->m_data + first * ring->m_slotSize;
            }
        }
    } else if (m_readQueue) {
        SNavDataQueue *queue = m_readQueue();
        if (queue)
            message = (const char *)navQueue_peek(queue, (unsigned *)size);
    }
    return (const SNavCoreMessage *)message;
}
