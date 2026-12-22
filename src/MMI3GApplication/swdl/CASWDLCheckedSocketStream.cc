/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 */
#include "CASWDLCheckedSocketStream.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void *copyMemory(void *target, const void *source, unsigned size) __asm__("FUN_08049910");

extern const CHBTraceInfo s_trace __asm__("d_09ce5150");
extern const char s_file[] __asm__("s_095c67cc");
extern const char s_sendSize[] __asm__("s_095c67ec");
extern const char s_sendBytes[] __asm__("s_095c6800");
extern const char s_sendByte[] __asm__("s_095c6834");

int CASWDLCheckedSocketStream::readBytes(void *buffer, int size)
{
    int count = CHBSocketStream::read(buffer, size);
    if (count <= 0) {
        m_socket = 0;
        count = 0;
    }
    return count;
}

int CASWDLCheckedSocketStream::writeBytes(const void *data, int size)
{
    if (!m_sendBuffer) {
        m_sendBuffer = new unsigned char[1000];
        m_sendCapacity = 1000;
    }
    if (!m_sendSize) {
        if (m_sendCapacity <= 1)
            hbAssertFailed(102, s_file);
        m_sendBuffer[0] = m_kind;
        m_sendSize = 1;
    }
    if (m_sendCapacity < m_sendSize + size) {
        unsigned char *buffer = new unsigned char[m_sendCapacity * 2];
        copyMemory(buffer, m_sendBuffer, m_sendSize);
        if (m_sendBuffer) {
            delete[] m_sendBuffer;
            m_sendBuffer = 0;
        }
        m_sendBuffer = buffer;
        m_sendCapacity *= 2;
    }
    copyMemory(m_sendBuffer + m_sendSize, data, size);
    m_sendSize += size;
    return size;
}

const char *CASWDLCheckedSocketStream::receive(unsigned size)
{
    if (!m_receiveBuffer) {
        m_receiveBuffer = new char[1000];
        m_receiveCapacity = 1000;
    }
    if (m_receiveCapacity < m_received + size) {
        char *buffer = new char[m_receiveCapacity * 2];
        copyMemory(buffer, m_receiveBuffer, m_received);
        if (m_receiveBuffer) {
            delete[] m_receiveBuffer;
            m_receiveBuffer = 0;
        }
        m_receiveBuffer = buffer;
        m_receiveCapacity *= 2;
    }
    CHBSocketStream::read(m_receiveBuffer, size);
    unsigned start = m_received;
    m_received += size;
    return m_receiveBuffer + start;
}

void CASWDLCheckedSocketStream::escapeMarkers()
{
    for (int i = 0; i < m_sendSize - 8; i++) {
        if (m_sendBuffer[i] == 0 && m_sendBuffer[i + 1] == 0 && m_sendBuffer[i + 2] == 0
            && m_sendBuffer[i + 3] == 0 && m_sendBuffer[i + 4] == 0 && m_sendBuffer[i + 5] == 0
            && m_sendBuffer[i + 6] == 0 && m_sendBuffer[i + 7] == 0) {
            if (m_sendCapacity < m_sendSize + 8) {
                unsigned char *buffer = new unsigned char[m_sendCapacity * 2];
                copyMemory(buffer, m_sendBuffer, m_sendSize);
                if (m_sendBuffer) {
                    delete[] m_sendBuffer;
                    m_sendBuffer = 0;
                }
                m_sendBuffer = buffer;
                m_sendCapacity *= 2;
            }
            for (int j = m_sendSize - 1; j >= i; j--)
                m_sendBuffer[j + 8] = m_sendBuffer[j];
            i += 15;
            m_sendSize += 8;
        }
    }
}

int CASWDLCheckedSocketStream::transmit(const char *data, unsigned size)
{
    CHBTrace trace(&s_trace);
    trace.info(s_sendSize, size);
    const unsigned char *bytes = reinterpret_cast<const unsigned char *>(data);
    for (unsigned i = 0; i < size;) {
        if (i + 7 < size) {
            trace.info(s_sendBytes, bytes[i], bytes[i + 1], bytes[i + 2], bytes[i + 3], bytes[i + 4], bytes[i + 5],
                       bytes[i + 6], bytes[i + 7]);
            i += 8;
        } else {
            trace.info(s_sendByte, bytes[i]);
            i++;
        }
    }
    CHBSocketStream::write(data, size);
    return size;
}
