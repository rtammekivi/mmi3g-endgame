#ifndef CHBSQLRECORDSET_H
#define CHBSQLRECORDSET_H

#pragma interface

#include "CHBList.h"
#include "CHBString.h"
#include "CHBBinaryData.h"

struct sqlite3_stmt;
class CHBSqlStatement;

enum { SQL_CELL_INTEGER = 0, SQL_CELL_TEXT = 1, SQL_CELL_BLOB = 2, SQL_CELL_NULL = 3 };
enum { SQL_COLUMN_INTEGER = 0, SQL_COLUMN_CHAR = 1, SQL_COLUMN_TEXT = 2, SQL_COLUMN_UNKNOWN = 3 };


class CHBSqlRecordset {
public:
    CHBSqlRecordset();
    CHBSqlRecordset(CHBSqlStatement &statement, sqlite3_stmt **handle, int empty);
    virtual ~CHBSqlRecordset();
    virtual int isEmpty() const;
    virtual int count() const;
    virtual int columnType(int column) const;
    virtual CHBString columnName(int column) const;
    virtual bool next();
    virtual bool reset();
    virtual int valueType(int column) const;
    virtual bool isNull(int column) const;
    virtual int toInt(int column) const;
    virtual long long toInt64(int column) const;
    virtual const char *toText(int column) const;
    virtual CHBString toString(int column) const;
    virtual const void *toBlob(int column, int *size) const;
    CHBSqlRecordset &operator=(const CHBSqlRecordset &recordset) __asm__("FUN_083238ec");

private:
    CHBList<int> m_types;
    int m_empty;
    int m_first;
    sqlite3_stmt **m_statement;
};

#endif
