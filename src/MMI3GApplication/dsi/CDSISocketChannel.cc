/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fcheck-new -fno-builtin */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CDSIStreamC1Ei=0x08700aec _ZN25CDSISocketChannelIOStreamC1Ei=0x0870316c _ZN25CDSISocketChannelIOStreamD1Ev=0x087031a8 _ZN27CDSISocketChannelConnectionC1EiP15CDSIStreamQueueiii=0x08701abc _Znwj=0x0807e738 */
#include "CHBTrace.h"
#include "CDSISocketChannel.h"

struct timeval {
    long tv_sec;
    long tv_usec;
};

struct fd_set {
    long bits[8];
};

int memset(void *dst, int value, unsigned size) __asm__("FUN_0804b7cc");
int select(int count, fd_set *read, fd_set *write, fd_set *except, timeval *timeout) __asm__("FUN_08049f30");

#define FD_ZERO(set) memset(set, 0, sizeof(*(set)))
#define FD_SET(fd, set) ((set)->bits[(fd) / 32] |= 1 << ((fd) % 32))
#define FD_ISSET(fd, set) ((set)->bits[(fd) / 32] >> ((fd) % 32) & 1)

extern const CHBTraceInfo s_traceExecute __asm__("d_09cf6164");
extern const CHBTraceInfo s_sendStream __asm__("d_09cf6170");
extern const CHBTraceInfo s_write __asm__("d_09cf61f4");
extern const CHBTraceInfo s_read __asm__("d_09cf6200");
extern const char s_threadName[] __asm__("s_095d5dd0");
extern const char s_selectFailed[] __asm__("s_095d5de4");
extern const char s_invalidStream[] __asm__("s_095d5dfc");
extern const char s_file[] __asm__("s_095d5e38");
extern const char s_exception[] __asm__("s_095d5e58");
extern const char s_readInvalidSocket[] __asm__("s_095d68dc");
extern const char s_sent[] __asm__("s_095d6918");
extern const char s_sendReturnedZero[] __asm__("s_095d6948");
extern const char s_writeInvalidSocket[] __asm__("s_095d6964");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int socketHandle(int socket) __asm__("FUN_08c7b0c4");
int socketSend(int socket, const void *data, int size) __asm__("FUN_08c7b114");
int socketReceive(int socket, void *data, int size) __asm__("FUN_08c7b12c");

CDSISocketChannelConnection::CDSISocketChannelConnection(int socket, CDSIStreamQueue *queue, int sender, int address,
                                                         int port)
    : m_sender(sender)
{
    m_socket = socket;
    m_queue = queue;
    m_address = address;
    m_port = port;
    m_receiving = 0;
    m_sending = 0;
    if (m_sender) {
        m_stream = 0;
    } else {
        m_stream = new CDSIStream(4096);
        m_stream->reset();
    }
}

CDSIStream *CDSISocketChannelConnection::receiveStream()
{
    if (m_sender) {
        int handle = socketHandle(m_socket);
        m_queue->removeConnection(handle);
        return 0;
    }
    if (!m_receiving) {
        m_stream->reset();
        m_receiving = 1;
    }
    CDSISocketChannelIOStream io(m_socket);
    CDSIStream *stream = 0;
    if (m_stream->read(&io)) {
        stream = m_stream;
        if (g_dsiError.get() != -1 && g_dsiError.get() == 4) {
            g_dsiError.clear();
            m_receiving = 0;
            m_queue->closeConnection(this);
            return 0;
        }
        if (g_dsiError.get() != -1)
            g_dsiError.clear();
        m_stream = new CDSIStream(4096);
        m_receiving = 0;
        m_queue->addConnection(this);
    }
    return stream;
}

bool CDSISocketChannelConnection::sendStream(CDSIStream *stream)
{
    CHBTrace trace(&s_sendStream);
    if (m_sender)
        hbAssertFailed(141, s_file);
    if (!m_sending) {
        stream->prepare();
        m_sending = 1;
    }
    CDSISocketChannelIOStream io(m_socket);
    bool done = stream->write(&io);
    if (g_dsiError.get() != -1) {
        if (trace.isEnabled(64))
            trace.debug(s_exception, g_dsiError.get());
        g_dsiError.clear();
        m_sending = 0;
        return false;
    }
    if (done) {
        m_sending = 0;
        return true;
    }
    return false;
}

int CDSISocketChannelIOStream::read(void *data, int size)
{
    CHBTrace trace(&s_read);
    int n = 0;
    if (m_socket != -1)
        n = socketReceive(m_socket, data, size);
    else
        trace.info(s_readInvalidSocket, size);
    return n;
}

int CDSISocketChannelIOStream::write(const void *data, unsigned size)
{
    CHBTrace trace(&s_write);
    int sent = 0;
    int left = size;
    if (m_socket != -1) {
        do {
            int n = socketSend(m_socket, (const char *)data + sent, left);
            if (!n) {
                trace.info(s_sendReturnedZero);
                return 0;
            }
            sent += n;
            left -= n;
            trace.info(s_sent, n, sent, size, left);
        } while (sent < size);
    } else {
        trace.info(s_writeInvalidSocket, size);
    }
    return sent;
}

int CDSISocketChannelThread::execute()
{
    CHBTrace trace(&s_traceExecute);
    CDSIStreamQueue *queue = m_queue;
    if (!m_started) {
        g_dsiError.registerThread(s_threadName);
        m_started = 1;
    }
    fd_set readable;
    FD_ZERO(&readable);
    int highest = 0;
    for (int i = 0; i < queue->connections(); i++) {
        unsigned socket = queue->connection(i)->socket();
        FD_SET(socket, &readable);
        if ((int)socket > highest)
            highest = socket;
    }
    timeval timeout;
    timeout.tv_sec = m_timeout / 1000;
    timeout.tv_usec = 0;
    int ready = select(highest + 1, &readable, 0, 0, &timeout);
    if (ready != 0) {
        if (ready == -1) {
            trace.info(s_selectFailed);
        } else if (ready > 0) {
            int i;
            for (i = 0; i < queue->connections(); i++) {
                unsigned socket = queue->connection(i)->socket();
                if (FD_ISSET(socket, &readable)) {
                }
            }
            for (i = 0; i < queue->connections(); i++) {
                CDSISocketChannelConnection *connection = queue->connection(i);
                unsigned socket = connection->socket();
                if (FD_ISSET(socket, &readable)) {
                    CDSIStream *stream = connection->receiveStream();
                    if (stream) {
                        if (stream->isInvalid())
                            trace.info(s_invalidStream);
                        else if (queue->put(stream) != 1)
                            continue;
                        delete stream;
                    }
                }
            }
        }
    }
    return 0;
}
