/* cflags: -gcc=3.3 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#pragma interface

#include "CProfileManagerCommand.h"

extern const CHBTraceInfo tracePerformCommand __asm__("d_09cfff4c");
extern const char s_0968e4c0[];
extern const char s_0968e4d8[];
extern const char s_0968e4f8[];
extern const char s_0968e518[];
extern const char s_0968e534[];
extern const char s_0968e548[];
extern const char s_0968e564[];
extern const char s_0968e578[];
extern const char s_0968e58c[];
extern const char s_0968e5a4[];

class CProfileManagerCompleteDbStartup : public CProfileManagerTransactionCommand {
public:
    virtual void performCommand() __asm__("FUN_0889b678");

private:
    unsigned m_version;
};

void CProfileManagerCompleteDbStartup::performCommand()
{
    CHBTrace trace(&tracePerformCommand);
    if (m_transaction == 0) {
        m_transaction = m_dms->createTransaction(this, 0);
        if (m_transaction != 0) {
            if (m_version <= 1)
                m_transaction->addStatement(s_0968e4c0, 0, 0);
            if (m_version <= 2)
                m_transaction->addStatement(s_0968e4d8, 0, 0);
            if (m_version <= 3)
                m_transaction->addStatement(s_0968e4f8, 0, 0);
            if (m_version <= 4)
                m_transaction->addStatement(s_0968e518, 0, 0);
            initializeTables(m_transaction, m_version);
            m_transaction->addStatement(s_0968e534, 0, 0);
            createWindowPerson(m_transaction, m_handler->region());
            fillWindowPerson(m_transaction, m_handler->region());
            m_transaction->addStatement(s_0968e548, 0, 0);
            m_transaction->addStatement(s_0968e564, 0, 0);
            m_transaction->addStatement(s_0968e578, 0, 0);
            m_transaction->execute();
        } else {
            trace.info(s_0968e58c);
            m_handler->ansCompleteDbStartup(0);
        }
    } else {
        trace.info(s_0968e5a4);
        m_handler->ansCompleteDbStartup(0);
    }
}
