/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN29CProfileManagerCommandHandler10ansSetViewEiii=0x0889a528 _ZN29CProfileManagerCommandHandler10cmdSetViewEji=0x08899f74 _ZN29CProfileManagerCommandHandler15ansRebuildOrderEi=0x0889a928 _ZN29CProfileManagerCommandHandler16ansCreateProfileEi=0x0889a45c _ZN29CProfileManagerCommandHandler16cmdDeleteProfileEPK15CProfileIntListi=0x08899ecc _ZN29CProfileManagerCommandHandler18ansCreateMEstorageEij=0x0889a37c _ZN29CProfileManagerCommandHandler18ansTidyOutStoragesEi=0x0889a860 _ZN29CProfileManagerCommandHandler19ansCreateLOCstorageEij=0x0889a30c _ZN29CProfileManagerCommandHandler19ansCreateSIMstorageEij=0x0889a3ec _ZN29CProfileManagerCommandHandler20ansCompleteDbStartupEi=0x0889a8c0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CProfileManagerPresCtrl.h"

extern const CHBTraceInfo traceCmdDeleteProfile __asm__("d_09cffee0");
extern const CHBTraceInfo traceCmdSetView __asm__("d_09cffec8");
extern const CHBTraceInfo traceAnsSetView __asm__("d_09cffe80");
extern const CHBTraceInfo traceAnsTidyOutStorages __asm__("d_09cffe68");
extern const CHBTraceInfo traceAnsCompleteDbStartup __asm__("d_09cffe5c");
extern const CHBTraceInfo traceAnsRebuildOrder __asm__("d_09cffe44");
extern const char s_0968da74[];
extern const char s_0968daec[];
extern const char s_0968db08[];
extern const char s_0968db2c[];

extern const CProfileManagerPresCtrl::Callback switchToProfileAfterCreateCallback __asm__("d_0968da5c");
extern const CProfileManagerPresCtrl::Callback afterStorageCreatedCallback __asm__("d_0968daa4");
extern const CProfileManagerPresCtrl::Callback afterDeleteProfilesViewCallback __asm__("d_0968daac");
extern const CProfileManagerPresCtrl::Callback afterSelectActiveProfileCallback __asm__("d_0968dab4");
extern const CProfileManagerPresCtrl::Callback afterMoveHomeProfileCallback __asm__("d_0968dabc");
extern const CProfileManagerPresCtrl::Callback afterDeviceDisconnectedCallback __asm__("d_0968dac4");
extern const CProfileManagerPresCtrl::Callback afterProfileDeletedCallback __asm__("d_0968dacc");
extern const CProfileManagerPresCtrl::Callback afterInitialUpdateProfileInfoCallback __asm__("d_0968db24");

class CProfileManagerDeleteProfile : public CProfileManagerCommand {
public:
    void set(const CProfileIntList *profiles, int homeProfile) __asm__("FUN_0889ecb4");
};

class CProfileManagerSetView : public CProfileManagerCommand {
public:
    void set(unsigned profileId, int kind) __asm__("FUN_0889df10");
};

void CProfileManagerCommandHandler::cmdDeleteProfile(const CProfileIntList *profiles, int homeProfile)
{
    CHBTrace trace(&traceCmdDeleteProfile);
    m_deleteProfile->set(profiles, homeProfile);
    m_deleteProfile->performCommand();
}

void CProfileManagerCommandHandler::cmdSetView(unsigned profileId, int kind)
{
    CHBTrace trace(&traceCmdSetView);
    if (profileId != 0) {
        m_setView->set(profileId, kind);
        m_setView->performCommand();
    } else {
        ansSetView(0, 0, kind);
    }
}

void CProfileManagerCommandHandler::ansCreateLOCstorage(int ok, unsigned storageId)
{
    if (ok) {
        m_presCtrl->setLocStorageId(storageId);
        m_presCtrl->createStorages();
    } else if (m_presCtrl->downloadToProfile() != 0) {
        m_presCtrl->finalizeDownloadToProfileResult(1, -1);
    } else {
        m_presCtrl->finishJob();
    }
}

