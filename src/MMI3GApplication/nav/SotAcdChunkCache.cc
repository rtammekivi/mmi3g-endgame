/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin-memcpy -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 __sdivsi3_i4=0x08048e3c */
#include "SotAcdChunks.h"

extern "C" void *memcpy(void *target, const void *source, unsigned int size);

int SotAcdChunkCache::allocate()
{
    if (!m_data)
        return -1;
    if (m_used + m_chunkSectors > m_sectors - m_reserved)
        return -3;
    for (unsigned int i = 0; i < MaxChunks; i++) {
        if (m_offsets[i] == -1) {
            m_offsets[i] = m_used;
            m_used += m_chunkSectors;
            return i;
        }
    }
    return -3;
}

int SotAcdChunkCache::reserve(int size)
{
    if (size > freeSize()) {
        m_reserved = 0;
        return -3;
    }
    m_reserved = (size + 2047) / 2048;
    m_reservedOffset = m_sectors - m_reserved;
    return Temporary;
}

int SotAcdChunkCache::chunkCount() const
{
    return (m_sectors - m_reserved) / m_chunkSectors;
}

void SotAcdChunkCache::release(unsigned int index)
{
    int highest = 0;
    int last = -1;
    if (index == Temporary) {
        if (m_reserved) {
            m_reservedOffset = 0;
            m_reserved = 0;
        }
        return;
    }
    if (index >= MaxChunks || m_offsets[index] == -1)
        return;
    for (int i = MaxChunks - 1; i >= 0; i--) {
        if (m_offsets[i] != -1 && m_offsets[i] > highest) {
            last = i;
            highest = m_offsets[i];
        }
    }
    if (last != -1 && highest > m_offsets[index]) {
        char *target = address(index);
        memcpy(target, address(last), m_chunkSectors);
        m_offsets[last] = m_offsets[index];
    }
    m_offsets[index] = -1;
    m_used -= m_chunkSectors;
}

char *SotAcdChunkCache::address(unsigned int index) const
{
    char *chunk;
    if (!m_data)
        return 0;
    if (index == Temporary) {
        if (!m_reserved)
            return 0;
        chunk = m_data + (m_reservedOffset << 11);
    } else {
        if (index >= MaxChunks || m_offsets[index] == -1)
            return 0;
        chunk = m_data + (m_offsets[index] << 11);
    }
    return chunk;
}
