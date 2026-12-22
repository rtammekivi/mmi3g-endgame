/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZNK7CHBListI9CHBStringEixEi=0x0806c590 _ZN13CVCardQueriesC1Ei=0x088a33fc _ZN13CVCardQueriesD1Ev=0x088a2be8 _ZN13CVCardCommandC2EP20CVCardCommandHandler=0x088abc3c _ZN13CVCardCommandD2Ev=0x088abc8c _ZTV21CVCardSetUSBFileNames=0x09692968 _ZN21CVCardSetUSBFileNamesC1EP20CVCardCommandHandler=0x088ab704 _ZN21CVCardSetUSBFileNamesD1Ev=0x088ab47c _ZN21CVCardSetUSBFileNamesD0Ev=0x088ab41c _ZdlPv=0x0807e414 _ZN20CVCardCommandHandler18ansSetUSBFileNamesEi=0x088a9978 _ZN20CVCardCommandHandler25ansSetSdCardLeftFileNamesEi=0x088a99fc _ZN20CVCardCommandHandler26ansSetSdCardRightFileNamesEi=0x088a9a80 */

#pragma interface

#include "CVCardCommand.h"

extern const char createUsbText[] __asm__("s_09692a64");
extern const char createLeftText[] __asm__("s_09692a74");
extern const char createRightText[] __asm__("s_09692a8c");
extern const char insertUsbText[] __asm__("s_09692aa4");
extern const char insertLeftText[] __asm__("s_09692ab0");
extern const char insertRightText[] __asm__("s_09692ac4");
extern const char deleteUsbText[] __asm__("s_09692ad8");
extern const char deleteLeftText[] __asm__("s_09692ae8");
extern const char deleteRightText[] __asm__("s_09692b00");
extern const CHBTraceInfo tracePerformCommand __asm__("d_09d00388");
extern const char insertFileNameText[] __asm__("s_096929e0");
extern const char regionText[] __asm__("s_096929f0");
extern const char createTableText[] __asm__("s_096929f4");
extern const char deleteTableText[] __asm__("s_09692a08");
extern const char initFailedText[] __asm__("s_09692a1c");
extern const char busyText[] __asm__("s_09692a34");
extern const CHBTraceInfo traceTransactionResult __asm__("d_09d0037c");
extern const char resultOkText[] __asm__("s_096929ac");
extern const char resultFailedText[] __asm__("s_096929c4");

template <> const CHBString &CHBList<CHBString>::operator[](int i) const;

class CVCardSetUSBFileNames : public CVCardCommand {
public:
    CVCardSetUSBFileNames(CVCardCommandHandler *handler);
    virtual ~CVCardSetUSBFileNames();
    virtual void performCommand() __asm__("FUN_088ab4d4");
    virtual void transactionResult(const CHBDmsResult &result, const CHBVariant &insertId) __asm__("FUN_088ab370");

private:
    void respond(int ok) __asm__("FUN_088ab310");
    void commit()
    {
        if (m_transaction != 0) {
            m_transaction->release();
            m_transaction = 0;
        }
    }
    void rollback()
    {
        if (m_transaction != 0) {
            m_transaction->rollback();
            m_transaction->release();
            m_transaction = 0;
        }
    }

    CVCardQueries m_createQueries;
    CVCardQueries m_deleteQueries;
    CVCardQueries m_insertQueries;
    int m_storage;
    const CHBList<CHBString> *m_fileNames;
    CHBDmsSqlTransaction *m_transaction;
};

CVCardSetUSBFileNames::CVCardSetUSBFileNames(CVCardCommandHandler *handler)
    : CVCardCommand(handler), m_createQueries(3), m_deleteQueries(3), m_insertQueries(3), m_storage(STORAGE_USB),
      m_fileNames(0), m_transaction(0)
{
    m_createQueries.insert(STORAGE_USB, createUsbText);
    m_createQueries.insert(STORAGE_SD_CARD_LEFT, createLeftText);
    m_createQueries.insert(STORAGE_SD_CARD_RIGHT, createRightText);
    m_insertQueries.insert(STORAGE_USB, insertUsbText);
    m_insertQueries.insert(STORAGE_SD_CARD_LEFT, insertLeftText);
    m_insertQueries.insert(STORAGE_SD_CARD_RIGHT, insertRightText);
    m_deleteQueries.insert(STORAGE_USB, deleteUsbText);
    m_deleteQueries.insert(STORAGE_SD_CARD_LEFT, deleteLeftText);
    m_deleteQueries.insert(STORAGE_SD_CARD_RIGHT, deleteRightText);
}

CVCardSetUSBFileNames::~CVCardSetUSBFileNames()
{
    commit();
}

void CVCardSetUSBFileNames::performCommand()
{
    CHBTrace trace(&tracePerformCommand);
    CHBString createQuery(m_createQueries.valueAt(m_createQueries.find(m_storage)));
    CHBString insertQuery(m_insertQueries.valueAt(m_insertQueries.find(m_storage)));
    CHBString deleteQuery(m_deleteQueries.valueAt(m_deleteQueries.find(m_storage)));
    CHBString insertFileName(insertFileNameText);
    if (m_handler->region() == 3) {
        insertFileName += regionText;
        insertQuery += regionText;
    }
    CHBVariant fileName;
    if (m_transaction == 0) {
        m_transaction = m_dms->createTransaction(this, 0);
        if (m_transaction != 0) {
            m_transaction->addStatement(deleteQuery, 0, 0);
            m_transaction->addStatement(createQuery, 0, 0);
            m_transaction->addStatement(createTableText, 0, 0);
            const CHBList<CHBString> *fileNames = m_fileNames;
            if (fileNames != 0) {
                for (int i = 0; i < fileNames->count(); i++) {
                    fileName = (*fileNames)[i];
                    m_transaction->addStatement(insertFileName, 0, &fileName);
                }
            }
            m_transaction->addStatement(insertQuery, 0, 0);
            m_transaction->addStatement(deleteTableText, 0, 0);
            m_transaction->execute();
        } else {
            trace.info(initFailedText);
            respond(0);
        }
    } else {
        trace.info(busyText);
        respond(0);
    }
}

void CVCardSetUSBFileNames::transactionResult(const CHBDmsResult &result, const CHBVariant &)
{
    CHBTrace trace(&traceTransactionResult);
    int ok = result.isOk();
    if (ok) {
        trace.info(resultOkText);
        commit();
        respond(1);
    } else {
        trace.info(resultFailedText);
        respond(0);
        rollback();
    }
}

void CVCardSetUSBFileNames::respond(int ok)
{
    switch (m_storage) {
    case STORAGE_USB:
        m_handler->ansSetUSBFileNames(ok);
        break;
    case STORAGE_SD_CARD_LEFT:
        m_handler->ansSetSdCardLeftFileNames(ok);
        break;
    case STORAGE_SD_CARD_RIGHT:
        m_handler->ansSetSdCardRightFileNames(ok);
        break;
    }
}
