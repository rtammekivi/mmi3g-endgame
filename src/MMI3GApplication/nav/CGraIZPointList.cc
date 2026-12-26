/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _Znaj=0x0807e760 memset=0x0804b7cc */
#include "CGraIZLists.h"

extern "C" void *memset(void *s, int c, unsigned int n);

int CGraIZPointList::create()
{
    char *data = new char[m_capacity * sizeof(CGraIZPoint) + m_buckets * sizeof(CGraIZPoint *) + m_linkCapacity * sizeof(short)];
    if (data) {
        m_items = (CGraIZPoint *)data;
        data += m_capacity * sizeof(CGraIZPoint);
        m_table = (CGraIZPoint **)data;
        data += m_buckets * sizeof(CGraIZPoint *);
        m_links = (unsigned short *)data;
    }
    return data != 0;
}

void CGraIZPointList::clear()
{
    m_count = 0;
    memset(m_table, 0, m_buckets * sizeof(CGraIZPoint *));
    memset(m_links, 0xffff, m_linkCapacity * sizeof(short));
    m_linkCount = 0;
    m_linksFree = m_linkCapacity;
}

CGraIZPoint *CGraIZPointList::allocate(unsigned int count)
{
    CGraIZPoint *point = 0;
    if (m_count < m_capacity && (count == 1 || count <= m_linksFree)) {
        point = m_items + m_count;
        point->m_next = CGraIZPoint::None;
        if (count != 1)
            point->m_vector = m_linkCount;
    }
    return point;
}

unsigned short CGraIZPointList::link(CGraIZPoint *point)
{
    unsigned int bucket = hash(point->m_x, point->m_y, point->m_layer);
    point->m_next = m_table[bucket] ? m_table[bucket] - m_items : -1;
    m_table[bucket] = point;
    m_count++;
    if (point->m_count != 1) {
        m_linkCount += point->m_count;
        m_linksFree -= point->m_count;
    }
    point = (CGraIZPoint *)((int)point - (int)m_items);
    point = (CGraIZPoint *)((int)point >> 4);
    return (int)point;
}

CGraIZPoint *CGraIZPointList::find(const SGraIZPointKey *key, unsigned int vector) const
{
    CGraIZPoint *found = m_table[hash(key->m_x, key->m_y, key->m_layer)];
    while (found) {
        if (key->m_x == found->m_x && key->m_y == found->m_y && key->m_layer == found->m_layer) {
            unsigned char i = 0;
            if (found->m_count == 1 && found->m_vector == vector)
                break;
            for (; i < found->m_count; i++)
                if (m_links[found->m_vector + i] == vector)
                    break;
            if (i < found->m_count)
                return found;
        }
        found = at(found->m_next);
    }
    return found;
}

CGraIZPoint *CGraIZPointList::find(const SGraIZPointKey *key) const
{
    CGraIZPoint *found = m_table[hash(key->m_x, key->m_y, key->m_layer)];
    while (found) {
        if (key->m_x == found->m_x && key->m_y == found->m_y && key->m_layer == found->m_layer)
            break;
        found = at(found->m_next);
    }
    return found;
}

CGraIZPoint *CGraIZPointList::next(const CGraIZPoint *point) const
{
    CGraIZPoint *next = (CGraIZPoint *)point;
    if (next)
        next = at(next->m_next);
    return next;
}
