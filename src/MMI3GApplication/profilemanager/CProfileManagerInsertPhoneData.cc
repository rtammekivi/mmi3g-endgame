/* cflags: -gcc=3.3 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CProfileManagerInsertPhoneData.h"

extern const CHBTraceInfo traceExecuteNextTransaction __asm__("d_09cfff94");
extern const CHBTraceInfo traceTransactionResult __asm__("d_09cfffa0");
extern const CHBTraceInfo tracePerformCommand __asm__("d_09cfffb8");
extern const char s_0968eba0[];
extern const char s_0968eba4[];
extern const char s_0968ebc0[];
extern const char s_0968ebec[];
extern const char s_0968ec00[];
extern const char s_0968ec18[];
extern const char s_0968ec90[];

void traceSystemEvent(const char *module, int id, const char *text, int a, int b) __asm__("FUN_09027c40");

void CProfileManagerInsertPhoneData::retryTransaction()
{
    if (m_retries == 0) {
        m_handler->ansInsertPhoneData(0);
    } else {
        traceSystemEvent(s_0968eba0, 73, s_0968eba4, 0, 0);
        m_retries--;
        m_timer->start(1000, 1);
    }
}

void CProfileManagerInsertPhoneData::executeNextTransaction()
{
    CHBTrace trace(&traceExecuteNextTransaction);
    if (m_step > 2) {
        m_handler->ansInsertPhoneData(1);
    } else if (m_transaction == 0) {
        m_transaction = m_dms->createTransaction(this, 0);
        if (m_transaction != 0) {
            Step step = s_steps[m_step++];
            (this->*step)();
            m_transaction->execute();
        } else {
            trace.info(s_0968ebc0, m_retries);
            retryTransaction();
        }
    } else {
        trace.info(s_0968ebec);
        m_handler->ansInsertPhoneData(0);
    }
}

void CProfileManagerInsertPhoneData::transactionResult(const CHBDmsResult &result, const CHBVariant &)
{
    CHBTrace trace(&traceTransactionResult);
    if (result.isOk()) {
        trace.info(s_0968ec00);
        if (m_transaction != 0) {
            m_transaction->release();
            m_transaction = 0;
        }
        executeNextTransaction();
    } else {
        trace.error(s_0968ec18, m_retries);
        if (m_transaction != 0) {
            m_transaction->rollback();
            m_transaction->release();
            m_transaction = 0;
        }
        retryTransaction();
    }
}

void CProfileManagerInsertPhoneData::performCommand()
{
    CHBTrace trace(&tracePerformCommand);
    if (m_limit == 0) {
        trace.info(s_0968ec90);
        m_handler->ansInsertPhoneData(1);
    } else {
        m_retries = 5;
        insertEntries();
    }
}

void CProfileManagerInsertPhoneData::processEvent(const CHBTimerEvent *event)
{
    if (*event->m_timer == *m_timer) {
        m_timer->stop();
        if (m_step != 0)
            m_step--;
        executeNextTransaction();
    }
}
