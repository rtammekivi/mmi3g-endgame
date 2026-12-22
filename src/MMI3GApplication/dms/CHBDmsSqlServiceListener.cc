/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN10CDmsSelectC1ERK9CHBStringRK16CHBDmsStringListiRK9CDmsWhereRK9CDmsOrderi=0x08318510 _ZN10CDmsSelectD1Ev=0x08318428 _ZN13CDmsStatementC1Ev=0x08309a08 _ZN13CDmsStatementD1Ev=0x083078fc _ZN15CHBDmsTableListC1Ev=0x08307240 _ZN15CHBDmsTableListD1Ev=0x08307954 _ZN16CHBDmsStringListC1Ev=0x080642b0 _ZN16CHBDmsStringListD1Ev=0x0804d4b0 _ZN19CHBSqlJobQueryMultiC1EiiP14CHBSqlDatabaseRK13CDmsStatementRKiRK9CHBString=0x0831b524 _ZN21CHBSqlJobNotifyTablesC1EiRK16CHBDmsStringListii=0x0831f674 _ZN9CDmsOrderC1Ev=0x0810f770 _ZN9CDmsOrderD1Ev=0x08111b6c _ZN9CDmsWhereC1Ev=0x08328cc4 _ZN9CDmsWhereD1Ev=0x08305d40 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 */
#include "CHBDmsSqlServiceImpl.h"
#include "CHBDmsSqlServiceJobs.h"

void CHBDmsSqlServiceImpl::registerListener(const CHBDmsSourceChange &change, int kind, const CHBString &query)
{
    CHBDmsStatus result = sourceState();
    if (!result.m_code && query.length()) {
        CHBDmsTableList tables;
        CHBString name = query;
        CHBDmsStringList columns;
        if (!resolve(name, tables, columns))
            return;
        m_id = DMS_EVENT_BATCH;
        if (m_isOpen && tables.count() > 0 && !m_isClosing) {
            CHBDmsStringList values;
            CDmsWhere where;
            CDmsOrder order;
            CDmsStatement queries;
            for (int i = 0; i < tables.count(); i++)
                queries.add(tables[i].m_query, values, where, order, tables[i].m_ignoreErrors != 0);
            startJob(new CHBSqlJobQueryMulti(0, m_id, m_database, queries, 1, name));
            m_jobs.insert(name, m_job);
        }
    }
    m_listeners.insert(m_nextListener, change);
    CHBDmsStringList none;
    startJob(new CHBSqlJobNotifyTables(m_nextListener, none, 0, m_id));
    m_nextListener++;
}
