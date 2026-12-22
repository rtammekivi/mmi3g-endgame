#ifndef CPROFILEMANAGERPRESCTRL_H
#define CPROFILEMANAGERPRESCTRL_H

#include "CProfileManagerCommand.h"

#pragma interface

class CHBTimer;
struct CHBTimerEvent;
class CPersistenceBuffer;
class CProfileManagerPresCtrl;

class CProfileManagerJob {
public:
    virtual void run();
};

class CProfileInfo {
public:
    int m_number;
    CHBString m_name;
};

class CProfileInfoList {
public:
    CProfileInfo &operator[](int index) __asm__("FUN_08895a28");

private:
    int m_0[4];
};

class CProfileSizeList {
    int m_0[4];
};

class CProfileIdentList {
    int m_0[4];
};

class CProfileManagerJobQueue {
public:
    void add(CProfileManagerJob *job) __asm__("FUN_08883278");
    void finish() __asm__("FUN_08883070");

private:
    int m_0[9];
};

class CProfileManagerObject {
public:
    virtual void v0();

private:
    int m_4[4];
};

class CProfMgrServiceStub {
public:
    virtual void s0();
    void deviceReconnect(const unsigned &profile, const CHBString &name, const int &error) __asm__("FUN_0919f370");
    void downloadFinished(const int &result, const int &a, const int &b, const int &unchanged)
        __asm__("FUN_0919f42c");
    void downloadToProfileResult(const int &result, const int &error) __asm__("FUN_0919f58c");
    void newDeviceConnected(const CHBString &name) __asm__("FUN_0919f630");
    void setMaximumCacheSize(unsigned size) __asm__("FUN_0919fa48");
    void setMaximumTopDestEntries(unsigned count) __asm__("FUN_0919fa84");
    void setMaximumPhoneEntries(unsigned count) __asm__("FUN_0919fac0");
    void setMaximumLocalEntries(unsigned count) __asm__("FUN_0919fafc");
    void setDownloadActive(int active) __asm__("FUN_0919fb38");
    void setConnected(int connected) __asm__("FUN_0919fb74");
    void setDownloadCount(unsigned count) __asm__("FUN_0919fbb0");
    void setHomeProfile(unsigned profile) __asm__("FUN_0919fbec");
    void setActiveProfile(unsigned profile) __asm__("FUN_0919fc28");
    void setProfileInfo(const CProfileInfoList &infos) __asm__("FUN_0919fc64");
    const unsigned &homeProfile() const { return m_homeProfile; }
    const unsigned &activeProfile() const { return m_activeProfile; }
    const int &connected() const { return m_connected; }
    const unsigned &maximumLocalEntries() const { return m_maximumLocalEntries; }
    const unsigned &maximumPhoneEntries() const { return m_maximumPhoneEntries; }
    const unsigned &maximumTopDestEntries() const { return m_maximumTopDestEntries; }
    const unsigned &maximumCacheSize() const { return m_maximumCacheSize; }

private:
    int m_4s[26];
    unsigned m_homeProfile;
    unsigned m_activeProfile;
    int m_116[11];
    int m_connected;
    int m_164;
    unsigned m_maximumLocalEntries;
    unsigned m_maximumPhoneEntries;
    unsigned m_maximumTopDestEntries;
    unsigned m_maximumCacheSize;
    int m_184[10];
};

class CProfMgrPhoneStub {
public:
    virtual void p0();
    void deviceConnectedResult(const int &error, const unsigned &simIdNew, const unsigned &meIdNew,
                               const unsigned &simIdOld, const unsigned &meIdOld) __asm__("FUN_091cd0a4");
    void profileIdentResult(const int &result, const CProfileIdentList &idents) __asm__("FUN_091cd210");

private:
    int m_4p[28];
};

