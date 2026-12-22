/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN21CPersistencyCacheNodeC1Ev=0x08518f7c _ZN22CPersistencyCacheEntryC1EPKci=0x08518f10 _ZN22CPersistencyCacheEntryD1Ev=0x08518f3c _ZN25CPersistencyCacheIteratorC1Ev=0x08519000 _ZN25CPersistencyCacheIteratorC1EP21CPersistencyCacheNode=0x08518f94 strcmp=0x0804bcd4 */
#include "CPersistencyFileCache.h"

extern "C" int strcmp(const char *a, const char *b);
void operator delete(void *);
int findLowerBound(const CPersistencyCacheIterator *items, int count, const CPersistencyCacheIterator &key,
                   CPersistencyCacheIndexOrder order) __asm__("FUN_0851ba04");

inline int CPersistencyCacheEntry::isDifferent(const CPersistencyCacheEntry &entry) const
{
    return strcmp(m_name, entry.m_name) != 0;
}

inline int CPersistencyCacheList::isOther(const CPersistencyCacheIterator &it,
                                          const CPersistencyCacheEntry &entry) const
{
    return it != end() && (*it).isDifferent(entry);
}

inline int CPersistencyCacheList::isBefore(const CPersistencyCacheIterator &it, const CPersistencyCacheEntry &entry)
{
    if (it != end()) {
        const CPersistencyCacheEntry &other = *it;
        return m_order.compare(other, entry) < 0;
    }
    return 0;
}

inline int CPersistencyCacheList::isAfter(const CPersistencyCacheIterator &it, const CPersistencyCacheEntry &entry)
{
    int after = 0;
    if (it != end()) {
        const CPersistencyCacheEntry &other = *it;
        if (m_order.compare(entry, other) < 0)
            after = 1;
    }
    return after;
}

CPersistencyCacheNode *CPersistencyCacheList::erase(CPersistencyCacheNode *node)
{
    CPersistencyCacheNode *next = node->m_next;
    if (node != end()) {
        node->m_next->m_previous = node->m_previous;
        node->m_previous->m_next = node->m_next;
        operator delete(node);
        --m_count;
    }
    return next;
}

CPersistencyCacheIterator CPersistencyCacheList::find(const CPersistencyCacheEntry &entry) const
{
    CPersistencyCacheIterator it(m_end->m_next);
    while (isOther(it, entry))
        ++it;
    return it;
}

void CPersistencyCacheList::move(CPersistencyCacheIterator it, CPersistencyCacheIterator before)
{
    if (it != before) {
        it.m_node->m_next->m_previous = it.m_node->m_previous;
        it.m_node->m_previous->m_next = it.m_node->m_next;
        it.m_node->m_next = before.m_node;
        it.m_node->m_previous = before.m_node->m_previous;
        before.m_node->m_previous = it.m_node;
        it.m_node->m_previous->m_next = it.m_node;
    }
}

int CPersistencyCacheOrder::compare(const CPersistencyCacheEntry &a, const CPersistencyCacheEntry &b)
{
    int order = b.excess() - a.excess();
    if (order == 0)
        order = strcmp(b.m_name, a.m_name);
    return order;
}

CPersistencyCacheIterator CPersistencyCacheList::begin() const
{
    CPersistencyCacheIterator it(m_end->m_next);
    return it;
}

void CPersistencyCacheList::clear()
{
    CPersistencyCacheIterator it = begin();
    while (it != end()) {
        CPersistencyCacheNode *node = it.m_node;
        ++it;
        operator delete(node);
    }
    m_end->m_next = m_end;
    m_end->m_previous = m_end;
    m_count = 0;
    m_isSorted = 1;
    m_isCounted = 1;
}

CPersistencyCacheIterator CPersistencyCacheList::findPosition(CPersistencyCacheIterator it,
                                                              const CPersistencyCacheEntry &entry)
{
    if (m_isSorted == 1) {
        if (it != end()) {
            ++it;
            while (isBefore(it, entry))
                ++it;
        }
    }
    return it;
}

static inline CPersistencyCacheNode *advance(CPersistencyCacheNode *&node)
{
    CPersistencyCacheNode *next = node->m_next;
    node = next;
    return next;
}

