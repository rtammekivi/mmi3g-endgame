/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 strlen=0x0804cc08 _ZN16CHBSqlStringListC1ERKS_=0x0806c508 _ZN16CHBSqlStringListD1Ev=0x0804d4b0 _ZN16CHBSqlStringListD2Ev=0x0804d4b0 _ZN15CHBSqlStatementC1EP14CHBSqlDatabase=0x083239c8 _ZN15CHBSqlStatementD1Ev=0x08323a54 _ZN10CHBSqlTextD1Ev=0x0832ca78 _ZN15CHBSqlValueListD1Ev=0x083288a0 _ZN11CHBSqlValueD1Ev=0x08305d40 _ZN11CHBSqlValueC1ERK15CHBSqlValueList=0x08328f10 _ZN17CHBSqlTransactionC1EP14CHBSqlDatabase=0x08321df4 _ZN17CHBSqlTransactionD1Ev=0x08321e48 _ZN15CHBSqlRecordsetC1Ev=0x083238b8 _ZN15CHBSqlRecordsetD1Ev=0x08323884 _ZN25CHBSqlSerializedRecordsetC1ER15CHBSqlRecordsetii=0x083233bc _ZN25CHBSqlSerializedRecordsetC1Ev=0x08322004 _ZN25CHBSqlSerializedRecordsetD1Ev=0x08322154 _ZN12CHBSqlSchemaC1Ev=0x08324248 _ZN12CHBSqlSchemaD1Ev=0x0831942c _ZN17CHBSqlCommandListC1ERKS_=0x08309d88 _ZN13CHBSqlIntListC1Ei=0x080728b0 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19CHBSqlShutdownEventC1Ei=0x08317bec _ZN19CHBSqlShutdownEventD1Ev=0x08317c78 _ZN18CDmsMultiStatementC1ERKS_=0x0830a830 _ZN32CHBSqlJobExecuteMultiTransactionC1EiiP14CHBSqlDatabaseRK18CDmsMultiStatementRKiRK9CHBString=0x0831c530 _ZTV32CHBSqlJobExecuteMultiTransaction=0x09488190 _ZN14CHBSqlTextListC1Ei=0x0806c468 _ZN14CHBSqlTextListD1Ev=0x0804d4b0 _ZN18CHBSqlRowIndexListC1Ei=0x080728b0 _ZN18CHBSqlRowIndexListD1Ev=0x080728e0 _ZN10CHBSqlRowsD1Ev=0x08327464 */
#pragma interface

#include "CHBSqlMultiStatement.h"

extern const char sqlNumberFormat[] __asm__("s_094882a0");
extern const char msgCanceled[] __asm__("s_09488218");
extern const char msgEmptyStatement[] __asm__("s_09488238");
extern const char msgNoLock[] __asm__("s_09488248");
extern const char msgEmptyTransaction[] __asm__("s_09488268");

class CHBSqlJobExecuteMultiTransaction : public CHBSqlJob {
public:
    CHBSqlJobExecuteMultiTransaction(int client, int id, CHBSqlDatabase *database, const CDmsMultiStatement &statements,
                                     const int &mode, const CHBString &name);
    virtual ~CHBSqlJobExecuteMultiTransaction();
    virtual int execute() __asm__("FUN_0831c9a4");
    virtual void vf4_WorkerJob();
    virtual bool executeStatement(const CDmsUpdate &update, int *changes) __asm__("FUN_0831cfac");
    virtual void sendResult();
    virtual void sendError(const CHBSqlResult &result, const CHBString &message);

private:
    bool bindValue(CHBSqlStatement &statement, const CHBSqlValue &value, CHBSqlTextList &texts) __asm__("FUN_0831c5e8");

    int m_lastId;
    int m_empty;
    int m_eventType;
    CHBSqlIntList m_ids;
    int m_changes;
    CDmsMultiStatement m_statements;
    int m_mode;
    int m_executed;
    int m_version;
    CHBString m_name;
    int m_aborted;
};

CHBSqlJobExecuteMultiTransaction::CHBSqlJobExecuteMultiTransaction(int client, int id, CHBSqlDatabase *database,
                                                                   const CDmsMultiStatement &statements,
                                                                   const int &mode, const CHBString &name)
    : CHBSqlJob(client, id, database), m_lastId(-1), m_empty(0), m_eventType(id), m_ids(42), m_changes(-1),
      m_statements(statements), m_mode(mode), m_executed(0), m_version(-1), m_name(name), m_aborted(0)
{
}

