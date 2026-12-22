#ifndef CHBDMSSQLSERVICEJOBS_H
#define CHBDMSSQLSERVICEJOBS_H

#pragma interface

#include "CHBSqlJob.h"

class CDmsMultiStatement;
class CDmsStatement;
class CHBDmsStringList;
class CHBDmsCollations;

class CHBSqlJobExecuteMultiTransaction : public CHBSqlJob {
public:
    CHBSqlJobExecuteMultiTransaction(int client, int id, CHBSqlDatabase *database, const CDmsMultiStatement &statements,
                                     const int &mode, const CHBString &name);
    virtual ~CHBSqlJobExecuteMultiTransaction();

private:
    int m_56[22];
};

class CHBSqlJobQueryMulti : public CHBSqlJob {
public:
    CHBSqlJobQueryMulti(int client, int id, CHBSqlDatabase *database, const CDmsStatement &queries, const int &mode,
                        const CHBString &name);
    virtual ~CHBSqlJobQueryMulti();

private:
    int m_56[29];
};

class CHBSqlJobExportData : public CHBSqlJob {
public:
    CHBSqlJobExportData(int client, int id, CHBSqlDatabase *database, const CDmsStatement &queries,
                        const CHBString &file);
    virtual ~CHBSqlJobExportData();

private:
    int m_56[22];
};

class CHBSqlJobExecuteBatch : public CHBSqlJob {
public:
    CHBSqlJobExecuteBatch(int client, int id, CHBSqlDatabase *database, const CHBString &query,
                          const CHBDmsStringList &rows, int inserts, const CHBString &insert, int updates);
    virtual ~CHBSqlJobExecuteBatch();

private:
    int m_56[9];
};

class CHBSqlJobCreateTable : public CHBSqlJob {
public:
    CHBSqlJobCreateTable(int client, int id, CHBSqlDatabase *database, const CHBString &name, CDmsStatement queries);
    virtual ~CHBSqlJobCreateTable();

private:
    int m_56[19];
};

class CHBSqlJobNotifyTables : public CHBSqlJob {
public:
    CHBSqlJobNotifyTables(int client, const CHBDmsStringList &tables, int changes, int id);
    virtual ~CHBSqlJobNotifyTables();

private:
    int m_56[2];
};

class CHBSqlJobCloseDatabase : public CHBSqlJob {
public:
    CHBSqlJobCloseDatabase(int client, int id, CHBSqlDatabase *database, int isShutdown);
    virtual ~CHBSqlJobCloseDatabase();

private:
    int m_56;
};

class CHBSqlJobOpenDatabase : public CHBSqlJob {
public:
    CHBSqlJobOpenDatabase(int client, int id, CHBSqlDatabase *database, const CHBDmsCollations *collations);
    CHBSqlJobOpenDatabase(int client, int id, CHBSqlDatabase *database, int fileValid, const CHBString &connection,
                          int checked, const CHBDmsCollations *collations);
    virtual ~CHBSqlJobOpenDatabase();

private:
    int m_56[30];
};

class CHBSqlJobAttachDetach : public CHBSqlJob {
public:
    CHBSqlJobAttachDetach(int client, int id, CHBSqlDatabase *database, const CHBString &file, const CHBString &name);
    virtual ~CHBSqlJobAttachDetach();

private:
    int m_56[3];
};

class CHBSqlJobGetSchema : public CHBSqlJob {
public:
    CHBSqlJobGetSchema(int client, int id, CHBSqlDatabase *database);
    virtual ~CHBSqlJobGetSchema();
};

class CHBSqlJobGetMetadata : public CHBSqlJob {
public:
    CHBSqlJobGetMetadata(int client, int id, CHBSqlDatabase *database);
    virtual ~CHBSqlJobGetMetadata();
};

class CHBSqlJobBackup : public CHBSqlJob {
public:
    CHBSqlJobBackup(int client, int id, CHBSqlDatabase *database);
    virtual ~CHBSqlJobBackup();
    void cancel() __asm__("FUN_08321328");

private:
    int m_56[2];
};

class CHBDmsTraceOutput;
class CHBDmsProfileOutput;

class CHBSqlJobTrace : public CHBSqlJob {
public:
    CHBSqlJobTrace(CHBSqlDatabase *database, CHBDmsTraceOutput *trace, int isTrace);
    CHBSqlJobTrace(CHBSqlDatabase *database, CHBDmsProfileOutput *profile, int isTrace);
    CHBSqlJobTrace(CHBSqlDatabase *database, int isTrace);
    virtual ~CHBSqlJobTrace();

private:
    int m_56[3];
};

class CHBSqlJobChangeCollationSetting : public CHBSqlJob {
public:
    CHBSqlJobChangeCollationSetting(const int &client, CHBSqlDatabase *database, const CHBDmsCollations *collations,
                                    const CHBString &locale, const CHBString &variant);
    CHBSqlJobChangeCollationSetting(const int &client, CHBSqlDatabase *database, const CHBDmsCollations *collations,
                                    const int &keyLevel);
    virtual ~CHBSqlJobChangeCollationSetting();

private:
    int m_56[5];
};

#endif
