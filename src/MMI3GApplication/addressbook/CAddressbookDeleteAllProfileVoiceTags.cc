/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 */
#pragma interface

#include "CAddressbookCommand.h"

extern const CHBTraceInfo tracePerformCommand __asm__("d_09cff838");
extern const CHBTraceInfo traceTransactionResult __asm__("d_09cff82c");
extern const char s_09684bcc[];
extern const char s_09684be8[];
extern const char s_09684c00[];
extern const char s_09684c14[];
extern const char s_09684c2c[];

class CAddressbookDeleteAllProfileVoiceTags : public CAddressbookTransactionCommand {
public:
    virtual void transactionResult(const CHBDmsResult &result, const CHBVariant &insertId) __asm__("FUN_08888890");
    virtual void performCommand() __asm__("FUN_08888758");

private:
    int m_profileId;
};

void CAddressbookDeleteAllProfileVoiceTags::performCommand()
{
    CHBTrace trace(&tracePerformCommand);
    CHBVariant argument;
    if (m_transaction == 0) {
        m_transaction = m_dms->createTransaction(this, 0);
        if (m_transaction != 0) {
            argument.set(m_profileId);
            m_transaction->addStatement(CHBString(s_09684bcc), 0, &argument);
            rebuildOrder(m_transaction, m_handler->region());
            m_transaction->execute();
        } else {
            trace.info(s_09684be8);
            respond(1);
        }
    } else {
        trace.info(s_09684c00);
        respond(1);
    }
}

void CAddressbookDeleteAllProfileVoiceTags::transactionResult(const CHBDmsResult &result, const CHBVariant &)
{
    CHBTrace trace(&traceTransactionResult);
    int ok = result.isOk();
    if (ok) {
        trace.info(s_09684c14);
        commit();
        respond(0);
    } else {
        trace.info(s_09684c2c);
        cancel();
        respond(1);
    }
}
