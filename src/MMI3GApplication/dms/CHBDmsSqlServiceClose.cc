/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 strlen=0x0804cc08 __movstrSI12_i4=0x0804d180 memcpy=0x08049910 memset=0x0804b7cc _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 __sdivsi3_i4=0x08048e3c __udivsi3_i4=0x0804a33c __udivdi3_i4=0x0804c428 memmove=0x0804929c _ZN16CHBDmsStringListC1Ei=0x0806c468 _ZN16CHBDmsStringListC1Ev=0x080642b0 _ZN16CHBDmsStringListC1ERKS_=0x0806c508 _ZN16CHBDmsStringListD1Ev=0x0804d4b0 _ZN9CDmsWhereC1Ev=0x08328cc4 _ZN9CDmsWhereC1ERKS_=0x08328cd8 _ZN9CDmsWhereD1Ev=0x08305d40 _ZN9CDmsOrderC1Ev=0x0810f770 _ZN9CDmsOrderD1Ev=0x08111b6c _ZN10CDmsUpdateC1ERK9CHBStringRK9CDmsWhereiiS2_=0x08332d28 _ZN10CDmsUpdateD1Ev=0x08332d6c _ZN18CDmsMultiStatementC1Ev=0x08309adc _ZN18CDmsMultiStatementC1ERKS_=0x0830a830 _ZN18CDmsMultiStatementD1Ev=0x083079ac _ZN10CDmsSelectC1ERK9CHBStringRK16CHBDmsStringListiRK9CDmsWhereRK9CDmsOrderi=0x08318510 _ZN10CDmsSelectD1Ev=0x08318428 _ZN13CDmsStatementC1Ev=0x08309a08 _ZN13CDmsStatementC1ERKS_=0x08309d88 _ZN13CDmsStatementD1Ev=0x083078fc _ZN15CHBDmsTableListC1Ev=0x08307240 _ZN15CHBDmsTableListD1Ev=0x08307954 _ZN24CHBSqlJobExecuteExplicitC1EiiP14CHBSqlDatabaseiRKiRK9CHBString=0x0831de20 _ZN24CHBSqlJobExecuteExplicitC1EiiP14CHBSqlDatabaseRK18CDmsMultiStatementiRKiRK9CHBString=0x0831dea4 _ZN32CHBSqlJobExecuteMultiTransactionC1EiiP14CHBSqlDatabaseRK18CDmsMultiStatementRKiRK9CHBString=0x0831c530 _ZN19CHBSqlJobQueryMultiC1EiiP14CHBSqlDatabaseRK13CDmsStatementRKiRK9CHBString=0x0831b524 _ZN20CHBSqlJobCreateTableC1EiiP14CHBSqlDatabaseRK9CHBString13CDmsStatement=0x0831fb24 _ZN21CHBSqlJobNotifyTablesC1EiRK16CHBDmsStringListii=0x0831f674 _ZN22CHBSqlJobCloseDatabaseC1EiiP14CHBSqlDatabasei=0x083202d0 _ZN21CHBSqlJobOpenDatabaseC1EiiP14CHBSqlDatabasePK16CHBDmsCollations=0x083208b4 _ZN21CHBSqlJobAttachDetachC1EiiP14CHBSqlDatabaseRK9CHBStringS4_=0x083217a4 _ZN15CDmsOptionTableD1Ev=0x08327d48 _ZN14CHBDmsSqlBatchC1Ev=0x08309ba4 _ZN17CHBDmsTableChangeC1Ev=0x0832cfb4 _ZN17CHBDmsTableChangeC1ERKS_=0x0832cffc _ZN17CHBDmsTableChangeD1Ev=0x0832d01c _ZN18CHBDmsSourceChangeC1Ev=0x0832fff8 _ZN18CHBDmsSourceChangeC1ERKS_=0x08330040 _ZN18CHBDmsSourceChangeD1Ev=0x08330060 _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBDmsSqlServiceImpl.h"
#include "CHBDmsSqlServiceJobs.h"

extern const char closeCommand[] __asm__("s_09486ee8");
extern const char maximumSize[] __asm__("s_09486f14");
extern const char unicodeName[] __asm__("s_09487374");