int CPersistencyCacheList::count()
{
    if (!m_isCounted) {
        CPersistencyCacheNode *node = CPersistencyCacheIterator(m_end->m_next).m_node;
        m_count = 1;
        while (advance(node) != end())
            ++m_count;
        m_isCounted = 1;
    }
    return m_count;
}

const char *CPersistencyFileCache::nextOversized()
{
    const char *name = 0;
    if (m_entries.count()) {
        CPersistencyCacheEntry *entry = m_entries.begin().operator->();
        if (entry->excess())
            name = m_entries.begin()->m_name;
    }
    return name;
}

int CPersistencyFileCache::setSize(int index, int size)
{
    if (index >= m_count)
        return 0;
    CPersistencyCacheEntry *entry = at(index).operator->();
    int change = size - entry->m_size;
    entry->m_size = size;
    m_usedSize += change;
    return change;
}

void CPersistencyFileCache::update(int index, int size, int used)
{
    unsigned before = at(index)->excess();
    setSize(index, size);
    setUsed(index, used);
    unsigned after = at(index)->excess();
    if (before != after) {
        CPersistencyCacheIterator position;
        if (before < after)
            position = m_entries.findPositionFromStart(at(index), *at(index));
        else
            position = m_entries.findPosition(at(index), *at(index));
        m_entries.move(at(index), position);
    }
}

CPersistencyCacheIterator CPersistencyCacheList::insert(CPersistencyCacheIterator it,
                                                        const CPersistencyCacheEntry &entry)
{
    if (m_isSorted == 1) {
        if (m_order.compare(*it, entry) < 0) {
            m_isSorted = 0;
        } else {
            CPersistencyCacheIterator previous = it;
            --previous;
            if (begin() != previous) {
                if (m_order.compare(entry, *previous) < 0)
                    m_isSorted = 0;
            }
        }
    }
    insertBefore(it.m_node, entry);
    return CPersistencyCacheIterator(it.m_node->m_previous);
}

CPersistencyCacheIterator CPersistencyCacheList::insert(const CPersistencyCacheEntry &entry)
{
    if (!m_isSorted) {
        insertFirst(entry);
        return begin();
    }
    CPersistencyCacheIterator it = begin();
    while (isAfter(it, entry))
        ++it;
    insertBefore(it.m_node, entry);
    return CPersistencyCacheIterator(it.m_node->m_previous);
}

void CPersistencyCacheArray::remove(int first, int last)
{
    if (checkRange(first, last, 779)) {
        int to = first;
        for (int from = last + 1; from < m_count; ++from) {
            m_items[to++] = m_items[from];
        }
        m_count = m_count + (first - last) - 1;
    }
}

int findLowerBound(const CPersistencyCacheIterator *items, int count, const CPersistencyCacheIterator &key,
                   CPersistencyCacheIndexOrder order)
{
    int first = 0;
    while (count > 0) {
        int half = count / 2;
        int middle = half;
        if (order.compare(items[first + half], key) > 0) {
            ++middle;
            first += middle;
            middle = count - middle;
        }
        count = middle;
    }
    return first;
}

int CPersistencyFileCache::indexOf(const CPersistencyCacheIterator &it)
{
    int index = lowerBound(it);
    if (index >= m_count || m_order.compare((*this)[index], it) != 0)
        index = -1;
    return index;
}

int CPersistencyFileCache::indexOf(const char *name)
{
    CPersistencyCacheEntry entry(name, 0);
    CPersistencyCacheNode node;
    node.m_entry = entry;
    return indexOf(CPersistencyCacheIterator(&node));
}

int CPersistencyFileCache::sizeOf(const char *name)
{
    CPersistencyCacheEntry entry(name, 0);
    CPersistencyCacheNode node;
    node.m_entry = entry;
    int size = 0;
    int index = indexOf(CPersistencyCacheIterator(&node));
    if (index != -1)
        size = at(index)->m_size;
    return size;
}

void CPersistencyFileCache::remove(const char *name)
{
    CPersistencyCacheEntry entry(name, 0);
    CPersistencyCacheNode node;
    node.m_entry = entry;
    int index = indexOf(CPersistencyCacheIterator(&node));
    if (index != -1) {
        m_usedSize -= at(index)->m_size;
        m_entries.erase(at(index).m_node);
        CPersistencyCacheArray::remove(index, index);
    }
}
