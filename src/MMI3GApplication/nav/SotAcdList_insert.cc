/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: strcmp=0x0804bcd4 */
#include "SotTrace.h"
#include "SotAcdList.h"

enum { MAX_DISTANCE = 20000000, NAME_SIZE = 10 };

extern const char s_noPosition[] __asm__("s_099288c4");

extern "C" int strcmp(const char *a, const char *b);
int copyText(char *to, const char *from, unsigned int size) __asm__("FUN_08edb6a0");

int SotAcdList::insert(const SotAcdPosition *const position, const char *name, int file, short heading, unsigned char info)
{
    SotAcdListEntry *last = 0;
    unsigned short previous = None;
    unsigned int direction = toAcdDirection(heading);
    if (!m_isPositionValid) {
        sotTrace(&sotError, s_noPosition);
        return 0;
    }
    int distance = m_position.distance(position);
    if (distance > MAX_DISTANCE)
        return 0;
    SotAcdListEntry *entry = first();
    while (entry && distance > entry->m_distance) {
        previous = m_current;
        last = entry;
        entry = next();
    }
    while (entry && distance == entry->m_distance) {
        if (entry->m_x == position->m_x && entry->m_y == position->m_y && entry->m_file == file
            && entry->m_info == info && entry->m_direction == direction && !strcmp(entry->m_name, name))
            return 0;
        previous = m_current;
        last = entry;
        entry = next();
    }
    unsigned short index;
    if (m_empty != None) {
        index = m_empty;
        m_empty = m_entries[index].m_next;
        if (m_empty != None)
            m_entries[m_empty].m_previous = None;
        m_count++;
    } else {
        if (m_entries[m_last].m_distance <= distance)
            return 0;
        index = m_last;
        m_last = m_entries[index].m_previous;
        if (m_last != None)
            m_entries[m_last].m_next = None;
    }
    if (!m_isSorting) {
        copyText(m_entries[index].m_name, name, NAME_SIZE);
        m_entries[index].m_file = file;
        m_entries[index].m_info = info;
        m_entries[index].m_direction = direction;
        m_entries[index].m_x = position->m_x;
        m_entries[index].m_y = position->m_y;
        m_entries[index].m_layer = position->m_layer;
    }
    m_entries[index].m_distance = distance;
    if (last)
        m_entries[index].m_next = last->m_next;
    else
        m_entries[index].m_next = m_first;
    if (m_entries[index].m_next == None)
        m_last = index;
    else
        m_entries[m_entries[index].m_next].m_previous = index;
    m_entries[index].m_previous = previous;
    if (m_entries[index].m_previous == None)
        m_first = index;
    else
        m_entries[m_entries[index].m_previous].m_next = index;
    return 1;
}