void CProfileManagerCommandHandler::ansCreateMEstorage(int ok, unsigned storageId)
{
    if (ok) {
        m_presCtrl->setMeStorageId(storageId);
        m_presCtrl->createStorages();
    } else if (m_presCtrl->downloadToProfile() != 0) {
        m_presCtrl->finalizeDownloadToProfileResult(1, -1);
    } else {
        m_presCtrl->finishJob();
    }
}

void CProfileManagerCommandHandler::ansCreateSIMstorage(int ok, unsigned storageId)
{
    if (ok) {
        m_presCtrl->setSimStorageId(storageId);
        m_presCtrl->createStorages();
    } else if (m_presCtrl->downloadToProfile() != 0) {
        m_presCtrl->finalizeDownloadToProfileResult(1, -1);
    } else {
        m_presCtrl->finishJob();
    }
}

void CProfileManagerCommandHandler::ansCreateProfile(int ok)
{
    if (ok)
        m_presCtrl->requestAllProfiles(switchToProfileAfterCreateCallback);
    else
        m_presCtrl->finalizeDownloadToProfileResult(1, -1);
}

void CProfileManagerCommandHandler::ansSetView(int ok, int storageId, int kind)
{
    CHBTrace trace(&traceAnsSetView);
    if (ok) {
        unsigned activeProfile = toProfileNumber(m_presCtrl->profileId());
        unsigned previousProfile = toProfileNumber(m_presCtrl->previousProfileId());
        int external = m_presCtrl->profileId() != 1;
        trace.info(s_0968da74, activeProfile);
        m_presCtrl->setActiveProfile(activeProfile);
        m_presCtrl->profileSwitched(previousProfile, activeProfile, external);
        m_presCtrl->setActiveStorage(storageId);
        switch (kind) {
        case 1:
            m_presCtrl->createStorages();
            break;
        case 0:
            m_presCtrl->updateEntryCount(afterStorageCreatedCallback);
            break;
        case 4:
            m_presCtrl->updateEntryCount(afterDeleteProfilesViewCallback);
            break;
        case 3:
            m_presCtrl->updateEntryCount(afterSelectActiveProfileCallback);
            break;
        case 5:
            m_presCtrl->updateEntryCount(afterMoveHomeProfileCallback);
            break;
        case 2:
            m_presCtrl->updateEntryCount(afterDeviceDisconnectedCallback);
            break;
        case 6:
            m_presCtrl->updateEntryCount(afterProfileDeletedCallback);
            break;
        }
    } else {
        switch (kind) {
        case 1:
            m_presCtrl->finalizeDeviceConnectedResult(2, 0, 0, 0, 0);
            m_presCtrl->finishJob();
            break;
        case 0:
            m_presCtrl->finalizeDownloadToProfileResult(1, -1);
            break;
        case 4:
            m_presCtrl->finalizeDeleteProfilesResult(1);
            break;
        case 3:
            m_presCtrl->finalizeSelectActiveProfileResult(1);
            break;
        case 5:
            m_presCtrl->finalizeMoveHomeProfile(1);
            break;
        case 2:
            m_presCtrl->finalizeDeviceDisconnected(2);
            break;
        case 6:
            m_presCtrl->finalizeProfilesDeleted(1);
            break;
        }
    }
}

void CProfileManagerCommandHandler::ansTidyOutStorages(int ok)
{
    CHBTrace trace(&traceAnsTidyOutStorages);
    if (!ok)
        trace.error(s_0968daec);
    m_presCtrl->finishTidyOutStorages();
}

void CProfileManagerCommandHandler::ansCompleteDbStartup(int ok)
{
    CHBTrace trace(&traceAnsCompleteDbStartup);
    if (!ok)
        trace.error(s_0968db08);
    m_presCtrl->requestAllProfiles(afterInitialUpdateProfileInfoCallback);
}

void CProfileManagerCommandHandler::ansRebuildOrder(int ok)
{
    CHBTrace trace(&traceAnsRebuildOrder);
    if (!ok)
        trace.error(s_0968db2c);
    m_presCtrl->orderRebuilt();
}
