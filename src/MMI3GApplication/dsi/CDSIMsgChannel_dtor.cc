/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN14CDSIMsgChannelD1Ev=0x086fc9ec _ZN14CDSIMsgChannelD0Ev=0x086fc8bc _ZTV14CDSIMsgChannel=0x095d48ec _ZN16CDSIQueueElementD1Ev=0x086fc3c8 _ZN12CDSIFreeListD1Ev=0x0805f374 _ZN9CDSIMutexD1Ev=0x080847ec _ZN13CDSISendQueueD1Ev=0x086fc440 _ZN11CDSIChannelD2Ev=0x086ff260 */
#include "CHBTrace.h"
#pragma interface

int close(int fd) __asm__("FUN_0804a87c");
extern const CHBTraceInfo s_destroyTrace __asm__("d_09cf5fbc");

class CDSIStream {
public:
    virtual void v0();
    virtual void release();
};

class CDSIQueueElement {
public:
    ~CDSIQueueElement();
    CDSIStream *stream() __asm__("FUN_086fc3f6");
    int m_0[2];
};

class CDSIMutex {
public:
    ~CDSIMutex();
    void lock() __asm__("FUN_0807c6b4");
    void unlock() __asm__("FUN_0807c6cc");
    int m_0[2];
};

class CDSIFreeList {
public:
    ~CDSIFreeList();
    CDSIQueueElement **first() __asm__("FUN_0805f418");
    void removeFirst() __asm__("FUN_0805f304");
    CDSIQueueElement *take()
    {
        CDSIQueueElement *element = *first();
        removeFirst();
        return element;
    }
    int count() const { return m_count; }
    int m_count;
    int m_4[3];
};

class CDSISendQueue {
public:
    ~CDSISendQueue();
    CDSIQueueElement *take() __asm__("FUN_086fc450");
    int m_count;
    int m_4[2];
};

class CDSIChannel {
public:
    ~CDSIChannel();
    virtual void c0();
    int m_4[11];
};

class CDSIMsgChannel : public CDSIChannel {
public:
    virtual ~CDSIMsgChannel();
    int m_file;
    int m_34;
    CDSISendQueue m_queue;
    CDSIMutex m_mutex;
    CDSIFreeList m_free;
};

CDSIMsgChannel::~CDSIMsgChannel()
{
    CHBTrace trace(&s_destroyTrace);
    if (m_file != -1)
        close(m_file);
    m_mutex.lock();
    int count = m_free.count();
    for (int i = 0; i < count; i++) {
            CDSIQueueElement *element = m_free.take();
            delete element;
    }
    count = m_queue.m_count;
    for (int i = 0; i < count; i++) {
        CDSIQueueElement *element = m_queue.take();
        CDSIStream *stream = element->stream();
        if (stream)
            stream->release();
        delete element;
    }
    m_mutex.unlock();
}
