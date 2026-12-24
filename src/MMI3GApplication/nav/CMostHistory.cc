/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 memmove=0x0804929c */
#include "CMostScreens.h"

extern "C" {
void *memcpy(void *target, const void *source, unsigned size);
void *memmove(void *target, const void *source, unsigned size);
}

extern const char g_wrapped[] __asm__("s_09a1e720");
enum { HeadSize = 20, TailSize = 4 };

void CMostHistory::add(SMostPage *page)
{
    page->m_entry.m_size = page->m_entry.m_size + 3 & ~3;
    int size = page->m_entry.m_size + HeadSize;
    int fullSize = page->m_entry.m_size + HeadSize + TailSize;
    if (m_size + fullSize > m_capacity) {
        char *entries = m_entries;
        char *end = entries + m_capacity / 3;
        char *entry = entries;
        while (entry < end)
            entry += ((SMostHistoryEntry *)entry)->m_size + HeadSize + TailSize;
        m_size -= entry - entries;
        memmove(entries, entry, m_size);
        warnScreen(&g_screenWarning, g_wrapped);
        if (m_size + fullSize > m_capacity) {
            warnScreen(&g_screenFailure, g_screenFile, 223, 0);
            return;
        }
    }
    memcpy(m_entries + m_size, &page->m_entry, size);
    *(short *)(m_entries + m_size + size) = size;
    m_size += fullSize;
}