void CHBDmsSqlServiceImpl::closeDatabases(int event)
{
    if (m_configuration && m_configuration->databases()) {
        m_id = event;
        if (m_configuration->databases()->name(0).length()) {
            if (!m_batch)
                m_batch = new CHBDmsSqlBatch;
            CHBString closing(closeCommand);
            CHBString query;
            CHBString name;
            for (int i = 0; i < m_configuration->databases()->count(); i++) {
                query = m_configuration->databases()->name(i);
                CHBDmsTableList tables;
                CDmsWhere options = m_configuration->databases()->options(i);
                CHBDmsStringList columns;
                CDmsWhere where;
                CDmsOrder order;
                if (options.type())
                    options.split(columns, where, order);
                if (!resolve(query, tables, columns)) {
                    sendTransactionResult(CHBSqlResult(SQL_UNKNOWN_DATABASE));
                    return;
                }
                name = tables[0].m_query;
                int created = createDatabase(name);
                CHBString table;
                int isTable = createTable(name, table);
                int next = 0;
                int position = 0;
                if (created != -1) {
                    if (created && m_isOpen) {
                        if (m_configuration->databases()->options(i).type()) {
                            CDmsWhere settings = m_configuration->databases()->options(i);
                            if (settings.type() && settings.type() == DMS_VALUE_OPTIONS) {
                                CDmsOptionTable entries = settings.options();
                                CDmsWhere size = entries.at(CHBString(maximumSize));
                                if (size.type() && size.type() == DMS_VALUE_UINT)
                                    m_maximumSize = size.toUInt();
                            }
                        }
                        CHBSqlJobOpenDatabase *job;
                        if (m_configuration) {
                            CHBDmsCollations *collations = m_configuration->collations();
                            if (collations->indexOf(CHBString(unicodeName)) < 0) {
                                CHBDmsCollator *collator = m_configuration->unicodeCollator();
                                if (collator) {
                                    collator->setLocale(m_configuration->locale());
                                    collations->insert(CHBString(unicodeName), collator);
                                }
                            }
                            job = new CHBSqlJobOpenDatabase(i, m_id, m_database, m_configuration->collations());
                        } else {
                            job = new CHBSqlJobOpenDatabase(i, m_id, m_database, 0);
                        }
                        m_batch->append(job);
                    }
                    next = 1;
                } else if (isCommand(name, closing, position) == 1 && m_isOpen && !m_isClosing) {
                    m_isClosing = 1;
                    CHBSqlJobCloseDatabase *job = new CHBSqlJobCloseDatabase(i, m_id, m_database, 0);
                    m_batch->append(job);
                    next = tables.count();
                } else if (isTable != -1 && m_isOpen && !m_isClosing) {
                    CHBDmsStringList changed;
                    CDmsStatement queries;
                    for (int j = next; j < tables.count(); j++) {
                        if (tables[j].m_isAttached == 1 && tables[j].m_database.length() && changed.indexOf(tables[j].m_database) < 0)
                            changed.append(tables[j].m_database);
                        queries.add(tables[j].m_query, columns, where, order, tables[j].m_ignoreErrors != 0);
                    }
                    CHBSqlJobCreateTable *job = new CHBSqlJobCreateTable(i, m_id, m_database, table, queries);
                    m_batch->append(job);
                    next = tables.count();
                }
                if (m_isOpen && tables.count() > next && !m_isClosing) {
                    CHBString file;
                    CHBString alias;
                    if (!isAttach(name, file, alias)) {
                        CDmsStatement queries;
                        CHBDmsStringList changed;
                        for (int j = next; j < tables.count(); j++) {
                            if (tables[j].m_isAttached == 1 && tables[j].m_database.length() && changed.indexOf(tables[j].m_database) < 0)
                                changed.append(tables[j].m_database);
                            queries.add(tables[j].m_query, columns, where, order, tables[j].m_ignoreErrors != 0);
                        }
                        CHBSqlJobQueryMulti *job = new CHBSqlJobQueryMulti(i, m_id, m_database, queries, 1, query);
                        m_batch->append(job);
                        m_jobs.insert(query, m_job);
                    } else if (m_isOpen && !m_isClosing) {
                        prepareAttach(file);
                        CHBSqlJobAttachDetach *job = new CHBSqlJobAttachDetach(m_request, m_id, m_database, file, alias);
                        m_batch->append(job);
                    }
                }
            }
            if (m_isOpen && !m_isClosing) {
                CHBDmsStringList none;
                CHBSqlJobNotifyTables *job = new CHBSqlJobNotifyTables(0, none, 0, m_id);
                m_batch->append(job);
            }
        }
    }
    if (m_id == DMS_EVENT_SHUTDOWN)
        m_shutdownJobs = m_batch->count();
    startBatch();
}
