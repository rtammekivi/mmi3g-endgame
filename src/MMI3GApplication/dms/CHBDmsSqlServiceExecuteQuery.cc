/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN12CHBSqlResultC1Ei=0x08323508 _ZN13CDmsStatementC1ERKS_=0x08309d88 _ZN13CDmsStatementD1Ev=0x083078fc _ZN14CHBSqlJobQueryC1EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBSqlStringListRK14CHBSqlRowRange=0x08318be4 _ZN15CHBDmsTableListC1Ev=0x08307240 _ZN15CHBDmsTableListD1Ev=0x08307954 _ZN16CHBDmsStringListC1ERKS_=0x0806c508 _ZN16CHBDmsStringListD1Ev=0x0804d4b0 _ZN19CHBSqlJobExportDataC1EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBSqlStringListP14CHBSqlExporteri=0x0831a368 _ZN25CHBSqlSerializedRecordsetC1Ev=0x08322004 _ZN25CHBSqlSerializedRecordsetD1Ev=0x08322154 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 */
#pragma interface

#include "CHBSqlJobExportData.h"
#include "CHBDmsSqlServiceImpl.h"

extern const char windowSuffix[] __asm__("s_094871a4");
extern const char idSuffix[] __asm__("s_094871ac");
extern const char countSuffix[] __asm__("s_094871b0");

void CHBDmsSqlServiceImpl::exportQuery(const CHBDmsStatementInfo &info, const CHBString &format)
{
    CHBSqlResult result = state();
    if (result.code() != 0) {
        CHBSqlSerializedRecordset recordset;
        sendQueryResult(result, recordset, 0);
        return;
    }
    m_id = 4713;
    CDmsStatement statements(info.statement());
    CHBDmsStringList names(info.tables());
    CHBString query(statements[0].m_query);
    if (info.row() != -1 || info.rows() != -1) {
        CHBString window(windowSuffix);
        if (!contains(query, window))
            query.append(window);
        if (info.row() != -1) {
            CHBString id(idSuffix);
            if (!contains(query, id))
                query.append(id);
        }
    }
    CHBDmsTableList tables;
    const CDmsSelect &select = statements[0];
    CHBDmsStringList columns(select.m_columns);
    if (!resolve(query, tables, columns)) {
        sendExportResult(CHBSqlResult(SQL_UNKNOWN_DATABASE));
        return;
    }
    statements[0].m_columns = columns;
    query = tables[0].m_query;
    if (m_isOpen && !m_isClosing) {
        CHBDmsStringList parameters(statements[0].m_columns);
        if (m_configuration && m_configuration->exporters()) {
            CHBSqlExporter *exporter = 0;
            if (m_configuration->exporters()->find(format, exporter) && exporter) {
                m_request = newRequest();
                startJob(new CHBSqlJobExportData(m_request, m_id, m_database, query,
                                                 (const CHBSqlStringList &)parameters, exporter, 0));
                return;
            }
        }
        sendExportResult(CHBSqlResult(SQL_OK));
    } else {
        sendExportResult(CHBSqlResult(SQL_DATABASE_NOT_OPEN));
    }
}

void CHBDmsSqlServiceImpl::executeQuery(const CHBDmsStatementInfo &info)
{
    CHBSqlResult result = state();
    if (result.code() != 0) {
        CHBSqlSerializedRecordset recordset;
        sendQueryResult(result, recordset, 0);
        return;
    }
    m_id = 4712;
    CDmsStatement statements(info.statement());
    CHBString query(statements[0].m_query);
    if (info.isCount()) {
        CHBString count(countSuffix);
        if (!contains(query, count))
            query.append(count);
    } else if (info.row() != -1 || info.rows() != -1) {
        CHBString window(windowSuffix);
        if (!contains(query, window))
            query.append(window);
        if (info.row() != -1) {
            CHBString id(idSuffix);
            if (!contains(query, id))
                query.append(id);
        }
    }
    CHBDmsTableList tables;
    CHBDmsStringList columns(statements[0].m_columns);
    if (!resolve(query, tables, columns)) {
        sendQueryResult(CHBSqlResult(SQL_UNKNOWN_DATABASE), CHBSqlSerializedRecordset(), 0);
        return;
    }
    statements[0].m_columns = columns;
    query = tables[0].m_query;
    if (m_isOpen && !m_isClosing) {
        m_request = newRequest();
        CHBDmsStringList parameters(statements[0].m_columns);
        CHBSqlRowRange range;
        if (info.isCount()) {
            range.m_first = -1;
            range.m_count = -1;
            range.m_key = -1;
        } else {
            range.m_first = info.firstRow();
            range.m_count = info.rows();
            range.m_key = info.row();
        }
        if (query.length()) {
            startJob(new CHBSqlJobQuery(m_request, m_id, m_database, query, (const CHBSqlStringList &)parameters,
                                        range));
        } else {
            resumeRequest(m_request);
            sendQueryResult(CHBSqlResult(SQL_OK), CHBSqlSerializedRecordset(), 0);
        }
    } else {
        sendQueryResult(CHBSqlResult(SQL_DATABASE_NOT_OPEN), CHBSqlSerializedRecordset(), 0);
    }
}
