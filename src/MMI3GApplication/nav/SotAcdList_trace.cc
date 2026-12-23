/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "SotTrace.h"
#include "SotAcdList.h"

extern const char s_size[] __asm__("s_09928964");
extern const char s_ends[] __asm__("s_0992898c");
extern const char s_entry[] __asm__("s_099289b8");
extern const char s_notSorted[] __asm__("s_09928a20");
extern const char s_inconsistent[] __asm__("s_09928a60");

static inline int isInside(const SotAcdListEntry *entry, unsigned short count)
{
    int hasEntry = entry != 0;
    int isValid = count < SotAcdList::MaxEntries;
    return hasEntry & isValid;
}

void SotAcdList::trace(int isVerbose) const
{
    unsigned short count;
    if (isVerbose) {
        sotTrace(&sotDebug, s_size, m_count, MaxEntries);
        sotTrace(&sotDebug, s_ends, m_first, m_last, m_empty);
    }
    const SotAcdListEntry *entry = m_first == None ? 0 : &m_entries[m_first];
    count = 0;
    while (isInside(entry, count)) {
        count++;
        if (isVerbose)
            sotTrace(&sotDebug, s_entry, count, entry->m_x, entry->m_y, entry->m_name, entry->m_distance, entry->m_file,
                     entry->m_info, entry->m_direction, entry->m_previous, entry->m_next);
        if (entry->m_distance < 0)
            sotTrace(&sotDebug, s_notSorted, count);
        entry = entry->m_next == None ? 0 : &m_entries[entry->m_next];
    }
    if (count != m_count)
        sotTrace(&sotError, s_inconsistent, count, m_count);
    entry = m_empty == None ? 0 : &m_entries[m_empty];
    count = 0;
    while (isInside(entry, count)) {
        count++;
        entry = entry->m_next == None ? 0 : &m_entries[entry->m_next];
    }
    if (count != MaxEntries - m_count)
        sotTrace(&sotError, s_inconsistent, count, MaxEntries - m_count);
}
