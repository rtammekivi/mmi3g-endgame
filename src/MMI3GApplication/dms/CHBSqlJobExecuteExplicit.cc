/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 strlen=0x0804cc08 _ZN16CHBSqlStringListC1ERKS_=0x0806c508 _ZN16CHBSqlStringListD1Ev=0x0804d4b0 _ZN16CHBSqlStringListD2Ev=0x0804d4b0 _ZN15CHBSqlStatementC1EP14CHBSqlDatabase=0x083239c8 _ZN15CHBSqlStatementD1Ev=0x08323a54 _ZN10CHBSqlTextD1Ev=0x0832ca78 _ZN15CHBSqlValueListD1Ev=0x083288a0 _ZN11CHBSqlValueD1Ev=0x08305d40 _ZN11CHBSqlValueC1ERK15CHBSqlValueList=0x08328f10 _ZN17CHBSqlTransactionC1EP14CHBSqlDatabase=0x08321df4 _ZN17CHBSqlTransactionD1Ev=0x08321e48 _ZN15CHBSqlRecordsetC1Ev=0x083238b8 _ZN15CHBSqlRecordsetD1Ev=0x08323884 _ZN25CHBSqlSerializedRecordsetC1ER15CHBSqlRecordsetii=0x083233bc _ZN25CHBSqlSerializedRecordsetC1Ev=0x08322004 _ZN25CHBSqlSerializedRecordsetD1Ev=0x08322154 _ZN12CHBSqlSchemaC1Ev=0x08324248 _ZN12CHBSqlSchemaD1Ev=0x0831942c _ZN17CHBSqlCommandListC1ERKS_=0x08309d88 _ZN13CHBSqlIntListC1Ei=0x080728b0 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CHBSqlTextListC1Ei=0x0806c468 _ZN14CHBSqlTextListD1Ev=0x0804d4b0 _ZN18CHBSqlRowIndexListC1Ei=0x080728b0 _ZN18CHBSqlRowIndexListD1Ev=0x080728e0 _ZN10CHBSqlRowsD1Ev=0x08327464 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN19CHBSqlShutdownEventC1Ei=0x08317bec _ZN19CHBSqlShutdownEventD1Ev=0x08317c78 _ZN14CHBThreadLocalI17CHBSqlTransactionE3setERKPS0_=0x08063b48 _ZN18CDmsMultiStatementC1Ei=0x083151b0 _ZN18CDmsMultiStatementC1ERKS_=0x0830a830 _ZTV24CHBSqlJobExecuteExplicit=0x094882f8 _ZN24CHBSqlJobExecuteExplicitC1EiiP14CHBSqlDatabaseiRKiRK9CHBString=0x0831de20 _ZN24CHBSqlJobExecuteExplicitC1EiiP14CHBSqlDatabaseRK18CDmsMultiStatementiRKiRK9CHBString=0x0831dea4 */
#pragma interface

#include "CHBSqlMultiStatement.h"
#include "CHBWorkerThread.h"

extern const char msgAlreadyOngoing[] __asm__("s_0948838c");
extern const char msgNoRollback[] __asm__("s_094883b0");
extern const char msgNoCommit[] __asm__("s_094883e0");
extern const char sqlNumberFormat[] __asm__("s_0948840c");
extern const char msgNoTransaction[] __asm__("s_09488410");
extern const char msgCanceled[] __asm__("s_09488444");
extern const char msgEmptyStatement[] __asm__("s_09488464");
extern const char msgNoLock[] __asm__("s_09488474");

void *operator new(unsigned size) throw();

extern CHBThreadLocal<CHBSqlTransaction> currentTransaction __asm__("d_09cd8bcc");

enum {
    TRANSACTION_BEGIN = 0,
    TRANSACTION_COMMIT = 1,
    TRANSACTION_ROLLBACK = 2
};

