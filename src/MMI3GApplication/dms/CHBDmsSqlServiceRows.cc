/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -DCHBSTRING_CAPACITY_CTOR -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN15CHBDmsConditionC1Ev=0x0832cd8c _ZN15CHBDmsConditionD1Ev=0x0832cdb4 _ZN16CHBDmsStringListC1Ev=0x080642b0 _ZN16CHBDmsStringListD1Ev=0x0804d4b0 _ZN21CHBSqlJobExecuteBatchC1EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBDmsStringListiS4_i=0x0831f1ec _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1Ej=0x08079034 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 */
/* asmtree-syms: */
#include "CHBDmsSqlServiceImpl.h"
#include "CHBDmsSqlServiceJobs.h"

enum {
    DMS_EVENT_INSERT = 4715,
    DMS_EVENT_DELETE = 4718,
    DMS_EVENT_UPDATE = 4719
};

enum { DMS_UPDATE_OR_INSERT = 1 };

extern const char fileName[] __asm__("s_09486cc4");
extern const char insertCommand[] __asm__("s_094870c8");
extern const char openBracket[] __asm__("s_094870d8");
extern const char separator[] __asm__("s_094870dc");
extern const char valuesKeyword[] __asm__("s_094870e0");
extern const char nextValue[] __asm__("s_094870f0");
extern const char closeBracket[] __asm__("s_094870f8");
extern const char deleteCommand[] __asm__("s_094870fc");
extern const char whereKeyword[] __asm__("s_0948710c");
extern const char space[] __asm__("s_09487114");
extern const char valueMark[] __asm__("s_09487118");
extern const char andKeyword[] __asm__("s_0948711c");
extern const char updateCommand[] __asm__("s_09487124");
extern const char setKeyword[] __asm__("s_0948712c");
extern const char assignValue[] __asm__("s_09487134");
extern const char valueSeparator[] __asm__("s_0948713c");
extern const char noText[] __asm__("d_09487014");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

void CHBDmsSqlServiceImpl::insertRows(const CHBString &table, const CHBString &index, const CHBDmsStringList &rows,
                                      const CHBDmsStringList &columns, const int &updates)
{
    CHBDmsStatus result = sourceState();
    if (result.m_code || (!rows.count() && !updates)) {
        ((CHBDmsSourceStub *)this)->sendInsertResult(result);
        return;
    }
    m_request = ((CHBDmsSourceStub *)this)->newRequest();
    m_id = DMS_EVENT_INSERT;
    if (!columns.count()) {
        hbAssertFailed(1975, fileName);
        return;
    }
    CHBString query((unsigned)(columns.count() * 10));
    query.append(insertCommand);
    query.append(table);
    query.append(openBracket);
    query.append(columns[0]);
    int i;
    for (i = 1; i < columns.count(); i++) {
        query.append(separator);
        query.append(columns[i]);
    }
    query.append(valuesKeyword);
    for (i = 1; i < columns.count(); i++)
        query.append(nextValue);
    query.append(closeBracket);
    if (m_isOpen && !m_isClosing) {
        CHBSqlJobExecuteBatch *job =
            new CHBSqlJobExecuteBatch(m_request, m_id, m_database, query, rows, 0, CHBString(noText), updates);
        startJob(job);
    }
}

void CHBDmsSqlServiceImpl::deleteRows(const CHBString &table, const CHBString &index,
                                      const CHBDmsConditionList &conditions, const CHBDmsStringList &rows,
                                      const int &updates)
{
    CHBDmsStatus result = sourceState();
    int isOk = result.isOk();
    CHBDmsSourceStub *stub = this;
    if (!isOk) {
        stub->sendDeleteResult(result);
        return;
    }
    m_request = stub->newRequest();
    m_id = DMS_EVENT_DELETE;
    CHBDmsCondition condition;
    CHBString query(deleteCommand);
    query.append(table);
    query.append(whereKeyword);
    query.append(conditions[0].m_column);
    query.append(space);
    query.append(condition.operatorText(conditions[0].m_comparison));
    query.append(valueMark);
    for (int i = 1; i < conditions.count(); i++) {
        query.append(andKeyword);
        query.append(conditions[i].m_column);
        query.append(space);
        query.append(condition.operatorText(conditions[i].m_comparison));
        query.append(valueMark);
    }
    if (m_isOpen && !m_isClosing) {
        CHBSqlJobExecuteBatch *job =
            new CHBSqlJobExecuteBatch(m_request, m_id, m_database, query, rows, 0, CHBString(noText), updates);
        startJob(job);
    }
}

void CHBDmsSqlServiceImpl::updateRows(const CHBString &table, const CHBString &index,
                                      const CHBDmsConditionList &conditions, const CHBDmsStringList &keys,
                                      const CHBDmsStringList &rows, const CHBDmsStringList &columns, const int &mode,
                                      const int &updates)
{
    CHBDmsStatus result = sourceState();
    if (result.m_code || !conditions.count()) {
        ((CHBDmsSourceStub *)this)->sendUpdateResult(result);
        return;
    }
    m_request = ((CHBDmsSourceStub *)this)->newRequest();
    m_id = DMS_EVENT_UPDATE;
    CHBDmsCondition condition;
    if (!columns.count()) {
        hbAssertFailed(2080, fileName);
    } else if (keys.count() != rows.count()) {
        hbAssertFailed(2081, fileName);
    } else {
        CHBString query(updateCommand);
        query.append(table);
        query.append(setKeyword);
        query.append(columns[0]);
        query.append(assignValue);
        int i;
        for (i = 1; i < columns.count(); i++) {
            query.append(separator);
            query.append(columns[i]);
            query.append(assignValue);
        }
        query.append(whereKeyword);
        query.append(conditions[0].m_column);
        query.append(space);
        query.append(condition.operatorText(conditions[0].m_comparison));
        query.append(valueMark);
        for (i = 1; i < conditions.count(); i++) {
            query.append(andKeyword);
            query.append(conditions[i].m_column);
            query.append(space);
            query.append(condition.operatorText(conditions[i].m_comparison));
            query.append(valueMark);
        }
        CHBString insert(insertCommand);
        if (mode == DMS_UPDATE_OR_INSERT) {
            insert.append(table);
            insert.append(openBracket);
            insert.append(columns[0]);
            for (i = 1; i < columns.count(); i++) {
                insert.append(separator);
                insert.append(columns[i]);
            }
            for (i = 0; i < conditions.count(); i++) {
                insert.append(separator);
                insert.append(conditions[i].m_column);
            }
            insert.append(valuesKeyword);
            for (i = 1; i < columns.count(); i++)
                insert.append(nextValue);
            for (i = 0; i < conditions.count(); i++)
                insert.append(nextValue);
            insert.append(closeBracket);
        }
        CHBDmsStringList parameters;
        for (i = 0; i < keys.count() && i < rows.count(); i++) {
            CHBString parameter;
            parameter.append(rows[i]);
            parameter.append(valueSeparator);
            parameter.append(keys[i]);
            parameters.append(parameter);
        }
        if (m_isOpen && !m_isClosing)
            startJob(new CHBSqlJobExecuteBatch(m_request, m_id, m_database, query, parameters,
                                               mode == DMS_UPDATE_OR_INSERT, insert, updates));
    }
}
