/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN21CProfileManagerSetPinC1EP29CProfileManagerCommandHandler=0x0889d5f8 _ZN22CProfileManagerSavePinC1EP29CProfileManagerCommandHandler=0x0889d250 _ZN22CProfileManagerSetNameC1EP29CProfileManagerCommandHandler=0x0889da64 _ZN22CProfileManagerSetViewC1EP29CProfileManagerCommandHandler=0x0889de40 _ZN27CProfileManagerRebuildOrderC1EP29CProfileManagerCommandHandler=0x0889ad24 _ZN28CProfileManagerCreateProfileC1EP29CProfileManagerCommandHandler=0x0889f59c _ZN28CProfileManagerDeleteProfileC1EP29CProfileManagerCommandHandler=0x0889ec10 _ZN28CProfileManagerUpdateProfileC1EP29CProfileManagerCommandHandler=0x0889f08c _ZN29CProfileManagerCommandHandlerC1EP23CProfileManagerPresCtrl=0x08899900 _ZN29CProfileManagerCommandHandlerD0Ev=0x08899be4 _ZN29CProfileManagerCommandHandlerD1Ev=0x08899ab4 _ZN30CProfileManagerCreateMEstorageC1EP29CProfileManagerCommandHandler=0x0889fdc0 _ZN30CProfileManagerInsertPhoneDataC1EP29CProfileManagerCommandHandler=0x0889cb94 _ZN30CProfileManagerMoveHomeProfileC1EP29CProfileManagerCommandHandler=0x0889bcb0 _ZN30CProfileManagerTidyOutStoragesC1EP29CProfileManagerCommandHandler=0x0889b96c _ZN31CProfileManagerCreateLOCstorageC1EP29CProfileManagerCommandHandler=0x088a01b0 _ZN31CProfileManagerCreateSIMstorageC1EP29CProfileManagerCommandHandler=0x0889f9d0 _ZN32CProfileManagerCompleteDbStartupC1EP29CProfileManagerCommandHandler=0x0889aff8 _ZN32CProfileManagerDeleteAllProfilesC1EP29CProfileManagerCommandHandler=0x0889e378 _ZTV29CProfileManagerCommandHandler=0x0968d94c _ZdlPv=0x0807e414 _Znwj=0x0807e738 */
#include "CProfileManagerCommand.h"

class CProfileManagerCreateLOCstorage : public CProfileManagerCommand {
public:
    CProfileManagerCreateLOCstorage(CProfileManagerCommandHandler *handler);

private:
    int m_12;
};

class CProfileManagerCreateMEstorage : public CProfileManagerCommand {
public:
    CProfileManagerCreateMEstorage(CProfileManagerCommandHandler *handler);

private:
    int m_12[2];
};

class CProfileManagerCreateSIMstorage : public CProfileManagerCommand {
public:
    CProfileManagerCreateSIMstorage(CProfileManagerCommandHandler *handler);

private:
    int m_12[2];
};

class CProfileManagerCreateProfile : public CProfileManagerCommand {
public:
    CProfileManagerCreateProfile(CProfileManagerCommandHandler *handler);

private:
    int m_12[7];
};

class CProfileManagerUpdateProfile : public CProfileManagerCommand {
public:
    CProfileManagerUpdateProfile(CProfileManagerCommandHandler *handler);

private:
    int m_12[5];
};

class CProfileManagerDeleteProfile : public CProfileManagerCommand {
public:
    CProfileManagerDeleteProfile(CProfileManagerCommandHandler *handler);

private:
    int m_12[3];
};

class CProfileManagerDeleteAllProfiles : public CProfileManagerCommand {
public:
    CProfileManagerDeleteAllProfiles(CProfileManagerCommandHandler *handler);

private:
    int m_12[6];
};

class CProfileManagerSetView : public CProfileManagerCommand {
public:
    CProfileManagerSetView(CProfileManagerCommandHandler *handler);

private:
    int m_12[5];
};

