/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN20CSPHTelephonySAEventnwEj=0x0807e738 _ZN20CSPHTelephonySAEventC1Eisiiii=0x08700b78 */
#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int nextEventCounter() __asm__("FUN_08700ad0");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo eventTrace __asm__("d_09d7fda0");
extern const char sourceFile[] __asm__("s_099c8f24");
extern const char networkRegistrationResponse[] __asm__("s_099ca774");
extern const char abortNetworkRegistrationResponse[] __asm__("s_099ca7b4");
extern const char networkSearchResponse[] __asm__("s_099ca7f8");
extern const char abortNetworkSearchResponse[] __asm__("s_099ca830");
extern const char dialNumberResponse[] __asm__("s_099ca86c");
extern const char acceptCallResponse[] __asm__("s_099ca8a0");
extern const char hangupCallResponse[] __asm__("s_099ca8d4");
extern const char swapCallsResponse[] __asm__("s_099ca908");
extern const char joinCallsResponse[] __asm__("s_099ca93c");
extern const char splitCallResponse[] __asm__("s_099ca970");
extern const char phoneEnableResponse[] __asm__("s_099ca9a4");
extern const char changeCodeResponse[] __asm__("s_099ca9dc");
extern const char restoreFactorySettingsResponse[] __asm__("s_099caa10");
extern const char callWaitingResponse[] __asm__("s_099caa50");
extern const char callForwardResponse[] __asm__("s_099caa88");
extern const char facilityLockResponse[] __asm__("s_099caac0");
extern const char cLIRResponse[] __asm__("s_099caaf8");
extern const char telPowerResponse[] __asm__("s_099cab28");
extern const char emergencyNumbersResponse[] __asm__("s_099cab5c");
extern const char serviceCodeAbortResponse[] __asm__("s_099cab98");
extern const char activationStateUpdate[] __asm__("s_099cabd4");
extern const char nADStateUpdate[] __asm__("s_099cac10");
extern const char nADTemperatureUpdate[] __asm__("s_099cac44");
extern const char lockStateUpdate[] __asm__("s_099cac7c");
extern const char signalQualityUpdate[] __asm__("s_099cacb0");
extern const char registerStateUpdate[] __asm__("s_099cace8");
extern const char networkProviderUpdate[] __asm__("s_099cad20");
extern const char networkTypeUpdate[] __asm__("s_099cad5c");
extern const char networkIdentifiersUpdate[] __asm__("s_099cad94");
extern const char callListUpdate[] __asm__("s_099cadd0");
extern const char callDurationListUpdate[] __asm__("s_099cae04");
extern const char disconnectReasonUpdate[] __asm__("s_099cae40");
extern const char handsFreeModeUpdate[] __asm__("s_099cae7c");
extern const char mICMuteStateUpdate[] __asm__("s_099caeb4");
extern const char powerDownDelayUpdate[] __asm__("s_099caeec");
extern const char suppServiceResponseUpdate[] __asm__("s_099caf24");
extern const char serviceCodeTypeUpdate[] __asm__("s_099caf64");
extern const char cradlePlugInStateUpdate[] __asm__("s_099cafa0");
extern const char conferenceCallIDUpdate[] __asm__("s_099cafdc");
extern const char telEmerNumsAttrUpdate[] __asm__("s_099cb018");
extern const char cDMAThreeWayCallingSettingUpdate[] __asm__("s_099cb054");
extern const char unknownEvent[] __asm__("s_099cb098");

struct NetworkSearchResultItem;

struct DialNumberValue2 {
    int m_0[22];
};

struct CallWaitingResultItem;

struct CallForwardResultItem;

struct FacilityLockResultItem;

struct ActivationState {
    int m_0[4];
};

struct NADTemperature {
    int m_0[2];
};

struct LockState {
    int m_0[2];
};

struct RegisterState {
    int m_0[4];
};

struct NetworkProvider {
    int m_0[3];
};

struct NetworkIdentifiers {
    int m_0[10];
};

struct CallListItem;

struct CallDurationListItem;

struct ServiceCodeType {
    int m_0[3];
};

struct NetworkSearchResultList {
    int count() const { return m_0; }
    const NetworkSearchResultItem &at(int index) const __asm__("FUN_0882b668");

    int m_0;
    char m_4[20];
};

