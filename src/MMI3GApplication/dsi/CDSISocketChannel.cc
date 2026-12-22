/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fcheck-new -fno-builtin */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CDSIStreamC1Ei=0x08700aec _ZN25CDSISocketChannelIOStreamC1Ei=0x0870316c _ZN25CDSISocketChannelIOStreamD1Ev=0x087031a8 _ZN27CDSISocketChannelConnectionC1EiP15CDSIStreamQueueiii=0x08701abc _Znwj=0x0807e738 */
#include "CHBTrace.h"
#include "CDSISocketChannel.h"

extern const CHBTraceInfo s_sendStream __asm__("d_09cf6170");
extern const CHBTraceInfo s_write __asm__("d_09cf61f4");
extern const CHBTraceInfo s_read __asm__("d_09cf6200");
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
