/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CHBVariantC1ERK14CHBVariantList=0x08328f10 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZNK7CHBListIxEixEi=0x0887dcbc */

#pragma interface

#include "CVCardCommand.h"

extern const CHBTraceInfo tracePerformCommand __asm__("d_09d0034c");
extern const char moveText[] __asm__("s_09692640");
extern const char initFailedText[] __asm__("s_09692654");
extern const char busyText[] __asm__("s_0969266c");
extern const CHBTraceInfo traceTransactionResult __asm__("d_09d00340");
extern const char resultOkText[] __asm__("s_0969260c");
extern const char resultFailedText[] __asm__("s_09692624");

template <> const long long &CHBList<long long>::operator[](int i) const;

class CVCardMoveFromBtInbox : public CVCardCommand {
public:
    virtual void performCommand() __asm__("FUN_088aa9a4");
    virtual void transactionResult(const CHBDmsResult &result, const CHBVariant &insertId) __asm__("FUN_088aa900");

private:
    const CHBList<long long> *m_ids;
    unsigned m_storageId;
    CHBDmsSqlTransaction *m_transaction;
};

void CVCardMoveFromBtInbox::performCommand()
{
    CHBTrace trace(&tracePerformCommand);
    if (m_transaction == 0) {
        m_transaction = m_dms->createTransaction(this, 0);
        if (m_transaction != 0) {
            for (int i = 0; i < m_ids->count(); i++) {
                CHBVariantListBuilder builder(2, 1);
                CHBVariant value;
                value = m_storageId;
                builder.add(value);
                value = (unsigned)(*m_ids)[i];
                builder.add(value);
                CHBVariant arguments(builder.list());
                m_transaction->addStatement(moveText, 0, &arguments);
            }
            if (m_ids->count() > 0)
                rebuildOrder(m_transaction, m_handler->region());
            m_transaction->execute();
        } else {
            trace.info(initFailedText);
            m_handler->ansMoveFromBtInbox(0);
        }
    } else {
        trace.info(busyText);
        m_handler->ansMoveFromBtInbox(0);
    }
}

void CVCardMoveFromBtInbox::transactionResult(const CHBDmsResult &result, const CHBVariant &)
{
    CHBTrace trace(&traceTransactionResult);
    int ok = result.isOk();
    if (ok) {
        trace.info(resultOkText);
        release(m_transaction);
        m_handler->ansMoveFromBtInbox(1);
    } else {
        trace.info(resultFailedText);
        m_handler->ansMoveFromBtInbox(0);
        cancel(m_transaction);
    }
}
