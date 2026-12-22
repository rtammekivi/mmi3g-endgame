/* cflags: -gcc=3.3 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#pragma interface

#include "CProfileManagerCommand.h"

extern const CHBTraceInfo tracePerformCommand __asm__("d_09cfff70");
extern const char s_0968e6b0[];
extern const char s_0968e6c8[];
extern const char s_0968e6dc[];
extern const char s_0968e6fc[];
extern const char s_0968e714[];

class CProfileManagerTidyOutStorages : public CProfileManagerTransactionCommand {
public:
    virtual void performCommand() __asm__("FUN_0889ba10");
};

void CProfileManagerTidyOutStorages::performCommand()
{
    CHBTrace trace(&tracePerformCommand);
    if (m_transaction == 0) {
        m_transaction = m_dms->createTransaction(this, 0);
        if (m_transaction != 0) {
            m_transaction->addStatement(s_0968e6b0, 0, 0);
            m_transaction->addStatement(s_0968e6c8, 0, 0);
            m_transaction->addStatement(s_0968e6dc, 0, 0);
            m_transaction->execute();
        } else {
            trace.info(s_0968e6fc);
            m_handler->ansTidyOutStorages(0);
        }
    } else {
        trace.info(s_0968e714);
        m_handler->ansTidyOutStorages(0);
    }
}
