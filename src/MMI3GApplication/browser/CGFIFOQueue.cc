/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/browser -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV11CGFIFOQueue=0x09934a64 _ZN11CGFIFOQueueD1Ev=0x08f76c28 _ZN11CGFIFOQueueD0Ev=0x08f76ca0 _ZN9CGMessageD1Ev=0x08f76c18 _ZN13CGMessageListD1Ev=0x08f76c18 _ZN7CGMutexD1Ev=0x080847ec _ZdlPv=0x0807e414 */
#pragma interface "CGFIFOQueue.cc"
#include "CHBTrace.h"

extern "C" int close(int fd) __asm__("FUN_0804d12c");
int pipe(int *fds) __asm__("FUN_0804a41c");
int fcntl(int fd, int command, ...) __asm__("FUN_0804cff8");
int write(int fd, const void *data, unsigned size) __asm__("FUN_0804a72c");
void *clearMemory(void *data, int value, unsigned size) __asm__("FUN_0804b7cc");
int hbCheckFailed(int kind, int line) __asm__("FUN_08c7b6ec");

struct timeval {
    int tv_sec;
    int tv_usec;
};

struct fd_set {
    int bits[8];
};

int select(int n, fd_set *readable, fd_set *writable, fd_set *failed, timeval *timeout) __asm__("FUN_08049f30");

extern const CHBTraceInfo putDebugTrace __asm__("d_09d76adc");
extern const CHBTraceInfo putTrace __asm__("d_09d76ae8");
extern const CHBTraceInfo getDebugTrace __asm__("d_09d76af4");
extern const CHBTraceInfo getTrace __asm__("d_09d76b00");
extern const char queueInit[] __asm__("s_09934a74");
extern const char noSetPtrPipe[] __asm__("s_09934a98");
extern const char noWakeupPipe[] __asm__("s_09934ac8");
extern const char setPtrBlocking[] __asm__("s_09934af8");
extern const char wakeupBlocking[] __asm__("s_09934b38");
extern const char setPtrSizeDebug[] __asm__("s_09934b78");
extern const char setPtrSize[] __asm__("s_09934b94");
extern const char wakeupError[] __asm__("s_09934c1c");
extern const char getPtrSizeDebug[] __asm__("s_09934c5c");
extern const char getPtrSize[] __asm__("s_09934c78");

class CGMessage {
public:
    void setNext(CGMessage *next) __asm__("FUN_08f77558");
    CGMessage *next() const __asm__("FUN_08f77568");
};

class CGMessageList {
public:
    ~CGMessageList();
    void append(CGMessage *message) __asm__("FUN_08f76e78");
    CGMessage *takeFirst() __asm__("FUN_08f772c0");
    int count() const { return m_count; }

private:
    int m_count;
    CGMessage *m_first;
    CGMessage *m_last;
};

class CGMutex {
public:
    ~CGMutex();
    void lock() __asm__("FUN_0807c6b4");
    void unlock() __asm__("FUN_0807c6cc");
};

class CGFIFOQueue {
public:
    enum Wakeup {
        MessageReady,
        Interrupted,
        TimedOut,
        Failed,
    };

    virtual ~CGFIFOQueue();
    int init() __asm__("FUN_08f76d1c");
    void put(int priority, CGMessage *message) __asm__("FUN_08f76efc");
    void get(CGMessage **message) __asm__("FUN_08f77370");
    Wakeup wait(int timeout) __asm__("FUN_08f77158");
    void clear() __asm__("FUN_08f77308");
    void drainSetPtr() __asm__("FUN_08f76e18");
    void drainWakeup() __asm__("FUN_08f76e48");

private:
    CGMessageList *m_list;
    CGMutex *m_mutex;
    int m_setPtrPipe[2];
    int m_wakeupPipe[2];
    int m_setPtrDescriptor;
    int m_wakeupDescriptor;
};

CGFIFOQueue::~CGFIFOQueue()
{
    close(m_setPtrPipe[0]);
    close(m_setPtrPipe[1]);
    close(m_wakeupPipe[0]);
    close(m_wakeupPipe[1]);
    if (m_list) {
        clear();
        delete m_list;
    }
    delete m_mutex;
}

