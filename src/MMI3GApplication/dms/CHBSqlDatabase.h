#ifndef CHBSQLDATABASE_H
#define CHBSQLDATABASE_H

#pragma interface

#include "CHBList.h"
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
    SQL_CANCELED = 69,
    SQL_RESTORED = 73,
    SQL_REMOVED = 74,
    SQL_REMOVE_FAILED = 75
};

class CHBDmsStatus {
public:
    CHBDmsStatus(int code) : m_code(code) {}
    CHBDmsStatus(const CHBDmsStatus &status) : m_code(status.m_code) {}
    bool isOk() const { return m_code == SQL_OK; }
    void set(int code) { m_code = code; }

    int m_code;
};

class CHBSqlResult {
public:
    CHBSqlResult(int code);
    CHBSqlResult(long code);
    CHBSqlResult(const CHBSqlResult &result) : m_code(result.m_code) {}
    CHBSqlResult &operator=(const CHBSqlResult &result)
    {
        if (this != &result)
            m_code = result.m_code;
        return *this;
    }
    bool isOk() const { return m_code == SQL_OK; }
    int code() const { return m_code; }
    void set(int code) { m_code = code; }
    CHBDmsStatus status() const __asm__("FUN_0833260c");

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

struct CHBSqlSchemaEntry {
    CHBSqlSchemaEntry();
    ~CHBSqlSchemaEntry();

    CHBString m_name;
    CHBString m_table;
    CHBString m_sql;
};

struct CHBSqlSchemaTable {
    CHBSqlSchemaTable();
    CHBSqlSchemaTable(const CHBSqlSchemaTable &table);
    ~CHBSqlSchemaTable();
    void append(const CHBSqlSchemaEntry &entry) __asm__("FUN_08326b7c");
    int count() const { return m_count; }
    const CHBSqlSchemaEntry &operator[](int index) const __asm__("FUN_0830a300");

    int m_count;
    int m_4[5];
};

struct CHBSqlSchema {
    CHBSqlSchema();
    CHBSqlSchema(const CHBSqlSchema &schema);
    ~CHBSqlSchema();
    void clear() __asm__("FUN_0832440c");

    int m_version;
    CHBSqlSchemaTable m_tables[4];
};

struct CHBSqlMetadata {
    CHBSqlMetadata();
    CHBSqlMetadata(int pageSize, int pageCount, int freePages);

