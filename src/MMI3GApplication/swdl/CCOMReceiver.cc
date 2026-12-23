/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZN25CASWDLCheckedSocketStreamC1EP14CCOMConnectioni=0x086be548 _ZN25CASWDLCheckedSocketStreamD1Ev=0x086be5a4 _ZN11CSWCheckSumC1Ei=0x086c4c4c _ZN11CSWCheckSumD1Ev=0x086c4c74 _ZN8CCOMDataC1EPKci=0x086d88fc _ZN8CCOMDataD1Ev=0x086d8734 _ZN8CCOMDataC1EPKhi=0x086d88fc */
#include "CCOMReceiver.h"
#include "CASWDLCheckedSocketStream.h"
#include "CHBTrace.h"

class CSWCheckSum {
public:
    CSWCheckSum(int kind);
    ~CSWCheckSum();
    void add(const unsigned char *data, int size) __asm__("FUN_086c4dec");

    int m_0;
    int m_4;
    int m_value;
};

class CCOMData {
public:
    CCOMData(const unsigned char *data, int size);
    ~CCOMData();

private:
    int m_0[5];
};

class CCOMEvent {
public:
    virtual ~CCOMEvent();
    virtual void v2();
    virtual void send();
};

CCOMEvent *createEvent(const CCOMData &data) __asm__("FUN_086bdfb8");
void *copyMemory(void *target, const void *source, unsigned size) __asm__("FUN_08049910");
int waitForData(int socket, int timeout) __asm__("FUN_08c7afd4");
int controlDevice(int socket, unsigned request, ...) __asm__("FUN_08048eac");

extern const char s_removeIncomplete[] __asm__("s_095c6660");
extern const char s_removeGarbage[] __asm__("s_095c6684");
extern const CHBTraceInfo s_trace __asm__("d_09ce5144");
extern const char s_rejectLength[] __asm__("s_095c65d8");
extern const char s_rejectSum[] __asm__("s_095c6608");
extern const char s_messageGarbage[] __asm__("s_095c6634");
extern const char s_received[] __asm__("s_095c66a4");
extern const char s_receivedBytes[] __asm__("s_095c66bc");
extern const char s_receivedByte[] __asm__("s_095c66f4");
extern const char s_connected[] __asm__("s_095c6708");
extern const char s_selected[] __asm__("s_095c6720");
extern const char s_connectionLost[] __asm__("s_095c6738");

void CCOMReceiver::remove(int position, int count)
{
    if (position == 0 && m_size == count) {
        m_size = 0;
        m_offset = 0;
    } else {
        if (m_offset > position)
            m_offset -= count;
        for (int i = position; i < m_size - count; i++)
            m_buffer[i] = m_buffer[i + count];
        m_size -= count;
    }
}

bool CCOMReceiver::checkMessage(int position, int size)
{
    CHBTrace trace(&s_trace);
    int length = number(position + 8);
    if (length > size) {
        trace.warning(s_rejectLength, size, length);
        return false;
    }
    CSWCheckSum sum(1);
    sum.add(m_buffer + position + 16, length);
    int expected = number(position + 12);
    if (expected != sum.m_value) {
        trace.warning(s_rejectSum, sum.m_value, expected);
        return false;
    }
    if (length < size)
        trace.warning(s_messageGarbage, size - length);
    return true;
}

bool CCOMReceiver::removeIncomplete()
{
    CHBTrace trace(&s_trace);
    if (m_size <= 15)
        return false;
    int found = 0;
    int start = 0;
    for (int i = m_offset; i < m_size - 15; i++) {
        const unsigned char *data = m_buffer + i;
        if (__builtin_expect(isMarker(data), 0)) {
            if (!found) {
                found = 1;
                start = i;
            } else {
                int count = i - start;
                if (!checkMessage(start, count - 17)) {
                    trace.info(s_removeIncomplete, start, count);
                    for (int j = start; j < m_size - count; j++)
                        m_buffer[j] = m_buffer[j + count];
                    m_size -= count;
                    m_offset = start;
                    return true;
                }
                start = i;
            }
            i += 7;
        } else {
            if (isEscapedMarker(data))
                i += 15;
        }
    }
    if (!found) {
        trace.warning(s_removeGarbage, m_size);
        m_size = 0;
        m_offset = 0;
    }
    return false;
}

bool CCOMReceiver::dispatch()
{
    for (int i = m_offset; i < m_size - 16; i++) {
        const unsigned char *data = m_buffer + i;
        if (isMarker(data)) {
            int length = number(i + 8);
            if (m_size >= i + length + 16 && checkMessage(i, length)) {
                CCOMData message(m_buffer + i + 16, length);
                createEvent(message)->send();
                remove(i, length + 17);
                return true;
            }
        } else if (isEscapedMarker(data)) {
            i += 15;
        }
    }
    return false;
}

void CCOMReceiver::receive(CASWDLCheckedSocketStream &stream, int size)
{
    CHBTrace trace(&s_trace);
    if (!m_buffer) {
        m_buffer = new unsigned char[1000];
        m_capacity = 1000;
    }
    if (m_capacity < m_size + size) {
        unsigned char *buffer = new unsigned char[m_capacity * 2];
        copyMemory(buffer, m_buffer, m_size);
        if (m_buffer) {
            delete[] m_buffer;
            m_buffer = 0;
        }
        m_buffer = buffer;
        m_capacity *= 2;
    }
    copyMemory(m_buffer + m_size, stream.receive(size), size);
    trace.info(s_received, size);
    for (int i = 0; i < size;) {
        if (i + 7 < size) {
            trace.info(s_receivedBytes, m_buffer[m_size + i], m_buffer[m_size + i + 1], m_buffer[m_size + i + 2],
                       m_buffer[m_size + i + 3], m_buffer[m_size + i + 4], m_buffer[m_size + i + 5],
                       m_buffer[m_size + i + 6], m_buffer[m_size + i + 7]);
            i += 8;
        } else {
            trace.info(s_receivedByte, m_buffer[m_size + i]);
            i++;
        }
    }
    m_size += size;
    while (removeIncomplete())
        ;
    while (dispatch())
        ;
}

int CCOMReceiver::run()
{
    CHBTrace trace(&s_trace);
    if (!m_listening) {
        if (m_server->listen())
            m_listening = 1;
    } else if (!m_server->m_connection) {
        m_server->m_connection = m_server->accept(100);
        if (m_server->m_connection) {
            trace.info(s_connected);
            m_server->m_connection->setBlocking(1);
        }
    } else {
        int socket = m_server->m_connection->m_socket;
        CASWDLCheckedSocketStream stream(m_server->m_connection, 0);
        int failed = 0;
        int count = waitForData(m_server->m_connection->m_socket, 100);
        int bytes = 0;
        if (count > 0) {
            if (controlDevice(socket, 0x4004667f, &bytes) != -1 && bytes > 0)
                receive(stream, bytes);
            else
                failed = 1;
        } else if (count < 0) {
            failed = 1;
        }
        trace.info(s_selected, count, bytes);
        if (failed) {
            trace.warning(s_connectionLost);
            if (m_buffer) {
                delete[] m_buffer;
                m_buffer = 0;
            }
            m_size = 0;
            if (m_server->m_connection)
                delete m_server->m_connection;
            m_server->m_connection = 0;
        }
    }
    return 10;
}