class CProfMgrDatabaseStub {
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void startupResult(const int &result);
    void deleteDatabaseResult(const int &result) __asm__("FUN_091cf1c8");
    void dataLoaded() __asm__("FUN_091cf4a4");
    void setNewTopDestEntryAvailable(int available) __asm__("FUN_091cf774");
    void setNewEntryAvailable(int available) __asm__("FUN_091cf7f0");
    void profileSwitched(const unsigned &previousProfile, const unsigned &activeProfile, const int &external)
        __asm__("FUN_091cf3f8");
    void setActiveStorage(int storageId) __asm__("FUN_091cf82c");
    const int &listening() const { return m_listening; }

private:
    int m_4d[31];
    int m_listening;
    int m_132[6];
};

class CProfMgrHeadsetStub {
public:
    virtual void h0();
    void profileSizeResult(const int &result, const CProfileSizeList &sizes) __asm__("FUN_091d13bc");

private:
    int m_4h[26];
};

class CProfMgrStateStub {
public:
    virtual void s0();

private:
    int m_4t[28];
};

class CServiceState {
public:
    const int &state() const { return m_state; }
    int availability() const { return m_availability; }

private:
    int m_0[25];
    int m_state;
    int m_availability;
};

class CTelephonyClient {
public:
    virtual void c0();

private:
    int m_4c[6];
};

class CObjectAccessClient {
public:
    virtual void c0();
    int deleteDevice(const unsigned &pid) __asm__("FUN_08890790");
    int getValueByName(const unsigned &pid, const CHBString &name) __asm__("FUN_088907d0");

protected:
    int m_4o[4];
    CServiceState *m_objectAccessState;
    int m_24o;
};

class CDatabaseStartupClient {
public:
    virtual void c0();
    void start(const int &mode, const CHBString &path) __asm__("FUN_08890814");
    int startWatching() __asm__("FUN_0889088c");
    int restart() __asm__("FUN_088908c8");

protected:
    int m_4a[4];
    CServiceState *m_startupState;
    int m_24a;
};

class CPersistenceClient {
public:
    virtual void c0();
    void connect(unsigned mask, int notify) __asm__("FUN_08718b30");
    void read(int space, unsigned key, int size) __asm__("FUN_0858904c");

private:
    int m_4e[6];
};

class CProfileTimerListener {
public:
    virtual void t0();

private:
    int m_4l[3];
};

inline unsigned minimum(unsigned a, unsigned b)
{
    return a >= b ? b : a;
}

unsigned toProfileNumber(unsigned profileId) __asm__("FUN_08890904");
unsigned toProfileId(unsigned profileNumber) __asm__("FUN_0888f170");
void assertionFailed(int line, const char *file) __asm__("FUN_08084cfc");
unsigned columnNumber(CHBDmsSqlView *view, const CHBString &column) __asm__("FUN_08891800");

