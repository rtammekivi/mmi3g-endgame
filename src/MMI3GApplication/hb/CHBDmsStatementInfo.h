#ifndef CHBDMSSTATEMENTINFO_H
#define CHBDMSSTATEMENTINFO_H

#include "CHBString.h"

struct CDmsStringList {
    CDmsStringList();
    CDmsStringList(int capacity);
    CDmsStringList(const CDmsStringList &list);
    ~CDmsStringList();
    CDmsStringList &operator=(const CDmsStringList &list) __asm__("FUN_080b1208");
    void append(const CHBString &text) __asm__("FUN_08064d54");
    int indexOf(const CHBString &text) const __asm__("FUN_080af8b8");
    const CHBString &at(int index) const __asm__("FUN_0806c590");
    CHBString &operator[](int index) __asm__("FUN_080643b4");
    int count() const { return m_0[0]; }

    int m_0[4];
};

class CDmsCondition;

class CDmsWhere {
public:
    CDmsWhere();
#ifdef CDMSWHERE_MAP
    CDmsWhere(const CHBVariantMap &map);
#endif
    ~CDmsWhere();
    CDmsWhere &set(const CDmsCondition *condition) __asm__("FUN_0832900c");

private:
    int m_0[2];
};

class CDmsOrder {
public:
    CDmsOrder();
    ~CDmsOrder();

private:
    int m_0[4];
};

class CDmsSelectOptions {
public:
    void get(CDmsStringList &columns, CDmsWhere &where, CDmsOrder &order) const __asm__("FUN_08332488");
    void columns(CDmsStringList &columns) const __asm__("FUN_083321b4");
};

class CDmsSelect {
public:
    CDmsSelect();
    CDmsSelect(const CDmsSelect &select);
    CDmsSelect &operator=(const CDmsSelect &select) __asm__("FUN_083185d0");
    CDmsSelect(const CHBString &query, const CDmsStringList &columns, int c, const CDmsWhere &where,
               const CDmsOrder &order, int flags);
    ~CDmsSelect();
    unsigned flags() const { return m_0[0]; }
    const CHBString &query() const { return *(const CHBString *)&m_0[1]; }

private:
    int m_0[13];
};

class CDmsUpdate {
public:
    CDmsUpdate();
    CDmsUpdate(const CDmsUpdate &update);
    CDmsUpdate &operator=(const CDmsUpdate &update) __asm__("FUN_08332dec");
    CDmsUpdate(const CHBString &filter, const CDmsWhere &where, int a, int flags, const CHBString &extra);
    ~CDmsUpdate();

private:
    int m_0[6];
};

class CDmsStatement {
public:
    CDmsStatement();
    CDmsStatement(const CDmsStatement &statement);
    ~CDmsStatement();
    void set(const CDmsSelect &select) __asm__("FUN_0830b07c");
    CDmsSelect &operator[](int index) __asm__("FUN_0830a77c");
    int count() const { return m_0[0]; }

private:
    int m_0[16];
};

class CDmsMultiStatement {
public:
    CDmsMultiStatement();
    CDmsMultiStatement(const CDmsMultiStatement &statement);
    ~CDmsMultiStatement();
    void set(const CDmsUpdate &update) __asm__("FUN_0830b4b4");

private:
    int m_0[9];
};

extern "C" unsigned atomic_add_value(volatile unsigned *loc, unsigned incr) __asm__("FUN_0804992c");
extern "C" unsigned atomic_sub_value(volatile unsigned *loc, unsigned decr) __asm__("FUN_0804aac8");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void *operator new(unsigned size) throw();

template <class T> class CHBDmsShared {
public:
    CHBDmsShared(T *data);
    ~CHBDmsShared();
    void addRef();
    void release();

private:
    unsigned m_refs;
    T *m_data;
};

template <class T> class CHBDmsSharedPtr {
public:
    CHBDmsSharedPtr(T *data);
#ifdef CHBDMSSHAREDPTR_EXT
    ~CHBDmsSharedPtr();
    const T *get() const;
    T *data();
#endif
    CHBDmsSharedPtr &assign(const CHBDmsSharedPtr &other)
    {
        if (m_shared != other.m_shared) {
            if (m_shared)
                m_shared->release();
            m_shared = other.m_shared;
            if (m_shared)
                m_shared->addRef();
        }
        return *this;
    }

private:
    CHBDmsShared<T> *m_shared;
};

