#ifndef CGMAPSTYLERESOURCEPARSER_H
#define CGMAPSTYLERESOURCEPARSER_H

#pragma interface

class CGMapStyleMutex {
public:
    CGMapStyleMutex(int isRecursive, int isShared) __asm__("FUN_080847d8");
    ~CGMapStyleMutex() __asm__("FUN_080847ec");

private:
    int m_count;
    unsigned m_owner;
};

int lockMutex(CGMapStyleMutex *mutex) __asm__("FUN_0804c770");
int unlockMutex(CGMapStyleMutex *mutex) __asm__("FUN_0804bd28");

class CGMapStyleLock {
public:
    CGMapStyleLock(CGMapStyleMutex *mutex) : m_mutex(mutex) { lockMutex(m_mutex); }
    ~CGMapStyleLock() { unlockMutex(m_mutex); }

private:
    CGMapStyleMutex *m_mutex;
};

struct SGMapStyleHeader {
    unsigned m_magic;
    unsigned m_size;
    unsigned m_groupCount;
    unsigned m_globals;
    unsigned m_version;
    unsigned m_groups[1];
};

struct SGMapStyleGroup {
    unsigned m_tableCount;
    unsigned m_table;
    unsigned m_tables[1];
};

struct SGMapStyleTable {
    int m_count;
    unsigned m_keys[1];
};

struct CGMapStyleResource {
    CGMapStyleResource() : m_data(0), m_type(-1) {}
    CGMapStyleResource(const void *data, int type) : m_data(data), m_type(type) {}

    const void *m_data;
    int m_type;
};

class CGMapStyleResourceParser {
public:
    CGMapStyleResourceParser(const SGMapStyleHeader *header);
    void select(int group, int variant);
    void find(unsigned key, CGMapStyleResource *resource);

private:
    const SGMapStyleGroup *findGroup(unsigned group) const __asm__("FUN_08d1d698");
    const SGMapStyleTable *findTable(const SGMapStyleGroup *group, unsigned variant) const
        __asm__("FUN_08d1d704");
    int findIndex(const SGMapStyleTable *table, unsigned key) const;
    void read(const SGMapStyleTable *table, unsigned index, CGMapStyleResource *resource) const;

    const SGMapStyleHeader *m_header;
    int m_group;
    int m_variant;
    const SGMapStyleGroup *m_groupData;
    const SGMapStyleTable *m_globalTable;
    const SGMapStyleTable *m_groupTable;
    const SGMapStyleTable *m_variantTable;
    CGMapStyleMutex m_mutex;
    unsigned m_version;
};

#endif
