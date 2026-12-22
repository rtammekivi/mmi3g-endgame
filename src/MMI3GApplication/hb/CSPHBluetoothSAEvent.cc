/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN20CSPHBluetoothSAEventnwEj=0x0807e738 _ZN20CSPHBluetoothSAEventC1Eisiiii=0x08700b78 */
#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int nextEventCounter() __asm__("FUN_08700ad0");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo eventTrace __asm__("d_09d7e7c0");
extern const char sourceFile[] __asm__("s_09993ca8");
extern const char connectServiceResponse[] __asm__("s_09994eb4");
extern const char abortConnectServiceResponse[] __asm__("s_09994eec");
extern const char disconnectServiceResponse[] __asm__("s_09994f2c");
extern const char getServicesResponse[] __asm__("s_09994f68");
extern const char inquiryResponse[] __asm__("s_09994fa0");
extern const char abortInquiryResponse[] __asm__("s_09994fd4");
extern const char passkeyResponseResponse[] __asm__("s_0999500c");
extern const char removeAuthenticationResponse[] __asm__("s_09995048");
extern const char switchBTStateResponse[] __asm__("s_09995088");
extern const char reconnectAbortResponse[] __asm__("s_099950c0");
extern const char reconnectContinueResponse[] __asm__("s_099950f8");
extern const char restoreFactorySettingsResponse[] __asm__("s_09995134");
extern const char acceptIncomingServiceRequestResponse[] __asm__("s_09995174");
extern const char setCurrentSDPRecordResponse[] __asm__("s_099951bc");
extern const char accessibleModeUpdate[] __asm__("s_099951fc");
extern const char bTStateUpdate[] __asm__("s_09995234");
extern const char discoveredDevicesUpdate[] __asm__("s_09995268");
extern const char translateUpdate[] __asm__("s_099952a4");
extern const char trustedDevicesUpdate[] __asm__("s_099952d8");
extern const char passkeyStateUpdate[] __asm__("s_09995310");
extern const char serviceRequestStateUpdate[] __asm__("s_09995348");
extern const char userFriendlyNameUpdate[] __asm__("s_09995388");
extern const char reconnectIndicatorUpdate[] __asm__("s_099953c4");
extern const char incomingServiceRequestUpdate[] __asm__("s_09995400");
extern const char supportedBTProfilesUpdate[] __asm__("s_09995440");
extern const char currentSDPRecordUpdate[] __asm__("s_09995480");
extern const char masterRoleRequestErrorUpdate[] __asm__("s_099954bc");
extern const char unknownEvent[] __asm__("s_099954fc");

struct DiscoveredDevices {
    int m_0[7];
};

struct PasskeyState {
    int m_0[4];
};

struct ServiceRequestState {
    int m_0[3];
};

struct IncomingServiceRequest {
    int m_0[3];
};

struct MasterRoleRequestError {
    int m_0[3];
};

struct TranslateItem;

struct TranslateList {
    int count() const { return m_0; }
    const TranslateItem &at(int index) const __asm__("FUN_09097518");

    int m_0;
    char m_4[28];
};

struct TrustedDevicesItem;

struct TrustedDevicesList {
    int count() const { return m_0; }
    const TrustedDevicesItem &at(int index) const __asm__("FUN_089304b0");

    int m_0;
    char m_4[32];
};

struct GetServicesValue1List {
    int count() const { return m_0; }
    const int &at(int index) const __asm__("FUN_080d3950");

    int m_0;
    char m_4[12];
};

struct CSPHBluetoothSAEvent {
    CSPHBluetoothSAEvent(int service, short id, int a, int b, int counter, int session);
    void *operator new(unsigned size) throw();
    virtual void destroyInPlace();
    virtual void destroy();
    void setType(int kind, short type)
    {
        m_kind = kind;
        m_type = type;
    }
    void putString(const CHBString &value) __asm__("FUN_08700aa8");
    void putInt32(int value) __asm__("FUN_08700a80");
    template <class T> void writeInt32(const T &value) { putInt32(value); }
    void put(const DiscoveredDevices &value) __asm__("FUN_09097400");
    void put(const TranslateItem &value) __asm__("FUN_09096464");
    void put(const TrustedDevicesItem &value) __asm__("FUN_09096560");
    void put(const PasskeyState &value) __asm__("FUN_09096664");
    void put(const ServiceRequestState &value) __asm__("FUN_09096750");
    void putInt64(long long value) __asm__("FUN_09052abc");
    template <class T> void writeInt64(const T &value) { putInt64(value); }
    void put(const IncomingServiceRequest &value) __asm__("FUN_09096814");
    void put(const MasterRoleRequestError &value) __asm__("FUN_090968d0");

    char m_4[28];
    int m_kind;
    short m_type;
    char m_38[42];
};

