#ifndef CHBSQLSTATEMENT_H
#define CHBSQLSTATEMENT_H

#include "CHBSqlJob.h"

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

class CHBSqlRecordset {
public:
    CHBSqlRecordset();
    virtual ~CHBSqlRecordset();
    virtual void vf2_Recordset();
    virtual int count();
    virtual void vf4_Recordset();
    virtual void vf5_Recordset();
    virtual bool next();
    virtual bool reset();
    virtual void vf8_Recordset();
    virtual void vf9_Recordset();
    virtual int toInt(int column);

private:
    int m_4[7];
};

class CHBSqlSerializedRecordset {
public:
    CHBSqlSerializedRecordset();
    CHBSqlSerializedRecordset(CHBSqlRecordset &recordset, int first, int last);
    virtual ~CHBSqlSerializedRecordset();

private:
    int m_4[21];
};

class CHBSqlStatement {
public:
    CHBSqlStatement(CHBSqlDatabase *database);
    ~CHBSqlStatement();
    bool finalize() __asm__("FUN_083239f0");
    bool bind(int index, int value) __asm__("FUN_08323d20");
    bool bind(int index, long long value) __asm__("FUN_08323d6c");
    bool bind(int index, const CHBString &value, int copy, int size) __asm__("FUN_08323e4c");
    bool bindBlob(int index, const void *data, int size, int copy) __asm__("FUN_08323e64");
    bool execute(int *changes) __asm__("FUN_08323b98");
    bool query(CHBSqlRecordset &recordset) __asm__("FUN_08323bf0");
    bool reset() __asm__("FUN_08323b7c");

private:
    void *m_statement;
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

class CHBSqlTransaction {
public:
    CHBSqlTransaction(CHBSqlDatabase *database);
    ~CHBSqlTransaction();
    bool begin(int mode) __asm__("FUN_08321e6c");
    int commit(int restart, int mode) __asm__("FUN_08321ee4");
    bool rollback() __asm__("FUN_08321e08");
    int isActive() const { return m_active; }

private:
    CHBSqlDatabase &m_database;
    int m_active;
};

#endif
