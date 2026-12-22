#ifndef CGTELGENERALHANDLER_H
#define CGTELGENERALHANDLER_H

#pragma interface
#include "CGTelCallHandler.h"

extern const CHBTraceInfo traceTelGeneralHandler __asm__("d_09cdb4d0");
extern const char sourceFileTelGeneralHandler[] __asm__("s_0950b00c");

enum {
    ATTRIBUTE_REGISTER_STATE = 0xc0000003,
    ATTRIBUTE_LINE_STATE = 0xc0000005,
    ATTRIBUTE_SUPP_SERVICE_NOTIFY = 0xc000001f,
    ATTRIBUTE_SUPP_SERVICE_RELEASE = 0xc0000020,
    ATTRIBUTE_SUPP_SERVICE_REQUEST = 0xc0000021
};

class CTelSuppServiceState {
public:
    CTelSuppServiceState();
    ~CTelSuppServiceState();

    CHBString m_text;
    int m_state;
};

class CTelServiceStates {
public:
    CTelServiceStates();
    ~CTelServiceStates();
    void append(const int &state) __asm__("FUN_08415458");

    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

class CTelCallWaitingStatus {
public:
    CTelCallWaitingStatus();
    ~CTelCallWaitingStatus();

    int m_voice;
    int m_data;
    int m_fax;
};

class CTelCallForwardStatus {
public:
    CTelCallForwardStatus();

    int m_mode;
    int m_reason;
    int m_callType;
    CHBString m_number;
    unsigned short m_time;
    int m_active;
};

class CGTelGeneralHandler {
public:
    void handleNetworkName() __asm__("FUN_08413bd0");
    void handleLineState() __asm__("FUN_08413cec");
    void handleRegisterState() __asm__("FUN_08413dfc");
    void handleSuppService() __asm__("FUN_08413ed4");
    void setCallWaiting(const int &action, const int &serviceClass) __asm__("FUN_0841409c");
    void handleCallWaitingStatus() __asm__("FUN_08414298");
    void setClir(const int &action) __asm__("FUN_084143f0");
    void handleClirStatus() __asm__("FUN_084145e4");
    void setCallForward(const int &mode, const int &reason, const int &callType, const CHBString &number,
        const unsigned char &time) __asm__("FUN_08414704");
    void handleCallForwardStatus() __asm__("FUN_08414b3c");
    void setCallBarring(const int &type, const int &mode, const int &callType, const CHBString &password)
        __asm__("FUN_08414d54");
    void handleCallBarringStatus() __asm__("FUN_084150dc");
    void handleServices() __asm__("FUN_08415474");

private:
    int m_0;
    CTelephonyStubAccess *m_stub;
    CTelephoneFblockAccess *m_phone;
};

#endif
