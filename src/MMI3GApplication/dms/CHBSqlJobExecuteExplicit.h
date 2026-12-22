#ifndef CHBSQLJOBEXECUTEEXPLICIT_H
#define CHBSQLJOBEXECUTEEXPLICIT_H

#pragma interface

#include "CHBSqlJob.h"

class CDmsMultiStatement;

enum {
    TRANSACTION_BEGIN = 0,
    TRANSACTION_COMMIT = 1,
    TRANSACTION_ROLLBACK = 2,
    TRANSACTION_EXECUTE = 3
};

class CHBSqlJobExecuteExplicit : public CHBSqlJob {
public:
    CHBSqlJobExecuteExplicit(int client, int id, CHBSqlDatabase *database, int action, const int &mode, const CHBString &name);
    CHBSqlJobExecuteExplicit(int client, int id, CHBSqlDatabase *database, const CDmsMultiStatement &statements, int action,
                             const int &mode, const CHBString &name);
    virtual ~CHBSqlJobExecuteExplicit();

private:
    int m_56[23];
};

#endif