class CHBSqlJobExecuteExplicit : public CHBSqlJob {
public:
    CHBSqlJobExecuteExplicit(int client, int id, CHBSqlDatabase *database, int action, const int &mode, const CHBString &name);
    CHBSqlJobExecuteExplicit(int client, int id, CHBSqlDatabase *database, const CDmsMultiStatement &statements, int action,
                             const int &mode, const CHBString &name);
    virtual ~CHBSqlJobExecuteExplicit();
    virtual int execute() __asm__("FUN_0831e9b4");
    virtual void vf4_WorkerJob();
    virtual void sendResult();
    virtual void sendError(const CHBSqlResult &result, const CHBString &message);

private:
    bool controlTransaction(int report) __asm__("FUN_0831da70");
    bool bindValue(CHBSqlStatement &statement, const CHBSqlValue &value, CHBSqlTextList &texts) __asm__("FUN_0831df28");
    bool executeQuery(const CDmsUpdate &update, int *changes, const CHBString &query) __asm__("FUN_0831e514");
    bool executeStatement(const CDmsUpdate &update, int *changes) __asm__("FUN_0831e76c");

    CDmsMultiStatement m_statements;
    int m_action;
    int m_executed;
    CHBSqlIntList m_ids;
    int m_lastId;
    int m_version;
    int m_eventType;
    int m_changes;
    int m_empty;
    int m_mode;
    CHBString m_name;
    int m_aborted;
};

CHBSqlJobExecuteExplicit::CHBSqlJobExecuteExplicit(int client, int id, CHBSqlDatabase *database, int action, const int &mode,
                                                   const CHBString &name)
    : CHBSqlJob(client, id, database), m_statements(0), m_action(action), m_executed(0), m_ids(0), m_lastId(-1),
      m_version(-1), m_eventType(id), m_changes(-1), m_empty(0), m_mode(mode), m_name(name), m_aborted(0)
{
}

CHBSqlJobExecuteExplicit::CHBSqlJobExecuteExplicit(int client, int id, CHBSqlDatabase *database,
                                                   const CDmsMultiStatement &statements, int action, const int &mode,
                                                   const CHBString &name)
    : CHBSqlJob(client, id, database), m_statements(statements), m_action(action), m_executed(0), m_ids(42),
      m_lastId(-1), m_version(-1), m_eventType(id), m_changes(-1), m_empty(0), m_mode(mode), m_name(name), m_aborted(0)
{
}

bool CHBSqlJobExecuteExplicit::controlTransaction(int report)
{
    bool ok = true;
    if (m_action == TRANSACTION_BEGIN) {
        bool isOngoing = currentTransaction.get() != 0;
        if (isOngoing) {
            sendError(CHBSqlResult(SQL_ALREADY_ONGOING), CHBString(msgAlreadyOngoing));
            ok = false;
        } else {
            currentTransaction.set(new CHBSqlTransaction(m_database));
            if (currentTransaction.get() && currentTransaction.get()->begin(m_mode)) {
                sendResult();
            } else {
                sendError(CHBSqlResult(m_database->errorCode()), CHBString(m_database->errorMessage()));
                delete currentTransaction.get();
                currentTransaction.set(0);
                ok = false;
            }
        }
    } else if (m_action == TRANSACTION_ROLLBACK) {
        if (!currentTransaction.get()) {
            sendError(CHBSqlResult(SQL_NO_TRANSACTION), CHBString(msgNoRollback));
            ok = false;
        } else if (currentTransaction.get()->rollback()) {
            sendResult();
            delete currentTransaction.get();
            currentTransaction.set(0);
        } else {
            sendError(CHBSqlResult(m_database->errorCode()), CHBString(m_database->errorMessage()));
            ok = false;
        }
    } else if (m_action == TRANSACTION_COMMIT) {
        if (!currentTransaction.get()) {
            sendError(CHBSqlResult(SQL_NO_TRANSACTION), CHBString(msgNoCommit));
            ok = false;
        } else if (currentTransaction.get()->commit(0, 1) == 0) {
            if (report)
                sendResult();
            delete currentTransaction.get();
            currentTransaction.set(0);
        } else {
            currentTransaction.get()->rollback();
            if (report)
                sendError(CHBSqlResult(m_database->errorCode()), CHBString(m_database->errorMessage()));
            ok = false;
        }
    }
    return ok;
}

