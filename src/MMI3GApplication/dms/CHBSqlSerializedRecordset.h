#ifndef CHBSQLSERIALIZEDRECORDSET_H
#define CHBSQLSERIALIZEDRECORDSET_H

#pragma interface

#include "CHBSqlRecordset.h"

class CHBSqlCell {
public:
    CHBSqlCell(unsigned size);
    ~CHBSqlCell();
    int type() const { return m_type; }
    int toInt() const __asm__("FUN_0832234c");
    long long toInt64() const __asm__("FUN_083223c8");
    const char *toText() const __asm__("FUN_08322448");
    const void *toBlob(int *size) const __asm__("FUN_083224e8");

    int m_type;
    char *m_data;
    int m_size;
};

struct CHBSqlCells {
    CHBSqlCells() : m_cells(0) {}
    CHBSqlCells(const CHBSqlCells &cells) : m_data(cells.m_data), m_cells(0) {}

    CHBBinaryData m_data;
    CHBSqlCell **m_cells;
};

class CHBSqlSerializedRecordset {
public:
    CHBSqlSerializedRecordset();
    CHBSqlSerializedRecordset(const CHBSqlSerializedRecordset &recordset);
    CHBSqlSerializedRecordset(CHBSqlRecordset &recordset, int first, int last);
    virtual ~CHBSqlSerializedRecordset();
    CHBSqlSerializedRecordset &operator=(const CHBSqlSerializedRecordset &other) __asm__("FUN_08322bbc");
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

private:
    void freeCells() __asm__("FUN_0832206c");
    void allocateCells() __asm__("FUN_08322828");
    void serialize(CHBSqlRecordset &recordset, int first, int last) __asm__("FUN_08323024");

    unsigned m_rowCount;
    unsigned m_columnCount;
    unsigned m_row;
    CHBList<int> m_types;
    CHBList<CHBString> m_names;
    CHBList<unsigned> m_sizes;
    CHBSqlCells m_cells;
    CHBList<unsigned> m_offsets;
};

#endif
