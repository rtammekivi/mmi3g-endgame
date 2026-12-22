#ifndef CPROFILEMANAGERCOMMAND_H
#define CPROFILEMANAGERCOMMAND_H

#include "CHBTrace.h"
#include "../addressbook/CHBDmsSqlClient.h"

#pragma interface

class CProfileManagerCommandHandler {
public:
    virtual void cmdCreateLOCstorage();
    virtual void cmdCreateMEstorage();
    virtual void cmdCreateSIMstorage();
    virtual void cmdCreateProfile();
    virtual void cmdUpdateProfile();
    virtual void cmdDeleteProfile();
    virtual void cmdDeleteAllProfiles();
    virtual void cmdSetView();
    virtual void cmdSetName();
    virtual void cmdSetPin();
    virtual void cmdSavePin();
    virtual void cmdInsertPhoneData();
    virtual void cmdMoveHomeProfile();
    virtual void cmdTidyOutStorages();
    virtual void cmdCompleteDbStartup();
    virtual void cmdRebuildOrder();
    virtual void ansCreateLOCstorage(int ok, unsigned storageId);
    virtual void ansCreateMEstorage(int ok, unsigned storageId);
    virtual void ansCreateSIMstorage(int ok, unsigned storageId);
    virtual void ansCreateProfile(int ok);
    virtual void ansUpdateProfile(int ok);
    virtual void ansDeleteProfile(int ok);
    virtual void ansDeleteAllProfiles(int ok);
    virtual void ansSetView(int ok, int storageId, int kind);
    virtual void ansSetName(int ok);
    virtual void ansSetPin(int ok);
    virtual void ansSavePin(int ok);
    virtual void ansInsertPhoneData(int ok);
    virtual void ansMoveHomeProfile(int ok);
    virtual void ansTidyOutStorages(int ok);
    virtual void ansCompleteDbStartup(int ok);
    virtual void ansRebuildOrder(int ok);
    virtual int region();
};

class CProfileManagerCommand : public CHBDmsSqlClientListener {
public:
    CProfileManagerCommand();
    virtual ~CProfileManagerCommand();
    virtual void performCommand();

protected:
    CHBDmsSqlClient *m_dms;
    CProfileManagerCommandHandler *m_handler;
};

class CProfileManagerTransactionCommand : public CProfileManagerCommand {
protected:
    void commit()
    {
        if (m_transaction != 0) {
            m_transaction->release();
            m_transaction = 0;
        }
    }
    void cancel()
    {
        if (m_transaction != 0) {
            m_transaction->rollback();
            m_transaction->release();
            m_transaction = 0;
        }
    }

    CHBDmsSqlTransaction *m_transaction;
};

void createWindowPerson(CHBDmsSqlTransaction *transaction, int region) __asm__("FUN_08883bc0");
void fillWindowPerson(CHBDmsSqlTransaction *transaction, int region) __asm__("FUN_08883afc");
void initializeTables(CHBDmsSqlTransaction *transaction, unsigned version) __asm__("FUN_0889b150");

#endif
