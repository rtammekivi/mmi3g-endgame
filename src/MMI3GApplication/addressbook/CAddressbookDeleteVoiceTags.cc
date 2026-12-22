/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 */
#pragma interface

#include "CAddressbookCommand.h"
#include "CHBList.h"

extern const CHBTraceInfo tracePerformCommand __asm__("d_09cff850");
extern const CHBTraceInfo traceTransactionResult __asm__("d_09cff844");
extern const char s_09684d9c[];
extern const char s_09684dac[];
extern const char s_09684dc4[];
extern const char s_09684d68[];
extern const char s_09684d80[];

template <> int &CHBList<int>::operator[](int i) __asm__("FUN_0806baf8");

class CAddressbookDeleteVoiceTags : public CAddressbookTransactionCommand {
public:
    virtual void transactionResult(const CHBDmsResult &result, const CHBVariant &insertId) __asm__("FUN_08888a28");
    virtual void performCommand() __asm__("FUN_08888bd8");

private:
    CHBList<int> m_ids;
};

void CAddressbookDeleteVoiceTags::performCommand()
{
    CHBTrace trace(&tracePerformCommand);
    CHBVariant argument;
    if (m_transaction == 0) {
        m_transaction = m_dms->createTransaction(this, 0);
        if (m_transaction != 0) {
            for (int i = 0; i < m_ids.count(); i++) {
                argument.set(m_ids[i]);
                m_transaction->addStatement(CHBString(s_09684d9c), 0, &argument);
            }
            rebuildOrder(m_transaction, m_handler->region());
            m_transaction->execute();
        } else {
            trace.info(s_09684dac);
            respond(1);
        }
    } else {
        trace.info(s_09684dc4);
        respond(1);
    }
}

void CAddressbookDeleteVoiceTags::transactionResult(const CHBDmsResult &result, const CHBVariant &)
{
    CHBTrace trace(&traceTransactionResult);
    int ok = result.isOk();
    if (ok) {
        trace.info(s_09684d68);
        commit();
        respond(0);
    } else {
        trace.info(s_09684d80);
        cancel();
        respond(1);
    }
}
