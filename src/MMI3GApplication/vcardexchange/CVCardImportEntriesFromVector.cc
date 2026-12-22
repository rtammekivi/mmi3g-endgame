/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBSqlRowC1Ev=0x08f5b518 _ZN9CHBSqlRowD1Ev=0x08f5b550 _ZN12CHBSqlColumnC1Ev=0x08f5b138 _ZNK7CHBListIP17CAddressbookEntryEixEi=0x088aa344 _ZN16CAddressbookNaviC1Ev=0x085bfd98 _ZN16CAddressbookNaviD1Ev=0x085bfd48 _ZN17CAddressbookPhoneC1Ev=0x085bd1a8 _ZN17CAddressbookPhoneD1Ev=0x085bd210 _ZN19CAddressbookAddressC1Ev=0x085bf414 _ZN19CAddressbookAddressD1Ev=0x085bf4d0 */

#pragma interface

#include "CVCardCommand.h"

extern const CHBTraceInfo tracePerformCommand __asm__("d_09d00334");
extern const char selectSizeText[] __asm__("s_096923dc");
extern const char commandFailedText[] __asm__("s_096923f8");
extern const char commandBusyText[] __asm__("s_09692408");
extern const CHBTraceInfo traceImportNextEntries __asm__("d_09d00310");
extern const CHBTraceInfo traceTransactionResult __asm__("d_09d0031c");
extern const char resultOkText[] __asm__("s_09692418");
extern const char resultFailedText[] __asm__("s_09692430");

typedef CHBList<CAddressbookEntry *> CVCardEntryList;

template <> CAddressbookEntry *const &CVCardEntryList::operator[](int i) const;

class CVCardImportEntriesFromVector : public CVCardCommand {
public:
    virtual void performCommand() __asm__("FUN_088aa130");
    virtual void transactionResult(const CHBDmsResult &result, const CHBVariant &insertId) __asm__("FUN_088aa5a8");

private:
    bool readLocSize(CHBDmsSqlView &view, unsigned &size, unsigned &storageId) __asm__("FUN_088aa220");
    void importNextEntries() __asm__("FUN_088aa378");

    int hasNext(unsigned imported) const { return m_index < m_count && imported < 50; }

    CHBDmsSqlView *m_view;
    CHBDmsSqlTransaction *m_transaction;
    unsigned m_profileId;
    unsigned m_maxEntries;
    unsigned m_index;
    const CVCardEntryList *m_entries;
    int m_36;
    int m_type;
    unsigned m_count;
};

void CVCardImportEntriesFromVector::performCommand()
{
    CHBTrace trace(&tracePerformCommand);
    if (m_view == 0) {
        CHBVariant profileId;
        profileId = m_profileId;
        m_view = m_dms->createView(this, selectSizeText, 0, -1, 0, 0, &profileId, -1);
        if (m_view == 0) {
            trace.error(commandFailedText);
            m_handler->ansImportEntriesFromVector(0, 0);
        }
    } else {
        trace.error(commandBusyText);
        m_handler->ansImportEntriesFromVector(0, 0);
    }
}

bool CVCardImportEntriesFromVector::readLocSize(CHBDmsSqlView &view, unsigned &size, unsigned &storageId)
{
    CHBSqlRow row;
    CHBSqlColumn column;
    const CHBSqlColumns *columns = view.columns();
    if (columns == 0)
        return false;
    if (columns->count() != 4)
        return false;
    if (view.status() != 1)
        return false;
    if (CHBSqlRowIndex(0) != view.fetchRow(0, &row))
        return false;
    size = row.value(0).toUInt();
    storageId = row.value(3).toUInt();
    return true;
}

void CVCardImportEntriesFromVector::importNextEntries()
{
    CHBTrace trace(&traceImportNextEntries);
    if (m_index > m_count) {
        m_handler->ansImportEntriesFromVector(1, m_count);
    } else if (m_transaction == 0) {
        m_transaction = m_dms->createTransaction(this, 0);
        if (m_transaction != 0) {
            if (m_index == m_count) {
                rebuildOrder(m_transaction, m_handler->region());
                m_index++;
            } else {
                for (unsigned n = 0; hasNext(n); m_index++, n++) {
                    CAddressbookEntry *entry = (*m_entries)[m_index];
                    insertPerson(m_type, *entry, 0, *m_transaction);
                    CAddressbookPhone phone;
                    int i;
                    for (i = 0; i < 5; i++) {
                        entry->phone(phone, i);
                        if (phone.number().length() != 0)
                            insertPhone(entry->id(), phone, 0, *m_transaction);
                    }
                    CAddressbookAddress address;
                    CAddressbookNavi navi;
                    for (i = 0; i < 2; i++) {
                        entry->address(address, i);
                        entry->navi(navi, i);
                        insertAddress(entry->id(), address, navi, 0, *m_transaction);
                    }
                }
            }
            m_transaction->execute();
        }
    } else {
        trace.info(commandBusyText);
        m_handler->ansImportEntriesFromVector(0, 0);
    }
}

void CVCardImportEntriesFromVector::transactionResult(const CHBDmsResult &result, const CHBVariant &)
{
    CHBTrace trace(&traceTransactionResult);
    if (result.isOk()) {
        trace.info(resultOkText);
        release(m_transaction);
        importNextEntries();
    } else {
        trace.error(resultFailedText);
        cancel(m_transaction);
        m_handler->ansImportEntriesFromVector(0, 0);
    }
}
