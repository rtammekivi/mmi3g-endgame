/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CHBVariantC1ERK14CHBVariantList=0x08328f10 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#pragma interface

#include "CProfileManagerCommand.h"

extern const CHBTraceInfo tracePerformCommand __asm__("d_09d000cc");
extern const char s_0968fd00[];
extern const char s_0968fd18[];
extern const char s_0968fd30[];

extern const CHBString emptyString __asm__("d_09a6b4c0");

class CProfileManagerCreateProfile : public CProfileManagerTransactionCommand {
public:
    virtual void performCommand() __asm__("FUN_0889f73c");

private:
    unsigned m_profileId;
    CHBString m_name;
    unsigned m_meStorageId;
    unsigned m_locStorageId;
    unsigned m_simStorageId;
    unsigned m_dlStorageId;
};

void CProfileManagerCreateProfile::performCommand()
{
    CHBTrace trace(&tracePerformCommand);
    if (m_transaction == 0) {
        m_transaction = m_dms->createTransaction(this, 0);
        if (m_transaction != 0) {
            CHBVariantListBuilder builder(4, 1);
            CHBVariant value;
            value = m_profileId;
            builder.add(value);
            value = m_name;
            builder.add(value);
            value = m_name;
            builder.add(value);
            value = emptyString;
            builder.add(value);
            value = m_locStorageId;
            builder.add(value);
            value = m_simStorageId;
            builder.add(value);
            value = m_meStorageId;
            builder.add(value);
            value = m_dlStorageId;
            builder.add(value);
            CHBVariant arguments(builder.list());
            m_transaction->addStatement(s_0968fd00, 0, &arguments);
            m_transaction->execute();
        } else {
            trace.info(s_0968fd18);
            m_handler->ansCreateProfile(0);
        }
    } else {
        trace.info(s_0968fd30);
        m_handler->ansCreateProfile(0);
    }
}
