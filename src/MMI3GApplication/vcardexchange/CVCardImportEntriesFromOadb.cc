/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CHBVariantC1ERK14CHBVariantList=0x08328f10 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZNK7CHBListIxEixEi=0x0887dcbc _ZN9CHBSqlRowC1Ev=0x08f5b518 _ZN9CHBSqlRowD1Ev=0x08f5b550 _ZN7CHBListIxEC1Ev=0x08787ffc _ZN7CHBListIxED1Ev=0x08788060 _ZN7CHBListIxE6resizeEiRKx=0x087d1cac _ZN7CHBListIxE6appendERKx=0x08789b58 */

#pragma interface
#define CHBLIST_CTOR_OUT_OF_LINE

#include "CVCardCommand.h"

extern const CHBTraceInfo tracePerformCommand __asm__("d_09d00370");
extern const char selectIdsText[] __asm__("s_09692760");
extern const char commandFailedText[] __asm__("s_0969277c");
extern const char commandBusyText[] __asm__("s_0969278c");
extern const CHBTraceInfo traceTransactionResult __asm__("d_09d00364");
extern const char resultOkText[] __asm__("s_0969279c");
extern const char resultFailedText[] __asm__("s_096927b4");
extern const CHBTraceInfo traceImportEntries __asm__("d_09d00358");
extern const char importPersonText[] __asm__("s_096927f0");
extern const char importPhoneText[] __asm__("s_09692800");
extern const char importAddressText[] __asm__("s_09692810");
extern const char rebuildOrderText[] __asm__("s_09692820");
extern const char initFailedText[] __asm__("s_0969283c");
extern const char busyText[] __asm__("s_09692854");

template <> CHBList<long long>::CHBList();
template <> CHBList<long long>::~CHBList();
template <> const long long &CHBList<long long>::operator[](int i) const;
template <> void CHBList<long long>::resize(int n, const long long &fill);
template <> void CHBList<long long>::append(const long long &value);

class CVCardImportEntriesFromOadb : public CVCardCommand {
public:
    virtual void performCommand() __asm__("FUN_088aacf0");
    virtual void transactionResult(const CHBDmsResult &result, const CHBVariant &insertId) __asm__("FUN_088aaddc");
    virtual void valuesChanged(CHBDmsSqlView *view) __asm__("FUN_088ab18c");

private:
    bool readIds(CHBDmsSqlView &view, CHBList<long long> &ids) __asm__("FUN_088aae80");
    void importEntries(const CHBList<long long> &ids) __asm__("FUN_088aaf7c");

    unsigned m_deviceId;
    unsigned m_storageId;
    CHBDmsSqlView *m_view;
    CHBDmsSqlTransaction *m_transaction;
};

void CVCardImportEntriesFromOadb::performCommand()
{
    CHBTrace trace(&tracePerformCommand);
    if (m_view == 0) {
        CHBVariant deviceId;
        deviceId = m_deviceId;
        m_view = m_dms->createView(this, selectIdsText, 0, -1, 0, 0, &deviceId, -1);
        if (m_view == 0) {
            trace.info(commandFailedText);
            m_handler->ansImportEntriesFromOadb(0);
        }
    } else {
        trace.info(commandBusyText);
        m_handler->ansImportEntriesFromOadb(0);
    }
}

void CVCardImportEntriesFromOadb::transactionResult(const CHBDmsResult &result, const CHBVariant &)
{
    CHBTrace trace(&traceTransactionResult);
    int ok = result.isOk();
    if (ok) {
        trace.info(resultOkText);
        release(m_transaction);
        m_handler->ansImportEntriesFromOadb(1);
    } else {
        trace.info(resultFailedText);
        m_handler->ansImportEntriesFromOadb(0);
        cancel(m_transaction);
    }
}

bool CVCardImportEntriesFromOadb::readIds(CHBDmsSqlView &view, CHBList<long long> &ids)
{
    CHBSqlRow row;
    const CHBSqlColumns *columns = view.columns();
    if (columns == 0)
        return false;
    if (columns->count() != 1)
        return false;
    ids.resize(0, 0);
    for (unsigned i = 0; i < (unsigned)view.status(); i++) {
        if (CHBSqlRowIndex(0) != view.fetchRow(i, &row))
            return false;
        ids.append(row.value(0).toInt64());
    }
    return true;
}

void CVCardImportEntriesFromOadb::importEntries(const CHBList<long long> &ids)
{
    CHBTrace trace(&traceImportEntries);
    if (m_transaction == 0) {
        m_transaction = m_dms->createTransaction(this, 0);
        if (m_transaction != 0) {
            for (int i = 0; i < ids.count(); i++) {
                CHBVariantListBuilder builder(2, 1);
                CHBVariant value;
                value = m_storageId;
                builder.add(value);
                value = (unsigned)ids[i];
                builder.add(value);
                CHBVariant arguments(builder.list());
                m_transaction->addStatement(importPersonText, 2, &arguments);
                m_transaction->addStatement(importPhoneText, 0, &value);
                m_transaction->addStatement(importAddressText, 0, &value);
            }
            if (ids.count() > 0)
                m_transaction->addStatement(rebuildOrderText, 0, 0);
            m_transaction->execute();
        } else {
            trace.info(initFailedText);
            m_handler->ansImportEntriesFromOadb(0);
        }
    } else {
        trace.info(busyText);
        m_handler->ansImportEntriesFromOadb(0);
    }
}

void CVCardImportEntriesFromOadb::valuesChanged(CHBDmsSqlView *view)
{
    if (m_view != 0 && view == m_view && view->state() == 2) {
        CHBList<long long> ids;
        int ok = readIds(*m_view, ids);
        m_view->release();
        m_view = 0;
        if (!ok)
            m_handler->ansImportEntriesFromOadb(0);
        else
            importEntries(ids);
    }
}
