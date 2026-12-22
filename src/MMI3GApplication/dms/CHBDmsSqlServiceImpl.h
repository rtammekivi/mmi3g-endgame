#ifndef CHBDMSSQLSERVICEIMPL_H
#define CHBDMSSQLSERVICEIMPL_H

#pragma interface

#include "CHBSqlDatabase.h"

void *operator new(unsigned size) throw();

enum {
    SQL_NOTHING_PENDING = 55,
    SQL_UNKNOWN_DATABASE = 71
};

enum {
    DMS_EVENT_DATABASE_JOB = 4711,
    DMS_EVENT_BATCH = 4714,
    DMS_EVENT_SHUTDOWN = 4722,
    DMS_EVENT_DIAGNOSIS = 4723
};

class CHBDmsStringList {
public:
    CHBDmsStringList();
    CHBDmsStringList(int capacity);
    CHBDmsStringList(const CHBDmsStringList &list);
    ~CHBDmsStringList();
    CHBDmsStringList &operator=(const CHBDmsStringList &list) __asm__("FUN_080b1208");
    int count() const { return m_count; }
    CHBString &operator[](int index) __asm__("FUN_080643b4");
    int indexOf(const CHBString &text) const __asm__("FUN_080af8b8");
    void append(const CHBString &text) __asm__("FUN_08064d54");
    void clear() __asm__("FUN_0806e1c4");

private:
    int m_count;
    int m_4[3];
};

class CDmsWhere {
public:
    CDmsWhere();
    CDmsWhere(const CDmsWhere &where);
    ~CDmsWhere();
    CDmsWhere &operator=(const CDmsWhere &where) __asm__("FUN_0832900c");
    void columns(CHBDmsStringList &columns) const __asm__("FUN_083321b4");
    void values(CHBDmsStringList &values) const __asm__("FUN_0833226c");

private:
    int m_0[2];
};

class CDmsOrder {
public:
    CDmsOrder();
    ~CDmsOrder();

private:
    int m_0[4];
};

class CDmsUpdate {
public:
    CDmsUpdate(const CHBString &query, const CDmsWhere &where, int returnsId, int ignoreErrors,
               const CHBString &alternative);
    ~CDmsUpdate();

    int m_returnsId;
    CHBString m_query;
    CHBString m_alternative;
    CDmsWhere m_where;
    int m_ignoreErrors;
};

class CDmsMultiStatement {
public:
    CDmsMultiStatement();
    CDmsMultiStatement(const CDmsMultiStatement &statements);
    ~CDmsMultiStatement();
    int count() const { return m_count; }
    CDmsUpdate &operator[](int index) __asm__("FUN_0830a744");
    void append(const CDmsUpdate &update) __asm__("FUN_0830b4b4");
    void add(const CHBString &query, const CDmsWhere &where, int returnsId, int ignoreErrors,
             const CHBString &alternative)
    {
        append(CDmsUpdate(query, where, returnsId, ignoreErrors, alternative));
    }
    void add(const CHBString &query, const CDmsWhere &where, int ignoreErrors)
    {
        append(CDmsUpdate(query, where, 0, ignoreErrors, CHBString()));
    }
    void add(const CHBString &query, int ignoreErrors)
    {
        append(CDmsUpdate(query, CDmsWhere(), 0, ignoreErrors, CHBString()));
    }

private:
    int m_count;
    int m_4[8];
};

class CDmsSelect {
public:
    CDmsSelect(const CHBString &query, const CHBDmsStringList &columns, int limit, const CDmsWhere &where,
               const CDmsOrder &order, int ignoreErrors);
    ~CDmsSelect();

    int m_flags;
    CHBString m_query;
    CHBDmsStringList m_columns;
    int m_24[7];
};

class CDmsStatement {
public:
    CDmsStatement();
    CDmsStatement(const CDmsStatement &statement);
    ~CDmsStatement();
    int count() const { return m_count; }
    CDmsSelect &operator[](int index) __asm__("FUN_0830a77c");
    void append(const CDmsSelect &select) __asm__("FUN_0830b07c");
    void clear() __asm__("FUN_08309f6c");
    void reserve(int capacity) __asm__("FUN_08309e1c");

private:
    int m_count;
    int m_4[15];
};

