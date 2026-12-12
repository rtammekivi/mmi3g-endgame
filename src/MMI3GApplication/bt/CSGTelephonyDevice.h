#ifndef CSGTELEPHONYDEVICE_H
#define CSGTELEPHONYDEVICE_H

#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"
#include "CGScpApi.h"

extern "C" int atexit(void (*fn)(void));

class C_093d5154 {
public:
    C_093d5154();
    virtual ~C_093d5154();

protected:
    int m_data[4];
};

class CHBMutex {
public:
    CHBMutex(int recursive, int flags);
    ~CHBMutex();
    int lock(int timeout) __asm__("FUN_080804bc");
    void unlock() __asm__("FUN_08080678");

private:
    int m_0[2];
};

class CSGTelephonyDeviceConfig {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual CHBString deviceDataName();
    virtual CHBString smsName();
    virtual CHBString serviceName();
    virtual CHBString vcardName();
    virtual CHBString dialUpName();
};

#define TELDEV_MEMBER(T, N)                                                                                         \
    class T {                                                                                                        \
    public:                                                                                                          \
        T(CGScpApi *api, const CHBString &name);                                                                     \
        ~T();                                                                                                        \
                                                                                                                     \
    private:                                                                                                         \
        char m_[N];                                                                                                  \
    };

TELDEV_MEMBER(CSGTelDevSMS, 0x148)
TELDEV_MEMBER(CSGTelDevSWUpdate, 0x130)
TELDEV_MEMBER(CSGTelDevDeviceData, 0x138)
TELDEV_MEMBER(CSGTelDevVersionInfo, 0x120)
TELDEV_MEMBER(CSGTelDevVCard, 0x11c)
TELDEV_MEMBER(CSGTelDevDialUp, 0x12c)

class CSGTelDevPhone {
public:
    CSGTelDevPhone(CGScpApi *api, const CHBString &deviceName, const CHBString &name);
    ~CSGTelDevPhone();

private:
    char m_[0x290];
};

const char *const &telephonyDeviceNameRef() __asm__("FUN_0804d424");
inline const char *const &telephonyDeviceName() { return telephonyDeviceNameRef(); }
CHBString telephonyReaderThreadName(int n) __asm__("FUN_0849e05c");
const char *telephonyChannel() __asm__("FUN_08556858");
int telephonyTimeout() __asm__("FUN_0855686c");

class CSGTelephonyDevice : public C_093d5154 {
public:
    CSGTelephonyDevice(CSGTelephonyDeviceConfig *config);
    virtual ~CSGTelephonyDevice();
    static int reserveReaderThread(const CHBString &name);

    CHBString m_name;
    int m_readerThread;
    CGScpApi m_scp;
    CSGTelDevSMS m_sms;
    CSGTelDevSWUpdate m_swUpdate;
    CSGTelDevDeviceData m_deviceData;
    CSGTelDevPhone m_phone;
    CSGTelDevVersionInfo m_versionInfo;
    CSGTelDevVCard m_vcard;
    CSGTelDevDialUp m_dialUp;
};

#endif
