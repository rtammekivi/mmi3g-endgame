/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 strlen=0x0804cc08 __movstrSI12_i4=0x0804d180 memcpy=0x08049910 memset=0x0804b7cc _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 __sdivsi3_i4=0x08048e3c __udivsi3_i4=0x0804a33c __udivdi3_i4=0x0804c428 memmove=0x0804929c _ZN16CHBDmsStringListC1Ei=0x0806c468 _ZN16CHBDmsStringListC1Ev=0x080642b0 _ZN16CHBDmsStringListC1ERKS_=0x0806c508 _ZN16CHBDmsStringListD1Ev=0x0804d4b0 _ZN9CDmsWhereC1Ev=0x08328cc4 _ZN9CDmsWhereC1ERKS_=0x08328cd8 _ZN9CDmsWhereD1Ev=0x08305d40 _ZN9CDmsOrderC1Ev=0x0810f770 _ZN9CDmsOrderD1Ev=0x08111b6c _ZN10CDmsUpdateC1ERK9CHBStringRK9CDmsWhereiiS2_=0x08332d28 _ZN10CDmsUpdateD1Ev=0x08332d6c _ZN18CDmsMultiStatementC1Ev=0x08309adc _ZN18CDmsMultiStatementC1ERKS_=0x0830a830 _ZN18CDmsMultiStatementD1Ev=0x083079ac _ZN10CDmsSelectC1ERK9CHBStringRK16CHBDmsStringListiRK9CDmsWhereRK9CDmsOrderi=0x08318510 _ZN10CDmsSelectD1Ev=0x08318428 _ZN13CDmsStatementC1Ev=0x08309a08 _ZN13CDmsStatementC1ERKS_=0x08309d88 _ZN13CDmsStatementD1Ev=0x083078fc _ZN15CHBDmsTableListC1Ev=0x08307240 _ZN15CHBDmsTableListD1Ev=0x08307954 _ZN24CHBSqlJobExecuteExplicitC1EiiP14CHBSqlDatabaseiRKiRK9CHBString=0x0831de20 _ZN24CHBSqlJobExecuteExplicitC1EiiP14CHBSqlDatabaseRK18CDmsMultiStatementiRKiRK9CHBString=0x0831dea4 _ZN31CHBSqlJobExecuteWithTransactionC1EiiP14CHBSqlDatabaseRK18CDmsMultiStatementRKiRK9CHBString=0x0831c530 */
#include "CHBDmsSqlServiceImpl.h"
#include "CHBSqlJobExecuteExplicit.h"

void CHBDmsSqlServiceImpl::executeInTransaction(const CHBDmsMultiStatementInfo &info, int id)
{
    CHBSqlResult result = state();
    if (result.m_code) {
        sendTransactionResult(result);
        return;
    }
    m_id = id;
    CDmsMultiStatement expanded;
    CDmsMultiStatement statements = info.statements();
    CHBString query;
    for (int i = 0; i < statements.count(); i++) {
        query = statements[i].m_query;
        CHBDmsTableList tables;
        CHBDmsStringList columns(10);
        statements[i].m_where.columns(columns);
        if (!resolve(query, tables, columns)) {
            resumeRequest(m_request);
            sendTransactionResult(CHBSqlResult(SQL_UNKNOWN_DATABASE));
            return;
        }
        if (columns.count() == 0) {
            CDmsWhere none;
            statements[i].m_where = none;
        }
        for (int j = 0; j < tables.count(); j++) {
            if (tables[j].m_isAttached == 1 && tables[j].m_database.length() && m_tables.indexOf(tables[j].m_database) < 0)
                m_tables.append(tables[j].m_database);
            if (j == 0) {
                CHBString alternative = statements[i].m_alternative;
                columns.clear();
                statements[i].m_where.columns(columns);
                CHBDmsTableList alternatives;
                if (!resolve(alternative, alternatives, columns)) {
                    resumeRequest(m_request);
                    sendTransactionResult(CHBSqlResult(SQL_UNKNOWN_DATABASE));
                    return;
                }
                if (columns.count() == 0) {
                    CDmsWhere none;
                    statements[i].m_where = none;
                }
                expanded.add(tables[0].m_query, statements[i].m_where, statements[i].m_returnsId,
                             tables[0].m_ignoreErrors != 0, alternatives[0].m_query);
            } else if (tables[j].m_hasParameters == 1) {
                expanded.add(tables[j].m_query, statements[0].m_where, tables[j].m_ignoreErrors != 0);
            } else {
                expanded.add(tables[j].m_query, tables[j].m_ignoreErrors != 0);
            }
        }
    }
    if (m_isOpen && !m_isClosing) {
        m_request = newRequest();
        startJob(new CHBSqlJobExecuteExplicit(m_request, m_id, m_database, expanded, TRANSACTION_EXECUTE, 1, query));
        m_jobs.insert(query, m_job);
    } else {
        result.set(SQL_DATABASE_NOT_OPEN);
        sendTransactionResult(result);
    }
}

void CHBDmsSqlServiceImpl::commitTransaction(const CHBDmsMultiStatementInfo &info, int id)
{
    CHBSqlResult result = state();
    if (result.m_code) {
        sendTransactionResult(result);
        return;
    }
    m_id = id;
    CDmsMultiStatement expanded;
    CDmsMultiStatement statements = info.statements();
    CHBString query;
    for (int i = 0; i < statements.count(); i++) {
        query = statements[i].m_query;
        CHBDmsTableList tables;
        CHBDmsStringList columns(10);
        statements[i].m_where.columns(columns);
        if (!resolve(query, tables, columns)) {
            resumeRequest(m_request);
            sendTransactionResult(CHBSqlResult(SQL_UNKNOWN_DATABASE));
            return;
        }
        if (columns.count() == 0) {
            CDmsWhere none;
            statements[i].m_where = none;
        }
        for (int j = 0; j < tables.count(); j++) {
            if (tables[j].m_isAttached == 1 && tables[j].m_database.length() && m_tables.indexOf(tables[j].m_database) < 0)
                m_tables.append(tables[j].m_database);
            if (j == 0) {
                CHBString alternative = statements[i].m_alternative;
                columns.clear();
                statements[i].m_where.columns(columns);
                CHBDmsTableList alternatives;
                if (!resolve(alternative, alternatives, columns)) {
                    resumeRequest(m_request);
                    sendTransactionResult(CHBSqlResult(SQL_UNKNOWN_DATABASE));
                    return;
                }
                if (columns.count() == 0) {
                    CDmsWhere none;
                    statements[i].m_where = none;
                }
                expanded.add(tables[0].m_query, statements[i].m_where, statements[i].m_returnsId,
                             tables[0].m_ignoreErrors != 0, alternatives[0].m_query);
            } else if (tables[j].m_hasParameters == 1) {
                expanded.add(tables[j].m_query, statements[0].m_where, tables[j].m_ignoreErrors != 0);
            } else {
                expanded.add(tables[j].m_query, tables[j].m_ignoreErrors != 0);
            }
        }
    }
    if (m_isOpen && !m_isClosing) {
        m_request = newRequest();
        startJob(new CHBSqlJobExecuteExplicit(m_request, m_id, m_database, expanded, TRANSACTION_COMMIT, 1, query));
        m_changedTables.insert(m_request, m_tables);
        m_tables.clear();
        m_jobs.insert(query, m_job);
    } else {
        result.set(SQL_DATABASE_NOT_OPEN);
        sendTransactionResult(result);
    }
}
