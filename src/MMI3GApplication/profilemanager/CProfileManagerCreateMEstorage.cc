/* cflags: -gcc=3.3 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: .text.FUN_0889fe98=0x0889fe98 _ZGVZN30CProfileManagerCreateMEstorage14performCommandEvE13insertStorage=0x09d00114 _ZN10CHBVariantC1ERK14CHBVariantList=0x08328f10 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZZN30CProfileManagerCreateMEstorage14performCommandEvE13insertStorage=0x09d0011c __tcf_0=0x0889fe98 atexit=0x0804bfac */
#pragma interface

#include "CProfileManagerCommand.h"

extern const CHBTraceInfo tracePerformCommand __asm__("d_09d00108");
extern const CHBTraceInfo traceTransactionResult __asm__("d_09d000fc");
extern const char s_0968ffd0[];
extern const char s_0968ffe0[];
extern const char s_0968fff8[];
extern const char s_0968ff9c[];
extern const char s_0968ffb4[];

class CProfileManagerCreateMEstorage : public CProfileManagerTransactionCommand {
public:
    virtual void performCommand() __asm__("FUN_0889ff70");
    virtual void transactionResult(const CHBDmsResult &result, const CHBVariant &insertId) __asm__("FUN_0889feb4");

private:
    CHBString m_ident;
};

void CProfileManagerCreateMEstorage::performCommand()
{
    CHBTrace trace(&tracePerformCommand);
    static const CHBString insertStorage(s_0968ffd0);
    if (m_transaction == 0) {
        m_transaction = m_dms->createTransaction(this, 0);
        if (m_transaction != 0) {
            CHBVariantListBuilder builder(2, 1);
            CHBVariant value;
            value = m_ident;
            builder.add(value);
            value = 1u;
            builder.add(value);
            CHBVariant arguments(builder.list());
            m_transaction->addStatement(insertStorage, 2, &arguments);
            m_transaction->execute();
        } else {
            trace.info(s_0968ffe0);
            m_handler->ansCreateMEstorage(0, 0);
        }
    } else {
        trace.info(s_0968fff8);
        m_handler->ansCreateMEstorage(0, 0);
    }
}

void CProfileManagerCreateMEstorage::transactionResult(const CHBDmsResult &result, const CHBVariant &insertId)
{
    CHBTrace trace(&traceTransactionResult);
    int ok = result.isOk();
    if (ok) {
        trace.info(s_0968ff9c);
        commit();
        m_handler->ansCreateMEstorage(1, insertId.toUInt());
    } else {
        trace.info(s_0968ffb4);
        m_handler->ansCreateMEstorage(0, 0);
        cancel();
    }
}
