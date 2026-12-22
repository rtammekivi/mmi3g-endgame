/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN18CHBDmsColumnSchemaC1Ev=0x08f5b138 */
#include "CHBString.h"

struct CHBDmsColumnSchema {
    CHBDmsColumnSchema();
    CHBDmsColumnSchema &operator=(const CHBDmsColumnSchema &other) __asm__("FUN_08f5b158");
    CHBString name;
    int type;
    int nullable;
    int m_12;
};

class CHBDmsColumnSchemaList {
public:
    const CHBDmsColumnSchema &operator[](int i) const __asm__("FUN_08f6100c");
    void clear() __asm__("FUN_08f61270");
    void append(const CHBDmsColumnSchema &column) __asm__("FUN_08f61414");

private:
    int m_0[7];
};

class CHBDmsResult {
public:
    CHBDmsResult() : m_code(0) {}
    CHBDmsResult(const CHBDmsResult &other) : m_code(other.m_code) {}

private:
    int m_code;
};

class CHBSqlStatementColumns {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned columnCount();
    virtual int columnType(unsigned index);
    virtual CHBString columnName(unsigned index);
};

class CHBDmsSqlViewSchema {
public:
    virtual unsigned columnCount() const;
    CHBDmsResult column(unsigned index, CHBDmsColumnSchema &column) const __asm__("FUN_08f61044");
    void read(CHBSqlStatementColumns &statement) __asm__("FUN_08f61430");

private:
    CHBDmsColumnSchemaList m_columns;
};

extern const char viewSchemaSource[] __asm__("s_09930748");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int hbDmsColumnType(int sqlType) __asm__("FUN_08332628");

CHBDmsResult CHBDmsSqlViewSchema::column(unsigned index, CHBDmsColumnSchema &column) const
{
    if (index >= columnCount())
        hbAssertFailed(67, viewSchemaSource);
    column = m_columns[index];
    return CHBDmsResult();
}

void CHBDmsSqlViewSchema::read(CHBSqlStatementColumns &statement)
{
    m_columns.clear();
    unsigned count = statement.columnCount();
    for (unsigned i = 0; i < count; i++) {
        CHBDmsColumnSchema column;
        column.name = statement.columnName(i);
        column.type = hbDmsColumnType(statement.columnType(i));
        column.nullable = 1;
        m_columns.append(column);
    }
}
