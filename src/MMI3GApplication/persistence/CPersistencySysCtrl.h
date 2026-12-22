#ifndef CPERSISTENCYSYSCTRL_H
#define CPERSISTENCYSYSCTRL_H

#pragma interface

#include "CPersistencyRegistration.h"

class CPersistencySysCtrl;
class CPersistencyClientEvent;

class CPersistencyState {
public:
    enum { FULLY_OPERABLE = 2, SHUTDOWN = 3 };

    static CPersistencyState *instance() __asm__("FUN_085165c8");
    int state() const __asm__("FUN_08516618");
};

class CHBTimerEvent {
public:
    const void *timer() const { return m_timer; }

private:
    int m_0[5];
    const void *m_timer;
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void processEvent(const CHBTimerEvent *event);

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    void stop() __asm__("FUN_08094a38");

private:
    int m_0[4];
};

int isSameTimer(const void *timer, const CHBTimer &other) __asm__("FUN_080949b0");

class CHBObject {
public:
    CHBObject();
    virtual ~CHBObject();

private:
    int m_4[4];
};

class CPersistencyStub {
public:
    CPersistencyStub();
    virtual ~CPersistencyStub();
    virtual void v2();
    virtual void v3();
    virtual void setState(int state) __asm__("FUN_085291f0");
    virtual void requestRegisterClient(const CHBString &roleName);
    virtual void requestUnregisterClient(const CHBString &roleName);
    virtual void requestStoreGeneralData(const CHBString &roleName, const unsigned char &setId,
                                         const CPersistencyVersion &version, const CHBByteStream &data,
                                         const int &storage, const int &storeMode);
    virtual void requestStoreProfileData(const CHBString &roleName, const unsigned char &setId,
                                         const CPersistencyVersion &version, const CHBByteStream &data,
                                         const int &storage, const int &storeMode);
    virtual void requestGetGeneralData(const CHBString &roleName, const unsigned char &setId);
    virtual void requestGetProfileData(const CHBString &roleName, const unsigned char &setId);
    virtual void responseStoreGeneralData(const CHBString &roleName, const unsigned char &setId, const int &success);
    virtual void responseStoreProfileData(const CHBString &roleName, const unsigned char &setId, const int &success);
    virtual void v13();
    virtual void v14();
    int newRequest() __asm__("FUN_0806fb00");
    void resumeRequest(int handle) __asm__("FUN_0806f7f0");

private:
    int m_4[28];
};

class CPersistencyAdminStub {
public:
    CPersistencyAdminStub();
    virtual ~CPersistencyAdminStub();
    virtual void v2();
    virtual void v3();
    virtual void setFullyOperable(int operable);
    virtual void setProfile(unsigned char profile);
    virtual void setState(int state) __asm__("FUN_085262f0");
    virtual void requestSetFullyOperable(const int &operable);
    virtual void requestSetProfile(const unsigned char &profile);
    virtual void requestStorePersistency();
    virtual void requestGetProfileDataOfProfile(const CHBString &roleName, const unsigned char &profile,
                                                const unsigned char &setId);
    virtual void requestSetProfileDataOfProfile(const CHBString &roleName, const unsigned char &profile,
                                                const unsigned char &setId, const CPersistencyVersion &version,
                                                const CHBByteStream &data, const int &storage, const int &storeMode);
    virtual void requestGetGeneralDataOfRole(const CHBString &roleName, const unsigned char &setId);
    virtual void requestSetGeneralDataOfRole(const CHBString &roleName, const unsigned char &setId,
                                             const CPersistencyVersion &version, const CHBByteStream &data,
                                             const int &storage, const int &storeMode);
    virtual void requestExport(const CHBString &medium);
    virtual void requestImport(const CHBString &medium);
    virtual void requestDeleteFiles(const unsigned char &files, const signed char &profile);
    virtual void responseSetProfile(const int &success);
    virtual void responseStorePersistency(const int &success);
    virtual void responseGetProfileDataOfProfile(const CHBString &roleName, const unsigned char &profile,
                                                 const unsigned char &setId, const CPersistencyVersion &version,
                                                 const CHBByteStream &data);
    virtual void responseSetProfileDataOfProfile(const CHBString &roleName, const unsigned char &profile,
                                                 const unsigned char &setId, const int &success);
    virtual void responseGetGeneralDataOfRole(const CHBString &roleName, const unsigned char &setId,
                                              const CPersistencyVersion &version, const CHBByteStream &data);
    virtual void responseSetGeneralDataOfRole(const CHBString &roleName, const unsigned char &setId,
                                              const int &success);
    virtual void responseExport(const int &success);
    virtual void responseImport(const int &success);
    virtual void responseSetFullyOperable(const int &success);
    virtual void responseDeleteFiles(const signed char &files);
    virtual void v27();
    virtual void v28();
    int newRequest() __asm__("FUN_0806fb00");
    void resumeRequest(int handle) __asm__("FUN_0806f7f0");
    unsigned char profile() const { return m_profile; }

private:
    int m_4[27];
    unsigned char m_profile;
    int m_116[4];
};

class CPersistencyClient {
public:
    CHBString roleName() const { return m_roleName; }

private:
    int m_0[26];
    CHBString m_roleName;
};

