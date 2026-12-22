#ifndef CQDBJOB_H
#define CQDBJOB_H

#pragma interface

#include "CHBTrace.h"
#include "CHBString.h"

class CMmeConfig {
public:
    const CHBString &qdbSection(int index) __asm__("FUN_083e7648");

    char m_0[32];
    CHBString m_deviceName;
    char m_36[8];
    CHBString m_qdbConfigFile;
    char m_48[16];
    CHBString m_icuDataFile;
};

class CGQdbApi {
public:
    CGQdbApi(const CHBString &path);
    virtual ~CGQdbApi();
    void setPath(const CHBString &path) __asm__("FUN_083e8694");
    const CHBString &path() const { return m_path; }
    int connect(int mode) __asm__("FUN_08f947d0");
    int disconnect() __asm__("FUN_08f94674");
    int backup(int scope) __asm__("FUN_08f9495c");
    int cancelBackup() __asm__("FUN_08f94a44");
    int collation(const char *data, int size, int reindex) __asm__("FUN_08f94b0c");
    int transaction(int operation, const char *name) __asm__("FUN_08f94c0c");
    int query(const char *sql, class CGQdbResult &result, int flags) __asm__("FUN_08f94cd8");
    CHBString errorMessage() __asm__("FUN_08f945f0");

private:
    CHBString m_path;
    CHBString m_dataSource;
    void *m_handle;
    int m_connected;
};

class CGQdbResult {
public:
    CGQdbResult();
    ~CGQdbResult();
    int columnIndex(const char *name) __asm__("FUN_08f94e2c");
    int rowCount() __asm__("FUN_08f94e90");
    int getInt64(int row, int column, unsigned long long *value) __asm__("FUN_08f94ea8");

private:
    void *m_vptr;
    void *m_result;
};

enum EDatabase {
    DATABASE_MME = 0,
    DATABASE_LIBRARY = 1,
    DATABASE_ALL = 4
};

class CHBJob {
public:
    CHBJob();
    virtual ~CHBJob();
    virtual void onCancel() __asm__("FUN_08c780e2");
    virtual int execute() = 0;
    virtual void vf4();
    void *operator new(unsigned size) throw() __asm__("FUN_0807e738");

protected:
    char m_4[16];
    int m_cancelled;
    char m_24[12];
};

class CQdbJob : public CHBJob {
public:
    CQdbJob(CMmeConfig *config, int session);
    virtual ~CQdbJob();
    CHBString databasePath(int database) __asm__("FUN_083eb1bc");

protected:
    CGQdbApi m_qdb;
    int m_session;
    CMmeConfig *m_config;
};

class CQdbJobSetLocale : public CQdbJob {
public:
    CQdbJobSetLocale(CMmeConfig *config, int session, const CHBString &locale, const CHBString &charset,
                     int collationLevel, int useICU);
    CQdbJobSetLocale(CMmeConfig *config, int session, int abort);
    virtual ~CQdbJobSetLocale();
    virtual void onCancel() __asm__("FUN_083e9d34");
    virtual int execute() __asm__("FUN_083ea43c");

private:
    bool isCancelled() const;
    void cancelReindex() __asm__("FUN_083e9d64");
    void setCollation() __asm__("FUN_083e9e50");
    void setLocale() __asm__("FUN_083ea0b8");
    void finish() __asm__("FUN_083ea3b8");

    static unsigned sLastId __asm__("d_09a37748");
    static unsigned sLastIdOnCancel __asm__("d_09a37744");
    static CQdbJobSetLocale *volatile sRunning __asm__("d_09a37740");

    unsigned m_id;
    int m_abort;
    int m_result;
    CHBString m_language;
    CHBString m_country;
    int m_collationLevel;
    int m_reindex;
};

class CQdbJobBackup : public CQdbJob {
public:
    CQdbJobBackup(CMmeConfig *config, int session, int database);
    CQdbJobBackup(CMmeConfig *config, int session, bool abort);
    virtual ~CQdbJobBackup();
    virtual void onCancel() __asm__("FUN_083ea970");
    virtual int execute() __asm__("FUN_083eae64");

private:
    int cancelBackup() __asm__("FUN_083eab34");
    int backup() __asm__("FUN_083eacb0");
    void finish() __asm__("FUN_083eaa84");

    static volatile unsigned sLastId __asm__("d_09a37750");
    static volatile unsigned sLastIdOnCancel __asm__("d_09a3774c");
    static CQdbJobBackup *sRunning __asm__("d_09a37754");

    unsigned m_id;
    int m_abort;
    int m_database;
    int m_result;
};

class CQdbJobDbVersion : public CQdbJob {
public:
    CQdbJobDbVersion(CMmeConfig *config, int session, int database);
    virtual ~CQdbJobDbVersion();
    virtual int execute() __asm__("FUN_083e8918");

private:
    void finish() __asm__("FUN_083e886c");

    int m_database;
    CHBString m_version;
};

class CQdbEvent {
public:
    CQdbEvent(int session) : m_session(session) {}
    CQdbEvent(const CQdbEvent &other);
    virtual ~CQdbEvent();

protected:
    int m_session;
};

class CQdbVersionEvent : public CQdbEvent {
public:
    CQdbVersionEvent(const CHBString &version, int session);
    virtual ~CQdbVersionEvent();
    void send() __asm__("FUN_083e884c");

private:
    CHBString m_version;
};

class CQdbBackupEvent : public CQdbEvent {
public:
    CQdbBackupEvent(int result, int session);
    virtual ~CQdbBackupEvent();
    void send() __asm__("FUN_083eaa64");

private:
    int m_result;
};

extern "C" unsigned addAtomic(volatile unsigned *value, unsigned count) __asm__("FUN_0804992c");
const char *databaseName(int database) __asm__("FUN_08f74ca4");
extern const CHBString emptyPath __asm__("d_09a6b4c0");

#endif