struct CSPHBluetoothSAAttributes {
    char m_0[100];
    int m_accessibleMode;
    int m_bTState;
    DiscoveredDevices m_discoveredDevices;
    TranslateList m_translate;
    TrustedDevicesList m_trustedDevices;
    PasskeyState m_passkeyState;
    ServiceRequestState m_serviceRequestState;
    CHBString m_userFriendlyName;
    unsigned m_reconnectIndicator;
    IncomingServiceRequest m_incomingServiceRequest;
    unsigned m_supportedBTProfiles;
    unsigned m_currentSDPRecord;
    MasterRoleRequestError m_masterRoleRequestError;
    int m_discoveredDevicesValid;
    int m_accessibleModeValid;
    int m_userFriendlyNameValid;
    int m_bTStateValid;
    int m_translateValid;
    int m_trustedDevicesValid;
    int m_passkeyStateValid;
    int m_serviceRequestStateValid;
    int m_reconnectIndicatorValid;
    int m_incomingServiceRequestValid;
    int m_supportedBTProfilesValid;
    int m_currentSDPRecordValid;
    int m_masterRoleRequestErrorValid;
    char m_324[24];
    CHBString m_connectServiceResult;
    CHBString m_connectServiceValue2;
    int m_connectServiceValue3;
    int m_connectServiceValue4;
    GetServicesValue1List m_getServicesValue1;
    int m_inquiryResult;
};

class CSPHBluetoothSA {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual int session(unsigned id);
    void onEvent(unsigned id) __asm__("FUN_09097550");

private:
    const CSPHBluetoothSAAttributes *attributes() const { return m_attributes; }
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
    int flag(int valid) __asm__("FUN_086fcffe");
    int send(CSPHBluetoothSAEvent *event) __asm__("FUN_086fe934");

    char m_4[176];
    CSPHBluetoothSAAttributes *m_attributes;
};

static inline CSPHBluetoothSAEvent *createEvent(int session, const short &id, int counter)
{
    CSPHBluetoothSAEvent *event = new CSPHBluetoothSAEvent(18, id, 0, 0, counter, session);
    if (!event)
        hbAssertFailed(1610, sourceFile);
    return event;
}

