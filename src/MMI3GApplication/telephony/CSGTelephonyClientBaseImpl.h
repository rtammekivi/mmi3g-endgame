#ifndef CSGTELEPHONYCLIENTBASEIMPL_H
#define CSGTELEPHONYCLIENTBASEIMPL_H

#pragma interface

#include "CTelephonyPhone.h"

enum TelPowerStatus {
    POWER_OFF = 1,
    POWER_ON_PENDING = 2,
    POWER_OFF_PENDING = 3,
    POWER_ON = 4
};

enum TelLockState {
    LOCK_PIN = 1,
    LOCK_PUK = 2,
    LOCK_ENABLE = 3,
    LOCK_DISABLE = 4,
    LOCK_PIN2 = 5
};

enum TelRequest {
    REQUEST_SWITCH_PHONE_POWER = 0x80000000,
    REQUEST_PHONE_ENABLE,
    REQUEST_DIAL_NUMBER,
    REQUEST_SEND_DTMF,
    REQUEST_SPLIT_CALL,
    REQUEST_JOIN_CALLS,
    REQUEST_SWAP_CALLS,
    REQUEST_HANGUP,
    REQUEST_ACCEPT_CALL,
    REQUEST_PUT_ACTIVE_CALLS_ON_HOLD,
    REQUEST_RESUME_CALLS_ON_HOLD,
    REQUEST_CALL_WAITING_SERVICE,
    REQUEST_CLIR,
    REQUEST_CHANGE_CODE,
    REQUEST_CALL_FORWARD,
    REQUEST_DEFLECT_CALL,
    REQUEST_CALL_BARRING,
    REQUEST_RELEASE_ACTIVE_CALL_ACCEPT_HELD_CALL
};

class CTelInstanceIdList {
public:
    int count() const { return m_count; }
    const unsigned char &operator[](int i) const __asm__("FUN_08085ec0");

private:
    int m_count;
    int m_capacity;
    unsigned char *m_data;
    unsigned char m_default;
};

class CSGTelephonyClientBase {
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
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void responsePhoneEnable(const int &result);

private:
    int m_4[6];
};

class CSGTelephonyClientBaseImpl : public CSGTelephonyClientBase {
public:
    void responseInvalid(unsigned id) __asm__("FUN_08994294");
    void onLockStatusUpdate(const int &status) __asm__("FUN_089945e4");
    void onHandsFreeStatusUpdate(const int &status, const int &validity) __asm__("FUN_089946a0");
    void onIMSIUpdate(const CHBString &imsi, const int &validity) __asm__("FUN_08994798");
    void onSIMIDUpdate(const CHBString &simId, const int &validity) __asm__("FUN_08994818");
    void responseSwitchPhonePower(const int &result) __asm__("FUN_0899493c");
    virtual void responsePhoneEnable(const int &result) __asm__("FUN_08994c60");
    void responseChangeCode(const int &result) __asm__("FUN_08994d6c");
    void requestChangeCodeFailed(int error) __asm__("FUN_08994e7c");
    void onSignalQualityUpdate(const unsigned short &quality, const int &validity) __asm__("FUN_08995040");

protected:
    int convertError(int error) __asm__("FUN_089949ec");
    int convertResult(unsigned result) __asm__("FUN_08994b64");
    int requestSwitchPhonePower(const int &on) __asm__("FUN_0897bb48");
    void connect(int instance) __asm__("FUN_08993434");

    CTelephonyPhone *m_phone;
};

class CSGTelephonyClientBaseNADImpl : public CSGTelephonyClientBaseImpl {
public:
    void onPowerStatusUpdate(const int &status, const int &validity) __asm__("FUN_08993650");
    void onIMEIUpdate(const CHBString &imei, const int &validity) __asm__("FUN_08993784");
    void onAvailableInstIDsUpdate(const CTelInstanceIdList &ids) __asm__("FUN_08993878");

private:
    int m_nadSwitchOnAllowed;
};

class CSGTelephonyClientBaseBTImpl : public CSGTelephonyClientBaseImpl {
public:
    void onIMEIUpdate(const CHBString &imei, const int &validity) __asm__("FUN_08993d64");
    void onDeviceSupportsInBandRingingUpdate(const int &supported, const int &validity) __asm__("FUN_08993e14");
    void onAvailableInstIDsUpdate(const CTelInstanceIdList &ids) __asm__("FUN_08993ebc");
};

extern const CHBString emptyTelString __asm__("d_09a6b4c0");

#endif
