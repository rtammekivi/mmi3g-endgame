/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#pragma interface

#include "CHBSqlJob.h"

#include "CHBTrace.h"

extern const CHBTraceInfo tiSqlJobTraceExecute __asm__("d_09cd8b8c");
extern const char msgTraceFailed[] __asm__("s_09487990");

class CHBSqlJobTrace : public CHBSqlJob {
public:
    CHBSqlJobTrace(int client, int id, CHBSqlDatabase *database);
    virtual ~CHBSqlJobTrace();
    virtual int execute() __asm__("FUN_08317a18");
    virtual void vf4_WorkerJob();

private:
    void *m_trace;
    void *m_profile;
    int m_statements;
};

int CHBSqlJobTrace::execute()
{
    CHBTrace trace(&tiSqlJobTraceExecute);
    if (m_database->isOpen()) {
        if (m_statements) {
            if (m_trace == 0) {
                m_database->stopTrace();
            } else if (!m_database->startTrace(m_trace)) {
                int code = m_database->errorCode();
                trace.info(msgTraceFailed, code, m_database->errorMessage());
                m_trace = 0;
            }
        } else {
            if (m_profile == 0) {
                m_database->stopProfile();
            } else if (!m_database->startProfile(m_profile)) {
                int code = m_database->errorCode();
                trace.info(msgTraceFailed, code, m_database->errorMessage());
                m_profile = 0;
            }
        }
    }
    return 1;
}