bool CHBSqlJobExecuteExplicit::bindValue(CHBSqlStatement &statement, const CHBSqlValue &value,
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

bool CHBSqlJobExecuteExplicit::executeQuery(const CDmsUpdate &update, int *changes, const CHBString &query)
{
    bool ok = false;
    CHBSqlStatement statement(m_database);
    if (m_database->prepare(query.c_str(), statement, &m_empty)) {
        CHBSqlRowIndexList unchanged(1);
        bool isRows = update.m_values.type() == SQL_VALUE_ROWS;
        if (isRows) {
            CHBSqlRows rows = rowsOf(update.m_values);
            unsigned i = 0;
            bool bound = true;
            ok = true;
            CHBSqlTextList texts(1);
            unsigned size = count(rows);
            for (; i < size && bound && ok && !m_aborted; i++) {
                CHBSqlValue row(at(rows, i));
                ok = false;
                bound = bindValue(statement, row, texts);
                if (bound) {
                    ok = statement.execute(changes);
                    if (ok) {
                        __asm__("" : "+r"(bound));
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
    return ok;
}

bool CHBSqlJobExecuteExplicit::executeStatement(const CDmsUpdate &update, int *changes)
{
    bool ok = false;
    int hasAlternative = update.m_alternative.isEmpty() ? 0 : 1;
    CHBString query(update.m_query);
    CHBString text(query);
    CHBString marker(sqlMarker);
    const char *pattern = sqlMarker;
    CHBStringIterator end = query.end();
    CHBStringIterator it = query.find(marker);
    while (it != end && !m_aborted) {
        CHBString number;
        number.format(sqlNumberFormat, m_lastId);
        text.replace(it, strlen(pattern), number);
        it = text.find(CHBString(pattern), it);
    }
    if (!m_aborted)
        ok = executeQuery(update, changes, text);
    if (hasAlternative && *changes == 0 && !m_aborted) {
        CHBString query(update.m_alternative);
        CHBString text(query);
        it = text.find(marker);
        while (it != text.end()) {
            CHBString number;
            number.format(sqlNumberFormat, m_lastId);
            text.replace(it, strlen(pattern), number);
            it = text.find(CHBString(pattern), it);
        }
        ok = executeQuery(update, changes, text);
    }
    return ok;
}

int CHBSqlJobExecuteExplicit::execute()
{
    int count = m_statements.count();
    int isControl = m_action == TRANSACTION_BEGIN || m_action == TRANSACTION_ROLLBACK;
    if (isControl) {
        controlTransaction(1);
        return 1;
    }
    int isCommit = (m_action == TRANSACTION_COMMIT) & (count == 0);
    if (isCommit) {
        controlTransaction(1);
        return 1;
    }
    if (!currentTransaction.get()) {
        sendError(CHBSqlResult(SQL_NO_TRANSACTION), CHBString(msgNoTransaction));
        return 1;
    }
    m_changes = -1;
    if (m_database->isOpen()) {
        bool ok = false;
        if (count > 0) {
            ok = true;
            int changes = 0;
            for (int i = 0; i < count && ok && !m_aborted; i++) {
                ok = executeStatement(m_statements[i], &changes);
                if (ok)
                    m_executed++;
                m_changes += changes;
                int ignoreErrors = m_statements[i].m_ignoreErrors;
                if (!ok && ignoreErrors)
                    ok = true;
            }
            if (m_changes != -1)
                m_changes++;
        }
        if (m_aborted) {
            if (m_shutdown) {
                if (currentTransaction.get()->isActive() && currentTransaction.get()->rollback()) {
                    delete currentTransaction.get();
                    currentTransaction.set(0);
                }
                m_database->setState(2);
                CHBSqlShutdownEvent event(m_client);
                event.send();
            } else {
                sendError(CHBSqlResult(SQL_CANCELED), CHBString(msgCanceled));
            }
        } else if (m_action == TRANSACTION_COMMIT) {
            if (ok) {
                controlTransaction(1);
            } else {
                bool isOngoing = currentTransaction.get() != 0;
                if (isOngoing)
                    currentTransaction.get()->rollback();
                if (m_empty)
                    sendError(CHBSqlResult(SQL_EMPTY_STATEMENT), CHBString(msgEmptyStatement));
                else
                    sendError(CHBSqlResult(m_database->errorCode()), CHBString(m_database->errorMessage()));
            }
        } else if (ok) {
            if (m_database->readVersion(&m_version))
                sendResult();
            else
                sendError(CHBSqlResult(m_database->errorCode()), CHBString(m_database->errorMessage()));
        } else {
            int code = m_database->errorCode();
            CHBString message(m_database->errorMessage());
            if (code == 0) {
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
        sendError(CHBSqlResult(m_database->errorCode()), CHBString(m_database->errorMessage()));
    }
    return 1;
}
