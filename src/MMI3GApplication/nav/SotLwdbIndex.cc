/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: strncmp=0x0804b0cc memcmp=0x0804b44c */
#include "SotTrace.h"
#include "SotLwdbIndex.h"

extern "C" int memcmp(const void *left, const void *right, unsigned int size);

extern const char s_magic[] __asm__("s_099293e8");
extern const char s_notValid[] __asm__("s_099293f0");
extern const char s_chunks[] __asm__("s_09929418");
extern const char s_version[] __asm__("s_09929434");
extern const char s_sizes[] __asm__("s_09929474");
extern const char s_tooMany[] __asm__("s_099294a4");
extern const char s_more[] __asm__("s_099294f0");
extern const char s_chunk[] __asm__("s_09929508");

int SotLwdbIndex::isValid() const
{
    if (!header())
        return 0;
    return !memcmp(s_magic, m_header, 5);
}

void SotLwdbIndex::trace() const
{
    if (!isValid()) {
        sotTrace(&sotDebug, s_notValid);
        return;
    }
    sotTrace(&sotDebug, s_chunks, m_header->m_chunkCount);
    sotTrace(&sotDebug, s_version, m_header->m_version, m_header->m_description, m_header->m_chunkCount);
    sotTrace(&sotDebug, s_sizes, m_header->m_indexSize, m_header->m_maxChunkSize);
    if (m_header->m_chunkCount > 10000u) {
        sotTrace(&sotError, s_tooMany, m_header->m_chunkCount, 10000);
        return;
    }
    for (int i = 0; i < m_header->m_chunkCount; i++) {
        if (i > 3) {
            sotTrace(&sotDebug, s_more);
            break;
        }
        const SotLwdbChunk *chunk = &m_header->m_chunks[i];
        sotTrace(&sotDebug, s_chunk, i, chunk->m_x, chunk->m_y, chunk->m_width, chunk->m_height, chunk->m_position,
                 chunk->m_size);
    }
}

int SotLwdbIndex::chunkPosition(int index) const
{
    if (!isValid() || index > count())
        return -1;
    return header()->m_chunks[index].m_position;
}

int SotLwdbIndex::chunkSize(int index) const
{
    if (!isValid() || index > count())
        return -1;
    return header()->m_chunks[index].m_size;
}
