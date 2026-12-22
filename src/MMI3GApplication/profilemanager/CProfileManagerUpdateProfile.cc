/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CHBVariantC1ERK14CHBVariantList=0x08328f10 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#pragma interface

#include "CProfileManagerCommand.h"

extern const CHBTraceInfo tracePerformCommand __asm__("d_09d000b4");
extern const char s_0968fae0[];
extern const char s_0968fb14[];
extern const char s_0968fb28[];
extern const char s_0968fb44[];
extern const char s_0968fb54[];
extern const char s_0968fb88[];
extern const char s_0968fb9c[];
extern const char s_0968fbb0[];
extern const char s_0968fbc8[];

class CProfileManagerUpdateProfile : public CProfileManagerTransactionCommand {
public:
    virtual void performCommand() __asm__("FUN_0889f1ec");

private:
    unsigned m_newMeStorageId;
    unsigned m_oldMeStorageId;
    unsigned m_newSimStorageId;
    unsigned m_oldSimStorageId;
};

void CProfileManagerUpdateProfile::performCommand()
{
    CHBTrace trace(&tracePerformCommand);
    if (m_transaction == 0) {
        m_transaction = m_dms->createTransaction(this, 0);
        if (m_transaction != 0) {
            if (m_oldMeStorageId != 0) {
                CHBVariantListBuilder builder(4, 1);
                CHBVariant value;
                value.set(m_newMeStorageId);
                builder.add(value);
                value.set(m_oldMeStorageId);
                builder.add(value);
                CHBVariant arguments(builder.list());
                trace.info(s_0968fae0, m_oldMeStorageId, m_newMeStorageId);
                m_transaction->addStatement(s_0968fb14, 0, &arguments);
                value.set(m_oldMeStorageId);
                trace.info(s_0968fb28, m_oldMeStorageId);
                m_transaction->addStatement(s_0968fb44, 0, &value);
            }
            if (m_oldSimStorageId != 0) {
                CHBVariantListBuilder builder(4, 1);
                CHBVariant value;
                value.set(m_newSimStorageId);
                builder.add(value);
                value.set(m_oldSimStorageId);
                builder.add(value);
                CHBVariant arguments(builder.list());
                trace.info(s_0968fb54, m_oldSimStorageId, m_newSimStorageId);
                m_transaction->addStatement(s_0968fb88, 0, &arguments);
                value.set(m_oldSimStorageId);
                trace.info(s_0968fb28, m_oldSimStorageId);
                m_transaction->addStatement(s_0968fb44, 0, &value);
            }
            if (m_oldMeStorageId != 0 || m_oldSimStorageId != 0)
                m_transaction->addStatement(s_0968fb9c, 0, 0);
            fillWindowPerson(m_transaction, m_handler->region());
            m_transaction->execute();
        } else {
            trace.info(s_0968fbb0);
            m_handler->ansUpdateProfile(0);
        }
    } else {
        trace.info(s_0968fbc8);
        m_handler->ansUpdateProfile(0);
    }
}
