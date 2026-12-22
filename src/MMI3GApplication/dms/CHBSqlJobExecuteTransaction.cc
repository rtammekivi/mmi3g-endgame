/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 strlen=0x0804cc08 _ZN16CHBSqlStringListC1ERKS_=0x0806c508 _ZN16CHBSqlStringListD1Ev=0x0804d4b0 _ZN16CHBSqlStringListD2Ev=0x0804d4b0 _ZN15CHBSqlStatementC1EP14CHBSqlDatabase=0x083239c8 _ZN15CHBSqlStatementD1Ev=0x08323a54 _ZN10CHBSqlTextD1Ev=0x0832ca78 _ZN15CHBSqlValueListD1Ev=0x083288a0 _ZN11CHBSqlValueD1Ev=0x08305d40 _ZN11CHBSqlValueC1ERK15CHBSqlValueList=0x08328f10 _ZN17CHBSqlTransactionC1EP14CHBSqlDatabase=0x08321df4 _ZN17CHBSqlTransactionD1Ev=0x08321e48 _ZN15CHBSqlRecordsetC1Ev=0x083238b8 _ZN15CHBSqlRecordsetD1Ev=0x08323884 _ZN25CHBSqlSerializedRecordsetC1ER15CHBSqlRecordsetii=0x083233bc _ZN25CHBSqlSerializedRecordsetC1Ev=0x08322004 _ZN25CHBSqlSerializedRecordsetD1Ev=0x08322154 _ZN12CHBSqlSchemaC1Ev=0x08324248 _ZN12CHBSqlSchemaD1Ev=0x0831942c _ZN17CHBSqlCommandListC1ERKS_=0x08309d88 _ZN13CHBSqlIntListC1Ei=0x080728b0 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19CHBSqlShutdownEventC1Ei=0x08317bec _ZN19CHBSqlShutdownEventD1Ev=0x08317c78 */
#pragma interface

#include "CHBSqlStatement.h"

extern const char sqlNumberFormat[] __asm__("s_094880a0");
extern const char msgCanceled[] __asm__("s_094880a4");
extern const char msgEmptyStatement[] __asm__("s_094880c4");
extern const char msgNoLock[] __asm__("s_094880d4");
extern const char msgEmptyTransaction[] __asm__("s_094880f4");

enum { DMS_EVENT_INSERTED_IDS = 4721 };

class CHBSqlJobExecuteTransaction : public CHBSqlJob {
public:
    CHBSqlJobExecuteTransaction();
    virtual ~CHBSqlJobExecuteTransaction();
    virtual int execute() __asm__("FUN_0831bb10");
    virtual void vf4_WorkerJob();
    virtual void sendResult();
    virtual void sendError(const CHBSqlResult &result, const CHBString &message);

private:
    bool executeCommand(const CHBSqlCommand &command, int *changes) __asm__("FUN_0831b5a8");

    CHBSqlCommandList m_commands;
    int m_mode;
    int m_executed;
    CHBSqlIntList m_ids;
    int m_lastId;
    int m_version;
    int m_eventType;
    int m_changes;
    int m_empty;
    int m_164;
    int m_aborted;
};

bool CHBSqlJobExecuteTransaction::executeCommand(const CHBSqlCommand &command, int *changes)
{
    bool done = false;
    CHBSqlStatement statement(m_database);
    CHBString query(command.m_query);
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
    if (m_database->prepare(text.c_str(), statement, &m_empty)) {
        bool bound = true;
        const CHBSqlStringList &texts = command.m_texts;
        const CHBSqlIntList &kinds = command.m_kinds;
        const CHBSqlValue &values = command.m_values;
        if (command.m_kinds.count() == 0) {
            unsigned i = 0;
            unsigned count = command.m_texts.count();
            for (; i < count && bound && !m_aborted; i++) {
                if (texts[i] == CHBString(sqlMarker)) {
                    bound = statement.bind(i + 1, m_lastId);
                } else {
                    const CHBString &value = texts[i];
                    bound = statement.bind(i + 1, value, 0, -1);
                }
            }
        } else {
            int text = 0;
            int blob = 0;
            CHBSqlValueList blobs = values.toList();
            unsigned i = 0;
            unsigned count = command.m_kinds.count();
            for (; i < count && bound && !m_aborted; i++) {
                if (kinds[i]) {
                    CHBSqlText data = at(blobs, blob).toText();
                    bound = statement.bindBlob(i + 1, data.data(0, 0), data.size(), 0);
                    blob++;
                } else {
                    if (texts[text] == CHBString(sqlMarker)) {
                        bound = statement.bind(i + 1, m_lastId);
                    } else {
                        const CHBString &value = texts[text];
                        bound = statement.bind(i + 1, value, 0, -1);
                    }
                    text++;
                }
            }
        }
        if (bound && statement.execute(changes)) {
            if (m_eventType == DMS_EVENT_INSERTED_IDS)
                m_ids.append((int)m_database->lastInsertId());
            if (command.m_returnsId)
                m_lastId = m_database->lastInsertId();
            done = true;
        }
        statement.finalize();
    }
    return done;
}

int CHBSqlJobExecuteTransaction::execute()
{
    m_changes = -1;
    if (m_database->isOpen()) {
        int code = 0;
        bool begun = false;
        bool done = false;
        if (m_commands.count() > 0) {
            CHBSqlTransaction transaction(m_database);
            if (transaction.begin(m_mode)) {
                int changes = 0;
                bool ok = true;
                int i = 0;
                int count = m_commands.count();
                for (; i < count && ok && !m_aborted; i++) {
                    ok = executeCommand(m_commands[i], &changes);
                    if (ok)
                        m_executed++;
                    m_changes += changes;
                    if (!ok && m_commands[i].m_ignoreErrors)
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