class CProfileManagerSetName : public CProfileManagerCommand {
public:
    CProfileManagerSetName(CProfileManagerCommandHandler *handler);

private:
    int m_12[3];
};

class CProfileManagerSetPin : public CProfileManagerCommand {
public:
    CProfileManagerSetPin(CProfileManagerCommandHandler *handler);

private:
    int m_12[3];
};

class CProfileManagerSavePin : public CProfileManagerCommand {
public:
    CProfileManagerSavePin(CProfileManagerCommandHandler *handler);

private:
    int m_12[3];
};

class CProfileManagerInsertPhoneData : public CProfileManagerCommand {
public:
    CProfileManagerInsertPhoneData(CProfileManagerCommandHandler *handler);

private:
    int m_12[15];
};

class CProfileManagerMoveHomeProfile : public CProfileManagerCommand {
public:
    CProfileManagerMoveHomeProfile(CProfileManagerCommandHandler *handler);

private:
    int m_12[6];
};

class CProfileManagerTidyOutStorages : public CProfileManagerCommand {
public:
    CProfileManagerTidyOutStorages(CProfileManagerCommandHandler *handler);

private:
    int m_12[2];
};

class CProfileManagerCompleteDbStartup : public CProfileManagerCommand {
public:
    CProfileManagerCompleteDbStartup(CProfileManagerCommandHandler *handler);

private:
    int m_12[2];
};

class CProfileManagerRebuildOrder : public CProfileManagerCommand {
public:
    CProfileManagerRebuildOrder(CProfileManagerCommandHandler *handler);

private:
    int m_12;
};

CProfileManagerCommandHandler::CProfileManagerCommandHandler(CProfileManagerPresCtrl *presCtrl)
    : m_presCtrl(presCtrl)
{
    m_createLOCstorage = new CProfileManagerCreateLOCstorage(this);
    m_createMEstorage = new CProfileManagerCreateMEstorage(this);
    m_createSIMstorage = new CProfileManagerCreateSIMstorage(this);
    m_createProfile = new CProfileManagerCreateProfile(this);
    m_updateProfile = new CProfileManagerUpdateProfile(this);
    m_deleteProfile = new CProfileManagerDeleteProfile(this);
    m_deleteAllProfiles = new CProfileManagerDeleteAllProfiles(this);
    m_setView = new CProfileManagerSetView(this);
    m_setName = new CProfileManagerSetName(this);
    m_setPin = new CProfileManagerSetPin(this);
    m_savePin = new CProfileManagerSavePin(this);
    m_insertPhoneData = new CProfileManagerInsertPhoneData(this);
    m_moveHomeProfile = new CProfileManagerMoveHomeProfile(this);
    m_tidyOutStorages = new CProfileManagerTidyOutStorages(this);
    m_completeDbStartup = new CProfileManagerCompleteDbStartup(this);
    m_rebuildOrder = new CProfileManagerRebuildOrder(this);
}

CProfileManagerCommandHandler::~CProfileManagerCommandHandler()
{
    delete m_createLOCstorage;
    m_createLOCstorage = 0;
    delete m_createMEstorage;
    m_createMEstorage = 0;
    delete m_createSIMstorage;
    m_createSIMstorage = 0;
    delete m_createProfile;
    m_createProfile = 0;
    delete m_updateProfile;
    m_updateProfile = 0;
    delete m_deleteProfile;
    m_deleteProfile = 0;
    delete m_deleteAllProfiles;
    m_deleteAllProfiles = 0;
    delete m_setView;
    m_setView = 0;
    delete m_setName;
    m_setName = 0;
    delete m_setPin;
    m_setPin = 0;
    delete m_savePin;
    m_savePin = 0;
    delete m_insertPhoneData;
    m_insertPhoneData = 0;
    delete m_moveHomeProfile;
    m_moveHomeProfile = 0;
    delete m_tidyOutStorages;
    m_tidyOutStorages = 0;
    delete m_completeDbStartup;
    m_completeDbStartup = 0;
    delete m_rebuildOrder;
    m_rebuildOrder = 0;
}