struct CallWaitingResultList {
    int count() const { return m_0; }
    const CallWaitingResultItem &at(int index) const __asm__("FUN_0882bcf8");

    int m_0;
    char m_4[16];
};

struct CallForwardResultList {
    int count() const { return m_0; }
    const CallForwardResultItem &at(int index) const __asm__("FUN_0882ba94");

    int m_0;
    char m_4[24];
};

struct FacilityLockResultList {
    int count() const { return m_0; }
    const FacilityLockResultItem &at(int index) const __asm__("FUN_0882b824");

    int m_0;
    char m_4[20];
};

struct EmergencyNumbersResultList {
    int count() const { return m_0; }
    const CHBString &at(int index) const __asm__("FUN_0806c590");

    int m_0;
};

struct CallListList {
    int count() const { return m_0; }
    const CallListItem &at(int index) const __asm__("FUN_0882c740");

    int m_0;
    char m_4[40];
};

struct CallDurationListList {
    int count() const { return m_0; }
    const CallDurationListItem &at(int index) const __asm__("FUN_0882c584");

    int m_0;
    char m_4[16];
};

struct TelEmerNumsAttrList {
    int count() const { return m_0; }
    const CHBString &at(int index) const __asm__("FUN_0806c590");

    int m_0;
    char m_4[12];
};

struct CSPHTelephonySAEvent {
    CSPHTelephonySAEvent(int service, short id, int a, int b, int counter, int session);
    void *operator new(unsigned size) throw();
    virtual void destroyInPlace();
    virtual void destroy();
    void setType(int kind, short type)
    {
        m_kind = kind;
        m_type = type;
    }
    void putInt32(int value) __asm__("FUN_08700a80");
    template <class T> void writeInt32(const T &value) { putInt32(value); }
    void putString(const CHBString &value) __asm__("FUN_08700aa8");
    void putBool(int value) __asm__("FUN_09052b14");
    template <class T> void writeBool(const T &value) { putBool(value); }
    void put(const NetworkSearchResultItem &value) __asm__("FUN_0910e9e8");
    void put(const DialNumberValue2 &value) __asm__("FUN_0910fd98");
    void put(const CallWaitingResultItem &value) __asm__("FUN_0910e80c");
    void put(const CallForwardResultItem &value) __asm__("FUN_0910e87c");
    void put(const FacilityLockResultItem &value) __asm__("FUN_0910e964");
    void put(const ActivationState &value) __asm__("FUN_0910e450");
    void put(const NADTemperature &value) __asm__("FUN_0910e510");
    void put(const LockState &value) __asm__("FUN_0910e578");
    void put(const RegisterState &value) __asm__("FUN_0910ee9c");
    void put(const NetworkProvider &value) __asm__("FUN_0910e5e0");
    void put(const NetworkIdentifiers &value) __asm__("FUN_0910e69c");
    void put(const CallListItem &value) __asm__("FUN_0910eaa4");
    void put(const CallDurationListItem &value) __asm__("FUN_0910ebb8");
    void put(const ServiceCodeType &value) __asm__("FUN_0910edfc");

    char m_4[28];
    int m_kind;
    short m_type;
    char m_38[42];
};

struct CSPHTelephonySAAttributes {
    char m_0[100];
    ActivationState m_activationState;
    int m_nADState;
    NADTemperature m_nADTemperature;
    LockState m_lockState;
    int m_signalQuality;
    RegisterState m_registerState;
    NetworkProvider m_networkProvider;
    int m_networkType;
    NetworkIdentifiers m_networkIdentifiers;
    CallListList m_callList;
    CallDurationListList m_callDurationList;
    int m_disconnectReason;
    int m_handsFreeMode;
    int m_mICMuteState;
    int m_powerDownDelay;
    DialNumberValue2 m_suppServiceResponse;
    ServiceCodeType m_serviceCodeType;
    int m_cradlePlugInState;
    int m_conferenceCallID;
    TelEmerNumsAttrList m_telEmerNumsAttr;
    int m_cDMAThreeWayCallingSetting;
    int m_activationStateValid;
    int m_lockStateValid;
    int m_registerStateValid;
    int m_disconnectReasonValid;
    int m_networkProviderValid;
    int m_handsFreeModeValid;
    int m_mICMuteStateValid;
    int m_callListValid;
    int m_callDurationListValid;
    int m_nADStateValid;
    int m_signalQualityValid;
    int m_networkTypeValid;
    int m_networkIdentifiersValid;
    int m_suppServiceResponseValid;
    int m_powerDownDelayValid;
    int m_nADTemperatureValid;
    int m_serviceCodeTypeValid;
    int m_cradlePlugInStateValid;
    int m_conferenceCallIDValid;
    int m_telEmerNumsAttrValid;
    int m_cDMAThreeWayCallingSettingValid;
    char m_504[40];
    int m_networkRegistrationResult;
    NetworkSearchResultList m_networkSearchResult;
    DialNumberValue2 m_dialNumberValue2;
    int m_changeCodeResult;
    CallWaitingResultList m_callWaitingResult;
    CallForwardResultList m_callForwardResult;
    FacilityLockResultList m_facilityLockResult;
    int m_cLIRResult;
    int m_cLIRValue2;
    EmergencyNumbersResultList m_emergencyNumbersResult;
};

