/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls -fcheck-new */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN13CDSIConnectorC1EiPviii=0x08701abc _ZN13CDSIConnectorD1Ev=0x08701b24 _ZN11CDSIChannelC2Ei=0x086ff700 _ZN14CDSIMsgChannelC1Eii=0x086fc69c _ZTV14CDSIMsgChannel=0x095d48ec _ZN15CDSIStreamQueueC1Ev=0x086fc42a _ZN12CHBSemaphoreC1Eii=0x080847d8 _ZN13CDSIAddressesC1Ei=0x086fc67c _ZN10CDSIVectorD2Ev=0x086ff940 _ZN10CDSIVectorD1Ev=0x086ff9cc _ZN10CDSIVectorD0Ev=0x086ffa58 _ZTV10CDSIVector=0x095d58c8 */
#pragma interface

#include "CHBTrace.h"
#include "CHBString.h"
#include "libcImports.h"

class CDSIConnector {
public:
    CDSIConnector(int socket, void *owner, int, int, int);
    ~CDSIConnector();
    int m_0[4];
    int m_socket;
    int m_14[3];
};

struct CDSIConnectorList {
    void addItem(CDSIConnector *const &connector) __asm__("FUN_0805f580");
    void removeItem(CDSIConnector *const &connector) __asm__("FUN_0807bf28");
    void add(CDSIConnector *connector) { addItem(connector); }
    void remove(CDSIConnector *connector) { removeItem(connector); }
};

struct CDSIReceiver {
    void *m_channel;
    int m_priority;
    short start(int name) __asm__("FUN_086fbe14");
};

extern const CHBTraceInfo s_startTrace __asm__("d_09cf5f74");
extern const CHBTraceInfo s_connectTrace __asm__("d_09cf5f50");
extern const CHBTraceInfo s_disconnectTrace __asm__("d_09cf5f44");
extern const char s_startingThread[] __asm__("s_095d4680");
extern const char s_threadStarted[] __asm__("s_095d4690");
extern const char s_socketChannel[] __asm__("s_095d4640");
extern const char s_creating[] __asm__("s_095d46bc");
extern const char s_created[] __asm__("s_095d46e4");
extern const char s_closing[] __asm__("s_095d47d8");

class CDSISocketChannel {
public:
    void start(int name, int priority) __asm__("FUN_086fbe3c");
    void connect(int socket) __asm__("FUN_086fbf70");
    void disconnect(CDSIConnector *connector) __asm__("FUN_086fc1d0");
    CDSIConnector *active() __asm__("FUN_086fbd30");
    void setActive(CDSIConnector *connector) __asm__("FUN_086fbd40");

    int m_0[11];
    short m_thread;
    int m_30;
    CDSIConnectorList m_connectors;
};

void CDSISocketChannel::start(int name, int priority)
{
    CHBTrace trace(&s_startTrace);
    trace.info(s_startingThread);
    CDSIReceiver receiver;
    receiver.m_channel = this;
    receiver.m_priority = priority;
    m_thread = receiver.start(name);
    if (m_thread == 32767)
        hbAssertFailed(73, s_socketChannel);
    trace.info(s_threadStarted);
}

void CDSISocketChannel::connect(int socket)
{
    CHBTrace trace(&s_connectTrace);
    trace.info(s_creating, socket);
    m_connectors.add(new CDSIConnector(socket, this, 0, 0, 0));
    trace.info(s_created);
}

void CDSISocketChannel::disconnect(CDSIConnector *connector)
{
    CHBTrace trace(&s_disconnectTrace);
    if (trace.isEnabled(64))
        trace.debug(s_closing, connector->m_socket);
    if (active() == connector)
        setActive(0);
    m_connectors.remove(connector);
    delete connector;
}

class CDSIChannel {
public:
    CDSIChannel(int instance);
    virtual CHBString describe();
    int m_4[10];
};

class CDSIStreamQueue {
public:
    CDSIStreamQueue();
    void *pop() __asm__("FUN_086fc450");
    int m_count;
    void *m_head;
    void *m_tail;
};

class CHBSemaphore {
public:
    CHBSemaphore(int count, int limit);
    void lock() __asm__("FUN_0807c6b4");
    void unlock() __asm__("FUN_0807c6cc");
    int m_0[2];
};

