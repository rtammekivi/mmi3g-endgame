/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: atexit=0x0804bfac _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN18CHBDmsColumnSchemaC1Ev=0x08f5b138 _ZN10CHBVariantD1Ev=0x08305d40 _ZN9CHBDmsRowC1Ev=0x08f5b518 _ZN9CHBDmsRowD1Ev=0x08f5b550 */
#include "CHBString.h"

extern const char sourceFile[] __asm__("s_096808b0");
extern const char columnId[] __asm__("s_0968136c");
extern const char columnDescription[] __asm__("s_09681374");
extern const char columnVoiceTag[] __asm__("s_0968138c");
extern const char columnEntryType[] __asm__("s_09681398");
extern const char columnSortKey[] __asm__("s_09681660");
extern const char columnPhoneCount[] __asm__("s_09681668");
extern const char columnNavigable[] __asm__("s_09681674");
extern const char columnTopDestination[] __asm__("s_09681680");
extern const char columnPhoneType[] __asm__("s_096813a8");
extern const char columnPhoneNumber[] __asm__("s_096813b0");
void assertFailed(int line, const char *file) __asm__("FUN_08084cfc");

struct CHBDmsColumnSchema {
    CHBDmsColumnSchema();

    CHBString m_name;
    int m_type;
    int m_nullable;
    int m_12;
};

class CHBVariant {
public:
    ~CHBVariant();
    long long toInt64() const __asm__("FUN_083290cc");
    int toInt() const __asm__("FUN_08329088");
    CHBString toString() const __asm__("FUN_08329238");

private:
    int m_0[2];
};

class CHBDmsRow {
public:
    CHBDmsRow();
    ~CHBDmsRow();
    CHBVariant get(int column) const __asm__("FUN_08f5b5a8");

private:
    int m_0[3];
};

class CHBDmsResult {
public:
    CHBDmsResult() : m_code(0) {}
    CHBDmsResult(const CHBDmsResult &other) : m_code(other.m_code) {}
    int operator!=(const CHBDmsResult &other) const { return (m_code ^ other.m_code) != 0; }

private:
    int m_code;
};

class CHBDmsSqlViewSchema {
public:
    virtual unsigned columnCount();
    virtual CHBDmsResult column(unsigned index, CHBDmsColumnSchema &column);
};

class CAddressbookEntry {
public:
    void clear() __asm__("FUN_090730b8");
    void setId(const long long &id) __asm__("FUN_09073104");
    void setEntryType(const int &type) __asm__("FUN_0907312c");
    void setDescription(const CHBString &description) __asm__("FUN_09073140");
    void setVoiceTag(const int &voiceTag) __asm__("FUN_0907316a");
    void setPhoneNumber(const CHBString &number) __asm__("FUN_0907317c");
    void setPhoneType(const int &type) __asm__("FUN_09073194");
};

class CAddressbookEntrySummary {
public:
    void construct() __asm__("FUN_090731b8");
    void clear() __asm__("FUN_090732c0");
    void setId(const long long &id) __asm__("FUN_09073300");
    void setSortKey(const int &sortKey) __asm__("FUN_09073328");
    void setEntryType(const int &type) __asm__("FUN_0907334a");
    void setDescription(const CHBString &description) __asm__("FUN_0907336c");
    void setVoiceTag(const int &voiceTag) __asm__("FUN_09073396");
    void setPhoneCount(const int &phoneCount) __asm__("FUN_090733a8");
    void setNavigable(const int &navigable) __asm__("FUN_090733ca");
    void setTopDestination(const int &topDestination) __asm__("FUN_090733ec");
};

class CAddressbookEntrySummaryList {
public:
    void clear() __asm__("FUN_0887fc28");
    void append(const CAddressbookEntrySummary &entry) __asm__("FUN_0887fe10");
};

extern CAddressbookEntrySummary summaryEntry __asm__("d_09cff630");
extern char summaryEntryReady __asm__("d_09cff5f8");
void destroySummaryEntry() __asm__("FUN_0887d1b0");
extern "C" int atexit(void (*function)());

