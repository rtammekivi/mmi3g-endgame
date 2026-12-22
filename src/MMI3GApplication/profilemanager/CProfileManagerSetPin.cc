/* cflags: -gcc=3.3 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: .text.FUN_0889d6d4=0x0889d6d4 .text.FUN_0889d6f0=0x0889d6f0 _ZGVZN21CProfileManagerSetPin14performCommandEvE16deleteForeignPin=0x09d00000 _ZGVZN21CProfileManagerSetPin14performCommandEvE16updateProfilePin=0x09d00008 _ZN10CHBVariantC1ERK14CHBVariantList=0x08328f10 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZZN21CProfileManagerSetPin14performCommandEvE16deleteForeignPin=0x09d00014 _ZZN21CProfileManagerSetPin14performCommandEvE16updateProfilePin=0x09d00010 __tcf_0=0x0889d6d4 __tcf_1=0x0889d6f0 atexit=0x0804bfac */
#pragma interface

#include "CProfileManagerCommand.h"

extern const CHBTraceInfo tracePerformCommand __asm__("d_09cffff4");
extern const char s_0968f14c[];
extern const char s_0968f160[];
extern const char s_0968f174[];
extern const char s_0968f18c[];

class CProfileManagerSetPin : public CProfileManagerTransactionCommand {
public:
    virtual void performCommand() __asm__("FUN_0889d7b4");

private:
    unsigned m_profileId;
    CHBString m_pin;
};

void CProfileManagerSetPin::performCommand()
{
    CHBTrace trace(&tracePerformCommand);
    static const CHBString updateProfilePin(s_0968f14c);
    static const CHBString deleteForeignPin(s_0968f160);
    if (m_transaction == 0) {
        m_transaction = m_dms->createTransaction(this, 0);
        if (m_transaction != 0) {
            CHBVariantListBuilder builder(2, 1);
            CHBVariant value;
            value = m_pin;
            builder.add(value);
            value = m_profileId;
            builder.add(value);
            CHBVariant pinArguments(builder.list());
            m_transaction->addStatement(updateProfilePin, 0, &pinArguments);
            value = m_profileId;
            builder.add(value);
            CHBVariant foreignArguments(builder.list());
            m_transaction->addStatement(deleteForeignPin, 0, &foreignArguments);
            m_transaction->execute();
        } else {
            trace.info(s_0968f174);
            m_handler->ansSetPin(0);
        }
    } else {
        trace.info(s_0968f18c);
        m_handler->ansSetPin(0);
    }
}
