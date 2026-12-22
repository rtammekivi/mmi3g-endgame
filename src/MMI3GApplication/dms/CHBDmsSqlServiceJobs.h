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

#endif
