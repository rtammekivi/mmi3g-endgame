/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "SotAcdCDRead.h"

void SotAcdCDRead::init(SotAcdMemory *memory)
{
    if (memory) {
        m_index.setHeader(align(memory->m_index));
        m_chunks = &memory->m_chunks;
        m_chunks->clear();
        m_index.trace();
        m_cache.init(memory);
        m_isComplete = 0;
        m_isInterrupted = 0;
        m_cache.setMemory(align(memory->m_buffer), 256, 4);
        m_buffer = align(memory->m_buffer);
    }
}

void SotAcdCDRead::load(SotAcdMemory *memory)
{
    if (memory) {
        m_index.setHeader(align(memory->m_index));
        m_index.trace();
        m_chunks = &memory->m_chunks;
        m_cache.load(memory);
        m_isComplete = memory->m_isComplete;
        m_isInterrupted = memory->m_isInterrupted;
        m_cache.setMemory(align(memory->m_buffer), 256, 4);
        m_buffer = align(memory->m_buffer);
    }
}
