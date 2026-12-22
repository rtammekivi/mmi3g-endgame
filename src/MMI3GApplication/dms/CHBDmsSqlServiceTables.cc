/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN10CDmsSelectC1ERK9CHBStringRK16CHBDmsStringListiRK9CDmsWhereRK9CDmsOrderi=0x08318510 _ZN10CDmsSelectD1Ev=0x08318428 _ZN13CDmsStatementC1Ev=0x08309a08 _ZN13CDmsStatementD1Ev=0x083078fc _ZN14CHBDmsJobEntryC1ERK9CHBStringRK11CHBDmsJobId=0x08309a98 _ZN14CHBDmsJobEntryD1Ev=0x08309ac4 _ZN15CHBDmsTableListC1Ev=0x08307240 _ZN15CHBDmsTableListD1Ev=0x08307954 _ZN16CHBDmsStringListC1Ev=0x080642b0 _ZN16CHBDmsStringListD1Ev=0x0804d4b0 _ZN19CHBSqlJobQueryMultiC1EiiP14CHBSqlDatabaseRK13CDmsStatementRKiRK9CHBString=0x0831b524 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CDmsOrderC1Ev=0x0810f770 _ZN9CDmsOrderD1Ev=0x08111b6c _ZN9CDmsWhereC1Ev=0x08328cc4 _ZN9CDmsWhereD1Ev=0x08305d40 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 */
/* asmtree-syms: */
#include "CHBDmsSqlServiceImpl.h"
#include "CHBDmsSqlServiceJobs.h"
#include "CHBTrace.h"

enum {
    DMS_EVENT_CLEAR_TABLE = 4714,
    DMS_EVENT_CREATE_TABLE = 4717
};

enum { SQL_CANCEL_FAILED = 70 };

extern const CHBTraceInfo tiReplaceMarks __asm__("d_09cd8b38");
extern const char mark[] __asm__("s_09487074");
extern const char tooManyStrings[] __asm__("s_09487078");
extern const char tooManyMarks[] __asm__("s_094870a0");
extern const char deleteCommand[] __asm__("s_094870fc");
extern const char createTableCommand[] __asm__("s_09487318");
extern const char openBracket[] __asm__("s_09487328");

int CHBDmsSqlServiceImpl::replaceMarks(CHBString &query, CHBDmsStringList &arguments) const
{
    CHBTrace trace(&tiReplaceMarks);
    CHBString text(query);
    for (int i = 0; i < arguments.count(); i++) {
        CHBStringIterator position = text.find(CHBString(mark));
        if (position != text.end()) {
            text.replace(position, 1, arguments[i]);
        } else {
            trace.info(tooManyMarks);
            return 0;
        }
    }
    CHBStringIterator position = text.find(CHBString(mark));
    if (position != text.end()) {
        trace.info(tooManyStrings);
        return 0;
    }
    arguments.clear();
    query = text;
    return 1;
}

int CHBDmsJobMap::indexOf(const CHBString &query) const
{
    return find(CHBDmsJobEntry(query, CHBDmsJobId()));
}

void CHBDmsSqlServiceImpl::cancelQuery(const CHBString &query)
{
    CHBSqlResult result = state();
    if (result.m_code) {
        ((CHBDmsAdministrationStub *)this)->sendCancelResult(CHBDmsStatus(result.m_code));
        return;
    }
    if (m_isOpen && !m_isClosing) {
        int index = m_jobs.indexOf(query);
        if (index != -1) {
            CHBDmsAdministrationStub *stub = this;
            m_shutdownRequest = stub->newRequest();
            CHBDmsJobId job = m_jobs.at(index);
            if (!m_worker->isDone(job)) {
                if (m_worker->cancel(job))
                    stub->sendCancelResult(CHBDmsStatus(SQL_OK));
                else
                    stub->sendCancelResult(CHBDmsStatus(SQL_CANCEL_FAILED));
            }
        } else {
            ((CHBDmsAdministrationStub *)this)->sendCancelResult(CHBDmsStatus(SQL_OK));
        }
    } else {
        ((CHBDmsAdministrationStub *)this)->sendCancelResult(CHBDmsStatus(SQL_DATABASE_NOT_OPEN));
    }
}

void CHBDmsSqlServiceImpl::clearTable(int request, const CHBString &table)
{
    CHBDmsStatus result = sourceState();
    if (!result.m_code && m_isOpen && !m_isClosing) {
        CHBString query(deleteCommand);
        query.append(table);
        m_id = DMS_EVENT_CLEAR_TABLE;
        CDmsStatement statement;
        CHBDmsStringList columns;
        statement.add(query, columns, 0);
        startJob(new CHBSqlJobQueryMulti(0, m_id, m_database, statement, 1, query));
        m_jobs.insert(query, m_job);
    }
}

void CHBDmsSqlServiceImpl::requestCreateTable(int request, const CHBString &table, const CHBString &text)
{
    CHBDmsStatus result = sourceState();
    if (result.m_code) {
        ((CHBDmsSourceStub *)this)->sendCreateTableResult(result);
        return;
    }
    if (!m_isOpen || m_isClosing)
        return;
    m_request = ((CHBDmsSourceStub *)this)->newRequest();
    CHBString query(text);
    m_id = DMS_EVENT_CREATE_TABLE;
    CDmsStatement statement;
    CHBDmsStringList columns;
    CDmsWhere where;
    CDmsOrder order;
    if (query.charAt(0) == '$') {
        CHBDmsTableList tables;
        CHBDmsStringList names;
        if (!resolve(query, tables, names))
            return;
        for (int i = 0; i < tables.count(); i++)
            statement.add(tables[i].m_query, columns, where, order, 1);
    } else {
        CHBString command(createTableCommand);
        command.append(table);
        CHBString bracket(openBracket);
        CHBStringIterator end = query.end();
        CHBStringIterator position = query.find(bracket);
        if (position != end)
            command.append(query.mid(position, query.length()));
        statement.add(command, columns, where, order, 1);
    }
    startJob(new CHBSqlJobQueryMulti(m_request, m_id, m_database, statement, 1, query));
    m_jobs.insert(query, m_job);
}
