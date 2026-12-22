/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-cse-skip-blocks */
/* asmtree-syms: _ZN13CNavSemaphoreC1Ev=0x082014ac _ZN13CNavSemaphoreD1Ev=0x081fd0bc _ZN16CGuidanceDetailsC1Ev=0x082083f4 memcpy=0x08049910 atexit=0x0804bfac __tcf_0=0x08208778 __tcf_1=0x082088a8 __tcf_2=0x08209068 _ZGVZN17CGrmCommunication10sendBufferEiiPK10SGrmSenderPKciE9semaphore=0x09b0db08 _ZZN17CGrmCommunication10sendBufferEiiPK10SGrmSenderPKciE9semaphore=0x09b0db20 _ZGVZN17CGrmCommunication11sendToQueueEPK10SGrmResultE9semaphore=0x09b0db00 _ZZN17CGrmCommunication11sendToQueueEPK10SGrmResultE9semaphore=0x09b0db34 _ZGVZN17CGrmCommunication11sendToQueueEPK15SGrmQueueHeaderE9semaphore=0x09b0daf8 _ZZN17CGrmCommunication11sendToQueueEPK15SGrmQueueHeaderE9semaphore=0x09b0db48 */
#include "CGrmCommunication.h"
#include "CNavSemaphore.h"
#include "navTrace.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);

const char *orderTypeName(int type) __asm__("FUN_08201dac");
int readBasket(int basket, void *data, unsigned size) __asm__("FUN_08e82bdc");

extern char grmTrace[] __asm__("d_09b0dac8");
extern char grmErrorTrace[] __asm__("d_09b0dad8");
extern char grmWarningTrace[] __asm__("d_09b0dae8");
extern const char s_readFailed[] __asm__("s_0941c5e4");
extern const char s_stateInactive[] __asm__("s_0941c61c");
extern const char s_writeToQueue[] __asm__("s_0941c664");
extern const char s_noBuffer[] __asm__("s_0941c6a4");
extern const char s_noQueue[] __asm__("s_0941c6e4");
extern const char s_ringFailed[] __asm__("s_0941c718");
extern const char s_ringSuccessful[] __asm__("s_0941c758");
extern const char s_queueFailed[] __asm__("s_0941c85c");
extern const char s_queueSuccessful[] __asm__("s_0941c8a0");

class CGuidanceDetails {
public:
    CGuidanceDetails();

private:
    int m_details[60];
};

struct SGuidanceBasket {
    int m_0;
    int m_state;
    int m_8[16];
    CGuidanceDetails m_details;
};

struct SQueueBuffer {
    int m_orderNumber;
    int m_priority;
    int m_8[3];
    int m_size;
};

class CNavQueue {
public:
    SQueueBuffer *reserve(int size) __asm__("FUN_081fb790");
    int commit(int size) __asm__("FUN_081fbdb8");
    int write(const void *data, int size) __asm__("FUN_081fc020");
};

class CNavRing;

CNavQueue *getNavQueue() __asm__("FUN_081fc120");
CNavRing *getNavRing() __asm__("FUN_081fc9ec");
int writeRing(CNavRing *ring, const void *data, unsigned size, int mode) __asm__("FUN_08ea1938");

int CGrmCommunication::isRGActive(int update)
{
    if (update) {
        SGuidanceBasket basket;
        int active;
        if (readBasket(7, &basket, sizeof basket) > 0) {
            if (basket.m_state == 2)
                active = 1;
            else
                active = 0;
        } else {
            navTrace(grmErrorTrace, s_readFailed);
            active = m_active;
        }
        if (!active && m_active == 1) {
            navTrace(grmTrace, s_stateInactive);
            setState(0);
        }
        m_active = active;
    }
    return m_active;
}

static inline int areSet(const void *a, const void *b)
{
    return a && b;
}

void CGrmCommunication::sendBuffer(int orderNumber, int priority, const SGrmSender *sender, const char *data, int size)
{
    static CNavSemaphore semaphore;
    if (semaphore.enter()) {
        CNavQueue *queue = getNavQueue();
        if (queue) {
            SQueueBuffer *buffer = queue->reserve(size + sizeof *buffer);
            if (areSet(buffer, data)) {
                buffer->m_orderNumber = orderNumber;
                buffer->m_priority = priority;
                buffer->m_size = size;
                memcpy(buffer + 1, data, size);
                queue->commit(size + sizeof *buffer);
                navTrace(grmTrace, s_writeToQueue, data, size, orderNumber, priority);
            } else {
                navTrace(grmWarningTrace, s_noBuffer);
            }
        } else {
            navTrace(grmWarningTrace, s_noQueue);
        }
        semaphore.leave();
    }
}

void CGrmCommunication::sendToQueue(const SGrmResult *result)
{
    int sent = 0;
    static CNavSemaphore semaphore;
    if (semaphore.enter()) {
        CNavRing *ring = getNavRing();
        if (ring && writeRing(ring, result, sizeof *result, 0) == 0)
            sent = 1;
        semaphore.leave();
    }
    if (!sent)
        navTrace(grmWarningTrace, s_ringFailed, orderTypeName(result->m_orderType));
    else
        navTrace(grmTrace, s_ringSuccessful, orderTypeName(result->m_orderType));
}

void CGrmCommunication::sendToQueue(const SGrmQueueHeader *header)
{
    int sent = 0;
    static CNavSemaphore semaphore;
    if (semaphore.enter()) {
        CNavQueue *queue = getNavQueue();
        if (queue && queue->write(header, queueSize(header)) == 0)
            sent = 1;
        semaphore.leave();
    }
    if (!sent)
        navTrace(grmWarningTrace, s_queueFailed, orderTypeName(header->m_orderType));
    else
        navTrace(grmTrace, s_queueSuccessful, orderTypeName(header->m_orderType));
}
