/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: .text.FUN_0889df24=0x0889df24 _ZGVZN22CProfileManagerSetView14performCommandEvE10getStorage=0x09d00060 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZZN22CProfileManagerSetView14performCommandEvE10getStorage=0x09d00068 __tcf_0=0x0889df24 atexit=0x0804bfac */
#pragma interface

#include "CProfileManagerCommand.h"

extern const CHBTraceInfo tracePerformCommand __asm__("d_09d00054");
extern const CHBTraceInfo traceValuesChanged __asm__("d_09d0003c");
extern const CHBTraceInfo traceTransactionResult __asm__("d_09d00048");
extern const char s_0968f3e0[];
extern const char s_0968f3f8[];
extern const char s_0968f40c[];
extern const char s_0968f428[];
extern const char s_0968f444[];
extern const char s_0968f45c[];
extern const char s_0968f478[];
extern const char s_0968f490[];
extern const char s_0968f4a4[];
extern const char s_0968f4c0[];
extern const char s_0968f4d8[];

unsigned columnNumber(CHBDmsSqlView *view, const CHBString &column) __asm__("FUN_08891800");

class CProfileManagerSetView : public CProfileManagerTransactionCommand {
public:
    virtual void performCommand() __asm__("FUN_0889df40");
    virtual void valuesChanged(CHBDmsSqlView *view) __asm__("FUN_0889dff0");
    virtual void transactionResult(const CHBDmsResult &result, const CHBVariant &insertId) __asm__("FUN_0889e1e0");

private:
    CHBDmsSqlView *m_view;
    unsigned m_profileId;
    unsigned m_storageId;
    int m_kind;
};

void CProfileManagerSetView::performCommand()
{
    CHBTrace trace(&tracePerformCommand);
    static const CHBString getStorage(s_0968f3e0);
    CHBVariant argument;
    argument = m_profileId;
    m_view = m_dms->createView(this, getStorage, 0, -1, 0, 0, &argument, -1);
}

void CProfileManagerSetView::valuesChanged(CHBDmsSqlView *view)
{
    CHBTrace trace(&traceValuesChanged);
    if (view == m_view && view->state() == 2) {
        m_storageId = columnNumber(view, s_0968f3f8);
        m_view->release();
        m_view = 0;
        if (m_storageId != 0) {
            if (m_transaction == 0) {
                m_transaction = m_dms->createTransaction(this, 0);
                if (m_transaction != 0) {
                    CHBVariant argument;
                    argument = m_profileId;
                    m_transaction->addStatement(s_0968f40c, 0, 0);
                    m_transaction->addStatement(s_0968f428, 0, &argument);
                    fillWindowPerson(m_transaction, m_handler->region());
                    if (m_kind != 3) {
                        m_transaction->addStatement(s_0968f444, 0, 0);
                        m_transaction->addStatement(s_0968f45c, 0, &argument);
                    }
                    m_transaction->execute();
                } else {
                    trace.info(s_0968f478);
                    m_handler->ansSetView(0, 0, m_kind);
                }
            } else {
                trace.info(s_0968f490);
                m_handler->ansSetView(0, 0, m_kind);
            }
        } else {
            trace.info(s_0968f4a4, m_profileId);
            m_handler->ansSetView(0, 0, m_kind);
        }
    }
}

void CProfileManagerSetView::transactionResult(const CHBDmsResult &result, const CHBVariant &insertId)
{
    CHBTrace trace(&traceTransactionResult);
    int ok = result.isOk();
    if (ok) {
        trace.info(s_0968f4c0);
        commit();
        m_handler->ansSetView(1, m_storageId, m_kind);
    } else {
        trace.info(s_0968f4d8);
        m_handler->ansSetView(0, 0, m_kind);
        cancel();
    }
}
