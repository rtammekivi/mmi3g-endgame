#ifndef CHBVARIANT_H
#define CHBVARIANT_H

#pragma interface

#include "CDateTime.h"
#include "CHBBinaryData.h"
#include "CHBString.h"

class CHBDmsStreamable;
class CHBVariantList;
class CHBVariantMap;
class CHBVariantRowArray;
class CHBVariantTable;

enum {
    VARIANT_NONE = 0,
    VARIANT_BOOL = 1,
    VARIANT_CHAR = 2,
    VARIANT_INT = 3,
    VARIANT_UINT = 4,
    VARIANT_UINT64 = 5,
    VARIANT_INT64 = 6,
    VARIANT_FLOAT = 7,
    VARIANT_STRING = 8,
    VARIANT_BINARY = 9,
    VARIANT_TIME = 10,
    VARIANT_OBJECT = 11,
    VARIANT_LIST = 12,
    VARIANT_MAP = 13,
    VARIANT_TABLE = 14,
    VARIANT_SHARED_STRING = 17
};

struct CHBVariantBool {
    CHBVariantBool(int value) : m_value(value) {}
    CHBVariantBool(const CHBVariantBool &other);

    int m_value;
};

struct CHBSharedText {
    unsigned m_references;
    char *m_text;
};

struct CHBVariantValue {
    CHBVariantValue() { m_type = VARIANT_NONE; }
    explicit CHBVariantValue(int type) { m_type = type; }
    ~CHBVariantValue() {}
    void retain() __asm__("FUN_08328a90");
    void release() __asm__("FUN_08328b84");

    unsigned char m_type;
    union {
        int m_int;
        unsigned m_uint;
        float m_float;
        CHBBinaryBuffer *m_binary;
        CHBString *m_string;
        CHBSharedText *m_shared;
    };
};

class CHBVariant : public CHBVariantValue {
public:
    CHBVariant();
    CHBVariant(unsigned value);
    CHBVariant(long long value);
    CHBVariant(unsigned long long value);
    CHBVariant(const CHBString &text, int isShared);
    CHBVariant(const CHBBinaryData &data);
    CHBVariant(const CHBVariant &other);
    ~CHBVariant();
    const CHBVariantValue &value() const __asm__("FUN_08329454");
    void clear() __asm__("FUN_08328c8c");
    void assign(const CHBVariantValue &value) __asm__("FUN_08329880");

    int toChar() const __asm__("FUN_08329050");
    CHBVariantBool toBool() const __asm__("FUN_08329068");
    int toInt() const __asm__("FUN_08329088");
    unsigned toUInt() const __asm__("FUN_083290aa");
    CHBBinaryData toBinary() const __asm__("FUN_08329318");
    int toBinary(CHBBinaryData &data) const __asm__("FUN_08329288");
    float toFloat() const __asm__("FUN_083291cc");
    CHBString toString() const __asm__("FUN_08329238");
    CHBString toString(int isQuoted) const __asm__("FUN_08331ec4");
    CDateTime toTime() const __asm__("FUN_083291f0");
    CHBDmsStreamable *toObject() const __asm__("FUN_0832937c");
    CHBVariantList toList() const __asm__("FUN_08329394");
    CHBVariantMap toMap() const __asm__("FUN_083293d4");
    CHBVariantTable toTable() const __asm__("FUN_08329414");

    void setChar(int value) __asm__("FUN_08329464");
    void setBool(const CHBVariantBool &value) __asm__("FUN_08329494");
    void setInt(int value) __asm__("FUN_083294c0");
    void setUInt(unsigned value) __asm__("FUN_083294e8");
    void setUInt64(unsigned long long value) __asm__("FUN_08329510");
    void setInt64(long long value) __asm__("FUN_08329584");
    void setFloat(float value) __asm__("FUN_083295f8");
    void setTime(const CDateTime &time) __asm__("FUN_08329624");
    void setString(const CHBString &text, int isShared) __asm__("FUN_0832966c");
    void setBinary(const CHBBinaryData &data) __asm__("FUN_08329718");
    void setObject(CHBDmsStreamable *object) __asm__("FUN_08329760");
    void setList(const CHBVariantList &list) __asm__("FUN_083297a8");
    void setMap(const CHBVariantMap &map) __asm__("FUN_083297f0");
    void setTable(const CHBVariantTable &table) __asm__("FUN_08329838");

    int write(CHBDmsOutputStream &stream) const __asm__("FUN_08329b10");
    int read(CHBDmsInputStream &stream) __asm__("FUN_0832a234");
};

class CHBVariantRow {
public:
    CHBVariantRow();
    CHBVariantRow(const CHBVariantRow &row) : m_data(row.m_data) {}
    ~CHBVariantRow();
    void retain() __asm__("FUN_0831cec8");
    void release() __asm__("FUN_0831cea0");

private:
    void *m_data;
};

class CHBVariantList {
public:
    CHBVariantList();
    ~CHBVariantList();
    unsigned count() const __asm__("FUN_0831c510");
    CHBVariant at(unsigned index) const __asm__("FUN_0831a890");
    const CHBVariantRow &row() const __asm__("FUN_08328eec");
    int write(CHBDmsOutputStream &stream) const __asm__("FUN_08329e44");
    int read(CHBDmsInputStream &stream) __asm__("FUN_0832a680");

private:
    void *m_vtable;
    CHBVariantRow m_row;
};

class CHBVariantMap {
public:
    CHBVariantMap();
    CHBVariantMap(CHBVariantRowArray *data, int isRetained);
    ~CHBVariantMap();
    unsigned count() const __asm__("FUN_0831c4f0");
    CHBVariantList at(unsigned index) const __asm__("FUN_0831cf64");
    int write(CHBDmsOutputStream &stream) const __asm__("FUN_08329a74");
    int read(CHBDmsInputStream &stream) __asm__("FUN_0832a17c");

private:
    void *m_vtable;
    void *m_data;
};

class CHBVariantTable {
public:
    CHBVariantTable();
    ~CHBVariantTable();
    int write(CHBDmsOutputStream &stream) const __asm__("FUN_083298cc");
    int read(CHBDmsInputStream &stream) __asm__("FUN_083299bc");

private:
    void *m_vtable;
    void *m_data;
};

#endif
