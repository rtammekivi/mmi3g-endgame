/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memcpy=0x08049910 */
#include "CHBGWavePlayer.h"

void *hbMemset(void *p, int value, unsigned size) __asm__("FUN_0804b7cc");
void *hbMemcpy(void *dst, const void *src, unsigned size) __asm__("FUN_08049910");

unsigned CHBWaveStream::fill(unsigned value, unsigned size)
{
    unsigned filled = 0;
    if (m_kind == STREAM_CLOSED || m_kind == STREAM_FILL) {
        if (m_kind == STREAM_CLOSED) {
            m_kind = STREAM_FILL;
            m_fillValue = value;
        }
        if (m_fillValue == value)
            filled = size;
    }
    m_writePos += filled;
    return filled;
}

unsigned CHBWaveStream::read(void *buffer, unsigned size)
{
    unsigned count = 0;
    if (buffer) {
        switch (m_kind) {
        case STREAM_BUFFER:
            count = m_buffer.get(buffer, size);
            break;
        case STREAM_FILL:
            if (m_writePos >= m_readPos + size)
                count = size;
            else
                count = m_writePos - m_readPos;
            if (fits(count, size))
                hbMemset(buffer, m_fillValue, count);
            break;
        case STREAM_MEMORY:
            if (m_memory) {
                if (m_writePos >= m_readPos + size)
                    count = size;
                else
                    count = m_writePos - m_readPos;
                if (fits(count, size))
                    hbMemcpy(buffer, m_memory + m_readPos, count);
            }
            break;
        }
    }
    m_readPos += count;
    return count;
}

unsigned CHBWaveStream::write(const void *buffer, unsigned size)
{
    unsigned count = 0;
    if (isWritable()) {
        if (buffer)
            count = m_buffer.put(buffer, size);
        if (m_kind == STREAM_CLOSED)
            m_kind = STREAM_BUFFER;
    }
    m_writePos += count;
    return count;
}
