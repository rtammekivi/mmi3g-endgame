/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN8CVariantD1Ev=0x08305d40 _ZN11CColumnInfoC1Ev=0x08f5b138 */
#include "CHBString.h"

extern const char addressbookFile[] __asm__("s_096808b0");
void hbAssert(int line, const char *file) __asm__("FUN_08084cfc");

class CVariant {
public:
    ~CVariant();
    unsigned toUInt() const __asm__("FUN_083290aa");
    unsigned long long toUInt64() const __asm__("FUN_083290cc");

private:
    char m_0[8];
};

class CMediaRow {
public:
    CMediaRow();
    ~CMediaRow();
    CVariant get(int column) const __asm__("FUN_08f5b5a8");

private:
    char m_0[12];
};

struct CQueryStatus {
    int m_code;
    CQueryStatus(int code) : m_code(code) {}
    ~CQueryStatus() {}
    int operator!=(const CQueryStatus &other) const { return differs(m_code, other.m_code); }

private:
    static int differs(int a, int b) { return (a ^ b) != 0; }
};

struct CColumnInfo {
    CColumnInfo();
    CHBString m_name;
    int m_type[3];
};

class CResultSetMetaData {
public:
    virtual unsigned count();
    virtual CQueryStatus column(unsigned index, CColumnInfo &info);
};

class CMediaResultSet {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual unsigned count();
    virtual CResultSetMetaData *metaData();
    virtual void v10();
    virtual void v11();
    virtual CQueryStatus row(unsigned index, CMediaRow &row);
};

class CUIntList {
public:
    void resize(int count, const unsigned &fill) __asm__("FUN_0814b1e0");
    void append(const unsigned &value) __asm__("FUN_0806bec8");
};

class CUInt64List {
public:
    void resize(int count, const unsigned long long &fill) __asm__("FUN_087d1cac");
    void append(const unsigned long long &value) __asm__("FUN_08789b58");
};

unsigned collectColumnValues(CMediaResultSet *rows, const CHBString &name, CUInt64List &values) __asm__("FUN_0887f428");
unsigned collectColumnValues(CMediaResultSet *rows, const CHBString &name, CUIntList &values) __asm__("FUN_0887f664");

unsigned collectColumnValues(CMediaResultSet *rows, const CHBString &name, CUInt64List &values)
{
    CMediaRow row;
    CColumnInfo info;
    unsigned rowCount = rows->count();
    CResultSetMetaData *meta = rows->metaData();
    if (meta == 0) {
        hbAssert(2046, addressbookFile);
        return rowCount;
    }
    unsigned columns = meta->count();
    values.resize(0, 0);
    for (unsigned i = 0; i < rowCount; i++) {
        rows->row(i, row);
        for (unsigned c = 0; c < columns; c++) {
            if (CQueryStatus(0) != meta->column(c, info)) {
                hbAssert(2062, addressbookFile);
                return rowCount;
            }
            if (info.m_name == name)
                values.append(row.get(c).toUInt64());
        }
    }
    return rowCount;
}

unsigned collectColumnValues(CMediaResultSet *rows, const CHBString &name, CUIntList &values)
{
    CMediaRow row;
    CColumnInfo info;
    unsigned rowCount = rows->count();
    CResultSetMetaData *meta = rows->metaData();
    if (meta == 0) {
        hbAssert(1999, addressbookFile);
        return rowCount;
    }
    unsigned columns = meta->count();
    values.resize(0, 0);
    for (unsigned i = 0; i < rowCount; i++) {
        rows->row(i, row);
        for (unsigned c = 0; c < columns; c++) {
            if (CQueryStatus(0) != meta->column(c, info)) {
                hbAssert(2015, addressbookFile);
                return rowCount;
            }
            if (info.m_name == name)
                values.append(row.get(c).toUInt());
        }
    }
    return rowCount;
}
