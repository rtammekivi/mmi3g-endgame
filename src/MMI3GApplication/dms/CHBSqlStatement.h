#ifndef CHBSQLSTATEMENT_H
#define CHBSQLSTATEMENT_H

#include "CHBSqlDatabase.h"
#include "CHBSqlJob.h"
#include "CHBSqlRecordset.h"
#include "CHBSqlSerializedRecordset.h"

extern "C" unsigned strlen(const char *s);
extern const char *const sqlMarker __asm__("d_09489894");

class CHBSqlText {
public:
    CHBSqlText();
    ~CHBSqlText();
    const char *data(int offset, int size) const __asm__("FUN_0832c590");
    int size() const __asm__("FUN_0832c550");

private:
    void *m_p;
};

class CHBSqlValueList {
public:
    ~CHBSqlValueList();

    int m_0[2];
};

class CHBSqlValue {
public:
    CHBSqlValue(const CHBSqlValueList &list);
    ~CHBSqlValue();
    CHBSqlText toText() const __asm__("FUN_08329318");
    CHBSqlValueList toList() const __asm__("FUN_08329394");
    int toInt() const __asm__("FUN_08329088");
    unsigned toUInt() const __asm__("FUN_083290aa");
    long long toInt64() const __asm__("FUN_083290cc");
    CHBString toString(int escape) const __asm__("FUN_08331ec4");
    int type() const { return m_type; }

    unsigned char m_type;
    int m_value;
};

CHBSqlValue at(const CHBSqlValueList &list, int index) __asm__("FUN_0831a890");
unsigned count(const CHBSqlValueList &list) __asm__("FUN_0831c510");

struct CHBSqlIntList {
    CHBSqlIntList(int capacity);
    CHBSqlIntList(const CHBSqlIntList &list);
    ~CHBSqlIntList();
    int count() const { return m_count; }
    const int &operator[](int index) const __asm__("FUN_081c8ddc");
    void append(const int &value) __asm__("FUN_0806dfe8");

    int m_count;
    int m_4[3];
};

struct CHBSqlCommand {
    int m_returnsId;
    CHBString m_query;
    CHBSqlStringList m_texts;
    CHBSqlValue m_values;
    CHBSqlIntList m_kinds;
    int m_ignoreErrors;
};

struct CHBSqlCommandList {
    CHBSqlCommandList(const CHBSqlCommandList &list);
    ~CHBSqlCommandList();
    int count() const { return m_count; }
    CHBSqlCommand &operator[](int index) __asm__("FUN_0830a77c");

    int m_count;
    int m_4[15];
};

class CHBSqlStatement {
public:
    CHBSqlStatement(CHBSqlDatabase *database);
    CHBSqlStatement(sqlite3_stmt *statement, CHBSqlDatabase *database);
    ~CHBSqlStatement();
    bool finalize() __asm__("FUN_083239f0");
    bool bind(int index, int value) __asm__("FUN_08323d20");
    bool bind(int index, long long value) __asm__("FUN_08323d6c");
    bool bind(int index, const CHBString &value, int copy, int size) __asm__("FUN_08323e4c");
    bool bind(int index, const char *text, int copy, int size) __asm__("FUN_08323dc0");
    bool bindNull(int index) __asm__("FUN_08323cdc");
    bool bindBlob(int index, const void *data, int size, int copy) __asm__("FUN_08323e64");
    bool execute(int *changes) __asm__("FUN_08323b98");
    bool query(CHBSqlRecordset &recordset) __asm__("FUN_08323bf0");
    bool query(int &value) __asm__("FUN_08323c78");
    bool reset() __asm__("FUN_08323b7c");
    int columnCount() const __asm__("FUN_08323a68");
    int columnType(int column) const __asm__("FUN_08323a9c");
    CHBSqlStatement &operator=(CHBSqlStatement &statement) __asm__("FUN_08323a20");

private:
    sqlite3_stmt *m_statement;
    CHBSqlDatabase &m_database;
};

class CHBSqlShutdownEvent {
public:
    CHBSqlShutdownEvent(int client);
    virtual ~CHBSqlShutdownEvent();
    void send() __asm__("FUN_0831baf0");

private:
    int m_4[4];
};

enum { TRANSACTION_DEFERRED = 0, TRANSACTION_IMMEDIATE = 1, TRANSACTION_EXCLUSIVE = 2 };
enum { COMMIT_OK = 0, COMMIT_NOT_RESTARTED = 1, COMMIT_BUSY = 2, COMMIT_FAILED = 3 };

class CHBSqlTransaction {
public:
    CHBSqlTransaction(CHBSqlDatabase *database);
    ~CHBSqlTransaction();
    int begin(int mode) __asm__("FUN_08321e6c");
    int commit(int restart, int mode) __asm__("FUN_08321ee4");
    bool rollback() __asm__("FUN_08321e08");
    int isActive() const { return m_active; }

private:
    CHBSqlDatabase &m_database;
    int m_active;
};

#endif