struct CDSIStream {
    virtual void v0();
    virtual void destroy();
};

struct CDSIStreamItem {
    CDSIStream *stream() __asm__("FUN_086fc3f6");
    void reset() __asm__("FUN_086fc416");
};

class CDSIItemList {
public:
    void addItem(CDSIStreamItem *const &item) __asm__("FUN_0805f580");
    void add(CDSIStreamItem *item) { addItem(item); }
};

class CDSIAddresses {
public:
    CDSIAddresses(int count);
    int m_0[4];
};

extern const CHBTraceInfo s_msgCtorTrace __asm__("d_09cf5fb0");
extern const CHBTraceInfo s_dequeueTrace __asm__("d_09cf5f80");
extern const char s_msgCtor[] __asm__("s_095d4a2c");

class CDSIMsgChannel : public CDSIChannel {
public:
    CDSIMsgChannel(int instance, int name);
    CDSIStream *dequeueStream() __asm__("FUN_086fcba8");
    void clearStreams() __asm__("FUN_086fcb14");

    short m_thread;
    int m_connection;
    int m_channel;
    CDSIStreamQueue m_queue;
    CHBSemaphore m_lock;
    CDSIAddresses m_freeItems;
    int m_name;
};

CDSIMsgChannel::CDSIMsgChannel(int instance, int name)
    : CDSIChannel(instance), m_thread(32767), m_connection(-1), m_channel(-1), m_lock(1, 0), m_freeItems(20),
      m_name(name)
{
    CHBTrace trace(&s_msgCtorTrace);
    trace.info(s_msgCtor, instance);
}

CDSIStream *CDSIMsgChannel::dequeueStream()
{
    CDSIStream *stream = 0;
    CHBTrace trace(&s_dequeueTrace);
    m_lock.lock();
    CDSIStreamItem *item = (CDSIStreamItem *)m_queue.pop();
    if (item) {
        stream = item->stream();
        item->reset();
        ((CDSIItemList &)m_freeItems).add(item);
    }
    m_lock.unlock();
    return stream;
}

void CDSIMsgChannel::clearStreams()
{
    m_lock.lock();
    CDSIStreamItem *item = (CDSIStreamItem *)m_queue.pop();
    while (item) {
        CDSIStream *stream = item->stream();
        item->reset();
        ((CDSIItemList &)m_freeItems).add(item);
        if (stream)
            stream->destroy();
        item = (CDSIStreamItem *)m_queue.pop();
    }
    m_lock.unlock();
}

extern const CHBTraceInfo s_vectorTrace __asm__("d_09cf6140");
extern const char s_vectorDelete[] __asm__("s_095d58d8");
extern const char s_vectorGrow[] __asm__("s_095d59dc");
extern int s_inputVectors __asm__("d_09a395a8");
extern int s_outputVectors __asm__("d_09a395b0");
extern char s_dsiErrors[] __asm__("d_09cf5e04");
int dsiError(void *errors) __asm__("FUN_086fb6d4");

class CDSIVector {
public:
    virtual ~CDSIVector();
    void grow(int size) __asm__("FUN_086fff0c");
    void resize(int size) __asm__("FUN_086ffd14");

    int m_capacity;
    int m_size;
    int m_position;
    char *m_data;
    int m_direction;
};

CDSIVector::~CDSIVector()
{
    CHBTrace trace(&s_vectorTrace);
    if (m_direction == 1)
        s_inputVectors--;
    else if (m_direction == 2)
        s_outputVectors--;
    trace.info(s_vectorDelete, m_direction, m_size, m_capacity);
    if (m_data)
        delete[] m_data;
}

void CDSIVector::grow(int size)
{
    CHBTrace trace(&s_vectorTrace);
    int needed = m_size + size;
    if (needed > m_capacity) {
        int capacity = needed;
        if (needed < m_capacity * 4)
            capacity = m_capacity * 4;
        trace.info(s_vectorGrow, m_direction, m_size, m_capacity, size, m_size, capacity);
        resize(capacity);
        if (dsiError(s_dsiErrors) != -1)
            return;
    }
}
