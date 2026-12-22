#ifndef CSGPERSISTENCYMESSAGES_H
#define CSGPERSISTENCYMESSAGES_H

#pragma interface

#include "CHBProxy.h"
#include "CHBRequestProxy.h"
#include "CHBString.h"
#include "CHBStub.h"

void *operator new(unsigned size) throw();
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CHBByteStream {
public:
    CHBByteStream &operator=(const CHBByteStream &stream) __asm__("FUN_0807d6b4");

private:
    int m_0[6];
};

struct CSGPersistencyRequestBody {
    void setSetId(const unsigned char &setId) { m_setId = setId; }

    CHBString m_roleName;
    unsigned char m_setId;
    CInterfaceVersion m_version;
    CHBByteStream m_data;
    int m_storage;
    int m_storeMode;
};

struct CSGPersistencyRequest : public CHBRequestMessage {
    CSGPersistencyRequestBody m_body;
};

class CSGPersistencyProxy : public CHBRequestProxy {
public:
    int requestStoreGeneralData(const void *owner, const CHBString &roleName, unsigned char setId,
                                const CInterfaceVersion &version, const CHBByteStream &data, const int &storage,
                                const int &storeMode) __asm__("FUN_08529710");
    int requestStoreProfileData(const void *owner, const CHBString &roleName, unsigned char setId,
                                const CInterfaceVersion &version, const CHBByteStream &data, const int &storage,
                                const int &storeMode) __asm__("FUN_085297b0");

private:
    CSGPersistencyRequest *createRequest(int id) __asm__("FUN_08529638");
};

struct CSGPersistencyMessage : public CHBProxyMessage {
    const int &success() const { return m_success; }

    int m_state;
    CHBString m_roleName;
    unsigned char m_setId;
    int m_success;
};

class CSGPersistencyNotificationProxy : public CHBProxy {
public:
    void handleMessage(const CSGPersistencyMessage &message) __asm__("FUN_08529a24");

    int m_state;
    int m_stateState;
    int m_successState;
    int m_roleNameState;
    int m_setIdState;
    CHBString m_roleName;
    unsigned char m_setId;
    int m_success;
};

struct CHBClientEvent {
    int m_0[6];
    unsigned m_type;
    unsigned m_id;
    int m_sequence;
};

class CSGPersistencyClientBase {
public:
    virtual ~CSGPersistencyClientBase();
    virtual void v2();
    virtual void onState(const int &state, const int &attributeState);
    virtual void errorRegisterClient(int type);
    virtual void errorUnregisterClient(int type);
    virtual void errorStoreGeneralData(int type);
    virtual void responseStoreGeneralData(const CHBString &roleName, unsigned char setId, int success);
    virtual void errorStoreProfileData(int type);
    virtual void responseStoreProfileData(const CHBString &roleName, unsigned char setId, int success);
    virtual void errorGetGeneralData(int type);
    virtual void errorGetProfileData(int type);
    virtual void unexpectedMessage(int id);

    void handleEvent(const CHBClientEvent &event) __asm__("FUN_08528b7c");

private:
    int m_4[4];
    CSGPersistencyNotificationProxy *m_proxy;
    int m_sequence;
};

struct CSGPersistencyClientMessage : public CHBProxyMessage {
    CHBString m_roleName;
};

class CSGPersistencyClientProxy : public CHBProxy {
public:
    void handleMessage(const CSGPersistencyClientMessage &message) __asm__("FUN_08527be8");

private:
    int m_state;
    CHBString m_roleName;
};

struct CSGDTCPParamLoaderMessage : public CHBProxyMessage {
    int m_state;
};

class CSGDTCPParamLoaderProxy : public CHBProxy {
public:
    void handleMessage(const CSGDTCPParamLoaderMessage &message) __asm__("FUN_08524b7c");

private:
    int m_state;
};

struct CSGDTCPParamsProviderMessage : public CHBProxyMessage {
    int m_result;
    CHBByteStream m_certificate;
    CHBByteStream m_key;
    CHBByteStream m_constants;
};

class CSGDTCPParamsProviderProxy : public CHBProxy {
public:
    void handleMessage(const CSGDTCPParamsProviderMessage &message) __asm__("FUN_0852af9c");

    int m_resultState;
    int m_certificateState;
    int m_keyState;
    int m_constantsState;
    int m_result;
    CHBByteStream m_certificate;
    CHBByteStream m_key;
    CHBByteStream m_constants;
};

class CSGDTCPParamsProviderClientBase {
public:
    virtual ~CSGDTCPParamsProviderClientBase();
    virtual void v2();
    virtual void errorStoreParams(int type);
    virtual void responseStoreParams(int result);
    virtual void errorClearParams(int type);
    virtual void errorGetParams(int type);
    virtual void responseGetParams(const CHBByteStream &certificate, const CHBByteStream &key,
                                   const CHBByteStream &constants);
    virtual void unexpectedMessage(int id);

    void handleEvent(const CHBClientEvent &event) __asm__("FUN_0852aad4");

private:
    int m_4[4];
    CSGDTCPParamsProviderProxy *m_proxy;
    int m_sequence;
};

struct CSGPersistencyAdminValues {
    void setOperable(const int &operable) { m_operable = operable; }
    void setProfile(const unsigned char &profile) { m_profile = profile; }
    void setState(const int &state) { m_state = state; }

    int m_operable;
    unsigned char m_profile;
    int m_state;
    int m_success;
    CHBString m_roleName;
    unsigned char m_setProfile;
    unsigned char m_setId;
};

class CSGPersistencyAdminMessage : public CHBStubMessage {
public:
    CSGPersistencyAdminMessage(const CHBProcess &process, int type, unsigned id);

    CSGPersistencyAdminValues m_values;
    char m_80[36];
};

class CSGPersistencyAdminStub : public CHBStub {
public:
    void responseSetGeneralDataOfRole(const CHBString &roleName, const unsigned char &setId, const int &success)
        __asm__("FUN_08525d78");
    void responseSetProfileDataOfProfile(const CHBString &roleName, const unsigned char &profile,
                                         const unsigned char &setId, const int &success) __asm__("FUN_08525f08");
    void sendAttributeTo(unsigned id) __asm__("FUN_085261d8");

private:
    CSGPersistencyAdminMessage *createNotification(CHBStubClient &client) __asm__("FUN_08525ae8");

    int m_operable;
    unsigned char m_profile;
    int m_state;
    int m_operableState;
    int m_profileState;
    int m_stateState;
};

struct CSGPersistencyResponseValues {
    CHBString m_roleName;
    unsigned char m_setId;
    int m_success;
};

struct CSGPersistencyResponseBody {
    int m_state;
    CSGPersistencyResponseValues m_values;
};

class CSGPersistencyResponse : public CHBStubMessage {
public:
    CSGPersistencyResponse(const CHBProcess &process, int type, unsigned id);

    CSGPersistencyResponseBody m_body;
};

class CSGPersistencyStub : public CHBStub {
public:
    void responseStoreProfileData(const CHBString &roleName, const unsigned char &setId, const int &success)
        __asm__("FUN_08529004");
    void responseStoreGeneralData(const CHBString &roleName, const unsigned char &setId, const int &success)
        __asm__("FUN_085290c0");
};

#endif
