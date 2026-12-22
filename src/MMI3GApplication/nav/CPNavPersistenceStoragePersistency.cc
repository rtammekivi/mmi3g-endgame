/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZTV22CNavPersistenceStorage=0x0948a04c _ZTV34CPNavPersistenceStoragePersistency=0x099347ac _ZN12CPersistenceC2Ev=0x08527134 _ZN12CPersistenceD2Ev=0x08527160 _ZN18CPersistencyClientC2Ev=0x08529de0 _ZN18CPersistencyClientD2Ev=0x08529e04 _ZN15CPersistencyKeyC1Eii=0x08084d62 _ZN15CPersistencyKeyD1Ev=0x08084da2 _ZdlPv=0x0807e414 _ZThn4_N34CPNavPersistenceStoragePersistencyD1Ev=0x08f764e0 _ZThn4_N34CPNavPersistenceStoragePersistencyD0Ev=0x08f765c4 _ZThn112_N34CPNavPersistenceStoragePersistencyD1Ev=0x08f764d4 _ZThn112_N34CPNavPersistenceStoragePersistencyD0Ev=0x08f765b8 _ZThn4_N34CPNavPersistenceStoragePersistency18requestProfileDataERKhRK19CPersistenceVersionRK12CMostPayload=0x08f76910 _ZThn4_N34CPNavPersistenceStoragePersistency18requestGeneralDataERKhRK19CPersistenceVersionRK12CMostPayload=0x08f76980 _ZN34CPNavPersistenceStoragePersistencyC1ERK9CHBStringRKi=0x08f76410 _ZN34CPNavPersistenceStoragePersistencyD1Ev=0x08f764ec _ZN34CPNavPersistenceStoragePersistencyD0Ev=0x08f765d0 */
#pragma interface "CPNavPersistenceStoragePersistency.cc"
#include "CHBTrace.h"
#include "CMostProperty.h"

extern const CHBTraceInfo traceInfo __asm__("d_09d76ad0");
extern const char persistencyRole[] __asm__("s_09934834");
extern const char constructorCalled[] __asm__("s_09934848");
extern const char destructorCalled[] __asm__("s_0993485c");
extern const char disableCalled[] __asm__("s_09934884");
extern const char writeStreamCalled[] __asm__("s_0993488c");
extern const char descriptionFormat[] __asm__("s_099348ac");
extern const char profileDataRequested[] __asm__("s_099348d8");
extern const char generalDataRequested[] __asm__("s_09934928");
extern const char noData[] __asm__("s_09934978");
extern const char dataAvailable[] __asm__("s_0993498c");
extern const char unexpectedId[] __asm__("s_0993499c");

class CNavPersistenceClient {
public:
    enum Event {
        NoData,
        DataAvailable,
        Ready,
        Disabled,
    };

    virtual void onPersistenceEvent(Event event);
};

class CNavPersistenceStorage {
public:
    virtual CHBString description() = 0;
    virtual void enable() = 0;
    virtual void disable() = 0;
    virtual void setClient(CNavPersistenceClient *client) = 0;
    virtual int writeStream(const CMostPayload &stream) = 0;
    virtual int readStream(CMostPayload &stream) = 0;
};

struct CPersistenceVersion {
    unsigned short majorVersion;
    unsigned short minorVersion;
};

class CPersistence {
public:
    CPersistence();
    virtual ~CPersistence();
    virtual void v2();
    virtual void v3();
    virtual void requestProfileData(const unsigned char &setId, const CPersistenceVersion &version,
                                    const CMostPayload &data);
    virtual void requestGeneralData(const unsigned char &setId, const CPersistenceVersion &version,
                                    const CMostPayload &data);
    virtual void requestStoreGeneralPersistency();
    virtual void requestStoreProfilePersistency();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();

private:
    int m_4[26];
};

class CPersistencyClient {
public:
    CPersistencyClient();
    virtual ~CPersistencyClient();
    virtual void processEvent();

private:
    int m_4[3];
};

class CPersistencyKey {
public:
    CPersistencyKey(int a, int b);
    ~CPersistencyKey();

private:
    int m_0[2];
};

class CPersistencyProxy {
public:
    static CPersistencyProxy *get(const char *role) __asm__("FUN_0852954c");
    static void release(const char *role) __asm__("FUN_085295a8");
    void unregisterRole(const CHBString &role) __asm__("FUN_085296cc");
    int requestWrite(CPersistencyClient *client, const CHBString &role, int count, const CPersistencyKey &key,
                     const CMostPayload &stream, const int &type, const int &user) __asm__("FUN_08529710");
};

