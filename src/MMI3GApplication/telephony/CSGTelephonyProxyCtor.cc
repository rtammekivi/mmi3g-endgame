/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CSGTelephonyProxyC1EPKcS1_=0x0847000c _ZTV17CSGTelephonyProxy=0x0951d89c _ZN8CHBProxyC2EPKcS1_iPKvPiS4_=0x080936c8 _ZN19CTelActivationStateC1Ev=0x08085636 _ZN13CTelCallEntryC1Ev=0x08f7e2e8 _ZN16CTelServiceStateC1Ev=0x08073e7c _ZN11CTelNetworkC1Ev=0x0846b924 _ZN16CTelRegistrationC1Ev=0x08414084 _ZN13CTelPhoneInfoC1Ev=0x0846b9c0 _ZN13CTelLockStateC1Ev=0x08414b24 */
#include "CHBString.h"

class CHBProxy {
public:
    CHBProxy(const char *interface, const char *name, int major, const void *info, int *attributeStates, int *responseIds);
    virtual ~CHBProxy();

private:
    char m_4[96];
};

class CTelActivationState {
public:
    CTelActivationState();

private:
    int m_0[12];
};

class CTelCallEntry {
public:
    CTelCallEntry();

private:
    int m_0[11];
};

class CTelServiceState {
public:
    CTelServiceState();

private:
    int m_0[4];
};

class CTelNetwork {
public:
    CTelNetwork();

private:
    int m_0[2];
};

class CTelRegistration {
public:
    CTelRegistration();

private:
    int m_0[4];
};

class CTelPhoneInfo {
public:
    CTelPhoneInfo();

private:
    int m_0[7];
};

class CTelLockState {
public:
    CTelLockState();

private:
    int m_0[11];
};

class CSGTelephonyProxy : public CHBProxy {
public:
    CSGTelephonyProxy(const char *interface, const char *name);
    virtual ~CSGTelephonyProxy();
    static const void *info() __asm__("FUN_0846fd1c");

private:
    CTelActivationState m_activation;
    CHBString m_provider;
    char m_152[12];
    CTelCallEntry m_call0;
    CTelCallEntry m_call1;
    CTelCallEntry m_call2;
    CTelCallEntry m_call3;
    CTelCallEntry m_call4;
    CTelCallEntry m_call5;
    CTelServiceState m_service;
    CTelServiceState m_supplementaryService;
    CTelNetwork m_network;
    CTelRegistration m_registration;
    CTelPhoneInfo m_phoneInfo;
    CHBString m_imei;
    CTelLockState m_lockState;
    CHBString m_manufacturer;
    CHBString m_model;
    CHBString m_revision;
    int m_attributeStates[34];
    int m_responseIds[1];
};

CSGTelephonyProxy::CSGTelephonyProxy(const char *interface, const char *name)
    : CHBProxy(interface, name, 84, info(), m_attributeStates, m_responseIds)
{
}
