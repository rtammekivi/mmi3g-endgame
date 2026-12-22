/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 strlen=0x0804cc08 __movstrSI12_i4=0x0804d180 memcpy=0x08049910 memset=0x0804b7cc _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 __sdivsi3_i4=0x08048e3c __udivsi3_i4=0x0804a33c __udivdi3_i4=0x0804c428 memmove=0x0804929c _ZN16CHBDmsStringListC1Ei=0x0806c468 _ZN16CHBDmsStringListC1Ev=0x080642b0 _ZN16CHBDmsStringListC1ERKS_=0x0806c508 _ZN16CHBDmsStringListD1Ev=0x0804d4b0 _ZN9CDmsWhereC1Ev=0x08328cc4 _ZN9CDmsWhereC1ERKS_=0x08328cd8 _ZN9CDmsWhereD1Ev=0x08305d40 _ZN9CDmsOrderC1Ev=0x0810f770 _ZN9CDmsOrderD1Ev=0x08111b6c _ZN10CDmsUpdateC1ERK9CHBStringRK9CDmsWhereiiS2_=0x08332d28 _ZN10CDmsUpdateD1Ev=0x08332d6c _ZN18CDmsMultiStatementC1Ev=0x08309adc _ZN18CDmsMultiStatementC1ERKS_=0x0830a830 _ZN18CDmsMultiStatementD1Ev=0x083079ac _ZN10CDmsSelectC1ERK9CHBStringRK16CHBDmsStringListiRK9CDmsWhereRK9CDmsOrderi=0x08318510 _ZN10CDmsSelectD1Ev=0x08318428 _ZN13CDmsStatementC1Ev=0x08309a08 _ZN13CDmsStatementC1ERKS_=0x08309d88 _ZN13CDmsStatementD1Ev=0x083078fc _ZN15CHBDmsTableListC1Ev=0x08307240 _ZN15CHBDmsTableListD1Ev=0x08307954 _ZN24CHBSqlJobExecuteExplicitC1EiiP14CHBSqlDatabaseiRKiRK9CHBString=0x0831de20 _ZN24CHBSqlJobExecuteExplicitC1EiiP14CHBSqlDatabaseRK18CDmsMultiStatementiRKiRK9CHBString=0x0831dea4 _ZN32CHBSqlJobExecuteMultiTransactionC1EiiP14CHBSqlDatabaseRK18CDmsMultiStatementRKiRK9CHBString=0x0831c530 _ZN19CHBSqlJobQueryMultiC1EiiP14CHBSqlDatabaseRK13CDmsStatementRKiRK9CHBString=0x0831b524 _ZN20CHBSqlJobCreateTableC1EiiP14CHBSqlDatabaseRK9CHBString13CDmsStatement=0x0831fb24 _ZN21CHBSqlJobNotifyTablesC1EiRK16CHBDmsStringListii=0x0831f674 _ZN22CHBSqlJobCloseDatabaseC1EiiP14CHBSqlDatabasei=0x083202d0 _ZN21CHBSqlJobOpenDatabaseC1EiiP14CHBSqlDatabasePK16CHBDmsCollations=0x083208b4 _ZN21CHBSqlJobAttachDetachC1EiiP14CHBSqlDatabaseRK9CHBStringS4_=0x083217a4 _ZN15CDmsOptionTableD1Ev=0x08327d48 _ZN14CHBDmsSqlBatchC1Ev=0x08309ba4 _ZN17CHBDmsTableChangeC1Ev=0x0832cfb4 _ZN17CHBDmsTableChangeC1ERKS_=0x0832cffc _ZN17CHBDmsTableChangeD1Ev=0x0832d01c _ZN18CHBDmsSourceChangeC1Ev=0x0832fff8 _ZN18CHBDmsSourceChangeC1ERKS_=0x08330040 _ZN18CHBDmsSourceChangeD1Ev=0x08330060 _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBDmsSqlServiceImpl.h"
#include "CHBDmsSqlServiceJobs.h"

extern const char emptyQuery[] __asm__("s_0948737c");
extern const char functionName[] __asm__("s_09487394");
extern const char functionText[] __asm__("s_094873a8");
extern const char closeName[] __asm__("s_09486ee8");
extern const char fileName[] __asm__("s_09486cc4");