class CPersistencyClientEvent {
public:
    const CPersistencyClient *client() const { return m_client; }
    const unsigned &updateId() const { return m_updateId; }

private:
    int m_0[5];
    const CPersistencyClient *m_client;
    int m_24;
    unsigned m_updateId;
};

class CPersistencyClientConsumer {
public:
    CPersistencyClientConsumer();
    virtual ~CPersistencyClientConsumer();
    virtual void processEvent(const CPersistencyClientEvent *event);

private:
    int m_4[3];
};

class CPersistencyNotifyEvent {
public:
    const CPersistencyTransactionEvent &transaction() const { return m_transaction; }

private:
    int m_0[5];
    CPersistencyTransactionEvent m_transaction;
};

class CPersistencyTransactionConsumer {
public:
    CPersistencyTransactionConsumer(CPersistencySysCtrl *sysCtrl);
    virtual ~CPersistencyTransactionConsumer();
    virtual void processEvent(const CPersistencyNotifyEvent *event);
    void subscribe() __asm__("FUN_08513edc");

private:
    int m_4[3];
    CPersistencySysCtrl *m_sysCtrl;
};

class CPersistencyPendingRequest {
public:
    CPersistencyPendingRequest(unsigned responseId, int type, const CHBString &roleName, const unsigned char setId,
                               const unsigned char profile, const int handle);

    unsigned m_responseId;
    int m_type;
    CHBString m_roleName;
    unsigned char m_setId;
    unsigned char m_profile;
    int m_handle;
};

class CPersistencyPendingList : public CHBList<CPersistencyPendingRequest *> {
public:
    CPersistencyPendingList();
};

class CPersistencySysCtrl : public CHBObject,
                            public CPersistencyStub,
                            public CPersistencyAdminStub,
                            public CPersistencyClientConsumer,
                            public CHBTimerListener {
public:
    CPersistencySysCtrl(CPersistencySysCtrlConfig *config);
    virtual ~CPersistencySysCtrl();
    virtual void processEvent(const CPersistencyClientEvent *event);
    virtual void processEvent(const CHBTimerEvent *event);
    virtual void requestRegisterClient(const CHBString &roleName);
    virtual void requestUnregisterClient(const CHBString &roleName);
    virtual void requestStoreGeneralData(const CHBString &roleName, const unsigned char &setId,
                                         const CPersistencyVersion &version, const CHBByteStream &data,
                                         const int &storage, const int &storeMode);
    virtual void requestStoreProfileData(const CHBString &roleName, const unsigned char &setId,
                                         const CPersistencyVersion &version, const CHBByteStream &data,
                                         const int &storage, const int &storeMode);
    virtual void requestGetGeneralData(const CHBString &roleName, const unsigned char &setId);
    virtual void requestGetProfileData(const CHBString &roleName, const unsigned char &setId);
    virtual void requestSetFullyOperable(const int &operable);
    virtual void requestSetProfile(const unsigned char &profile);
    virtual void requestStorePersistency();
    virtual void requestGetProfileDataOfProfile(const CHBString &roleName, const unsigned char &profile,
                                                const unsigned char &setId);
    virtual void requestSetProfileDataOfProfile(const CHBString &roleName, const unsigned char &profile,
                                                const unsigned char &setId, const CPersistencyVersion &version,
                                                const CHBByteStream &data, const int &storage, const int &storeMode);
    virtual void requestGetGeneralDataOfRole(const CHBString &roleName, const unsigned char &setId);
    virtual void requestSetGeneralDataOfRole(const CHBString &roleName, const unsigned char &setId,
                                             const CPersistencyVersion &version, const CHBByteStream &data,
                                             const int &storage, const int &storeMode);
    virtual void requestExport(const CHBString &medium);
    virtual void requestImport(const CHBString &medium);
    virtual void requestDeleteFiles(const unsigned char &files, const signed char &profile);

    void sendResponse(const CPersistencyResponse &response, int success) __asm__("FUN_08515004");

private:
    void initialize() __asm__("FUN_08513ef8");
    void exportFiles() __asm__("FUN_08514b68");
    void pendingRequestGetProfileDataOfProfile(const CHBString &roleName, const unsigned char &profile,
                                               const unsigned char &setId, int handle) __asm__("FUN_08514514");
    void pendingRequestGetGeneralDataOfRole(const CHBString &roleName, const unsigned char &setId, int handle)
        __asm__("FUN_08514800");
    void printEventInfo(const CPersistencyClientEvent *event) __asm__("FUN_08514f14");
    void addPendingRequest(unsigned responseId, int type, const CHBString &roleName, const unsigned char setId,
                           const unsigned char profile, int handle) __asm__("FUN_08515b20");
    void handlePendingRequests(const CPersistencyClientEvent *event) __asm__("FUN_08515f20");

    CPersistencyTransactionConsumer m_transactionConsumer;
    CPersistencySysCtrlConfig *m_config;
    CPersistencyRegistration m_registration;
    CPersistencyPendingList m_pendingRequests;
    int m_storeInProgress;
    int m_storeSession;
    CHBString m_exportMedium;
    int m_exportPending;
    CHBTimer m_storeTimer;
    int m_profileResponses;
};

#endif
