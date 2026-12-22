#ifndef CVCARDCOMMAND_H
#define CVCARDCOMMAND_H

#include "../addressbook/CAddressbookCommand.h"
#include "../addressbook/CAddressbookEntry.h"
#include "CHBList.h"

#pragma interface

class CVCardCommand;
class CVCardFileNames;
class CVCardExchangePresCtrl;

enum EVCardStorage {
    STORAGE_USB = 7,
    STORAGE_SD_CARD_LEFT,
    STORAGE_SD_CARD_RIGHT
};

class CVCardQueries {
public:
    CVCardQueries(int capacity);
    ~CVCardQueries();
    int find(const int &type) const __asm__("FUN_088a4234");
    const CHBString &valueAt(int index) const __asm__("FUN_088a252c");
    void insert(const int &type, const CHBString &query) __asm__("FUN_088a4964");

private:
    int m_0[7];
};

class CVCardCommandHandlerBase {
public:
    virtual ~CVCardCommandHandlerBase();
    virtual int region();
    virtual void ansGetEntry(int error);
};

class CVCardCommandHandler : public CVCardCommandHandlerBase {
public:
    CVCardCommandHandler(CVCardExchangePresCtrl *presCtrl);
    virtual ~CVCardCommandHandler();
    virtual int region();
    virtual void ansGetEntry(int error) __asm__("FUN_088a9b74");
    void setUSBFileNames(const CVCardFileNames &names) __asm__("FUN_088a9844");
    void setSdCardLeftFileNames(const CVCardFileNames &names) __asm__("FUN_088a9870");
    void setSdCardRightFileNames(const CVCardFileNames &names) __asm__("FUN_088a989c");
    void moveFromBtInbox(const CHBList<long long> &ids, int storage) __asm__("FUN_088a98f0");
    void importEntriesFromVector(int storage, int maxEntries, const CHBList<CAddressbookEntry *> &entries)
        __asm__("FUN_088a9918");
    void getEntry(const CAddressbookEntry &entry) __asm__("FUN_088a9940");
    void ansSetUSBFileNames(int ok);
    void ansSetSdCardLeftFileNames(int ok);
    void ansSetSdCardRightFileNames(int ok);
    void ansDeleteUSBFileNames(int ok) __asm__("FUN_088a9968");
    void ansImportEntriesFromOadb(int ok) __asm__("FUN_088a9b04");
    void ansMoveFromBtInbox(int ok) __asm__("FUN_088a9b64");
    void ansImportEntriesFromVector(int ok, int imported) __asm__("FUN_088a9e7c");

private:
    CHBDmsSqlClientListener *m_deleteFileNames;
    CHBDmsSqlClientListener *m_setUSBFileNames;
    CHBDmsSqlClientListener *m_setSdCardLeftFileNames;
    CHBDmsSqlClientListener *m_setSdCardRightFileNames;
    CHBDmsSqlClientListener *m_importFromOadb;
    CHBDmsSqlClientListener *m_moveFromBtInbox;
    CHBDmsSqlClientListener *m_importFromVector;
    CHBDmsSqlClientListener *m_getEntry;
    CVCardExchangePresCtrl *m_presCtrl;
};

class CVCardCommand : public CHBDmsSqlClientListener {
public:
    CVCardCommand(CVCardCommandHandler *handler = 0);
    virtual ~CVCardCommand();
    virtual void performCommand();

protected:
    void release(CHBDmsSqlTransaction *&transaction)
    {
        if (transaction != 0) {
            transaction->release();
            transaction = 0;
        }
    }
    void cancel(CHBDmsSqlTransaction *&transaction)
    {
        if (transaction != 0) {
            transaction->rollback();
            transaction->release();
            transaction = 0;
        }
    }

    CHBDmsSqlClient *m_dms;
    CVCardCommandHandler *m_handler;
};

#endif