class CPNavPersistenceStoragePersistency : public CNavPersistenceStorage,
                                           public CPersistence,
                                           public CPersistencyClient {
public:
    CPNavPersistenceStoragePersistency(const CHBString &role, const int &user);
    virtual CHBString description() __asm__("FUN_08f768d8");
    virtual void enable() __asm__("FUN_08f76720");
    virtual void disable() __asm__("FUN_08f76790");
    virtual void setClient(CNavPersistenceClient *client) __asm__("FUN_08f766a8");
    virtual int writeStream(const CMostPayload &stream) __asm__("FUN_08f767f8");
    virtual int readStream(CMostPayload &stream) __asm__("FUN_08f768ac");
    virtual ~CPNavPersistenceStoragePersistency();
    virtual void requestProfileData(const unsigned char &setId, const CPersistenceVersion &version,
                                    const CMostPayload &data) __asm__("FUN_08f7691c");
    virtual void requestGeneralData(const unsigned char &setId, const CPersistenceVersion &version,
                                    const CMostPayload &data) __asm__("FUN_08f7698c");
    virtual void requestStoreGeneralPersistency() __asm__("FUN_08f76a80");
    virtual void requestStoreProfilePersistency() __asm__("FUN_08f76ae0");
    virtual void processEvent() __asm__("FUN_08f76b40");

private:
    int m_enabled;
    CNavPersistenceClient *m_client;
    CHBString m_role;
    int m_user;
    CMostPayload m_data;
    CPersistencyProxy *m_proxy;
};

CPNavPersistenceStoragePersistency::CPNavPersistenceStoragePersistency(const CHBString &role, const int &user)
    : m_enabled(0), m_role(role), m_user(user), m_proxy(CPersistencyProxy::get(persistencyRole))
{
    CHBTrace trace(&traceInfo);
    trace.info(constructorCalled);
}

CPNavPersistenceStoragePersistency::~CPNavPersistenceStoragePersistency()
{
    CHBTrace trace(&traceInfo);
    trace.info(destructorCalled);
    if (m_enabled)
        m_proxy->unregisterRole(m_role);
    CPersistencyProxy::release(persistencyRole);
}

void CPNavPersistenceStoragePersistency::disable()
{
    CHBTrace trace(&traceInfo);
    trace.info(disableCalled);
    if (m_enabled) {
        if (m_client) {
            m_client->onPersistenceEvent(CNavPersistenceClient::NoData);
            m_client->onPersistenceEvent(CNavPersistenceClient::Disabled);
        }
    }
    m_enabled = 0;
}

int CPNavPersistenceStoragePersistency::writeStream(const CMostPayload &stream)
{
    CHBTrace trace(&traceInfo);
    trace.info(writeStreamCalled, stream.size());
    m_proxy->requestWrite(this, m_role, 1, CPersistencyKey(1, 1), stream, 1, m_user);
    return 1;
}

CHBString CPNavPersistenceStoragePersistency::description()
{
    CHBString text;
    text.format(descriptionFormat, m_role.c_str());
    return text;
}

void CPNavPersistenceStoragePersistency::requestProfileData(const unsigned char &setId,
                                                            const CPersistenceVersion &version,
                                                            const CMostPayload &data)
{
    CHBTrace trace(&traceInfo);
    trace.info(profileDataRequested, setId, version.majorVersion, version.minorVersion, data.size());
}

void CPNavPersistenceStoragePersistency::requestGeneralData(const unsigned char &setId,
                                                            const CPersistenceVersion &version,
                                                            const CMostPayload &data)
{
    CHBTrace trace(&traceInfo);
    trace.info(generalDataRequested, setId, version.majorVersion, version.minorVersion, data.size());
    if (setId == 0) {
        trace.info(noData);
        m_client->onPersistenceEvent(CNavPersistenceClient::NoData);
        m_client->onPersistenceEvent(CNavPersistenceClient::Ready);
    } else if (setId == 1) {
        trace.info(dataAvailable);
        m_data = data;
        m_client->onPersistenceEvent(CNavPersistenceClient::DataAvailable);
        m_client->onPersistenceEvent(CNavPersistenceClient::Ready);
    } else {
        trace.warning(unexpectedId, setId);
    }
}
