/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 strlen=0x0804cc08 _ZN16CHBSqlStringListC1ERKS_=0x0806c508 _ZN16CHBSqlStringListD1Ev=0x0804d4b0 _ZN16CHBSqlStringListD2Ev=0x0804d4b0 _ZN15CHBSqlStatementC1EP14CHBSqlDatabase=0x083239c8 _ZN15CHBSqlStatementD1Ev=0x08323a54 _ZN10CHBSqlTextD1Ev=0x0832ca78 _ZN15CHBSqlValueListD1Ev=0x083288a0 _ZN11CHBSqlValueD1Ev=0x08305d40 _ZN11CHBSqlValueC1ERK15CHBSqlValueList=0x08328f10 _ZN17CHBSqlTransactionC1EP14CHBSqlDatabase=0x08321df4 _ZN17CHBSqlTransactionD1Ev=0x08321e48 _ZN15CHBSqlRecordsetC1Ev=0x083238b8 _ZN15CHBSqlRecordsetD1Ev=0x08323884 _ZN25CHBSqlSerializedRecordsetC1ER15CHBSqlRecordsetii=0x083233bc _ZN25CHBSqlSerializedRecordsetC1Ev=0x08322004 _ZN25CHBSqlSerializedRecordsetD1Ev=0x08322154 _ZN12CHBSqlSchemaC1Ev=0x08324248 _ZN12CHBSqlSchemaD1Ev=0x0831942c _ZN17CHBSqlCommandListC1ERKS_=0x08309d88 _ZN13CHBSqlIntListC1Ei=0x080728b0 __movstrSI12_i4=0x0804d180 _ZN14CHBSqlJobQueryC1EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBSqlStringListRK14CHBSqlRowRange=0x08318be4 _ZN14CHBSqlJobQueryC2EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBSqlStringListRK14CHBSqlRowRange=0x08318c38 _ZTV14CHBSqlJobQuery=0x09487b74 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#pragma interface

#include "CHBSqlStatement.h"

#include "CHBSqlJobQuery.h"
#include "CHBTrace.h"

extern const CHBTraceInfo tiSqlJobQueryHandleRecordset __asm__("d_09cd8ba4");
extern const char msgTooFewRecords[] __asm__("s_09487be0");
extern const char msgResetFailed[] __asm__("s_09487c0c");
extern const char msgEmptyStatement[] __asm__("s_09487c74");
extern const char sqlNumberFormat[] __asm__("s_09487c54");
extern const char sqlWildcard[] __asm__("s_09487c70");
extern const char *firstMarker __asm__("d_09a334d0");
extern const char *countMarker __asm__("d_09a334d4");
extern const char *keyMarker __asm__("d_09a334d8");
extern const char *wildcardMarker __asm__("d_09a334dc");

CHBSqlJobQuery::CHBSqlJobQuery(int client, int id, CHBSqlDatabase *database, const CHBString &query,
                               const CHBSqlStringList &parameters, const CHBSqlRowRange &range)
    : CHBSqlJob(client, id, database), m_query(query), m_parameters(parameters), m_range(range), m_empty(0)
{
}

void CHBSqlJobQuery::handleRecordset(CHBSqlRecordset &recordset)
{
    CHBTrace trace(&tiSqlJobQueryHandleRecordset);
    if (m_range.m_key >= 0) {
        int position = -1;
        if ((unsigned)recordset.count() <= 1) {
            trace.info(msgTooFewRecords);
        } else {
            while (position < 0 && recordset.next()) {
                if (recordset.toInt(0) == m_range.m_key)
                    position = recordset.toInt(recordset.count() - 1);
            }
        }
        if (!recordset.reset())
            trace.info(msgResetFailed);
        if (position >= 0) {
            if (position > 0)
                position--;
            CHBSqlSerializedRecordset rows(recordset, 0, recordset.count() - 2);
            sendRows(rows, position);
        } else {
            sendRows(CHBSqlSerializedRecordset(), -1);
        }
    } else {
        CHBSqlSerializedRecordset rows(recordset, -1, -1);
        sendRows(rows, -1);
    }
}

CHBString CHBSqlJobQuery::buildQuery() const
{
    CHBString query(m_query);
    int first = m_range.m_first;
    int noKey = m_range.m_key < 0;
    int noFirst = first < 0;
    if (noKey & noFirst)
        first = 0;
    {
        CHBStringIterator it = query.find(CHBString(firstMarker));
        while (it != query.end()) {
            CHBString number;
            number.format(sqlNumberFormat, first);
            query.replace(it, strlen(firstMarker), number);
            it = query.find(CHBString(firstMarker), it);
        }
    }
    {
        CHBStringIterator it = query.find(CHBString(countMarker));
        while (it != query.end()) {
            CHBString number;
            number.format(sqlNumberFormat, m_range.m_count);
            query.replace(it, strlen(countMarker), number);
            it = query.find(CHBString(countMarker), it);
        }
    }
    if (m_range.m_key >= 0) {
        CHBStringIterator it = query.find(CHBString(keyMarker));
        while (it != query.end()) {
            CHBString number;
            number.format(sqlNumberFormat, m_range.m_key);
            query.replace(it, strlen(keyMarker), number);
            it = query.find(CHBString(keyMarker), it);
        }
    }
    return query;
}

int CHBSqlJobQuery::execute()
{
    if (m_database->isOpen()) {
        CHBSqlStatement statement(m_database);
        CHBString query = buildQuery();
        if (m_database->prepare(query.c_str(), statement, &m_empty)) {
            bool ok = true;
            for (int i = 0; i < m_parameters.count() && ok; i++) {
                CHBString wildcard(sqlWildcard);
                CHBStringIterator it = m_parameters[i].find(CHBString(wildcardMarker));
                while (it != m_parameters[i].end()) {
                    CHBString &parameter = (CHBString &)m_parameters[i];
                    parameter.replace(it, strlen(wildcardMarker), wildcard);
                    it = parameter.find(CHBString(wildcardMarker), it);
                }
                const CHBString &value = m_parameters[i];
                ok = statement.bind(i + 1, value, 0, -1);
            }
            CHBSqlRecordset recordset;
            if (ok && statement.query(recordset))
                handleRecordset(recordset);
            else
                sendError(CHBSqlResult(m_database->errorCode()), CHBString(m_database->errorMessage()));
            statement.finalize();
        } else if (m_empty) {
            sendError(CHBSqlResult(SQL_EMPTY_STATEMENT), CHBString(msgEmptyStatement));
        } else {
            sendError(CHBSqlResult(m_database->errorCode()), CHBString(m_database->errorMessage()));
        }
    } else {
        sendError(CHBSqlResult(m_database->errorCode()), CHBString(m_database->errorMessage()));
    }
    return 1;
}
