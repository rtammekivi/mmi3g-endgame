/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 strlen=0x0804cc08 _ZN16CHBSqlStringListC1ERKS_=0x0806c508 _ZN16CHBSqlStringListD1Ev=0x0804d4b0 _ZN16CHBSqlStringListD2Ev=0x0804d4b0 _ZN15CHBSqlStatementC1EP14CHBSqlDatabase=0x083239c8 _ZN15CHBSqlStatementD1Ev=0x08323a54 _ZN10CHBSqlTextD1Ev=0x0832ca78 _ZN15CHBSqlValueListD1Ev=0x083288a0 _ZN11CHBSqlValueD1Ev=0x08305d40 _ZN11CHBSqlValueC1ERK15CHBSqlValueList=0x08328f10 _ZN17CHBSqlTransactionC1EP14CHBSqlDatabase=0x08321df4 _ZN17CHBSqlTransactionD1Ev=0x08321e48 _ZN15CHBSqlRecordsetC1Ev=0x083238b8 _ZN15CHBSqlRecordsetD1Ev=0x08323884 _ZN25CHBSqlSerializedRecordsetC1ER15CHBSqlRecordsetii=0x083233bc _ZN25CHBSqlSerializedRecordsetC1Ev=0x08322004 _ZN25CHBSqlSerializedRecordsetD1Ev=0x08322154 _ZN12CHBSqlSchemaC1Ev=0x08324248 _ZN12CHBSqlSchemaD1Ev=0x0831942c _ZN17CHBSqlCommandListC1ERKS_=0x08309d88 _ZN13CHBSqlIntListC1Ei=0x080728b0 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#pragma interface

#include "CHBSqlStatement.h"

extern const char sqlNumberFormat[] __asm__("s_09487f3c");
extern const char msgEmptyStatement[] __asm__("s_09487f40");
extern const char msgEmptyList[] __asm__("s_09487f50");

class CHBSqlJobExecuteWithoutTransaction : public CHBSqlJob {
public:
    CHBSqlJobExecuteWithoutTransaction();
    virtual ~CHBSqlJobExecuteWithoutTransaction();
    virtual int execute() __asm__("FUN_0831ace4");
    virtual void vf4_WorkerJob();
    virtual void sendResult();
    virtual void sendError(const CHBSqlResult &result, const CHBString &message);

private:
    bool executeCommand(const CHBSqlCommand &command, int *changes) __asm__("FUN_0831a930");

    CHBSqlCommandList m_commands;
    int m_executed;
    int m_lastId;
    int m_version;
    int m_changes;
    int m_empty;
};

bool CHBSqlJobExecuteWithoutTransaction::executeCommand(const CHBSqlCommand &command, int *changes)
{
    bool done = false;
    CHBSqlStatement statement(m_database);
    CHBString query(command.m_query);
    CHBString text(query);
    CHBString marker(sqlMarker);
    const char *pattern = sqlMarker;
    CHBStringIterator it = text.find(marker);
    while (it != text.end()) {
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
            unsigned count = command.m_texts.count();
            for (unsigned i = 0; i < count && bound; i++) {
                if (texts[i] == CHBString(sqlMarker)) {
                    bound = statement.bind(i + 1, (long long)m_lastId);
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
            for (; i < count && bound; i++) {
                if (kinds[i]) {
                    CHBSqlText data = at(blobs, blob).toText();
                    bound = statement.bindBlob(i + 1, data.data(0, 0), data.size(), 0);
                    blob++;
                } else {
                    if (texts[text] == CHBString(sqlMarker)) {
                        bound = statement.bind(i + 1, (long long)m_lastId);
                    } else {
                        const CHBString &value = texts[text];
                        bound = statement.bind(i + 1, value, 0, -1);
                    }
                    text++;
                }
            }
        }
        if (bound && statement.execute(changes)) {
            if (command.m_returnsId)
                m_lastId = m_database->lastInsertId();
            done = true;
        }
        statement.finalize();
    }
    return done;
}

int CHBSqlJobExecuteWithoutTransaction::execute()
{
    m_changes = -1;
    if (m_database->isOpen()) {
        bool done = false;
        if (m_commands.count() > 0) {
            CHBSqlTransaction transaction(m_database);
            bool ok = true;
            int changes = 0;
            int count = m_commands.count();
            for (int i = 0; i < count && ok; i++) {
                ok = executeCommand(m_commands[i], &changes);
                if (ok)
                    m_executed++;
                m_changes += changes;
                if (!ok && m_commands[i].m_ignoreErrors)
                    ok = true;
            }
            if (m_changes != -1)
                m_changes++;
            if (ok)
                done = true;
            if (done) {
                if (m_database->readVersion(&m_version))
                    sendResult();
                else
                    sendError(CHBSqlResult(m_database->errorCode()), CHBString(m_database->errorMessage()));
            } else {
                int code = m_database->errorCode();
                CHBString message(m_database->errorMessage());
                if (code == 0 && m_empty) {
                    code = SQL_EMPTY_STATEMENT;
                    message = msgEmptyStatement;
                }
                sendError(CHBSqlResult(code), message);
            }
        } else {
            sendError(CHBSqlResult(SQL_MISUSE), CHBString(msgEmptyList));
        }
    } else {
        sendError(CHBSqlResult(m_database->errorCode()), CHBString(m_database->errorMessage()));
    }
    return 1;
}
