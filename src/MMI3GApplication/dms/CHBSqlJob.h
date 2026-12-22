#ifndef CHBSQLJOB_H
#define CHBSQLJOB_H

#pragma interface

#include "CHBString.h"

extern const CHBString sqlNoMessage __asm__("d_09a6b4c0");

enum {
    SQL_OK = 0,
    SQL_BUSY = 5,
    SQL_MISUSE = 21,
    SQL_DATABASE_NOT_OPEN = 50,
    SQL_ALREADY_OPEN = 51,
    SQL_NO_TRANSACTION = 54,
    SQL_ALREADY_ONGOING = 56,
    SQL_NO_COLLATION = 57,
    SQL_LOCALE_NOT_CHANGED = 58,
    SQL_EMPTY_STATEMENT = 59,
    SQL_FILE_ERROR = 60,
    SQL_CORRUPT = 61,
    SQL_IO_ERROR = 66,
    SQL_ABORTED = 67,
    SQL_SHUTDOWN = 68,
    SQL_CANCELED = 69
};

class CHBSqlResult {
public:
    CHBSqlResult(int code);
    CHBSqlResult(const CHBSqlResult &result) : m_code(result.m_code) {}
    CHBSqlResult &operator=(const CHBSqlResult &result)
    {
        if (this != &result)
            m_code = result.m_code;
        return *this;
    }
    bool isOk() const { return m_code == SQL_OK; }
    void set(int code) { m_code = code; }

    int m_code;
};

struct CHBSqlStringList {
    CHBSqlStringList(const CHBSqlStringList &list);
    ~CHBSqlStringList();
    int count() const { return m_count; }
    const CHBString &operator[](int index) const __asm__("FUN_0806c590");

    int m_count;
    int m_4[3];
};

struct CHBSqlSchemaTable {
    CHBSqlSchemaTable();
    CHBSqlSchemaTable(const CHBSqlSchemaTable &table);
    ~CHBSqlSchemaTable();

    int m_0[6];
};

struct CHBSqlSchema {
    CHBSqlSchema();
    CHBSqlSchema(const CHBSqlSchema &schema);
    ~CHBSqlSchema();

    int m_version;
    CHBSqlSchemaTable m_tables[4];
};

struct CHBSqlMetadata {
    CHBSqlMetadata();

    int m_pageCount;
    int m_pageSize;
    int m_freePages;
};

class CHBSqlStatement;

class CHBSqlDatabase {
public:
    virtual ~CHBSqlDatabase();
    virtual int vf2_Database();
    virtual int vf3_Database();
    virtual CHBSqlResult open();
    virtual CHBSqlResult close();
    virtual bool isOpen() const;
    virtual bool executeDirect(const char *sql);
    virtual bool prepare(const char *sql, CHBSqlStatement &statement, int *empty);

    int errorCode() const __asm__("FUN_083247f4");
    const char *errorMessage() const __asm__("FUN_08324834");
    CHBString path() const __asm__("FUN_083245cc");
    bool startTrace(void *context) __asm__("FUN_08324918");
    void stopTrace() __asm__("FUN_08324954");
    bool startProfile(void *context) __asm__("FUN_08324988");
    void stopProfile() __asm__("FUN_083249c4");
    bool hasCollation() const __asm__("FUN_08324d18");
    bool removeFile() __asm__("FUN_08324dbc");
    bool getSchema(CHBSqlSchema &schema) __asm__("FUN_08326f44");
    bool getMetadata(CHBSqlMetadata &metadata) __asm__("FUN_0832487c");
    bool executeFile(const char *file, const CHBSqlStringList &parameters, int &count, int delimiter, int prefixed,
                    const char *prefix, int flags) __asm__("FUN_0832639c");
    bool tableExists(const char *name, int *exists) __asm__("FUN_08324b6c");
    bool readVersion(int *version) __asm__("FUN_08326280");
    bool checkConnection(const CHBString &name) __asm__("FUN_08324d2c");
    bool createFunction(const char *name, void *context) __asm__("FUN_083249f8");
    long long lastInsertId() __asm__("FUN_08324b38");
    void setState(int state) __asm__("FUN_08324dcc");
    int openError() const { return m_openError; }
    bool attach(const char *file, const char *name) __asm__("FUN_08326924");
    bool detach(const char *name) __asm__("FUN_083269a0");

private:
    int m_4[23];
    int m_openError;
};

class CHBSqlJobEvent {
public:
    CHBSqlJobEvent(int client, int id, const CHBSqlResult &result, const CHBString &message);
    CHBSqlJobEvent(const CHBSqlJobEvent &event);
    virtual ~CHBSqlJobEvent();

private:
    int m_client;
    int m_id;
    CHBSqlResult m_result;
    CHBString m_message;
};

class CHBWorkerJob {
public:
    virtual ~CHBWorkerJob();
    virtual void abort();
    virtual int execute();
    virtual void vf4_WorkerJob();

private:
    int m_4[8];
};

class CHBSqlJob : public CHBWorkerJob {
public:
    CHBSqlJob(int client, int id, CHBSqlDatabase *database);
    virtual ~CHBSqlJob();
    virtual void abort();

protected:
    int m_client;
    int m_id;
    CHBSqlDatabase *m_database;
    int m_shutdown;
    CHBSqlResult m_result;
};

#endif
