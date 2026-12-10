/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10C_093d5154C2Ev=0x08075388 _ZN10C_093d5154D2Ev=0x080753b4 _ZN8CHBMutexC1Eii=0x08084800 _ZGVZN18CSGTelephonyDevice19reserveReaderThreadERK9CHBStringE7s_mutex=0x09cdda0c _ZZN18CSGTelephonyDevice19reserveReaderThreadERK9CHBStringE7s_mutex=0x09cdda14 __tcf_0=0x0849df8c atexit=0x0804bfac _ZN8CHBMutexD1Ev=0x08084844 _ZN8CGScpApiC1ERK9CHBStringS2_S2_i=0x08f70834 _ZN8CGScpApiD1Ev=0x08f70a00 _ZN12CSGTelDevSMSC1EP8CGScpApiRK9CHBString=0x084a0ac0 _ZN12CSGTelDevSMSD1Ev=0x084a0b88 _ZN17CSGTelDevSWUpdateC1EP8CGScpApiRK9CHBString=0x084bbab0 _ZN17CSGTelDevSWUpdateD1Ev=0x084bbb68 _ZN19CSGTelDevDeviceDataC1EP8CGScpApiRK9CHBString=0x084bcd24 _ZN19CSGTelDevDeviceDataD1Ev=0x084bcdd4 _ZN14CSGTelDevPhoneC1EP8CGScpApiRK9CHBStringS4_=0x084a6fe4 _ZN14CSGTelDevPhoneD1Ev=0x084a7144 _ZN20CSGTelDevVersionInfoC1EP8CGScpApiRK9CHBString=0x084a6398 _ZN20CSGTelDevVersionInfoD1Ev=0x084a6448 _ZN14CSGTelDevVCardC1EP8CGScpApiRK9CHBString=0x0849f7d4 _ZN14CSGTelDevVCardD1Ev=0x0849f864 _ZN15CSGTelDevDialUpC1EP8CGScpApiRK9CHBString=0x0849e300 _ZN15CSGTelDevDialUpD1Ev=0x0849e3dc _ZN18CSGTelephonyDevice19reserveReaderThreadERK9CHBString=0x0849dfa8 _ZdlPv=0x0807e414 */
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

const char *const &telephonyDeviceName() __asm__("FUN_0804d424");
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

extern const CHBTraceInfo traceTelephonyDevice __asm__("d_09cdda00");
extern const char telephonyNoReaderThread[] __asm__("s_0952b810");
extern int telephonyReaderThreads[] __asm__("d_09a37938");

int CSGTelephonyDevice::reserveReaderThread(const CHBString &name)
{
    CHBTrace trace(&traceTelephonyDevice);
    static CHBMutex s_mutex(1, 0);
    s_mutex.lock(-1);
    unsigned i;
    for (i = 1; i <= 2; i++) {
        if (telephonyReaderThreads[i] == 0) {
            telephonyReaderThreads[i] = 1;
            break;
        }
    }
    if (i > 2) {
        trace.error(telephonyNoReaderThread);
        i = 0;
    }
    s_mutex.unlock();
    return i;
}
