/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 _ZN16CHBSqlStringListC1ERKS_=0x0806c508 _ZN26CHBSqlJobExecuteBatchEventC1EiiRK12CHBSqlResultRK9CHBStringi=0x0831ef88 _ZTV26CHBSqlJobExecuteBatchEvent=0x09488494 _ZN21CHBSqlJobExecuteBatchC1EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBSqlStringListiS4_i=0x0831f1ec _ZTV21CHBSqlJobExecuteBatch=0x094884c0 */
#pragma interface

#include "CHBSqlJob.h"

extern const char noPrefix[] __asm__("d_0948851c");

class CHBSqlJobExecuteBatchEvent : public CHBSqlJobEvent {
public:
    CHBSqlJobExecuteBatchEvent(int client, int id, const CHBSqlResult &result, const CHBString &message, int count);
    virtual ~CHBSqlJobExecuteBatchEvent();

private:
    int m_count;
};

class CHBSqlJobExecuteBatch : public CHBSqlJob {
public:
    CHBSqlJobExecuteBatch(int client, int id, CHBSqlDatabase *database, const CHBString &file,
                          const CHBSqlStringList &parameters, int prefixed, const CHBString &prefix, int flags);
    virtual ~CHBSqlJobExecuteBatch();
    virtual int execute() __asm__("FUN_0831f0a0");
    virtual void vf4_WorkerJob();
    virtual void sendResult();
    virtual void sendError(const CHBSqlResult &result, const CHBString &message);

private:
    CHBString m_file;
    CHBSqlStringList m_parameters;
    int m_count;
    int m_prefixed;
    CHBString m_prefix;
    int m_flags;
};

CHBSqlJobExecuteBatchEvent::CHBSqlJobExecuteBatchEvent(int client, int id, const CHBSqlResult &result,
                                                       const CHBString &message, int count)
    : CHBSqlJobEvent(client, id, result, message), m_count(count)
{
}

CHBSqlJobExecuteBatch::CHBSqlJobExecuteBatch(int client, int id, CHBSqlDatabase *database, const CHBString &file,
                                             const CHBSqlStringList &parameters, int prefixed,
                                             const CHBString &prefix, int flags)
    : CHBSqlJob(client, id, database), m_file(file), m_parameters(parameters), m_count(0), m_prefixed(prefixed),
      m_prefix(prefix), m_flags(flags)
{
}

int CHBSqlJobExecuteBatch::execute()
{
    if (m_database->isOpen()) {
        if (m_prefixed) {
            if (m_database->executeFile(m_file.c_str(), m_parameters, m_count, ';', 1, m_prefix.c_str(), m_flags))
                sendResult();
            else
                sendError(CHBSqlResult(m_database->errorCode()), CHBString(m_database->errorMessage()));
        } else {
            if (m_database->executeFile(m_file.c_str(), m_parameters, m_count, ';', 0, noPrefix, m_flags))
                sendResult();
            else
                sendError(CHBSqlResult(m_database->errorCode()), CHBString(m_database->errorMessage()));
        }
    } else {
        sendError(CHBSqlResult(m_database->errorCode()), CHBString(m_database->errorMessage()));
    }
    return 1;
}
