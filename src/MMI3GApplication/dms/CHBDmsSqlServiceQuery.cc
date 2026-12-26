/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 strlen=0x0804cc08 __movstrSI12_i4=0x0804d180 memcpy=0x08049910 memset=0x0804b7cc _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 __sdivsi3_i4=0x08048e3c __udivsi3_i4=0x0804a33c __udivdi3_i4=0x0804c428 memmove=0x0804929c _ZN16CHBDmsStringListC1Ei=0x0806c468 _ZN16CHBDmsStringListC1Ev=0x080642b0 _ZN16CHBDmsStringListC1ERKS_=0x0806c508 _ZN16CHBDmsStringListD1Ev=0x0804d4b0 _ZN9CDmsWhereC1Ev=0x08328cc4 _ZN9CDmsWhereC1ERKS_=0x08328cd8 _ZN9CDmsWhereD1Ev=0x08305d40 _ZN9CDmsOrderC1Ev=0x0810f770 _ZN9CDmsOrderD1Ev=0x08111b6c _ZN10CDmsUpdateC1ERK9CHBStringRK9CDmsWhereiiS2_=0x08332d28 _ZN10CDmsUpdateD1Ev=0x08332d6c _ZN18CDmsMultiStatementC1Ev=0x08309adc _ZN18CDmsMultiStatementC1ERKS_=0x0830a830 _ZN18CDmsMultiStatementD1Ev=0x083079ac _ZN10CDmsSelectC1ERK9CHBStringRK16CHBDmsStringListiRK9CDmsWhereRK9CDmsOrderi=0x08318510 _ZN10CDmsSelectD1Ev=0x08318428 _ZN13CDmsStatementC1Ev=0x08309a08 _ZN13CDmsStatementC1ERKS_=0x08309d88 _ZN13CDmsStatementD1Ev=0x083078fc _ZN15CHBDmsTableListC1Ev=0x08307240 _ZN15CHBDmsTableListD1Ev=0x08307954 _ZN24CHBSqlJobExecuteExplicitC1EiiP14CHBSqlDatabaseiRKiRK9CHBString=0x0831de20 _ZN24CHBSqlJobExecuteExplicitC1EiiP14CHBSqlDatabaseRK18CDmsMultiStatementiRKiRK9CHBString=0x0831dea4 _ZN32CHBSqlJobExecuteMultiTransactionC1EiiP14CHBSqlDatabaseRK18CDmsMultiStatementRKiRK9CHBString=0x0831c530 _ZN19CHBSqlJobQueryMultiC1EiiP14CHBSqlDatabaseRK13CDmsStatementRKiRK9CHBString=0x0831b524 _ZN23CHBSqlJobQueryMultiNoTxC1EiiP14CHBSqlDatabaseRK13CDmsStatementRK9CHBString=0x0831a8d8 _ZN20CHBSqlJobCreateTableC1EiiP14CHBSqlDatabaseRK9CHBString13CDmsStatement=0x0831fb24 _ZN21CHBSqlJobNotifyTablesC1EiRK16CHBDmsStringListii=0x0831f674 _ZN22CHBSqlJobCloseDatabaseC1EiiP14CHBSqlDatabasei=0x083202d0 _ZN21CHBSqlJobOpenDatabaseC1EiiP14CHBSqlDatabasePK16CHBDmsCollations=0x083208b4 _ZN21CHBSqlJobAttachDetachC1EiiP14CHBSqlDatabaseRK9CHBStringS4_=0x083217a4 _ZN15CDmsOptionTableD1Ev=0x08327d48 _ZN14CHBDmsSqlBatchC1Ev=0x08309ba4 _ZN17CHBDmsTableChangeC1Ev=0x0832cfb4 _ZN17CHBDmsTableChangeC1ERKS_=0x0832cffc _ZN17CHBDmsTableChangeD1Ev=0x0832d01c _ZN18CHBDmsSourceChangeC1Ev=0x0832fff8 _ZN18CHBDmsSourceChangeC1ERKS_=0x08330040 _ZN18CHBDmsSourceChangeD1Ev=0x08330060 _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBDmsSqlServiceImpl.h"
#include "CHBDmsSqlServiceJobs.h"

class CHBSqlJobQueryMultiNoTx : public CHBSqlJob {
public:
    CHBSqlJobQueryMultiNoTx(int client, int id, CHBSqlDatabase *database, const CDmsStatement &queries, const CHBString &name);

private:
    int m_56[22];
};

void CHBDmsSqlServiceImpl::requestQuery(const CHBDmsStatementInfo &info, int id, int kind, const int &mode)
{
    CHBSqlResult result = state();
    if (result.m_code) {
        sendTransactionResult(result);
        return;
    }
    int isHandled = 0;
    m_request = newRequest();
    m_id = id;
    CDmsStatement statements = info.statement();
    CHBString query;
    CHBString name;
    m_openQueries = 0;
    m_queryTables.clear();
    m_queries.clear();
    m_queries.reserve(statements.count());
    for (int i = 0; i < statements.count(); i++) {
        CHBString file;
        CHBString alias;
        query = statements[i].m_query;
        CHBDmsTableList tables;
        CHBDmsStringList columns = statements[i].m_columns;
        if (!resolve(query, tables, columns)) {
            resumeRequest(m_request);
            sendTransactionResult(CHBSqlResult(SQL_UNKNOWN_DATABASE));
            return;
        }
        statements[i].m_columns = columns;
        for (int j = 0; j < tables.count(); j++) {
            m_openQueries++;
            name = tables[j].m_query;
            bool isOpened = isHandled || openDatabase(name);
            bool isTable = isOpened || openTable(name, tables, j, statements, i);
            bool isClosed = isTable || requestClose(name);
            isHandled = isClosed;
            __asm__("" : "+r"(isClosed));
            if (isAttach(name, file, alias)) {
                attach(file, alias);
                isHandled = 1;
                m_openQueries--;
            } else if (!isHandled) {
                appendQuery(name, tables, j, statements, i);
            }
        }
    }
    if (!isHandled) {
        if (m_queries.count() > 0) {
            startQueries(kind, mode, query);
        } else {
            resumeRequest(m_request);
            sendTransactionResult(CHBSqlResult(SQL_OK));
        }
    }
    if (m_openQueries) {
        resumeRequest(m_request);
        sendTransactionResult(CHBSqlResult(SQL_NO_TRANSACTION));
    }
}

void CHBDmsSqlServiceImpl::startQueries(int kind, const int &mode, const CHBString &query)
{
    if (!m_isOpen || m_isClosing)
        return;
    CHBSqlJob *job = 0;
    if (kind == 1)
        job = new CHBSqlJobQueryMulti(m_request, m_id, m_database, m_queries, mode, query);
    else if (kind == 2)
        job = new CHBSqlJobQueryMultiNoTx(m_request, m_id, m_database, m_queries, query);
    startJob(job);
    m_changedTables.insert(m_request, m_queryTables);
    m_jobs.insert(query, m_job);
}
