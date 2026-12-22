/* cflags: -gcc=3.3 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c .text.FUN_088a0250=0x088a0250 _ZGVZN31CProfileManagerCreateLOCstorage14performCommandEvE13insertStorage=0x09d00138 _ZZN31CProfileManagerCreateLOCstorage14performCommandEvE13insertStorage=0x09d00140 __tcf_0=0x088a0250 atexit=0x0804bfac _ZN10CHBVariantC1ERK14CHBVariantList=0x08328f10 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */

#pragma interface

#include "CProfileManagerCommand.h"

extern const CHBTraceInfo tracePerformCommand __asm__("d_09d0012c");
extern const char insertStorageText[] __asm__("s_09690138");
extern const char localText[] __asm__("s_09690148");
extern const char initFailedText[] __asm__("s_09690150");
extern const char busyText[] __asm__("s_09690168");
extern const CHBTraceInfo traceTransactionResult __asm__("d_09d00120");
extern const char resultOkText[] __asm__("s_09690104");
extern const char resultFailedText[] __asm__("s_0969011c");

class CProfileManagerCreateLOCstorage : public CProfileManagerTransactionCommand {
public:
    virtual void performCommand() __asm__("FUN_088a0328");
    virtual void transactionResult(const CHBDmsResult &result, const CHBVariant &insertId) __asm__("FUN_088a026c");
};

void CProfileManagerCreateLOCstorage::performCommand()
{
    CHBTrace trace(&tracePerformCommand);
    static const CHBString insertStorage(insertStorageText);
    if (m_transaction == 0) {
        m_transaction = m_dms->createTransaction(this, 0);
        if (m_transaction != 0) {
            CHBVariantListBuilder builder(2, 1);
            CHBVariant value;
            value = CHBString(localText);
            builder.add(value);
            value = 0u;
            builder.add(value);
            CHBVariant arguments(builder.list());
            m_transaction->addStatement(insertStorage, 2, &arguments);
            m_transaction->execute();
        } else {
            trace.info(initFailedText);
            m_handler->ansCreateLOCstorage(0, 0);
        }
    } else {
        trace.info(busyText);
        m_handler->ansCreateLOCstorage(0, 0);
    }
}

void CProfileManagerCreateLOCstorage::transactionResult(const CHBDmsResult &result, const CHBVariant &insertId)
{
    CHBTrace trace(&traceTransactionResult);
    int ok = result.isOk();
    if (ok) {
        trace.info(resultOkText);
        commit();
        m_handler->ansCreateLOCstorage(1, insertId.toUInt());
    } else {
        trace.info(resultFailedText);
        m_handler->ansCreateLOCstorage(0, 0);
        cancel();
    }
}
