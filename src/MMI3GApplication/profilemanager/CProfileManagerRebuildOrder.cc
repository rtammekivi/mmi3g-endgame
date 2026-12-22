/* cflags: -gcc=3.3 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#pragma interface

#include "CProfileManagerCommand.h"

extern const CHBTraceInfo tracePerformCommand __asm__("d_09cfff34");
extern const char s_0968e274[];
extern const char s_0968e28c[];

class CProfileManagerRebuildOrder : public CProfileManagerTransactionCommand {
public:
    virtual void performCommand() __asm__("FUN_0889adc4");
};

void CProfileManagerRebuildOrder::performCommand()
{
    CHBTrace trace(&tracePerformCommand);
    if (m_transaction == 0) {
        m_transaction = m_dms->createTransaction(this, 0);
        if (m_transaction != 0) {
            createWindowPerson(m_transaction, m_handler->region());
            fillWindowPerson(m_transaction, m_handler->region());
            m_transaction->execute();
        } else {
            trace.info(s_0968e274);
            m_handler->ansRebuildOrder(0);
        }
    } else {
        trace.info(s_0968e28c);
        m_handler->ansRebuildOrder(0);
    }
}