bool CHBSqlJobExecuteMultiTransaction::bindValue(CHBSqlStatement &statement, const CHBSqlValue &value,
                                                 CHBSqlTextList &texts)
{
    bool ok = true;
    if (value.type() == SQL_VALUE_LIST) {
        CHBSqlValueList list = value.toList();
        if (texts.capacity() < (int)count(list))
            texts.reserve(count(list));
        unsigned i = 0;
        unsigned size = count(list);
        for (; i < size && ok && !m_aborted; i++) {
            CHBSqlValue item = at(list, i);
            if (item.type() == SQL_VALUE_BLOB) {
                CHBSqlText data = item.toText();
                ok = statement.bindBlob(i + 1, data.data(0, 0), data.size(), 0);
                texts.append(CHBString());
            } else if (item.type() == SQL_VALUE_INT64 || item.type() == SQL_VALUE_UINT64) {
                ok = statement.bind(i + 1, item.toInt64());
                texts.append(CHBString());
            } else if (item.type() == SQL_VALUE_INT) {
                ok = statement.bind(i + 1, item.toInt());
                texts.append(CHBString());
            } else {
                bool isUnsigned = item.type() == SQL_VALUE_UINT;
                if (isUnsigned) {
                ok = statement.bind(i + 1, (long long)item.toUInt());
                texts.append(CHBString());
                } else {
                CHBString text = item.toString(0);
                texts.append(text);
                if (text == CHBString(sqlMarker)) {
                    ok = statement.bind(i + 1, (long long)m_lastId);
                } else {
                    const CHBString &parameter = texts[i];
                    ok = statement.bind(i + 1, parameter, 0, -1);
                }
                }
            }
        }
    } else if (value.type() != SQL_VALUE_NONE) {
        if (value.type() == SQL_VALUE_BLOB) {
            CHBSqlText data = value.toText();
            ok = statement.bindBlob(1, data.data(0, 0), data.size(), 0);
        } else if (value.type() == SQL_VALUE_INT64 || value.type() == SQL_VALUE_UINT64) {
            ok = statement.bind(1, value.toInt64());
        } else if (value.type() == SQL_VALUE_INT || value.type() == SQL_VALUE_UINT) {
            ok = statement.bind(1, value.toInt());
        } else {
            CHBString text = value.toString(0);
            if (text == CHBString(sqlMarker)) {
                ok = statement.bind(1, (long long)m_lastId);
            } else {
                texts.append(text);
                const CHBString &parameter = texts[0];
                ok = statement.bind(1, parameter, 0, -1);
            }
        }
    }
    return ok;
}

