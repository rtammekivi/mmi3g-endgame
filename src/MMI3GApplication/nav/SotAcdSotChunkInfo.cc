/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN18SotAcdSotChunkInfoC1Ev=0x08f46a44 */
#include "SotTrace.h"
#include "SotAcdChunks.h"

extern const char s_position[] __asm__("s_099295ec");
extern const char s_yes[] __asm__("s_09929624");
extern const char s_no[] __asm__("s_09929628");
extern const char s_chunk[] __asm__("s_0992962c");

SotAcdSotChunkInfo::SotAcdSotChunkInfo()
{
    for (unsigned int i = 0; i < MaxChunks; i++) {
        m_chunks[i].m_isPending = 0;
        m_chunks[i].m_number = -1;
        m_chunks[i].m_cacheIndex = -1;
        m_chunks[i].m_distance = -1;
    }
    m_x = 0;
    m_y = 0;
}

unsigned int SotAcdSotChunkInfo::count() const
{
    for (int i = MaxChunks - 1; i >= 0; i--) {
        if (m_chunks[i].m_number != -1)
            return i + 1;
    }
    return 0;
}

int SotAcdSotChunkInfo::number(int index) const
{
    int number = -1;
    if (isInside(index))
        number = m_chunks[index].m_number;
    return number;
}

void SotAcdSotChunkInfo::trace() const
{
    sotTrace(&sotDebug, s_position, m_x, m_y);
    for (unsigned int i = 0; i < count(); i++)
        sotTrace(&sotDebug, s_chunk, i, m_chunks[i].m_number, m_chunks[i].m_isPending ? s_yes : s_no,
                 m_chunks[i].m_cacheIndex, m_chunks[i].m_distance);
}

int SotAcdSotChunkInfo::contains(int number) const
{
    int isFound = 0;
    int size = count();
    for (int i = 0; i < size; i++) {
        if (this->number(i) == number) {
            if (isUsed(i))
                isFound = 1;
            break;
        }
    }
    return isFound;
}