struct CHBDmsTable {
    CHBString m_query;
    CHBString m_database;
    int m_isAttached;
    int m_ignoreErrors;
    int m_hasParameters;
};

class CHBDmsTableList {
public:
    CHBDmsTableList();
    ~CHBDmsTableList();
    int count() const { return m_count; }
    CHBDmsTable &operator[](int index) __asm__("FUN_0830a2c8");

private:
    int m_count;
    int m_4[7];
};

class CHBDmsMultiStatementInfo {
public:
    const CDmsMultiStatement &statements() const __asm__("FUN_08315338");
};

struct CHBDmsJobId {
    int m_worker;
    int m_number;
};

class CHBDmsJobMap {
public:
    CHBDmsJobId &insert(const CHBString &query, const CHBDmsJobId &job) __asm__("FUN_0830fa04");

private:
    int m_0[4];
};

class CHBDmsTableMap {
public:
    CHBDmsStringList &insert(const int &request, const CHBDmsStringList &tables) __asm__("FUN_0830e948");

private:
    int m_0[10];
};

class CHBSqlDatabase;
class CHBSqlJob;
class CHBThread;
class CHBDmsSqlConfiguration;
class CHBDmsSqlBatch;

class CHBDmsSqlStub {
public:
    CHBDmsSqlStub();
    virtual ~CHBDmsSqlStub();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void sendTransactionResult(const CHBSqlResult &result, const int &transaction = 0, const int &changes = -1);
    int newRequest() __asm__("FUN_0806fb00");
    void resumeRequest(int request) __asm__("FUN_0806f7f0");

private:
    int m_4[29];
};

class CHBDmsSourceStub {
public:
    CHBDmsSourceStub();
    virtual ~CHBDmsSourceStub();

private:
    int m_4[29];
};

class CHBDmsAdministrationStub {
public:
    CHBDmsAdministrationStub();
    virtual ~CHBDmsAdministrationStub();

private:
    int m_4[28];
};

class CHBDmsSqlHandlers {
private:
    int m_356[76];
};

class CHBDmsSqlServiceImpl : public CHBDmsSqlStub,
                             public CHBDmsSourceStub,
                             public CHBDmsAdministrationStub,
                             public CHBDmsSqlHandlers {
public:
    void beginTransaction(const int &mode) __asm__("FUN_08311508");
    void rollbackTransaction() __asm__("FUN_08310d54");
    void executeInTransaction(const CHBDmsMultiStatementInfo &info, int id) __asm__("FUN_083106ec");
    void commitTransaction(const CHBDmsMultiStatementInfo &info, int id) __asm__("FUN_08310e7c");

private:
    CHBSqlResult state() const __asm__("FUN_083061dc");
    bool resolve(const CHBString &query, CHBDmsTableList &tables, const CHBDmsStringList &columns) __asm__("FUN_0830b6d4");
    void startJob(CHBSqlJob *job) __asm__("FUN_0830692c");

    CHBString m_databaseName;
    int m_664[6];
    int m_isShutdown;
    int m_isDiagnosis;
    int m_request;
    CHBThread *m_worker;
    CHBDmsSqlConfiguration *m_configuration;
    CHBSqlDatabase *m_database;
    int m_id;
    CHBDmsSqlBatch *m_batch;
    CHBDmsJobId m_job;
    int m_728[26];
    CHBDmsTableMap m_changedTables;
    int m_872[11];
    int m_isOpen;
    int m_isClosing;
    int m_924[2];
    CHBDmsStringList m_tables;
    int m_948[2];
    int m_shutdownResult;
    CHBString m_shutdownText;
    int m_shutdownJobs;
    int m_shutdownRequest;
    int m_openQueries;
    CDmsStatement m_queries;
    CHBDmsStringList m_queryTables;
    int m_1056;
    CHBDmsJobMap m_jobs;
};

#endif