bool CHBSqlJobExecuteMultiTransaction::executeStatement(const CDmsUpdate &update, int *changes)
{
    bool ok = false;
    int hasAlternative = update.m_alternative.isEmpty() ? 0 : 1;
    CHBSqlStatement statement(m_database);
    CHBString query(update.m_query);
    CHBString text(query);
    CHBString marker(sqlMarker);
    const char *pattern = sqlMarker;
    int more;
    CHBStringIterator it = text.find(CHBString(pattern));
    while ((more = it != text.end() && !m_aborted)) {
        CHBString number;
        number.format(sqlNumberFormat, m_lastId);
        text.replace(it, strlen(pattern), number);
        it = text.find(CHBString(pattern), it);
    }
    CHBSqlRowIndexList unchanged(1);
    if (m_database->prepare(text.c_str(), statement, &m_empty)) {
        bool isRows = update.m_values.type() == SQL_VALUE_ROWS;
        if (isRows) {
            CHBSqlRows rows = rowsOf(update.m_values);
            unsigned i = 0;
            bool bound = true;
            ok = true;
            CHBSqlTextList texts(1);
            unchanged.reserve(count(rows));
            unsigned size = count(rows);
            for (; i < size && bound && ok && !m_aborted; ({ __asm__("" : "+r"(bound)); i++; })) {
                CHBSqlValue row(at(rows, i));
                bound = bindValue(statement, row, texts);
                if (bound) {
                    ok = statement.execute(changes);
                    if (ok) {
                        if (m_eventType == DMS_EVENT_INSERTED_IDS)
                            m_ids.append((int)m_database->lastInsertId());
                        if (update.m_returnsId)
                            m_lastId = m_database->lastInsertId();
                        ok = statement.reset();
                        texts.clear();
                        if (hasAlternative && m_changes == 0)
                            unchanged.append((int)i);
                    }
                }
            }
        } else {
            CHBSqlTextList texts(1);
            if (bindValue(statement, update.m_values, texts)) {
                ok = statement.execute(changes);
                if (ok) {
                    if (m_eventType == DMS_EVENT_INSERTED_IDS)
                        m_ids.append((int)m_database->lastInsertId());
                    if (update.m_returnsId)
                        m_lastId = m_database->lastInsertId();
                    if (hasAlternative && m_changes == 0)
                        unchanged.append(0);
                }
            }
        }
        statement.finalize();
    }
    if (hasAlternative && unchanged.count() > 0 && !m_aborted) {
        CHBString query(update.m_alternative);
        CHBString text(query);
        it = text.find(marker);
        while (it != text.end()) {
            CHBString number;
            number.format(sqlNumberFormat, m_lastId);
            text.replace(it, strlen(pattern), number);
            it = text.find(CHBString(pattern), it);
        }
        if (m_database->prepare(text.c_str(), statement, &m_empty)) {
            bool isRows = update.m_values.type() == SQL_VALUE_ROWS;
            if (isRows) {
                unsigned i = 0;
                CHBSqlRows rows = rowsOf(update.m_values);
                bool bound = true;
                ok = true;
                CHBSqlTextList texts(1);
                for (int pass = 0; pass < 1; pass++)
                    unchanged.reserve(count(rows));
                unsigned size = unchanged.count();
                for (; i < size && bound && ok && !m_aborted; i++) {
                    CHBSqlValue row(at(rows, unchanged[i]));
                    ok = false;
                    bound = bindValue(statement, row, texts);
                    if (bound) {
                        ok = statement.execute(changes);
                        if (ok) {
                            if (m_eventType == DMS_EVENT_INSERTED_IDS)
                                m_ids.append((int)m_database->lastInsertId());
                            if (update.m_returnsId)
                                m_lastId = m_database->lastInsertId();
                            ok = statement.reset();
                            texts.clear();
                        }
                    }
                }
            } else {
                CHBSqlTextList texts(1);
                if (bindValue(statement, update.m_values, texts)) {
                    ok = statement.execute(changes);
                    if (ok) {
                        if (m_eventType == DMS_EVENT_INSERTED_IDS)
                            m_ids.append((int)m_database->lastInsertId());
                        if (update.m_returnsId)
                            m_lastId = m_database->lastInsertId();
                    }
                }
            }
            statement.finalize();
        }
    }
    return ok;
}

int CHBSqlJobExecuteMultiTransaction::execute()
{
    m_changes = -1;
    bool begun = false;
    if (m_database->isOpen()) {
        int code = 0;
        if (m_statements.count() > 0) {
            CHBSqlTransaction transaction(m_database);
            bool done = false;
            if (transaction.begin(m_mode)) {
                begun = true;
                bool ok = true;
                int changes = 0;
                int i = 0;
                int count = m_statements.count();
                for (; i < count && ok && !m_aborted; i++) {
                    const CDmsUpdate &statement = m_statements[i];
                    ok = executeStatement(statement, &changes);
                    if (ok)
                        m_executed++;
                    m_changes += changes;
                    if (!ok && m_statements[i].m_ignoreErrors)
                        ok = true;
                }
                if (m_changes != -1)
                    m_changes++;
                if (!m_aborted) {
                    if (ok && m_database->readVersion(&m_version) && transaction.commit(0, 1) == 0) {
                        sendResult();
                        done = true;
                    }
                } else {
                    if (transaction.isActive())
                        transaction.rollback();
                    if (m_shutdown) {
                        m_database->setState(2);
                        CHBSqlShutdownEvent(m_client).send();
                    } else {
                        sendError(CHBSqlResult(SQL_CANCELED), CHBString(msgCanceled));
                    }
                    done = true;
                }
            }
            if (!done) {
                code = m_database->errorCode();
                CHBString message(m_database->errorMessage());
                if (begun && !transaction.rollback()) {
                    code = m_database->errorCode();
                    message = m_database->errorMessage();
                } else if (code == 0) {
                    if (m_empty) {
                        code = SQL_EMPTY_STATEMENT;
                        message = msgEmptyStatement;
                    } else {
                        code = SQL_BUSY;
                        message = msgNoLock;
                    }
                }
                sendError(CHBSqlResult(code), message);
            }
        } else {
            sendError(CHBSqlResult(SQL_MISUSE), CHBString(msgEmptyTransaction));
        }
    } else {
        sendError(CHBSqlResult(m_database->errorCode()), CHBString(m_database->errorMessage()));
    }
    return 1;
}