int CGFIFOQueue::init()
{
    CHBTrace trace(&putTrace);
    trace.info(queueInit);
    clearMemory(m_setPtrPipe, 0, sizeof(m_setPtrPipe));
    clearMemory(m_wakeupPipe, 0, sizeof(m_wakeupPipe));
    if (pipe(m_setPtrPipe)) {
        trace.info(noSetPtrPipe);
        return 0;
    }
    if (pipe(m_wakeupPipe)) {
        trace.info(noWakeupPipe);
        return 0;
    }
    m_setPtrDescriptor = m_setPtrPipe[0];
    m_wakeupDescriptor = m_wakeupPipe[0];
    if (fcntl(m_setPtrDescriptor, 4, 0x80) == -1) {
        trace.info(setPtrBlocking);
        return 0;
    }
    if (fcntl(m_wakeupDescriptor, 4, 0x80) == -1) {
        trace.info(wakeupBlocking);
        return 0;
    }
    return 1;
}

void CGMessageList::append(CGMessage *message)
{
    if (message == 0 && !hbCheckFailed(1, 190))
        return;
    if (m_count == 0) {
        m_first = message;
        m_last = message;
    } else {
        m_last->setNext(message);
        m_last = message;
    }
    m_count++;
    if (m_last->next() == 0)
        m_last->next();
    else
        hbCheckFailed(1, 207);
    m_last->setNext((CGMessage *)-1);
}

void CGFIFOQueue::put(int priority, CGMessage *message)
{
    int wakeup = 0;
    if (message) {
        m_mutex->lock();
        if (priority == 1)
            clear();
        m_list->append(message);
        m_mutex->unlock();
        write(m_setPtrPipe[1], &wakeup, sizeof(wakeup));
        if (m_list->count() > 1) {
            if (m_list->count() > 4) {
                CHBTrace trace(&putDebugTrace);
                trace.info(setPtrSizeDebug, m_list->count());
            } else {
                CHBTrace trace(&putTrace);
                trace.info(setPtrSize, m_list->count());
            }
        }
    }
}

CGFIFOQueue::Wakeup CGFIFOQueue::wait(int timeout)
{
    if (m_list->count() > 0) {
        drainSetPtr();
        drainWakeup();
        return MessageReady;
    }
    fd_set readable;
    clearMemory(&readable, 0, sizeof(readable));
    readable.bits[m_setPtrDescriptor / 32u] |= 1 << m_setPtrDescriptor % 32u;
    readable.bits[m_wakeupDescriptor / 32u] |= 1 << m_wakeupDescriptor % 32u;
    timeval interval;
    timeval *limit = 0;
    if (timeout >= 0) {
        interval.tv_sec = timeout / 1000u;
        interval.tv_usec = timeout % 1000 * 1000;
        limit = &interval;
    }
    switch (select((m_wakeupDescriptor > m_setPtrDescriptor ? m_wakeupDescriptor : m_setPtrDescriptor) + 1, &readable, 0, 0, limit)) {
    case -1: {
        CHBTrace trace(&getTrace);
        trace.info(wakeupError);
        return Failed;
    }
    case 0:
        return TimedOut;
    }
    if (readable.bits[m_setPtrDescriptor / 32u] & 1 << m_setPtrDescriptor % 32u) {
        drainSetPtr();
        return MessageReady;
    }
    if (readable.bits[m_wakeupDescriptor / 32u] & 1 << m_wakeupDescriptor % 32u) {
        drainWakeup();
        return Interrupted;
    }
    return Failed;
}

void CGFIFOQueue::get(CGMessage **message)
{
    if (message) {
        if (m_list->count() > 1) {
            if (m_list->count() > 4) {
                CHBTrace trace(&getDebugTrace);
                trace.info(getPtrSizeDebug, m_list->count());
            } else {
                CHBTrace trace(&getTrace);
                trace.info(getPtrSize, m_list->count());
            }
        }
        m_mutex->lock();
        *message = m_list->takeFirst();
        m_mutex->unlock();
    }
}