class CAddressbookQuery {
public:
    int readEntry(CAddressbookEntry &entry) __asm__("FUN_0887cd40");
    int readEntries(CAddressbookEntrySummaryList &entries) __asm__("FUN_0887fe2c");

private:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual int next();
    virtual CHBDmsSqlViewSchema *metaData();
    virtual void v10();
    virtual void v11();
    virtual CHBDmsResult getRow(int index, CHBDmsRow &row);
};

int CAddressbookQuery::readEntry(CAddressbookEntry &entry)
{
    CHBDmsRow row;
    CHBDmsColumnSchema schema;
    unsigned i;
    CHBDmsSqlViewSchema *meta;
    unsigned columns;
    int found = next();
    entry.clear();
    if (found) {
        meta = metaData();
        if (!meta) {
            assertFailed(1853, sourceFile);
            return found;
        }
        columns = meta->columnCount();
        getRow(0, row);
        for (i = 0; i < columns; i++) {
            if (CHBDmsResult() != meta->column(i, schema)) {
                assertFailed(1865, sourceFile);
                return found;
            }
            if (schema.m_name.end() != schema.m_name.find(CHBString(columnId))) {
                entry.setId(row.get(i).toInt64());
            } else if (schema.m_name.end() != schema.m_name.find(CHBString(columnDescription))) {
                entry.setDescription(row.get(i).toString());
            } else if (schema.m_name.end() != schema.m_name.find(CHBString(columnVoiceTag))) {
                entry.setVoiceTag(row.get(i).toInt());
            } else if (schema.m_name.end() != schema.m_name.find(CHBString(columnEntryType))) {
                entry.setEntryType(row.get(i).toInt());
            } else if (schema.m_name.end() != schema.m_name.find(CHBString(columnPhoneType))) {
                entry.setPhoneType(row.get(i).toInt());
            } else if (schema.m_name.end() != schema.m_name.find(CHBString(columnPhoneNumber))) {
                entry.setPhoneNumber(row.get(i).toString());
            }
        }
    }
    return found;
}

int CAddressbookQuery::readEntries(CAddressbookEntrySummaryList &entries)
{
    if (!summaryEntryReady) {
        summaryEntry.construct();
        summaryEntryReady = 1;
        atexit(destroySummaryEntry);
    }
    CHBDmsRow row;
    CHBDmsColumnSchema schema;
    unsigned index;
    unsigned i;
    CHBDmsSqlViewSchema *meta;
    unsigned columns;
    unsigned rows = next();
    meta = metaData();
    if (!meta) {
        assertFailed(1919, sourceFile);
        return rows;
    }
    columns = meta->columnCount();
    entries.clear();
    for (index = 0; index < rows; index++) {
        getRow(index, row);
        summaryEntry.clear();
        for (i = 0; i < columns; i++) {
            if (CHBDmsResult() != meta->column(i, schema)) {
                assertFailed(1937, sourceFile);
                return rows;
            }
            if (schema.m_name.end() != schema.m_name.find(CHBString(columnId))) {
                summaryEntry.setId(row.get(i).toInt64());
            } else if (schema.m_name.end() != schema.m_name.find(CHBString(columnDescription))) {
                summaryEntry.setDescription(row.get(i).toString());
            } else if (schema.m_name.end() != schema.m_name.find(CHBString(columnVoiceTag))) {
                summaryEntry.setVoiceTag(row.get(i).toInt());
            } else if (schema.m_name.end() != schema.m_name.find(CHBString(columnEntryType))) {
                summaryEntry.setEntryType(row.get(i).toInt());
            } else if (schema.m_name.end() != schema.m_name.find(CHBString(columnSortKey))) {
                summaryEntry.setSortKey(row.get(i).toInt() - 1);
            } else if (schema.m_name.end() != schema.m_name.find(CHBString(columnPhoneCount))) {
                summaryEntry.setPhoneCount(row.get(i).toInt());
            } else if (schema.m_name.end() != schema.m_name.find(CHBString(columnNavigable))) {
                summaryEntry.setNavigable(row.get(i).toInt());
            } else if (schema.m_name.end() != schema.m_name.find(CHBString(columnTopDestination))) {
                summaryEntry.setTopDestination(row.get(i).toInt());
            }
        }
        entries.append(summaryEntry);
    }
    return rows;
}
