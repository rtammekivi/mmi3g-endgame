/* cflags: -gcc=3.3 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: .text.FUN_0889db40=0x0889db40 _ZGVZN22CProfileManagerSetName14performCommandEvE17updateProfileName=0x09d00030 _ZN10CHBVariantC1ERK14CHBVariantList=0x08328f10 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZZN22CProfileManagerSetName14performCommandEvE17updateProfileName=0x09d00038 __tcf_0=0x0889db40 atexit=0x0804bfac */
#pragma interface

#include "CProfileManagerCommand.h"

extern const CHBTraceInfo tracePerformCommand __asm__("d_09d00024");
extern const char s_0968f2b8[];
extern const char s_0968f2cc[];
extern const char s_0968f2e4[];

class CProfileManagerSetName : public CProfileManagerTransactionCommand {
public:
    virtual void performCommand() __asm__("FUN_0889dc04");

private:
    unsigned m_profileId;
    CHBString m_name;
};

void CProfileManagerSetName::performCommand()
{
    CHBTrace trace(&tracePerformCommand);
    static const CHBString updateProfileName(s_0968f2b8);
    if (m_transaction == 0) {
        m_transaction = m_dms->createTransaction(this, 0);
        if (m_transaction != 0) {
            CHBVariantListBuilder builder(2, 1);
            CHBVariant value;
            value = m_name;
            builder.add(value);
            value = m_profileId;
            builder.add(value);
            CHBVariant arguments(builder.list());
            m_transaction->addStatement(updateProfileName, 0, &arguments);
            m_transaction->execute();
        } else {
            trace.info(s_0968f2cc);
            m_handler->ansSetName(0);
        }
    } else {
        trace.info(s_0968f2e4);
        m_handler->ansSetName(0);
    }
}
