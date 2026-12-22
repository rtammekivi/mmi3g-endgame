#ifndef CHBSQLMULTISTATEMENT_H
#define CHBSQLMULTISTATEMENT_H

#include "CHBSqlStatement.h"

enum { DMS_EVENT_INSERTED_IDS = 4721 };

enum {
    SQL_VALUE_NONE = 0,
    SQL_VALUE_INT = 3,
    SQL_VALUE_UINT = 4,
    SQL_VALUE_INT64 = 5,
    SQL_VALUE_UINT64 = 6,
    SQL_VALUE_BLOB = 9,
    SQL_VALUE_LIST = 12,
    SQL_VALUE_ROWS = 13
};

struct CHBSqlTextList {
    CHBSqlTextList(int capacity);
    ~CHBSqlTextList();
    CHBString &operator[](int index) __asm__("FUN_080643b4");
    void append(const CHBString &text) __asm__("FUN_08064d54");
    void reserve(int capacity) __asm__("FUN_0806c5c4");
    void clear() __asm__("FUN_0806e1c4");
    int capacity() const { return m_capacity; }

    int m_count;
    int m_capacity;
    int m_8[2];
};

struct CHBSqlRowIndexList {
    CHBSqlRowIndexList(int capacity);
    ~CHBSqlRowIndexList();
    int &operator[](int index) __asm__("FUN_08073230");
    void append(const int &value) __asm__("FUN_0806dfe8");
    void reserve(int capacity) __asm__("FUN_0806de0c");
    int count() const { return m_count; }

    int m_count;
    int m_4[3];
};

class CHBSqlRows {
public:
    ~CHBSqlRows();

private:
    int m_0[2];
};

CHBSqlRows rowsOf(const CHBSqlValue &value) __asm__("FUN_083293d4");
CHBSqlValueList at(const CHBSqlRows &rows, int index) __asm__("FUN_0831cf64");
unsigned count(const CHBSqlRows &rows) __asm__("FUN_0831c4f0");

struct CDmsUpdate {
    int m_returnsId;
    CHBString m_query;
    CHBString m_alternative;
    CHBSqlValue m_values;
    int m_ignoreErrors;
};

struct CDmsMultiStatement {
    CDmsMultiStatement(int capacity);
    CDmsMultiStatement(const CDmsMultiStatement &statement);
    ~CDmsMultiStatement();
    int count() const { return m_count; }
    CDmsUpdate &operator[](int index) __asm__("FUN_0830a744");

    int m_count;
    int m_4[8];
};

#endif
