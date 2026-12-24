#ifndef CHBDMSSQLCLIENT_H
#define CHBDMSSQLCLIENT_H

#include "CHBString.h"

#pragma interface

class CHBStringList;
class CHBVariant;

class CHBVariantList {
public:
    ~CHBVariantList();

private:
    void *m_data[2];
};

class CHBVariantListBuilder {
public:
    CHBVariantListBuilder(int capacity, int increment);
    ~CHBVariantListBuilder();
    CHBVariantListBuilder &add(const CHBVariant &value) __asm__("FUN_0833243c");
    CHBVariantList list() const __asm__("FUN_08334150");

private:
    void *m_data[4];
};

class CHBBlob {
public:
    CHBBlob();
    ~CHBBlob();
    unsigned size() const __asm__("FUN_0832c550");
    const char *data(unsigned offset, unsigned size) const __asm__("FUN_0832c590");

private:
    void *m_data;
};

class CHBBlobBuilder {
public:
    CHBBlobBuilder(unsigned capacity, int increment);
    ~CHBBlobBuilder();
    bool append(const char *data, unsigned size) __asm__("FUN_0832c4a0");
    CHBBlob blob() const __asm__("FUN_0832c3c8");

private:
    int m_0[2];
    void *m_data;
};

class CHBVariant {
public:
    CHBVariant();
    CHBVariant(const CHBVariantList &list);
    ~CHBVariant();
    void set(int value) __asm__("FUN_083294c0");
    void set(unsigned value) __asm__("FUN_083294e8");
    void set(long long value) __asm__("FUN_08329510");
    void set(unsigned long long value) __asm__("FUN_08329584");
    void set(const CHBString &value, int format) __asm__("FUN_0832966c");
    void set(const CHBBlob &value) __asm__("FUN_08329718");
    CHBVariant &operator=(const CHBVariant &value) __asm__("FUN_0832900c");
    CHBVariant &operator=(int value)
    {
        set(value);
        return *this;
    }
    CHBVariant &operator=(unsigned value)
    {
        set(value);
        return *this;
    }
    CHBVariant &operator=(long long value)
    {
        set(value);
        return *this;
    }
    CHBVariant &operator=(unsigned long long value)
    {
        set(value);
        return *this;
    }
    CHBVariant &operator=(const CHBBlob &value)
    {
        set(value);
        return *this;
    }
    CHBVariant &operator=(const CHBString &value)
    {
        set(value, 0);
        return *this;
    }
    int toInt() const __asm__("FUN_08329088");
    unsigned toUInt() const __asm__("FUN_083290aa");
    unsigned long long toUInt64() const __asm__("FUN_0832914c");
    long long toInt64() const __asm__("FUN_083290cc");
    bool toBlob(CHBBlob &blob) const __asm__("FUN_08329288");
    CHBString toPlainString() const __asm__("FUN_08329238");

private:
    char m_type;
    union {
        int m_int;
        void *m_object;
    };
};

class CHBDmsSqlView;

class CHBDmsResult {
public:
    int isOk() const { return m_code == 0; }

    int m_code;
};

class CHBSqlColumn {
public:
    CHBSqlColumn();
    const CHBString &name() const { return m_name; }

private:
    CHBString m_name;
    int m_4[3];
};

class CHBSqlRow {
public:
    CHBSqlRow();
    ~CHBSqlRow();
    CHBVariant value(int column) const __asm__("FUN_08f5b5a8");

private:
    int m_0;
    void *m_values[2];
};

class CHBSqlRowIndex {
public:
    CHBSqlRowIndex(int index) : m_index(index) {}
    CHBSqlRowIndex(const CHBSqlRowIndex &other) : m_index(other.m_index) {}
    int operator==(const CHBSqlRowIndex &other) const { return m_index == other.m_index; }
    int operator!=(const CHBSqlRowIndex &other) const { return (m_index ^ other.m_index) != 0; }

private:
    int m_index;
};

class CHBSqlColumns {
public:
    virtual int count() const;
    virtual CHBSqlRowIndex column(unsigned index, CHBSqlColumn *column) const;
};

class CHBDmsSqlView {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void release();
    virtual void v5();
    virtual void v6();
    virtual int state();
    virtual int status();
    virtual const CHBSqlColumns *columns();
    virtual void v10();
    virtual void v11();
    virtual CHBSqlRowIndex fetchRow(int index, CHBSqlRow *row);
};

class CHBDmsSqlTransaction {
public:
    virtual void t0();
    virtual void t1();
    virtual void t2();
    virtual void t3();
    virtual void release();
    virtual void t5();
    virtual void t6();
    virtual void addStatement(const CHBString &name, int kind, const CHBVariant *arguments);
    virtual void t8();
    virtual void t9();
    virtual void t10();
    virtual void t11();
    virtual void t12();
    virtual void t13();
    virtual void t14();
    virtual void t15();
    virtual void t16();
    virtual void t17();
    virtual void t18();
    virtual void t19();
    virtual void t20();
    virtual void t21();
    virtual void execute();
    virtual void rollback();
};

class CHBDmsSqlClientListener {
public:
    virtual ~CHBDmsSqlClientListener();
    virtual void l2();
    virtual void stateChanged();
    virtual void valuesChanged(CHBDmsSqlView *view);
    virtual void l5();
    virtual void l6();
    virtual void transactionResult(const CHBDmsResult &result, const CHBVariant &insertId);
    virtual void l8();
    virtual void l9();
    virtual void l10();
    virtual void l11();
    virtual void l12();
    virtual void l13();
};

class CHBDmsSqlClient {
public:
    virtual void c0();
    virtual void c1();
    virtual CHBDmsSqlView *createView(CHBDmsSqlClientListener *listener, const CHBString &query, int offset, int count,
                                      const CHBStringList *tables, int notify, const CHBVariant *arguments, int current);
    virtual int execute(CHBDmsSqlClientListener *listener, const CHBString &command, int a, int b, int c);
    virtual void c4();
    virtual void c5();
    virtual CHBDmsSqlTransaction *createTransaction(CHBDmsSqlClientListener *listener, int flags);
    virtual void c7();
    virtual void c8();
    virtual void c9();
    virtual void c10();
    virtual void disconnect(int a, int b);
    virtual int attach(CHBDmsSqlClientListener *listener, const CHBString &alias, const CHBString &path);
};

#endif
