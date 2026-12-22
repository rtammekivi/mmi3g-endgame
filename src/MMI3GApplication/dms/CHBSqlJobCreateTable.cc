/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 strlen=0x0804cc08 _ZN16CHBSqlStringListC1ERKS_=0x0806c508 _ZN16CHBSqlStringListD1Ev=0x0804d4b0 _ZN16CHBSqlStringListD2Ev=0x0804d4b0 _ZN15CHBSqlStatementC1EP14CHBSqlDatabase=0x083239c8 _ZN15CHBSqlStatementD1Ev=0x08323a54 _ZN10CHBSqlTextD1Ev=0x0832ca78 _ZN15CHBSqlValueListD1Ev=0x083288a0 _ZN11CHBSqlValueD1Ev=0x08305d40 _ZN11CHBSqlValueC1ERK15CHBSqlValueList=0x08328f10 _ZN17CHBSqlTransactionC1EP14CHBSqlDatabase=0x08321df4 _ZN17CHBSqlTransactionD1Ev=0x08321e48 _ZN15CHBSqlRecordsetC1Ev=0x083238b8 _ZN15CHBSqlRecordsetD1Ev=0x08323884 _ZN25CHBSqlSerializedRecordsetC1ER15CHBSqlRecordsetii=0x083233bc _ZN25CHBSqlSerializedRecordsetC1Ev=0x08322004 _ZN25CHBSqlSerializedRecordsetD1Ev=0x08322154 _ZN12CHBSqlSchemaC1Ev=0x08324248 _ZN12CHBSqlSchemaD1Ev=0x0831942c _ZN17CHBSqlCommandListC1ERKS_=0x08309d88 _ZN13CHBSqlIntListC1Ei=0x080728b0 __movstrSI12_i4=0x0804d180 _ZN20CHBSqlJobCreateTableC1EiiP14CHBSqlDatabaseRK9CHBStringRK17CHBSqlCommandList=0x0831fb24 _ZTV20CHBSqlJobCreateTable=0x094885f0 _ZN25CHBSqlJobCreateTableEventC1EiiRK12CHBSqlResultRK9CHBString=0x0831fa0c _ZTV25CHBSqlJobCreateTableEvent=0x094885c4 */
#pragma interface

#include "CHBSqlStatement.h"

extern const char msgEmptyStatement[] __asm__("s_09488660");

class CHBSqlJobCreateTableEvent : public CHBSqlJobEvent {
public:
    CHBSqlJobCreateTableEvent(int client, int id, const CHBSqlResult &result, const CHBString &message);
    virtual ~CHBSqlJobCreateTableEvent();

private:
    int m_version;
};

class CHBSqlJobCreateTable : public CHBSqlJob {
public:
    CHBSqlJobCreateTable(int client, int id, CHBSqlDatabase *database, const CHBString &table,
                         const CHBSqlCommandList &commands);
    virtual ~CHBSqlJobCreateTable();
    virtual int execute() __asm__("FUN_0831fe1c");
    virtual void vf4_WorkerJob();

private:
    bool executeCommand(const CHBSqlCommand &command) __asm__("FUN_0831fb74");
    void sendResult() __asm__("FUN_0831fde0");
    void sendError(const CHBSqlResult &result, const CHBString &message) __asm__("FUN_0831fda0");

    CHBString m_table;
    CHBSqlCommandList m_commands;
    int m_version;
    int m_empty;
};

CHBSqlJobCreateTableEvent::CHBSqlJobCreateTableEvent(int client, int id, const CHBSqlResult &result,
                                                     const CHBString &message)
    : CHBSqlJobEvent(client, id, result, message), m_version(-1)
{
}

CHBSqlJobCreateTable::CHBSqlJobCreateTable(int client, int id, CHBSqlDatabase *database, const CHBString &table,
                                           const CHBSqlCommandList &commands)
    : CHBSqlJob(client, id, database), m_table(table), m_commands(commands), m_version(-1), m_empty(0)
{
}

bool CHBSqlJobCreateTable::executeCommand(const CHBSqlCommand &command)
{
    bool ok = false;
    CHBSqlStatement statement(m_database);
    CHBString query(command.m_query);
    if (m_database->prepare(query.c_str(), statement, &m_empty)) {
        bool bound = true;
        const CHBSqlStringList &texts = command.m_texts;
        unsigned count = command.m_kinds.count();
        if (count == 0) {
            unsigned textCount = texts.count();
            for (unsigned i = 0; i < textCount && bound; i++) {
                const CHBString &value = texts[i];
                bound = statement.bind(i + 1, value, 0, -1);
            }
        } else {
            int text = 0;
            for (unsigned i = 0; i < count && bound; i++) {
                const CHBString &value = texts[text++];
                bound = statement.bind(i + 1, value, 0, -1);
            }
        }
        if (bound && statement.execute(0))
            ok = true;
        statement.finalize();
    }
    return ok;
}

int CHBSqlJobCreateTable::execute()
{
    bool ok = false;
    if (m_database->isOpen()) {
        int exists = 0;
        ok = m_database->tableExists(m_table.c_str(), &exists);
        if (ok && exists) {
            if (m_database->readVersion(&m_version))
                sendResult();
            else
                sendError(CHBSqlResult(m_database->errorCode()), CHBString(m_database->errorMessage()));
        } else {
            int i = 0;
            int count = m_commands.count();
            for (; i < count && ok; i++) {
                ok = executeCommand(m_commands[i]);
                if (!ok && m_commands[i].m_ignoreErrors)
                    ok = true;
            }
            if (ok) {
                if (m_database->readVersion(&m_version))
                    sendResult();
                else
                    sendError(CHBSqlResult(m_database->errorCode()), CHBString(m_database->errorMessage()));
            } else if (m_empty) {
                sendError(CHBSqlResult(SQL_EMPTY_STATEMENT), CHBString(msgEmptyStatement));
            } else {
                sendError(CHBSqlResult(m_database->errorCode()), CHBString(m_database->errorMessage()));
            }
        }
    } else {
        sendError(CHBSqlResult(m_database->errorCode()), CHBString(m_database->errorMessage()));
    }
    return 1;
}