void hbFatal(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

#define HB_FATAL(line, text)                                      \
    do {                                                          \
        hbFatal(line, fileName, CHBFormatString(text).c_str());   \
    } while (0)

void CHBDmsSqlServiceImpl::requestExecuteMulti(const CHBDmsMultiStatementInfo &info, const int &mode)
{
    CHBSqlResult result = state();
    if (result.m_code) {
        sendTransactionResult(result);
        return;
    }
    m_request = newRequest();
    CDmsMultiStatement statements = info.statements();
    CHBString query = statements[0].m_query;
    CHBDmsTableList tables;
    CHBDmsStringList columns(10);
    statements[0].m_where.columns(columns);
    if (!resolve(query, tables, columns)) {
        resumeRequest(m_request);
        sendTransactionResult(CHBSqlResult(SQL_UNKNOWN_DATABASE));
        return;
    }
    if (columns.count() == 0) {
        CDmsWhere none;
        statements[0].m_where = none;
    }
    if (tables.count() <= 0) {
        CHBString text;
        text.format(emptyQuery, query.c_str());
        reportError(CHBString(functionName), SQL_EMPTY_STATEMENT, text);
        HB_FATAL(876, functionText);
    }
    int next = 0;
    CHBString name = tables[next].m_query;
    m_id = DMS_EVENT_DATABASE_JOB;
    CHBString closing(closeName);
    int created = createDatabase(name);
    CHBString table;
    int isTable = createTable(name, table);
    int position = 0;
    if (created != -1) {
        if (created == 1) {
            setConfiguration(m_configuration, m_request);
        } else if (!m_isOpen) {
            resumeRequest(m_request);
            sendTransactionResult(result);
        } else if (tables.count() == 1) {
            resumeRequest(m_request);
            sendTransactionResult(result);
        }
        return;
    }
    if (isCommand(name, closing, position) == 1) {
        if (!closeDatabase(m_request)) {
            resumeRequest(m_request);
            CHBSqlResult error(SQL_NOTHING_PENDING);
            sendTransactionResult(error);
        }
        return;
    }
    if (isTable != -1) {
        CHBDmsStringList changed;
        CDmsStatement queries;
        for (int i = next; i < tables.count(); i++) {
            if (tables[i].m_isAttached == 1 && tables[i].m_database.length() && changed.indexOf(tables[i].m_database) < 0)
                changed.append(tables[i].m_database);
            if (tables[i].m_hasParameters == 1) {
                CHBDmsStringList values(6);
                statements[0].m_where.values(values);
                queries.add(tables[i].m_query, values, tables[i].m_ignoreErrors != 0);
            } else {
                queries.add(tables[i].m_query, tables[i].m_ignoreErrors != 0);
            }
        }
        CHBSqlJob *job = new CHBSqlJobCreateTable(m_request, m_id, m_database, table, queries);
        startJob(job);
        return;
    }
    if (m_isOpen && tables.count() > 0 && !m_isClosing) {
        CDmsMultiStatement expanded;
        CHBDmsStringList changed;
        for (int j = 0; j < tables.count(); j++) {
            if (tables[j].m_isAttached == 1 && tables[j].m_database.length() && changed.indexOf(tables[j].m_database) < 0)
                changed.append(tables[j].m_database);
            if (j == next) {
                CHBString alternative = statements[0].m_alternative;
                CHBDmsTableList alternatives;
                columns.clear();
                statements[0].m_where.columns(columns);
                if (!resolve(alternative, alternatives, columns)) {
                    resumeRequest(m_request);
                    sendTransactionResult(CHBSqlResult(SQL_UNKNOWN_DATABASE));
                    return;
                }
                if (columns.count() == 0) {
                    CDmsWhere none;
                    statements[0].m_where = none;
                }
                expanded.add(tables[0].m_query, statements[0].m_where, statements[0].m_returnsId,
                             tables[0].m_ignoreErrors != 0, alternatives[0].m_query);
            } else if (tables[j].m_hasParameters == 1) {
                expanded.add(tables[j].m_query, statements[0].m_where, tables[j].m_ignoreErrors != 0);
            } else {
                expanded.add(tables[j].m_query, tables[j].m_ignoreErrors != 0);
            }
        }
        if (expanded.count() > 0) {
            startJob(new CHBSqlJobExecuteMultiTransaction(m_request, m_id, m_database, expanded, mode, query));
            m_changedTables.insert(m_request, changed);
            m_jobs.insert(query, m_job);
        } else {
            resumeRequest(m_request);
            sendTransactionResult(CHBSqlResult(SQL_OK));
        }
    }
}