    int m_pageSize;
    int m_pageCount;
    int m_freePages;
};

struct sqlite3;
int hbTruncate(int file, int size) __asm__("FUN_08331a30");
int hbSeek(int file, int offset, int origin) __asm__("FUN_08331a44");
class CHBSqlDatabase;
class CHBSqlStatement;
class CHBSqlTransaction;

class CHBSqlSettings {
public:
    CHBSqlSettings();
    CHBSqlSettings(const CHBSqlSettings &settings);
    void setAutoVacuum(int autoVacuum) __asm__("FUN_083244ae");
    void setSynchronous(int synchronous) __asm__("FUN_083244ce");
    void setPageSize(int pageSize) __asm__("FUN_083244f0");
    void setCacheSize(int cacheSize) __asm__("FUN_08324564");
    void setIgnoreCase(int ignoreCase) __asm__("FUN_083245ac");
    int autoVacuum() const __asm__("FUN_083244be");
    int synchronous() const __asm__("FUN_083244de");
    int pageSize() const __asm__("FUN_08324554");
    int cacheSize() const __asm__("FUN_0832459c");
    int ignoreCase() const __asm__("FUN_083245bc");

private:
    int m_autoVacuum;
    int m_synchronous;
    int m_pageSize;
    int m_cacheSize;
    int m_ignoreCase;
};

class CHBSqlBusyHandler {
public:
    virtual int busy(int calls);
};

class CHBSqlFunctions {
public:
    virtual ~CHBSqlFunctions();
    virtual void registerAt(sqlite3 *handle);
};

class CHBSqlRecovery {
public:
    virtual ~CHBSqlRecovery();
    virtual void databaseRemoved(const CHBString &file, const CHBString &name);
};

class CHBSqlCollator {
public:
    virtual ~CHBSqlCollator();
    virtual void vf2_Collator();
    virtual void vf3_Collator();
    virtual void vf4_Collator();
    virtual void vf5_Collator();
    virtual void vf6_Collator();
    virtual void vf7_Collator();
    virtual void vf8_Collator();
    virtual void vf9_Collator();
    virtual int setLocale(const CHBString &locale, const CHBString &variant);
    virtual void setStrength(int strength);
};

enum {
    CHECK_FILE_NONE = 0,
    CHECK_FILE_BACKUP_DONE = 1,
    CHECK_FILE_BACKUP_STARTED = 2,
    CHECK_FILE_BACKUP_CHECK = 3,
    CHECK_FILE_RESTORE_CHECK = 4,
    CHECK_FILE_RESTORED = 5,
    CHECK_FILE_REMOVED = 6,
    CHECK_FILE_OPEN = 7,
    CHECK_FILE_CLOSED = 8
};

enum { SQL_EXPORT_SINGLE = 0, SQL_EXPORT_FIRST = 1, SQL_EXPORT_LAST = 2, SQL_EXPORT_CANCEL = 3, SQL_EXPORT_COMPLETE = 4 };

class CHBSqlDatabase {
public:
    CHBSqlDatabase(const char *file, const CHBString &name, const CHBSqlSettings &settings, CHBSqlFunctions *functions,
                   CHBSqlRecovery *recovery, int useBusyHandler, int makeBackup, CHBSqlBusyHandler *busyHandler);
    virtual ~CHBSqlDatabase();
    virtual CHBSqlResult checkFile(const char *file, CHBString &message);
    virtual CHBSqlResult checkIntegrity(CHBString &message);
    virtual CHBSqlResult open();
    virtual CHBSqlResult close();
    virtual bool isOpen() const;
    virtual bool executeDirect(const char *format, ...);
    virtual bool prepare(const char *sql, CHBSqlStatement &statement, int *empty);
    virtual int openHandle();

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
    bool insertRows(const char *insert, const CHBSqlStringList &rows, int &inserted, const char delimiter,
                    int updatesExisting, const char *update, int step) __asm__("FUN_0832639c");
    bool tableExists(const char *name, int *exists) __asm__("FUN_08324b6c");
    bool readVersion(int *version) __asm__("FUN_08326280");
    bool checkConnection(const CHBString &name) __asm__("FUN_08324d2c");
    bool createFunction(const char *name, void *context) __asm__("FUN_083249f8");
    long long lastInsertId() __asm__("FUN_08324b38");
    void setState(int state) __asm__("FUN_08324dcc");
    int state() const __asm__("FUN_08324dde");
    int openError() const { return m_openError; }
    bool attach(const char *file, const char *name) __asm__("FUN_08326924");
    bool detach(const char *name) __asm__("FUN_083269a0");
    static int handleBusy(void *context, int calls) __asm__("FUN_083245f0");

protected:
    bool configure() __asm__("FUN_08324c2c");
    int fileState(const CHBString &file) __asm__("FUN_08324f6c");
    int openCheckFile() __asm__("FUN_08324fc0");
    int checkFileState() __asm__("FUN_083252ec");
    int truncateCheckFile()
    {
        if (hbTruncate(m_checkHandle, 0) == -1)
            return 0;
        return hbSeek(m_checkHandle, 0, 0) != -1;
    }
    void writeCheckFile(unsigned char state, int rewind) __asm__("FUN_08325010");
    void closeCheckFile(unsigned char state) __asm__("FUN_08325070");
    void interrupt() __asm__("FUN_08324b08");
    void copyFile(const CHBString &target) __asm__("FUN_08325338");
    bool recover() __asm__("FUN_08325488");
    bool checkBackup(int *error) __asm__("FUN_08325718");
    bool restore(const CHBString &backup) __asm__("FUN_08325824");
    bool restore() __asm__("FUN_083258ec");
    void backup(const CHBString &file) __asm__("FUN_0832594c");
    void checkFiles() __asm__("FUN_083259dc");
    void removeDatabase() __asm__("FUN_083247c0");
    CHBString journalPath() const __asm__("FUN_08324728");
    CHBString backupPath() const __asm__("FUN_08324774");
    CHBString checkFilePath() const __asm__("FUN_083246dc");
    void readTables(CHBSqlStatement &statement, CHBSqlSchema &schema, const CHBString &name) __asm__("FUN_08326b98");
    bool readSchema(CHBSqlStatement &statement, CHBSqlSchema &schema, const CHBString &name) __asm__("FUN_08326e30");

    int m_inMemory;
    CHBString m_file;
    CHBString m_name;
    CHBSqlSettings m_settings;
    sqlite3 *m_handle;
    CHBSqlTransaction *m_transaction;
    CHBSqlFunctions *m_functions;
    CHBSqlRecovery *m_recovery;
    CHBSqlBusyHandler *m_busyHandler;
    int m_useBusyHandler;
    CHBList<CHBString> m_attached;
    int m_hasCollation;
    int m_state;
    int m_makeBackup;
    CHBString m_checkPath;
    int m_checkHandle;
    int m_openError;
    CHBSqlCollator *m_collation;
    int m_empty;
};

class CHBSqlMemoryDatabase : public CHBSqlDatabase {
public:
    CHBSqlMemoryDatabase(const CHBString &file, const CHBSqlSettings &settings, CHBSqlFunctions *functions,
                         int useBusyHandler, int makeBackup);
};

#endif
