#ifndef CPERSISTENCYFILECACHE_H
#define CPERSISTENCYFILECACHE_H

#pragma interface

class CPersistencyCacheEntry {
public:
    CPersistencyCacheEntry();
    CPersistencyCacheEntry(const char *name, int size);
    ~CPersistencyCacheEntry();
    CPersistencyCacheEntry &operator=(const CPersistencyCacheEntry &entry) __asm__("FUN_08518ec8");
    int excess() const { return m_size > m_used ? m_size - m_used : 0; }
    int isDifferent(const CPersistencyCacheEntry &entry) const;

    char *m_name;
    int m_size;
    int m_used;
};

class CPersistencyCacheNode {
public:
    CPersistencyCacheNode();

    CPersistencyCacheNode *m_next;
    CPersistencyCacheNode *m_previous;
    CPersistencyCacheEntry m_entry;
};

class CPersistencyCacheIterator {
public:
    CPersistencyCacheIterator();
    CPersistencyCacheIterator(CPersistencyCacheNode *node);
    CPersistencyCacheEntry &operator*() const __asm__("FUN_08519018");
    CPersistencyCacheEntry *operator->() const __asm__("FUN_0851902c");
    int operator!=(const CPersistencyCacheIterator &it) const { return m_node != it.m_node; }
    CPersistencyCacheIterator &operator++();
    CPersistencyCacheIterator &operator--();

    CPersistencyCacheNode *m_node;
};

inline CPersistencyCacheIterator &CPersistencyCacheIterator::operator++()
{
    m_node = m_node->m_next;
    return *this;
}

inline CPersistencyCacheIterator &CPersistencyCacheIterator::operator--()
{
    m_node = m_node->m_previous;
    return *this;
}

inline int operator!=(const CPersistencyCacheNode *node, const CPersistencyCacheIterator &it)
{
    return node != it.m_node;
}

class CPersistencyCacheOrder {
public:
    int compare(const CPersistencyCacheEntry &a, const CPersistencyCacheEntry &b) __asm__("FUN_0851917c");

private:
    int m_0[3];
};

class CPersistencyCacheList {
public:
    CPersistencyCacheIterator begin() const __asm__("FUN_085191bc");
    CPersistencyCacheIterator end() const { return CPersistencyCacheIterator(m_end); }
    CPersistencyCacheNode *erase(CPersistencyCacheNode *node) __asm__("FUN_08518fa8");
    CPersistencyCacheIterator find(const CPersistencyCacheEntry &entry) const __asm__("FUN_08519040");
    void move(CPersistencyCacheIterator it, CPersistencyCacheIterator before) __asm__("FUN_085190c0");
    void clear() __asm__("FUN_085191dc");
    CPersistencyCacheIterator findPositionFromStart(CPersistencyCacheIterator it, const CPersistencyCacheEntry &entry)
        __asm__("FUN_0851af98");
    CPersistencyCacheIterator findPosition(CPersistencyCacheIterator from, const CPersistencyCacheEntry &entry)
        __asm__("FUN_0851af0c");
    int count() __asm__("FUN_0851afd4");
    CPersistencyCacheIterator insert(CPersistencyCacheIterator it, const CPersistencyCacheEntry &entry)
        __asm__("FUN_0851c480");
    CPersistencyCacheIterator insert(const CPersistencyCacheEntry &entry) __asm__("FUN_0851c55c");
    void insertFirst(const CPersistencyCacheEntry &entry) __asm__("FUN_0851c52c");
    void insertBefore(CPersistencyCacheNode *node, const CPersistencyCacheEntry &entry) __asm__("FUN_0851aeb0");

private:
    int isAfter(const CPersistencyCacheIterator &it, const CPersistencyCacheEntry &entry);
    int isOther(const CPersistencyCacheIterator &it, const CPersistencyCacheEntry &entry) const;
    int isBefore(const CPersistencyCacheIterator &it, const CPersistencyCacheEntry &entry);

    CPersistencyCacheNode *m_end;
    int m_isSorted;
    CPersistencyCacheOrder m_order;
    int m_count;
    int m_isCounted;
};

class CPersistencyCacheIndexOrder {
public:
    int compare(CPersistencyCacheIterator a, CPersistencyCacheIterator b) __asm__("FUN_08519140");
};

class CPersistencyCacheArray {
public:
    void remove(int first, int last) __asm__("FUN_0851c6cc");
    CPersistencyCacheIterator &operator[](int index) __asm__("FUN_0851b13c");
    int checkRange(int first, int last, int line) const __asm__("FUN_08084924");

protected:
    int m_count;
    int m_capacity;
    CPersistencyCacheIterator *m_items;
    CPersistencyCacheIterator m_default;
    int m_16;
};

class CPersistencyFileCache : public CPersistencyCacheArray {
public:
    int usedSize() const { return m_usedSize; }
    const char *nextOversized() __asm__("FUN_0851b034");
    int setSize(int index, int size) __asm__("FUN_0851b4a0");
    void setUsed(int index, int used) __asm__("FUN_0851b50c");
    void update(int index, int size, int used) __asm__("FUN_0851b544");
    CPersistencyCacheIterator &at(int index) __asm__("FUN_0851b170");
    const char *name(int index) __asm__("FUN_0851b184");
    int lowerBound(const CPersistencyCacheIterator &it) __asm__("FUN_0851ba74");
    int indexOf(const CPersistencyCacheIterator &it) __asm__("FUN_0851baac");
    int indexOf(const char *name) __asm__("FUN_0851bb04");
    int sizeOf(const char *name) __asm__("FUN_0851c278");
    void remove(const char *name) __asm__("FUN_0851c72c");

private:
    CPersistencyCacheIndexOrder m_order;
    int m_usedSize;
    CPersistencyCacheList m_entries;
};

#endif
