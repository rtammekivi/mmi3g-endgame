#ifndef CGVBOMANAGER_H
#define CGVBOMANAGER_H

#pragma interface

#include "CHBSortedList.h"

struct SGVBOEntry {
    SGVBOEntry();
    const unsigned &vbo() const { return m_vbo; }
    const int &offset() const { return m_offset; }
    const int &size() const { return m_size; }

    unsigned m_vbo;
    int m_offset;
    int m_size;
    SGVBOEntry *m_previous;
    SGVBOEntry *m_next;
    int m_isFree;
};

typedef CHBMapEntry<unsigned, SGVBOEntry *> CGVBOMapEntry;

class CGVBOMap : public CHBSortedList<CGVBOMapEntry, CHBCompareEntries<CGVBOMapEntry, CHBCompareKeys<unsigned> > > {
public:
    CGVBOMap();
    ~CGVBOMap();
    int indexOf(unsigned key) const { return find(hbMapEntry<unsigned, SGVBOEntry *>(key, 0)); }
    int add(const unsigned &key, SGVBOEntry *const &entry) { return insertSorted(hbMapEntry(key, entry)); }
};

typedef CHBList<SGVBOEntry *> CGVBOFreeList;

int roundUpToWord(int size) __asm__("FUN_093c33e2");

class CGVBOManager {
public:
    CGVBOManager(int cacheSize, int blockSize, int memoryLimit);
    virtual ~CGVBOManager();
    unsigned alloc(int size) __asm__("FUN_093c492c");
    void free(unsigned buffer) __asm__("FUN_093c4658");
    void bind(unsigned buffer) __asm__("FUN_093c43fc");
    void unbind() __asm__("FUN_093c3458");
    void load(int offset, int size, const void *data) __asm__("FUN_093c34a4");
    void clear() __asm__("FUN_093c4e50");

private:
    int getGroup(int size) const __asm__("FUN_093c3420");
    int getFreeId() const __asm__("FUN_093c3c6c");
    void addFreeBuffer(SGVBOEntry *entry) __asm__("FUN_093c4290");
    void removeFreeBuffer(SGVBOEntry *entry) __asm__("FUN_093c3b78");
    void dump() const __asm__("FUN_093c3934");

    SGVBOEntry m_none;
    SGVBOEntry *m_bound;
    CGVBOMap m_buffers;
    CHBList<CGVBOFreeList> m_free;
    CGVBOMap m_vbos;
    int m_cacheSize;
    int m_blockSize;
    int m_memory;
    int m_memoryLimit;
    unsigned m_defaultVbo;
};

#endif
