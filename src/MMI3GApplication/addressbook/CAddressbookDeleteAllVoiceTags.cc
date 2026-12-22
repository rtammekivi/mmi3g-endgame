/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#pragma interface

#include "CAddressbookCommand.h"

extern const CHBTraceInfo tracePerformCommand __asm__("d_09cff820");
extern const CHBTraceInfo traceTransactionResult __asm__("d_09cff814");
extern const char s_09684a68[];
extern const char s_09684a7c[];
extern const char s_09684a94[];
extern const char s_09684aa8[];
extern const char s_09684ac0[];

class CAddressbookDeleteAllVoiceTags : public CAddressbookTransactionCommand {
public:
    virtual void transactionResult(const CHBDmsResult &result, const CHBVariant &insertId) __asm__("FUN_08888510");
    virtual void performCommand() __asm__("FUN_08888400");
};

void CAddressbookDeleteAllVoiceTags::performCommand()
{
    CHBTrace trace(&tracePerformCommand);
    if (m_transaction == 0) {
        m_transaction = m_dms->createTransaction(this, 0);
        if (m_transaction != 0) {
            m_transaction->addStatement(CHBString(s_09684a68), 0, 0);
            rebuildOrder(m_transaction, m_handler->region());
            m_transaction->execute();
        } else {
            trace.info(s_09684a7c);
            respond(1);
        }
    } else {
        trace.info(s_09684a94);
        respond(1);
    }
}

void CAddressbookDeleteAllVoiceTags::transactionResult(const CHBDmsResult &result, const CHBVariant &)
{
    CHBTrace trace(&traceTransactionResult);
    int ok = result.isOk();
    if (ok) {
        trace.info(s_09684aa8);
        commit();
        respond(0);
    } else {
        trace.info(s_09684ac0);
        cancel();
        respond(1);
    }
}
