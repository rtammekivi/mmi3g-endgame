/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN12CHBSqlSchemaC1Ev=0x08324248 _ZN12CHBSqlSchemaC1ERKS_=0x083195e4 _ZN12CHBSqlSchemaD1Ev=0x0831942c _ZN23CHBSqlJobGetSchemaEventC1EiiRK12CHBSqlSchema=0x08319630 _ZTV23CHBSqlJobGetSchemaEvent=0x09487ccc */
#pragma interface

#include "CHBSqlJob.h"

class CHBSqlJobGetSchemaEvent : public CHBSqlJobEvent {
public:
    CHBSqlJobGetSchemaEvent(int client, int id, const CHBSqlSchema &schema);
    virtual ~CHBSqlJobGetSchemaEvent();

private:
    CHBSqlSchema m_schema;
};

class CHBSqlJobGetSchema : public CHBSqlJob {
public:
    CHBSqlJobGetSchema(int client, int id, CHBSqlDatabase *database);
    virtual ~CHBSqlJobGetSchema();
    virtual int execute() __asm__("FUN_083197c0");
    virtual void vf4_WorkerJob();
    virtual void sendResult(const CHBSqlSchema &schema);
    virtual void sendError(const CHBSqlResult &result, const CHBString &message);
};

CHBSqlJobGetSchemaEvent::CHBSqlJobGetSchemaEvent(int client, int id, const CHBSqlSchema &schema)
    : CHBSqlJobEvent(client, id, CHBSqlResult(0), sqlNoMessage), m_schema(schema)
{
}

int CHBSqlJobGetSchema::execute()
{
    if (m_database->isOpen()) {
        CHBSqlSchema schema;
        if (m_database->getSchema(schema))
            sendResult(schema);
        else
            sendError(CHBSqlResult(m_database->errorCode()), CHBString(m_database->errorMessage()));
    } else {
        sendError(CHBSqlResult(m_database->errorCode()), CHBString(m_database->errorMessage()));
    }
    return 1;
}
