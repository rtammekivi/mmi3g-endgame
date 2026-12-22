/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN10CHBVariantC1ERK14CHBVariantList=0x08328f10 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN12CHBSqlColumnC1Ev=0x08f5b138 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBSqlRowC1Ev=0x08f5b518 _ZN9CHBSqlRowD1Ev=0x08f5b550 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#pragma interface

#include "CProfileManagerCommand.h"

extern const CHBTraceInfo tracePerformCommand __asm__("d_09d00084");
extern const CHBTraceInfo traceDeleteAllProfiles __asm__("d_09d0006c");
extern const char s_0968f62c[];
extern const char s_0968f644[];
extern const char s_0968f654[];
extern const char s_0968f698[];
extern const char s_0968f6ac[];
extern const char s_0968f6bc[];
extern const char s_0968f6dc[];
extern const char s_0968f6fc[];
extern const char s_0968f710[];
extern const char s_0968f72c[];
extern const char s_0968f744[];

class CProfileManagerDeleteAllProfiles : public CProfileManagerTransactionCommand {
public:
    virtual void performCommand() __asm__("FUN_0889e470");
    virtual void valuesChanged(CHBDmsSqlView *view) __asm__("FUN_0889eac4");

private:
    bool readConnectedDevice(CHBDmsSqlView *view, CHBString &name, CHBString &meIdent, CHBString &simIdent)
        __asm__("FUN_0889e608");
    void deleteAllProfiles() __asm__("FUN_0889e778");

    CHBDmsSqlView *m_view;
    CHBString m_name;
    CHBString m_meIdent;
    CHBString m_simIdent;
    unsigned m_profileId;
};

void CProfileManagerDeleteAllProfiles::performCommand()
{
    CHBTrace trace(&tracePerformCommand);
    if (m_view == 0) {
        CHBVariant argument;
        argument = m_profileId;
        m_view = m_dms->createView(this, s_0968f62c, 0, -1, 0, 0, &argument, -1);
        if (m_view == 0) {
            trace.error(s_0968f644);
            m_handler->ansDeleteAllProfiles(0);
        }
    } else {
        trace.error(s_0968f654);
        m_handler->ansDeleteAllProfiles(0);
    }
}

bool CProfileManagerDeleteAllProfiles::readConnectedDevice(CHBDmsSqlView *view, CHBString &name, CHBString &meIdent,
                                                           CHBString &simIdent)
{
    CHBSqlRow row;
    CHBSqlColumn column;
    const CHBSqlColumns *columns = view->columns();
    if (columns == 0)
        return false;
    if (columns->count() != 3)
        return false;
    if (view->status() != 1)
        return false;
    if (CHBSqlRowIndex(0) != view->fetchRow(0, &row))
        return false;
    name = row.value(0).toPlainString();
    meIdent = row.value(1).toPlainString();
    simIdent = row.value(2).toPlainString();
    return true;
}

void CProfileManagerDeleteAllProfiles::deleteAllProfiles()
{
    CHBTrace trace(&traceDeleteAllProfiles);
    if (m_transaction == 0) {
        m_transaction = m_dms->createTransaction(this, 0);
        if (m_transaction != 0) {
            m_transaction->addStatement(s_0968f698, 0, 0);
            initializeTables(m_transaction, 0);
            if (!m_meIdent.isEmpty()) {
                CHBVariantListBuilder builder(2, 1);
                CHBVariant value;
                value = m_meIdent;
                builder.add(value);
                value = 1u;
                builder.add(value);
                CHBVariant arguments(builder.list());
                m_transaction->addStatement(s_0968f6ac, 2, &arguments);
                m_transaction->addStatement(s_0968f6bc, 0, 0);
            }
            if (!m_simIdent.isEmpty()) {
                CHBVariantListBuilder builder(2, 1);
                CHBVariant value;
                value = m_simIdent;
                builder.add(value);
                value = 2u;
                builder.add(value);
                CHBVariant arguments(builder.list());
                m_transaction->addStatement(s_0968f6ac, 2, &arguments);
                m_transaction->addStatement(s_0968f6dc, 0, 0);
            }
            if (!m_name.isEmpty()) {
                CHBVariantListBuilder builder(2, 1);
                CHBVariant value;
                value = m_name;
                builder.add(value);
                value = 2u;
                builder.add(value);
                CHBVariant arguments(builder.list());
                m_transaction->addStatement(s_0968f6fc, 0, &arguments);
                m_transaction->addStatement(s_0968f710, 0, &arguments);
            }
            m_transaction->execute();
        } else {
            trace.info(s_0968f72c);
            m_handler->ansDeleteAllProfiles(0);
        }
    } else {
        trace.info(s_0968f744);
        m_handler->ansDeleteAllProfiles(0);
    }
}

void CProfileManagerDeleteAllProfiles::valuesChanged(CHBDmsSqlView *view)
{
    if (view == m_view && view->state() == 2) {
        readConnectedDevice(m_view, m_name, m_meIdent, m_simIdent);
        m_view->release();
        m_view = 0;
        deleteAllProfiles();
    }
}
