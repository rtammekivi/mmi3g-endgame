#ifndef CPROFILEMANAGERCOMMAND_H
#define CPROFILEMANAGERCOMMAND_H

#include "CHBTrace.h"
#include "../addressbook/CHBDmsSqlClient.h"

#pragma interface

class CProfileManagerCommand;
class CProfileManagerDeleteProfile;
class CProfileManagerPresCtrl;
class CProfileManagerSetView;

class CProfileIntList {
public:
    int count() const { return m_count; }
    int &operator[](int index) __asm__("FUN_0806baf8");
    const int &operator[](int index) const __asm__("FUN_080d3950");
    void removeAt(int index, int keep) __asm__("FUN_080dda68");
    int clear() __asm__("FUN_080d6bd4");
    void append(const int &value) __asm__("FUN_0806bec8");
    void resize(int count, const int &fill = 0) __asm__("FUN_0814b1e0");
    int indexOf(const unsigned &value) const __asm__("FUN_08073e94");

private:
    int m_count;
    int m_4[3];
};

class CProfileManagerCommandHandler {
public:
    CProfileManagerCommandHandler(CProfileManagerPresCtrl *presCtrl);
    virtual void cmdCreateLOCstorage();
    virtual void cmdCreateMEstorage(const CHBString &ident);
    virtual void cmdCreateSIMstorage(const CHBString &ident);
    virtual void cmdCreateProfile(unsigned profileId, const CHBString &name, unsigned locStorageId,
                                  unsigned meStorageId, unsigned simStorageId, unsigned newStorageId);
    virtual void cmdUpdateProfile(unsigned meStorageId, unsigned oldMeStorageId, unsigned simStorageId,
                                  unsigned oldSimStorageId);
    virtual void cmdDeleteProfile(const CProfileIntList *profiles, int homeProfile);
    virtual void cmdDeleteAllProfiles();
    virtual void cmdSetView(unsigned profileId, int kind);
    virtual void cmdSetName(unsigned profileId, const CHBString &name);
    virtual void cmdSetPin();
    virtual void cmdSavePin(unsigned homeProfile, unsigned activeProfile);
    virtual void cmdInsertPhoneData(unsigned profileId, unsigned meStorageId, unsigned simStorageId, unsigned limit,
                                    const CHBString &meHashcode, const CHBString &simHashcode);
    virtual void cmdMoveHomeProfile(unsigned oldProfileId, unsigned newProfileId, int copy, int remove);
    virtual void cmdTidyOutStorages();
    virtual void cmdCompleteDbStartup(unsigned version);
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
    virtual ~CProfileManagerCommandHandler();

private:
    CProfileManagerCommand *m_createLOCstorage;
    CProfileManagerCommand *m_createMEstorage;
    CProfileManagerCommand *m_createSIMstorage;
    CProfileManagerCommand *m_createProfile;
    CProfileManagerCommand *m_updateProfile;
    CProfileManagerDeleteProfile *m_deleteProfile;
    CProfileManagerCommand *m_deleteAllProfiles;
    CProfileManagerSetView *m_setView;
    CProfileManagerCommand *m_setName;
    CProfileManagerCommand *m_setPin;
    CProfileManagerCommand *m_savePin;
    CProfileManagerCommand *m_insertPhoneData;
    CProfileManagerCommand *m_moveHomeProfile;
    CProfileManagerCommand *m_tidyOutStorages;
    CProfileManagerCommand *m_completeDbStartup;
    CProfileManagerCommand *m_rebuildOrder;
    CProfileManagerPresCtrl *m_presCtrl;
};

class CProfileManagerCommand : public CHBDmsSqlClientListener {
public:
    CProfileManagerCommand(CProfileManagerCommandHandler *handler = 0);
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
