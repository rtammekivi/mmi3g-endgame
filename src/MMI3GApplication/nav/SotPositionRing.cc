/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/nav */
#include "SotTrace.h"
#include "SotPositionQueue.h"

extern "C" void *memmove(void *target, const void *source, unsigned int size) __asm__("FUN_0804929c");

extern const char s_nullPointer[] __asm__("s_0992827c");

void SotPositionRing::removeFirst()
{
    if (isEmpty())
        return;
    if (m_count == 1) {
        m_count = 0;
        return;
    }
    SNavPosition *first = m_positions;
    if (!first) {
        sotTrace(&sotError, s_nullPointer, 131);
        return;
    }
    SNavPosition *second = first + 1;
    if (!second) {
        sotTrace(&sotError, s_nullPointer, 133);
        return;
    }
    memmove(first, second, --m_count * sizeof(SNavPosition));
}

static inline int isOutside(int index, int count)
{
    return index >= count || index < 0;
}

SNavPosition *SotPositionRing::at(int index)
{
    if (!m_count || isOutside(index, m_count))
        return 0;
    return m_positions + index;
}

SNavPosition *SotPositionRing::previous()
{
    if (!m_count || m_cursor >= m_count || m_cursor < 0)
        return 0;
    return m_positions + m_cursor--;
}
