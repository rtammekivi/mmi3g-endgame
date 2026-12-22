/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: memcpy=0x08049910 */
#include "CBlockIterator.h"
#include "CGnTrace.h"

extern "C" void *memcpy(void *destination, const void *source, unsigned size);

extern const CGnTraceContext traceReadSafe __asm__("d_093de870");
extern const char s_sizeValid[] __asm__("s_093de830");
extern const char s_sizeOutOfRange[] __asm__("s_093de840");

int CBlockIterator::readUInt16()
{
    unsigned short value = m_data[0] << 8 | m_data[1];
    skip(2);
    return value;
}

int CBlockIterator::readUInt24()
{
    int value = m_data[0] << 16 | m_data[1] << 8 | m_data[2];
    skip(3);
    return value;
}

unsigned CBlockIterator::readUInt32()
{
    unsigned value = 0;
    if (m_data)
        value = m_data[0] << 24 | m_data[1] << 16 | m_data[2] << 8 | m_data[3];
    skip(4);
    return value;
}

unsigned long long CBlockIterator::readUInt64()
{
    unsigned long long value = 0;
    if (m_data)
        value = (unsigned long long)m_data[0] << 56 | (unsigned long long)m_data[1] << 48
            | (unsigned long long)m_data[2] << 40 | (unsigned long long)m_data[3] << 32
            | (unsigned long long)m_data[4] << 24 | (unsigned long long)m_data[5] << 16
            | (unsigned long long)m_data[6] << 8 | (unsigned long long)m_data[7];
    skip(8);
    return value;
}

void CBlockIterator::readSafe(void *data, unsigned size, unsigned maximumSize)
{
    if ((m_data == 0 || data == 0) != 0)
        return;
    GN_LIGHT_ASSERT(size <= maximumSize, &traceReadSafe, GnError, 75, s_sizeValid,
                    (s_sizeOutOfRange, size, maximumSize));
    if (size <= maximumSize) {
        memcpy(data, m_data, size);
        m_size -= size;
    } else {
        memcpy(data, m_data, maximumSize);
        unsigned rest = size - maximumSize;
        m_data += rest;
        m_size -= rest;
        m_size -= maximumSize;
    }
    m_data += size;
}

void CBlockIterator::readString(char &type, const char *&text, unsigned &length)
{
    if (!m_size)
        goto empty;
    type = readChar();
    text = (const char *)m_data;
    for (;;) {
        if (!m_size)
            goto empty;
        if (readChar() == 0)
            break;
    }
    length = (const char *)m_data - text - 1;
    return;
empty:
    type = 0;
    text = 0;
    length = 0;
}
