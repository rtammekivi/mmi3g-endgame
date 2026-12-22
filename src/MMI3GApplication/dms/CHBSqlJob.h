#ifndef CHBSQLJOB_H
#define CHBSQLJOB_H

#pragma interface

#include "CHBSqlDatabase.h"
#include "CHBString.h"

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