template <class T> CHBDmsShared<T>::CHBDmsShared(T *data) : m_refs(1), m_data(data)
{
}

template <class T> CHBDmsShared<T>::~CHBDmsShared()
{
    if (m_refs != 0)
        hbAssertFailed(177, T::sourceFile);
}

template <class T> void CHBDmsShared<T>::release()
{
    bool alive = atomic_sub_value(&m_refs, 1) != 1;
    if (!alive) {
        delete m_data;
        delete this;
    }
}

template <class T> CHBDmsSharedPtr<T>::CHBDmsSharedPtr(T *data) : m_shared(0)
{
    if (data)
        m_shared = new CHBDmsShared<T>(data);
}

struct CHBDmsStatementData {
    static const char sourceFile[] __asm__("s_094875fc");

    CHBDmsStatementData();
    CHBDmsStatementData(const CDmsStringList &tables);
    CHBDmsStatementData(const CDmsStringList &tables, CDmsStatement statement, int a, int b, int e, int flags);
#ifdef CHBDMSSHAREDPTR_EXT
    CHBDmsStatementData(const CHBDmsStatementData &data);
    void setFlags(int flags) __asm__("FUN_08315b50");
#endif
    ~CHBDmsStatementData();

    CDmsStatement m_statement;
    CDmsStringList m_tables;
    int m_a;
    int m_b;
    int m_e;
    int m_flags;
};

struct CHBDmsMultiStatementData {
    static const char sourceFile[] __asm__("s_094875dc");

    CHBDmsMultiStatementData();
    CHBDmsMultiStatementData(const CDmsStringList &tables);
    CHBDmsMultiStatementData(const CDmsStringList &tables, CDmsMultiStatement statement, int y, int z, int w);
    ~CHBDmsMultiStatementData();

    CDmsMultiStatement m_statement;
    CDmsStringList m_tables;
    int m_y;
    int m_z;
    int m_w;
};

class CHBDmsStatementInfo {
public:
    CHBDmsStatementInfo();
    CHBDmsStatementInfo(const CDmsStringList &tables);
    CHBDmsStatementInfo(const CDmsStringList &tables, CDmsStatement statement, int a, int b, int e, int flags);
    ~CHBDmsStatementInfo();
    CHBDmsStatementInfo &operator=(const CHBDmsStatementInfo &info) __asm__("FUN_08316610");
    CHBDmsStatementInfo &assign(const CHBDmsStatementInfo &info) __asm__("FUN_08316338");
    const CDmsStatement &statement() const __asm__("FUN_08315d58");
    const int &view() const __asm__("FUN_08315d78");
    int tableCount() const __asm__("FUN_08315d18");
    void setNotify(int notify) __asm__("FUN_0831637c");
    int firstRow() const __asm__("FUN_08315d38");
    int row() const __asm__("FUN_08315cf8");
    void setFirstRow(int row) __asm__("FUN_08316508");
    void setRowCount(int count) __asm__("FUN_08316484");
    void setRow(int row) __asm__("FUN_08316400");
    void addTables(const CDmsStringList &tables) __asm__("FUN_0831658c");
    void add(const CDmsSelect &select) __asm__("FUN_08316648");

private:
    CHBDmsSharedPtr<CHBDmsStatementData> m_data;
};

class CHBDmsMultiStatementInfo {
public:
    CHBDmsMultiStatementInfo();
    CHBDmsMultiStatementInfo(const CDmsStringList &tables);
    CHBDmsMultiStatementInfo(const CDmsStringList &tables, CDmsMultiStatement statement, int y, int z, int w);
    ~CHBDmsMultiStatementInfo();
    CHBDmsMultiStatementInfo &operator=(const CHBDmsMultiStatementInfo &info) __asm__("FUN_08315a20");
    CHBDmsMultiStatementInfo &assign(const CHBDmsMultiStatementInfo &info) __asm__("FUN_083159dc");
    void add(const CDmsUpdate &update) __asm__("FUN_08315a88");

private:
    CHBDmsSharedPtr<CHBDmsMultiStatementData> m_data;
};

#endif
