/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c .text.FUN_088ab9e4=0x088ab9e4 _ZGVZN24CVCardDeleteUSBFileNames14performCommandEvE11deleteTable=0x09d003ac _ZZN24CVCardDeleteUSBFileNames14performCommandEvE11deleteTable=0x09d003b4 __tcf_0=0x088ab9e4 atexit=0x0804bfac _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */

#pragma interface

#include "CVCardCommand.h"

extern const CHBTraceInfo tracePerformCommand __asm__("d_09d003a0");
extern const char deleteTableText[] __asm__("s_09692bf8");
extern const char initFailedText[] __asm__("s_09692c0c");
extern const char busyText[] __asm__("s_09692c24");
extern const CHBTraceInfo traceTransactionResult __asm__("d_09d00394");
extern const char resultOkText[] __asm__("s_09692c38");
extern const char resultFailedText[] __asm__("s_09692c50");

class CVCardDeleteUSBFileNames : public CVCardCommand {
public:
    virtual void performCommand() __asm__("FUN_088aba00");
    virtual void transactionResult(const CHBDmsResult &result, const CHBVariant &insertId) __asm__("FUN_088abad4");

private:
    CHBDmsSqlTransaction *m_transaction;
};

void CVCardDeleteUSBFileNames::performCommand()
{
    CHBTrace trace(&tracePerformCommand);
    static const CHBString deleteTable(deleteTableText);
    if (m_transaction == 0) {
        m_transaction = m_dms->createTransaction(this, 0);
        if (m_transaction != 0) {
            m_transaction->addStatement(deleteTable, 0, 0);
            m_transaction->execute();
        } else {
            trace.info(initFailedText);
            m_handler->ansDeleteUSBFileNames(0);
        }
    } else {
        trace.info(busyText);
        m_handler->ansDeleteUSBFileNames(0);
    }
}

void CVCardDeleteUSBFileNames::transactionResult(const CHBDmsResult &result, const CHBVariant &)
{
    CHBTrace trace(&traceTransactionResult);
    int ok = result.isOk();
    if (ok) {
        trace.info(resultOkText);
        release(m_transaction);
        m_handler->ansDeleteUSBFileNames(1);
    } else {
        trace.info(resultFailedText);
        m_handler->ansDeleteUSBFileNames(0);
        cancel(m_transaction);
    }
}
