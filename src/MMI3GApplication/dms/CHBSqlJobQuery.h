#ifndef CHBSQLJOBQUERY_H
#define CHBSQLJOBQUERY_H

#include "CHBSqlStatement.h"

struct CHBSqlRowRange {
    int m_first;
    int m_count;
    int m_key;
};

class CHBSqlJobQuery : public CHBSqlJob {
public:
    CHBSqlJobQuery(int client, int id, CHBSqlDatabase *database, const CHBString &query,
                   const CHBSqlStringList &parameters, const CHBSqlRowRange &range);
    virtual ~CHBSqlJobQuery();
    virtual void abort();
    virtual int execute() __asm__("FUN_08318c8c");
    virtual void vf4_WorkerJob();
    virtual void handleRecordset(CHBSqlRecordset &recordset) __asm__("FUN_08318858");
    virtual void sendRows(const CHBSqlSerializedRecordset &rows, int position);
    virtual void sendError(const CHBSqlResult &result, const CHBString &message);

private:
    CHBString buildQuery() const __asm__("FUN_083189a4");

    CHBString m_query;
    CHBSqlStringList m_parameters;
    CHBSqlRowRange m_range;
    int m_empty;
};

#endif