class CProfileManagerPresCtrl : public CProfileManagerObject,
                                public CProfMgrServiceStub,
                                public CProfMgrPhoneStub,
                                public CProfMgrDatabaseStub,
                                public CProfMgrHeadsetStub,
                                public CProfMgrStateStub,
                                public CHBDmsSqlClientListener,
                                public CTelephonyClient,
                                public CObjectAccessClient,
                                public CDatabaseStartupClient,
                                public CPersistenceClient,
                                public CProfileTimerListener {
public:
    typedef void (CProfileManagerPresCtrl::*Callback)();
    typedef void (CProfileManagerPresCtrl::*HashcodeCallback)(const CHBString &hashcode);

    bool isStartupPossible() const __asm__("FUN_08890d64");
    bool isStartupFailed() const __asm__("FUN_08890d8e");
    void startDatabase() __asm__("FUN_08890dc8");
    void handleStartupResult(const int &result, const CHBString &message) __asm__("FUN_08890e54");
    void closeDatabaseResult(const CHBDmsResult &result) __asm__("FUN_08890f70");
    void requestVersion() __asm__("FUN_0889104c");
    void versionViewChanged() __asm__("FUN_088910b8");
    bool isObjectAccessReady() const __asm__("FUN_088911ec");
    void informationDownloadedEntries(unsigned count) __asm__("FUN_088912a4");
    void initialPhonebookAccess() __asm__("FUN_0889130c");
    void attachResult(const CHBDmsResult &result) __asm__("FUN_08891458");
    void finishStartup() __asm__("FUN_08891500");
    void requestDownloadToProfile(const unsigned &profile) __asm__("FUN_088915b8");
    void finalizeDownloadToProfileResult(const int &result, const int &error) __asm__("FUN_0889163c");
    void processDownloadToProfile(const unsigned &profile) __asm__("FUN_088916c0");
    void meStorageViewChanged() __asm__("FUN_08891958");
    void finalizeDeviceConnectedResult(const int &result, const unsigned &simIdNew, const unsigned &meIdNew,
                                       const unsigned &simIdOld, const unsigned &meIdOld) __asm__("FUN_08891a9c");
    void finalizeDeviceReconnect(const unsigned &profile, const CHBString &name, const int &error)
        __asm__("FUN_08891bb8");
    void reconnectDevice() __asm__("FUN_08891c54");
    void finalizeNewDeviceConnected(const CHBString &name) __asm__("FUN_08891cb0");
    void switchToProfileAfterCreate() __asm__("FUN_08891d54");
    void tidyOutStorages(Callback next) __asm__("FUN_08891dd0");
    void createProfile() __asm__("FUN_08891e28");
    void afterStorageCreated() __asm__("FUN_08891e50");
    void responseDownload(const int &result) __asm__("FUN_08891f1c");
    void requestSelectActiveProfile(const unsigned &profile) __asm__("FUN_08892084");
    void processSelectActiveProfile(const unsigned &profile) __asm__("FUN_08892108");
    void finalizeSavePin(const int &result) __asm__("FUN_088923e0");
    void processSavePIN() __asm__("FUN_08892484");
    void finalizeSetProfileNameResult(const int &result) __asm__("FUN_088925c0");
    void processSetProfileName(const CHBString &name) __asm__("FUN_08892664");
    void profileNameSet() __asm__("FUN_0889263c");
    void finishProfileNameSet() __asm__("FUN_088927cc");
    void afterProfileNameSet() __asm__("FUN_08892704");
    void requestAllProfiles(Callback next) __asm__("FUN_088927ec");
    void requestProfileSize() __asm__("FUN_0889292c");
    void finalizeProfileSizeResult(const int &result, const CProfileSizeList &sizes) __asm__("FUN_088929b8");
    void requestProfileIdent() __asm__("FUN_08892b00");
    void finalizeProfileIdentResult(const int &result) __asm__("FUN_08892b6c");
    void requestSetMaximumEntries(const unsigned &localEntries, const unsigned &phoneEntries,
                                  const unsigned &topDestEntries) __asm__("FUN_08892c00");
    void finalizeSetMaximumEntries() __asm__("FUN_08892ca0");
    void processSetMaximumEntries(const unsigned &localEntries, const unsigned &phoneEntries,
                                  const unsigned &topDestEntries) __asm__("FUN_08892cbc");
    void requestSetMaximumCacheSize(const unsigned &size) __asm__("FUN_08892d70");
    void requestDeviceConnected(const CHBString &address, const CHBString &imsi, const CHBString &name)
        __asm__("FUN_08892e84");
    void switchToExistingProfile() __asm__("FUN_08892f3c");
    void requestDownloadFinished(const int &meDevicePid, const int &simDevicePid) __asm__("FUN_088930f8");
    void requestDeviceHashcode(int devicePid) __asm__("FUN_08893184");
    void meHashcodeReceived(const CHBString &hashcode) __asm__("FUN_08893200");
    void simHashcodeReceived(const CHBString &hashcode) __asm__("FUN_088978b4");
    void otherProfilePhoneEntryCountViewChanged() __asm__("FUN_08893244");
    void updateProfileStorages() __asm__("FUN_08893374");
    void finalizeDownloadFinished(const int &result) __asm__("FUN_088933c0");
    void downloadFinished5() __asm__("FUN_08893440");
    void processDownloadFinished(const int &meDevicePid, const int &simDevicePid) __asm__("FUN_0889351c");
    void requestDeviceDisconnected() __asm__("FUN_088935c0");
    void processDeviceDisconnected() __asm__("FUN_0889369c");
    void requestMoveHomeProfile(const unsigned &profile, const int &copy, const int &remove)
        __asm__("FUN_088937ec");
    void afterHomeProfileMoved() __asm__("FUN_088938a8");
    void finalizeMoveHomeProfile(const int &result) __asm__("FUN_08893924");
    void processMoveHomeProfile(const unsigned &profile, const int &copy, const int &remove)
        __asm__("FUN_088939c0");
    void profileSpecificSizeViewChanged() __asm__("FUN_08893a48");
    void profileSpecificTopDestSizeViewChanged() __asm__("FUN_08893be8");
    void afterProfileDeleted() __asm__("FUN_08893ed4");
    void afterProfilesDeleted() __asm__("FUN_08893ef4");
    void finishProfilesDeleted() __asm__("FUN_08893f4c");
    void finalizeDeleteDatabase(int ok) __asm__("FUN_08893fb4");
    void requestEntryMeter() __asm__("FUN_0889437c");
    void responseSetLocale(const CHBDmsResult &result) __asm__("FUN_088948e4");
    void finishTidyOutStorages() __asm__("FUN_08894960");
    void processEvent(const CHBTimerEvent *event) __asm__("FUN_088949e4");
    void requestDeleteProfile(const CProfileIntList &profiles) __asm__("FUN_08894c2c");
    void finalizeSelectActiveProfileResult(const int &result) __asm__("FUN_08892178");
    void finalizeSetPINresult(const int &result) __asm__("FUN_088922b4");
    void setPinFinished() __asm__("FUN_08892334");
    void finalizeDeleteProfilesResult(const int &result) __asm__("FUN_08892750");
    void finalizeDeviceDisconnected(const int &result) __asm__("FUN_08893720");
    void finalizeProfilesDeleted(const int &result) __asm__("FUN_08893f14");
    void finalizeEntryMeterResult(const unsigned &localEntries, const unsigned &phoneEntries,
                                  const unsigned &totalPhoneEntries) __asm__("FUN_088943ec");
    void entryMeterViewChanged() __asm__("FUN_08894470");
    void orderRebuilt() __asm__("FUN_0889465c");
    void startWithLocale(const CHBString &databasePath, Callback next) __asm__("FUN_08894730");
    void setLocale(const CHBString &path) __asm__("FUN_088948b4");
    void returnStorageIDsToPhone() __asm__("FUN_08891b44");
    void responseReadBuffer(int space, unsigned key, int result, const CPersistenceBuffer &buffer)
        __asm__("FUN_08895d78");
    void updateEntryCount(Callback next) __asm__("FUN_0889627c");
    void afterDeleteProfilesView() __asm__("FUN_08896394");
    void deleteProfiles2() __asm__("FUN_088963cc");
    void createStorages() __asm__("FUN_088964cc");
    void simStorageViewChanged() __asm__("FUN_088965b8");
    void compareHashcodes() __asm__("FUN_088966f4");
    void accessRightsViewChanged() __asm__("FUN_08896780");
    void profileInfoViewChanged() __asm__("FUN_08896b44");
    void profileSizeViewChanged() __asm__("FUN_08897050");
    void profileIdentViewChanged() __asm__("FUN_0889743c");
    void requestOtherProfilePhoneEntryCount() __asm__("FUN_088977a8");
    void responseDevProp_GetValueByName(const int &result, const CHBString &value) __asm__("FUN_08897948");
    void getDeviceHashcodeViewChanged() __asm__("FUN_08897a14");
    void valuesChanged(CHBDmsSqlView *view) __asm__("FUN_08897b88");
    void processDeviceConnected(const CHBString &address, const CHBString &imsi, const CHBString &name)
        __asm__("FUN_08897d28");
    void setMeStorageId(unsigned storageId) __asm__("FUN_088998c4");
    void setSimStorageId(unsigned storageId) __asm__("FUN_088998d8");
    void setLocStorageId(unsigned storageId) __asm__("FUN_088998ec");
    const int &downloadToProfile() const { return m_downloadToProfile; }
    unsigned profileId() const { return m_profileId; }
    unsigned previousProfileId() const { return m_previousProfileId; }
    void finishJob() { m_jobs.finish(); }
    void deleteOpenProfile() __asm__("FUN_088959ec");
    void deviceConnectedViewChanged() __asm__("FUN_08895a60");
    void getAccessRightsInfo() __asm__("FUN_08895bf0");
    void deleteNextDownloadDevicePid() __asm__("FUN_08895ee8");
    void devicePidsViewChanged() __asm__("FUN_08896004");

private:
    const int &newDataLoaded() const { return m_newDataLoaded; }

    CHBTimer *m_startupTimer;
    Callback m_afterAllProfiles;
    Callback m_afterTopDestSize;
    Callback m_afterTidyOutStorages;
    CHBDmsSqlClient *m_dms;
    int m_904;
    CHBDmsSqlView *m_versionView;
    CHBDmsSqlView *m_deviceView;
    CHBDmsSqlView *m_meStorageView;
    CHBDmsSqlView *m_simStorageView;
    CHBDmsSqlView *m_profilesView;
    CHBDmsSqlView *m_pinView;
    CHBDmsSqlView *m_profileSizeView;
    CHBDmsSqlView *m_profileIdentView;
    CHBDmsSqlView *m_hashcodeView;
    CHBDmsSqlView *m_phoneEntryCountView;
    CHBDmsSqlView *m_devicePidsView;
    CHBDmsSqlView *m_entryCountView;
    CHBDmsSqlView *m_topDestCountView;
    CHBDmsSqlView *m_entryMeterView;
    CProfileInfoList m_profileInfos;
    int m_980[6];
    CProfileIdentList m_idents;
    int m_1020[2];
    int m_pinIndex;
    unsigned m_profileId;
    unsigned m_previousProfileId;
    CHBString m_previousName;
    int m_downloadToProfile;
    int m_meDevicePid;
    int m_simDevicePid;
    unsigned m_meStorageId;
    unsigned m_oldMeStorageId;
    unsigned m_simStorageId;
    unsigned m_oldSimStorageId;
    unsigned m_locStorageId;
    CHBString m_meIdent;
    CHBString m_simIdent;
    CHBString m_name;
    CHBString m_1088[3];
    CProfileManagerCommandHandler *m_handler;
    int m_1104;
    CProfileIntList m_profilesToDelete;
    int m_attachRequest;
    int m_closeRequest;
    int m_connectPending;
    int m_firstAccess;
    int m_startupFinished;
    int m_removeDatabase;
    int m_downloadError;
    CProfileIntList m_devicePids;
    int m_newDataLoaded;
    CHBString m_meHashcode;
    CHBString m_simHashcode;
    CHBString m_1180[2];
    HashcodeCallback m_afterHashcode;
    Callback m_afterSetLocale;
    Callback m_afterDevicePidsDeleted;
    Callback m_afterSetName;
    CHBString m_1220;
    CProfileManagerJobQueue m_jobs;
    int m_startAttempts;
    int m_newDevicePending;
};

struct CMemberCall {
    int m_function;
    int m_offset;
};

#define memberCall(callback) (*(CMemberCall *)&(callback))

#endif
