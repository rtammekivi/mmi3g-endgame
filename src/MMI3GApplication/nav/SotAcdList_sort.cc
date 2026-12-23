/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN10SotAcdLockC1EPx=0x08f43030 _ZN10SotAcdLockD1Ev=0x08f43048 strcmp=0x0804bcd4 */
#include "SotTrace.h"
#include "SotAcdList.h"
extern const char s_position[] __asm__("s_09928914");

extern "C" int strcmp(const char *a, const char *b);
int copyText(char *to, const char *from, unsigned int size) __asm__("FUN_08edb6a0");

void SotAcdList::sort()
{
    unsigned short count = m_count;
    if (!count)
        return;
    m_entries[m_last].m_next = m_empty;
    if (m_empty != None)
        m_entries[m_empty].m_previous = m_last;
    m_empty = m_first;
    m_first = None;
    m_last = None;
    m_count = 0;
    m_current = 0;
    m_isSorting = 1;
    for (unsigned short i = 0; i < count; i++) {
        SotAcdPosition position;
        position.m_x = m_entries[m_empty].m_x;
        position.m_y = m_entries[m_empty].m_y;
        position.m_flags = 0;
        position.m_layer = m_entries[m_empty].m_layer;
        insert(&position, m_entries[m_empty].m_name, m_entries[m_empty].m_file, m_entries[m_empty].m_direction, m_entries[m_empty].m_info);
    }
    m_isSorting = 0;
}

int SotAcdList::add(const SotAcdPosition *position, const char *name, int file, short heading, unsigned char info)
{
    SotAcdLock lock(&m_mutex);
    return insert(position, name, file, heading, info);
}

void SotAcdList::setPosition(const SotAcdPosition *position)
{
    SotAcdLock lock(&m_mutex);
    const int &lastY = m_position.m_y;
    int lastX = m_position.m_x;
    sotTrace(&sotDebug, s_position, position->m_x, position->m_y, lastX, lastY, m_position.distance(position),
             listDistance());
    (SotAcdPosition &)m_position = *position;
    m_isPositionValid = 1;
    sort();
}
