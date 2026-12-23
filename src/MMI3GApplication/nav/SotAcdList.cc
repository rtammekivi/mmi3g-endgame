/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc __movstrSI12_i4=0x0804d180 _ZN10SotAcdLockC1EPx=0x08f43030 _ZN10SotAcdLockD1Ev=0x08f43048 _ZN10SotAcdListC1Ei=0x08f43060 */
#include "SotTrace.h"
#include "SotAcdList.h"

extern const char s_save[] __asm__("s_099287bc");
extern const char s_needReload[] __asm__("s_099287f0");

unsigned char toAcdDirection(int heading)
{
    if (heading < 0)
        return 255;
    return (heading % 360) * 128 / 360;
}

SotAcdList::SotAcdList(int size)
    : m_entries(0), m_size(size), m_count(0), m_empty(0), m_first(None), m_last(None), m_current(None),
      m_isPositionValid(0), m_isSorting(0), m_mutex(0)
{
    m_position.clear();
    createMutex(&m_mutex);
}

void SotAcdList::clear()
{
    SotAcdLock lock(&m_mutex);
    memset(m_entries, 0, sizeof(SotAcdListEntry) * MaxEntries);
    for (unsigned int i = 0; i < MaxEntries; i++) {
        if (i > 0)
            m_entries[i].m_previous = i - 1;
        else
            m_entries[i].m_previous = None;
        if (i < MaxEntries - 1)
            m_entries[i].m_next = i + 1;
        else
            m_entries[i].m_next = None;
    }
    m_empty = 0;
    m_count = 0;
    m_first = None;
    m_last = None;
    m_current = None;
}

void SotAcdList::load(SotAcdListMemory *memory)
{
    m_entries = memory->m_entries;
    m_count = memory->m_count;
    m_empty = memory->m_empty;
    m_first = memory->m_first;
    m_last = memory->m_last;
    m_current = memory->m_current;
    (SotAcdPosition &)m_position = memory->m_position;
    m_isPositionValid = memory->m_isPositionValid;
    m_isSorting = memory->m_isSorting;
}

void SotAcdList::save(SotAcdListMemory *memory) const
{
    sotTrace(&sotDebug, s_save);
    memory->m_count = m_count;
    memory->m_empty = m_empty;
    memory->m_first = m_first;
    memory->m_last = m_last;
    memory->m_current = m_current;
    memory->m_position = m_position;
    memory->m_isPositionValid = m_isPositionValid;
    memory->m_isSorting = m_isSorting;
}

int SotAcdList::position(SotAcdPosition *position) const
{
    *position = m_position;
    return m_isPositionValid;
}

SotAcdListEntry *SotAcdList::first()
{
    if (!m_count)
        return 0;
    m_current = m_first;
    return &m_entries[m_current];
}

SotAcdListEntry *SotAcdList::next()
{
    if (!m_count || m_current == None)
        return 0;
    if (m_entries[m_current].m_next != None) {
        m_current = m_entries[m_current].m_next;
        if (m_current >= MaxEntries)
            return 0;
        return &m_entries[m_current];
    }
    m_current = None;
    return 0;
}

int SotAcdList::needsReload(const SotAcdPosition *position) const
{
    if (!m_count)
        return 2;
    int margin = AlarmMargin;
    int distance = m_position.distance(position);
    int limit = m_entries[m_last].m_distance - margin;
    if (distance > limit) {
        sotTrace(&sotDebug, s_needReload, limit, distance);
        return 2;
    }
    unsigned int length = listDistance();
    int alarm = length * 2 / 3;
    int longest = length - 7500;
    if (alarm <= longest)
        alarm = longest;
    return distance > alarm - margin;
}
