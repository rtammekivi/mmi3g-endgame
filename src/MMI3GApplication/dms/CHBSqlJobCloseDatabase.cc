/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 _ZN27CHBSqlJobCloseDatabaseEventC1EiiRK12CHBSqlResult=0x083201b8 _ZN27CHBSqlJobCloseDatabaseEventD1Ev=0x0832024c _ZTV27CHBSqlJobCloseDatabaseEvent=0x09488670 */
#pragma interface

#include "CHBSqlJob.h"

class CHBSqlJobCloseDatabaseEvent : public CHBSqlJobEvent {
public:
    CHBSqlJobCloseDatabaseEvent(int client, int id, const CHBSqlResult &result);
    virtual ~CHBSqlJobCloseDatabaseEvent();
    void send() const __asm__("FUN_083204bc");
};

class CHBSqlJobCloseDatabase : public CHBSqlJob {
public:
    CHBSqlJobCloseDatabase(int client, int id, CHBSqlDatabase *database);
    virtual ~CHBSqlJobCloseDatabase();
    virtual int execute() __asm__("FUN_08320308");
    virtual void vf4_WorkerJob();
    virtual void sendResult(const CHBSqlResult &result) __asm__("FUN_083204dc");

private:
    int m_removeFile;
};

CHBSqlJobCloseDatabaseEvent::CHBSqlJobCloseDatabaseEvent(int client, int id, const CHBSqlResult &result)
    : CHBSqlJobEvent(client, id, result, sqlNoMessage)
{
}

int CHBSqlJobCloseDatabase::execute()
{
    if (m_database->isOpen()) {
        if (m_removeFile) {
            if (m_database->removeFile()) {
                sendResult(m_database->close());
            } else {
                CHBSqlResult result = m_database->close();
                if (result.isOk())
                    sendResult(CHBSqlResult(SQL_CORRUPT));
                else
                    sendResult(result);
            }
        } else {
            CHBSqlResult result = m_database->close();
            sendResult(result);
        }
    } else {
        sendResult(CHBSqlResult(m_database->errorCode()));
    }
    return 1;
}

void CHBSqlJobCloseDatabase::sendResult(const CHBSqlResult &result)
{
    CHBSqlJobCloseDatabaseEvent(m_client, m_id, result).send();
}