class CSPHTelephonySA {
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
    void onEvent(unsigned id) __asm__("FUN_0910ff28");

private:
    const CSPHTelephonySAAttributes *attributes() const { return m_attributes; }
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
    int flag(int valid) __asm__("FUN_086fcffe");
    int send(CSPHTelephonySAEvent *event) __asm__("FUN_086fe934");

    char m_4[176];
    CSPHTelephonySAAttributes *m_attributes;
};

static inline CSPHTelephonySAEvent *createEvent(int session, const short &id, int counter)
{
    CSPHTelephonySAEvent *event = new CSPHTelephonySAEvent(10, id, 0, 0, counter, session);
    if (!event)
        hbAssertFailed(2667, sourceFile);
    return event;
}

void CSPHTelephonySA::onEvent(unsigned id)
{
    CHBTrace trace(&eventTrace);
    if (!m_attributes)
        hbAssertFailed(2658, sourceFile);
    CSPHTelephonySAEvent *event = createEvent(session(id), this->id(), nextEventCounter());
    if (id == 0x80000006) {
        trace.info(networkRegistrationResponse, name(), 2000);
        event->setType(4, 2000);
        event->writeInt32(attributes()->m_networkRegistrationResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000013) {
        trace.info(abortNetworkRegistrationResponse, name(), 2002);
        event->setType(4, 2002);
        event->writeInt32(attributes()->m_networkRegistrationResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000007) {
        trace.info(networkSearchResponse, name(), 2001);
        event->setType(4, 2001);
        {
            const NetworkSearchResultList &list = attributes()->m_networkSearchResult;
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
        event->writeInt32(attributes()->m_networkRegistrationResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000008) {
        trace.info(abortNetworkSearchResponse, name(), 2003);
        event->setType(4, 2003);
        event->writeInt32(attributes()->m_networkRegistrationResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000000) {
        trace.info(dialNumberResponse, name(), 2004);
        event->setType(4, 2004);
        event->writeInt32(attributes()->m_networkRegistrationResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->put(attributes()->m_dialNumberValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000005) {
        trace.info(acceptCallResponse, name(), 2005);
        event->setType(4, 2005);
        event->writeInt32(attributes()->m_networkRegistrationResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000004) {
        trace.info(hangupCallResponse, name(), 2006);
        event->setType(4, 2006);
        event->writeInt32(attributes()->m_networkRegistrationResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000003) {
        trace.info(swapCallsResponse, name(), 2007);
        event->setType(4, 2007);
        event->writeInt32(attributes()->m_networkRegistrationResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000002) {
        trace.info(joinCallsResponse, name(), 2008);
        event->setType(4, 2008);
        event->writeInt32(attributes()->m_networkRegistrationResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000001) {
        trace.info(splitCallResponse, name(), 2009);
        event->setType(4, 2009);
        event->writeInt32(attributes()->m_networkRegistrationResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000009) {
        trace.info(phoneEnableResponse, name(), 2010);
        event->setType(4, 2010);
        event->writeInt32(attributes()->m_networkRegistrationResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x8000000c) {
        trace.info(changeCodeResponse, name(), 2011);
        event->setType(4, 2011);
        event->writeInt32(attributes()->m_changeCodeResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_networkRegistrationResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x8000000a) {
        trace.info(restoreFactorySettingsResponse, name(), 2012);
        event->setType(4, 2012);
        event->writeInt32(attributes()->m_networkRegistrationResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x8000000d) {
        trace.info(callWaitingResponse, name(), 2013);
        event->setType(4, 2013);
        {
            const CallWaitingResultList &list = attributes()->m_callWaitingResult;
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
        event->writeInt32(attributes()->m_networkRegistrationResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x8000000e) {
        trace.info(callForwardResponse, name(), 2014);
        event->setType(4, 2014);
        {
            const CallForwardResultList &list = attributes()->m_callForwardResult;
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
        event->writeInt32(attributes()->m_networkRegistrationResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x8000000f) {
        trace.info(facilityLockResponse, name(), 2015);
        event->setType(4, 2015);
        {
            const FacilityLockResultList &list = attributes()->m_facilityLockResult;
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
        event->writeInt32(attributes()->m_networkRegistrationResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000010) {
        trace.info(cLIRResponse, name(), 2016);
        event->setType(4, 2016);
        event->writeInt32(attributes()->m_cLIRResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_cLIRValue2);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->writeInt32(attributes()->m_networkRegistrationResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x8000000b) {
        trace.info(telPowerResponse, name(), 2017);
        event->setType(4, 2017);
        event->writeInt32(attributes()->m_networkRegistrationResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000011) {
        trace.info(emergencyNumbersResponse, name(), 2019);
        event->setType(4, 2019);
        {
            const EmergencyNumbersResultList &list = attributes()->m_emergencyNumbersResult;
            int count = list.count();
            event->writeInt32(count);
            if (lockStatus(&saLock) != -1)
                goto fail;
            for (int i = 0; i < count; ++i) {
                event->putString(list.at(i));
                if (lockStatus(&saLock) != -1)
                    goto fail;
            }
        }
        event->writeInt32(attributes()->m_networkRegistrationResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000012) {
        trace.info(serviceCodeAbortResponse, name(), 2018);
        event->setType(4, 2018);
        event->writeInt32(attributes()->m_networkRegistrationResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0xc0000000) {
        event->setType(2, 1);
        int valid = attributes()->m_activationStateValid;
        event->put(attributes()->m_activationState);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(activationStateUpdate, name(), 1, flag(valid));
    } else if (id == 0xc0000009) {
        event->setType(2, 2);
        int valid = attributes()->m_nADStateValid;
        event->writeInt32(attributes()->m_nADState);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(nADStateUpdate, name(), 2, flag(valid));
    } else if (id == 0xc000000f) {
        event->setType(2, 3);
        int valid = attributes()->m_nADTemperatureValid;
        event->put(attributes()->m_nADTemperature);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(nADTemperatureUpdate, name(), 3, flag(valid));
    } else if (id == 0xc0000001) {
        event->setType(2, 4);
        int valid = attributes()->m_lockStateValid;
        event->put(attributes()->m_lockState);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(lockStateUpdate, name(), 4, flag(valid));
    } else if (id == 0xc000000a) {
        event->setType(2, 5);
        int valid = attributes()->m_signalQualityValid;
        event->writeInt32(attributes()->m_signalQuality);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(signalQualityUpdate, name(), 5, flag(valid));
    } else if (id == 0xc0000002) {
        event->setType(2, 6);
        int valid = attributes()->m_registerStateValid;
        event->put(attributes()->m_registerState);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(registerStateUpdate, name(), 6, flag(valid));
    } else if (id == 0xc0000004) {
        event->setType(2, 7);
        int valid = attributes()->m_networkProviderValid;
        event->put(attributes()->m_networkProvider);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(networkProviderUpdate, name(), 7, flag(valid));
    } else if (id == 0xc000000b) {
        event->setType(2, 8);
        int valid = attributes()->m_networkTypeValid;
        event->writeInt32(attributes()->m_networkType);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(networkTypeUpdate, name(), 8, flag(valid));
    } else if (id == 0xc000000c) {
        event->setType(2, 9);
        int valid = attributes()->m_networkIdentifiersValid;
        event->put(attributes()->m_networkIdentifiers);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(networkIdentifiersUpdate, name(), 9, flag(valid));
    } else if (id == 0xc0000007) {
        event->setType(2, 10);
        int valid = attributes()->m_callListValid;
        const CallListList &list = attributes()->m_callList;
        int count = list.count();
        event->writeInt32(count);
        if (lockStatus(&saLock) != -1)
            goto fail;
        for (int i = 0; i < count; ++i) {
            event->put(list.at(i));
            if (lockStatus(&saLock) != -1)
                goto fail;
        }
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(callListUpdate, name(), 10, flag(valid));
    } else if (id == 0xc0000008) {
        event->setType(2, 11);
        int valid = attributes()->m_callDurationListValid;
        const CallDurationListList &list = attributes()->m_callDurationList;
        int count = list.count();
        event->writeInt32(count);
        if (lockStatus(&saLock) != -1)
            goto fail;
        for (int i = 0; i < count; ++i) {
            event->put(list.at(i));
            if (lockStatus(&saLock) != -1)
                goto fail;
        }
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(callDurationListUpdate, name(), 11, flag(valid));
    } else if (id == 0xc0000003) {
        event->setType(2, 12);
        int valid = attributes()->m_disconnectReasonValid;
        event->writeInt32(attributes()->m_disconnectReason);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(disconnectReasonUpdate, name(), 12, flag(valid));
    } else if (id == 0xc0000005) {
        event->setType(2, 13);
        int valid = attributes()->m_handsFreeModeValid;
        event->writeInt32(attributes()->m_handsFreeMode);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(handsFreeModeUpdate, name(), 13, flag(valid));
    } else if (id == 0xc0000006) {
        event->setType(2, 14);
        int valid = attributes()->m_mICMuteStateValid;
        event->writeInt32(attributes()->m_mICMuteState);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(mICMuteStateUpdate, name(), 14, flag(valid));
    } else if (id == 0xc000000e) {
        event->setType(2, 15);
        int valid = attributes()->m_powerDownDelayValid;
        event->writeInt32(attributes()->m_powerDownDelay);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(powerDownDelayUpdate, name(), 15, flag(valid));
    } else if (id == 0xc000000d) {
        event->setType(2, 16);
        int valid = attributes()->m_suppServiceResponseValid;
        event->put(attributes()->m_suppServiceResponse);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(suppServiceResponseUpdate, name(), 16, flag(valid));
    } else if (id == 0xc0000010) {
        event->setType(2, 17);
        int valid = attributes()->m_serviceCodeTypeValid;
        event->put(attributes()->m_serviceCodeType);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(serviceCodeTypeUpdate, name(), 17, flag(valid));
    } else if (id == 0xc0000011) {
        event->setType(2, 18);
        int valid = attributes()->m_cradlePlugInStateValid;
        event->writeInt32(attributes()->m_cradlePlugInState);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(cradlePlugInStateUpdate, name(), 18, flag(valid));
    } else if (id == 0xc0000012) {
        event->setType(2, 19);
        int valid = attributes()->m_conferenceCallIDValid;
        event->writeInt32(attributes()->m_conferenceCallID);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(conferenceCallIDUpdate, name(), 19, flag(valid));
    } else if (id == 0xc0000013) {
        event->setType(2, 20);
        int valid = attributes()->m_telEmerNumsAttrValid;
        const TelEmerNumsAttrList &list = attributes()->m_telEmerNumsAttr;
        int count = list.count();
        event->writeInt32(count);
        if (lockStatus(&saLock) != -1)
            goto fail;
        for (int i = 0; i < count; ++i) {
            event->putString(list.at(i));
            if (lockStatus(&saLock) != -1)
                goto fail;
        }
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(telEmerNumsAttrUpdate, name(), 20, flag(valid));
    } else if (id == 0xc0000014) {
        event->setType(2, 21);
        int valid = attributes()->m_cDMAThreeWayCallingSettingValid;
        event->writeBool(attributes()->m_cDMAThreeWayCallingSetting);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(cDMAThreeWayCallingSettingUpdate, name(), 21, flag(valid));
    } else {
        trace.error(unknownEvent, name(), id);
        goto done;
    }
    if (!event)
        hbAssertFailed(3387, sourceFile);
    if (!send(event))
        hbAssertFailed(3389, sourceFile);
    return;
fail:
    if (lockStatus(&saLock) == -1)
        hbAssertFailed(3396, sourceFile);
done:
    if (event)
        event->destroy();
}
