/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CGraIZVectorC1Ev=0x08f303e2 _Znaj=0x0807e760 memset=0x0804b7cc memcpy=0x08049910 */
#include "CGraIZLists.h"

extern "C" void *memset(void *s, int c, unsigned int n);
extern "C" void *memcpy(void *d, const void *s, unsigned int n);


CGraIZVector::CGraIZVector()
    : m_way(0), m_length(0), m_id(0), m_from(None), m_to(None), m_fromNext(None), m_toNext(None), m_flags(0), m_next(None)
{
}

int CGraIZVectorList::create()
{
    char *data = new char[m_capacity * (sizeof(CGraIZVector) + sizeof(short)) + m_buckets * sizeof(CGraIZVector *)];
    if (data) {
        m_items = (CGraIZVector *)data;
        data += m_capacity * sizeof(CGraIZVector);
        m_table = (CGraIZVector **)data;
        data += m_buckets * sizeof(CGraIZVector *);
        m_sent = (unsigned short *)data;
    }
    return data != 0;
}

void CGraIZVectorList::clear()
{
    m_count = 0;
    m_sentCount = 0;
    memset(m_table, 0, m_buckets * sizeof(CGraIZVector *));
}

CGraIZVector *CGraIZVectorList::find(unsigned int id) const
{
    CGraIZVector *vector = m_table[hash(id)];
    while (vector) {
        if (vector->m_id == id)
            break;
        vector = at(vector->m_next);
    }
    return vector;
}

CGraIZVector *CGraIZVectorList::findIndex(unsigned int id, int *index) const
{
    CGraIZVector *vector = m_table[hash(id)];
    while (vector) {
        if (vector->m_id == id)
            break;
        vector = at(vector->m_next);
    }
    *index = vector - m_items;
    return vector;
}

CGraIZVector *CGraIZVectorList::findNext(const CGraIZVector *vector) const
{
    CGraIZVector *next = (CGraIZVector *)vector;
    unsigned int id = next->m_id;
    next = nextOf(next);
    while (next) {
        if (next->m_id == id)
            break;
        next = nextOf(next);
    }
    return next;
}

extern bool sendAllVectors __asm__("d_0987496f");

static inline unsigned short sentEntry(unsigned int index, int isWhole)
{
    return isWhole ? index : index | 0x8000;
}

int CGraIZVectorList::add(const CGraIZVector *vector)
{
    unsigned int bucket = hash(vector->m_id);
    CGraIZVector *last = m_table[bucket];
    if (m_count >= m_capacity)
        return -1;
    if (flagsOf(vector->m_way, 0x8000000) || (sendAllVectors && !flagsOf(vector->m_way, 0x1c00))) {
        m_sent[m_sentCount++] = sentEntry(m_count, flagsOf(vector->m_way, 0x8000000));
    }
    memcpy(&m_items[m_count], vector, sizeof(*vector));
    m_items[m_count].m_next = CGraIZVector::None;
    if (last) {
        while (last->m_next != CGraIZVector::None)
            last = m_items + last->m_next;
        last->m_next = m_count;
    } else {
        m_table[bucket] = &m_items[m_count];
    }
    int index = m_count;
    m_count = index + 1;
    return index;
}