void CSPHBluetoothSA::onEvent(unsigned id)
{
    CHBTrace trace(&eventTrace);
    if (!m_attributes)
        hbAssertFailed(1601, sourceFile);
    CSPHBluetoothSAEvent *event = createEvent(session(id), this->id(), nextEventCounter());
    if (id == 0x80000001) {
        trace.info(connectServiceResponse, name(), 2000);
        event->setType(4, 2000);
        event->putString(attributes()->m_connectServiceResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putString(attributes()->m_connectServiceValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_connectServiceValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_connectServiceValue4);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000006) {
        trace.info(abortConnectServiceResponse, name(), 2001);
        event->setType(4, 2001);
        event->writeInt32(attributes()->m_connectServiceValue4);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000002) {
        trace.info(disconnectServiceResponse, name(), 2002);
        event->setType(4, 2002);
        event->putString(attributes()->m_connectServiceResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_connectServiceValue3);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_connectServiceValue4);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000005) {
        trace.info(getServicesResponse, name(), 2003);
        event->setType(4, 2003);
        event->putString(attributes()->m_connectServiceResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putString(attributes()->m_connectServiceValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        {
            const GetServicesValue1List &list = attributes()->m_getServicesValue1;
            int count = list.count();
            event->writeInt32(count);
            if (lockStatus(&saLock) != -1)
                goto fail;
            for (int i = 0; i < count; ++i) {
                event->putInt32(list.at(i));
                if (lockStatus(&saLock) != -1)
                    goto fail;
            }
        }
        event->writeInt32(attributes()->m_connectServiceValue4);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000004) {
        trace.info(inquiryResponse, name(), 2004);
        event->setType(4, 2004);
        event->writeInt32(attributes()->m_inquiryResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_connectServiceValue4);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000007) {
        trace.info(abortInquiryResponse, name(), 2005);
        event->setType(4, 2005);
        event->writeInt32(attributes()->m_connectServiceValue4);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000000) {
        trace.info(passkeyResponseResponse, name(), 2006);
        event->setType(4, 2006);
        event->putString(attributes()->m_connectServiceResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putString(attributes()->m_connectServiceValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_connectServiceValue4);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000003) {
        trace.info(removeAuthenticationResponse, name(), 2007);
        event->setType(4, 2007);
        event->putString(attributes()->m_connectServiceResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putString(attributes()->m_connectServiceValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_connectServiceValue4);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000008) {
        trace.info(switchBTStateResponse, name(), 2008);
        event->setType(4, 2008);
        event->writeInt32(attributes()->m_connectServiceValue4);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x8000000a) {
        trace.info(reconnectAbortResponse, name(), 2009);
        event->setType(4, 2009);
        event->writeInt32(attributes()->m_connectServiceValue4);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000009) {
        trace.info(reconnectContinueResponse, name(), 2010);
        event->setType(4, 2010);
        event->writeInt32(attributes()->m_connectServiceValue4);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x8000000b) {
        trace.info(restoreFactorySettingsResponse, name(), 2011);
        event->setType(4, 2011);
        event->writeInt32(attributes()->m_connectServiceValue4);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x8000000c) {
        trace.info(acceptIncomingServiceRequestResponse, name(), 2012);
        event->setType(4, 2012);
        event->writeInt32(attributes()->m_connectServiceValue4);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x8000000d) {
        trace.info(setCurrentSDPRecordResponse, name(), 2013);
        event->setType(4, 2013);
        event->writeInt32(attributes()->m_connectServiceValue4);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0xc0000001) {
        event->setType(2, 1);
        int valid = attributes()->m_accessibleModeValid;
        event->writeInt32(attributes()->m_accessibleMode);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(accessibleModeUpdate, name(), 1, flag(valid));
    } else if (id == 0xc0000003) {
        event->setType(2, 2);
        int valid = attributes()->m_bTStateValid;
        event->writeInt32(attributes()->m_bTState);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(bTStateUpdate, name(), 2, flag(valid));
    } else if (id == 0xc0000000) {
        event->setType(2, 3);
        int valid = attributes()->m_discoveredDevicesValid;
        event->put(attributes()->m_discoveredDevices);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(discoveredDevicesUpdate, name(), 3, flag(valid));
    } else if (id == 0xc0000004) {
        event->setType(2, 4);
        int valid = attributes()->m_translateValid;
        {
            const TranslateList &list = attributes()->m_translate;
            int count = list.count();
            event->writeInt32(count);
            if (lockStatus(&saLock) != -1)
                goto fail;
            for (int i = 0; i < count; ++i) {
                event->put(list.at(i));
                if (lockStatus(&saLock) != -1)
                    goto fail;
            }
        }
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(translateUpdate, name(), 4, flag(valid));
    } else if (id == 0xc0000005) {
        event->setType(2, 5);
        int valid = attributes()->m_trustedDevicesValid;
        {
            const TrustedDevicesList &list = attributes()->m_trustedDevices;
            int count = list.count();
            event->writeInt32(count);
            if (lockStatus(&saLock) != -1)
                goto fail;
            for (int i = 0; i < count; ++i) {
                event->put(list.at(i));
                if (lockStatus(&saLock) != -1)
                    goto fail;
            }
        }
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(trustedDevicesUpdate, name(), 5, flag(valid));
    } else if (id == 0xc0000006) {
        event->setType(2, 6);
        int valid = attributes()->m_passkeyStateValid;
        event->put(attributes()->m_passkeyState);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(passkeyStateUpdate, name(), 6, flag(valid));
    } else if (id == 0xc0000007) {
        event->setType(2, 7);
        int valid = attributes()->m_serviceRequestStateValid;
        event->put(attributes()->m_serviceRequestState);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(serviceRequestStateUpdate, name(), 7, flag(valid));
    } else if (id == 0xc0000002) {
        event->setType(2, 8);
        int valid = attributes()->m_userFriendlyNameValid;
        event->putString(attributes()->m_userFriendlyName);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(userFriendlyNameUpdate, name(), 8, flag(valid));
    } else if (id == 0xc0000008) {
        event->setType(2, 9);
        int valid = attributes()->m_reconnectIndicatorValid;
        event->writeInt64(attributes()->m_reconnectIndicator);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(reconnectIndicatorUpdate, name(), 9, flag(valid));
    } else if (id == 0xc0000009) {
        event->setType(2, 10);
        int valid = attributes()->m_incomingServiceRequestValid;
        event->put(attributes()->m_incomingServiceRequest);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(incomingServiceRequestUpdate, name(), 10, flag(valid));
    } else if (id == 0xc000000a) {
        event->setType(2, 11);
        int valid = attributes()->m_supportedBTProfilesValid;
        event->writeInt64(attributes()->m_supportedBTProfiles);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(supportedBTProfilesUpdate, name(), 11, flag(valid));
    } else if (id == 0xc000000b) {
        event->setType(2, 12);
        int valid = attributes()->m_currentSDPRecordValid;
        event->writeInt64(attributes()->m_currentSDPRecord);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(currentSDPRecordUpdate, name(), 12, flag(valid));
    } else if (id == 0xc000000c) {
        event->setType(2, 13);
        int valid = attributes()->m_masterRoleRequestErrorValid;
        event->put(attributes()->m_masterRoleRequestError);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(masterRoleRequestErrorUpdate, name(), 13, flag(valid));
    } else {
        trace.error(unknownEvent, name(), id);
        goto done;
    }
    if (!event)
        hbAssertFailed(2100, sourceFile);
    if (!send(event))
        hbAssertFailed(2102, sourceFile);
    return;
fail:
    if (lockStatus(&saLock) == -1)
        hbAssertFailed(2109, sourceFile);
done:
    if (event)
        event->destroy();
}
