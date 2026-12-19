/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c atexit=0x0804bfac _ZN10SClockTimeC1Ev=0x09154a74 _ZN10SClockTimeC1ERKS_=0x09154ad4 _ZN10SClockTimeD1Ev=0x09154ae8 _ZN10SClockTimeaSERKS_=0x09154a98 _ZN21SSettingsCapabilitiesC1ERKS_=0x09155030 _ZN21SSettingsCapabilitiesD1Ev=0x09155044 _ZGVZN20CCarKombiCDEFHandler17processStatusZeitEiE8lastTime=0x09cfe59c _ZZN20CCarKombiCDEFHandler17processStatusZeitEiE8lastTime=0x09cfe5a4 __tcf_0=0x0885fac4 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceZeit __asm__("d_09cfe470");
extern const char s_09672e88[];
extern int g_clockTimeForced __asm__("d_09a3bb20");

int propByte(const void *element) __asm__("FUN_0809d03c");
int propByte2(const void *element) __asm__("FUN_0809d178");
int propValue(const void *element) __asm__("FUN_0809e6ec");

class SClockTime {
public:
    SClockTime();
    SClockTime(const SClockTime &other);
    ~SClockTime();
    SClockTime &operator=(const SClockTime &other);

    unsigned char hours;
    unsigned char minutes;
    unsigned char seconds;
    unsigned char format;
    int source;
};

class SSettingsCapabilities {
public:
    SSettingsCapabilities(const SSettingsCapabilities &other);
    ~SSettingsCapabilities();

    int date;
    int dateFormat;
    int clock;
    int clockFormat;
    int clockSource;
    int language;
    int temperatureUnit;
    int distanceUnit;
    int distanceSpeedUnit;
    int pressureUnit;
    int volumeUnit;
    int consumptionUnit;
};

void traceClockTime(const char *where, const SClockTime &time) __asm__("FUN_088654a8");

class CCarKombiModel {
public:
    char *zeit() __asm__("FUN_091f3962");
};

class CCarKombiService {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void updateClockTime(const SClockTime &time);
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
    virtual void updateSettingsCapabilites(const SSettingsCapabilities &caps);
    virtual void v24();
    virtual void v25();
    virtual void updateClockDateByUserIsChanged(int changed);

    char m_pad4[148];
    SClockTime m_time;
    char m_padA0[184];
    SSettingsCapabilities m_settingsCapabilities;
};

class CCarKombiCDEFHandler {
public:
    void processStatusZeit(int error) __asm__("FUN_0885fae0");

    char m_pad0[16];
    CCarKombiService *m_service;
    char m_pad20[4];
    CCarKombiModel *m_model;
    char m_pad28[16];
    int m_zeitReceived;
};

void CCarKombiCDEFHandler::processStatusZeit(int error)
{
    CHBTrace trace(&traceZeit);
    if (error == 0) {
        m_zeitReceived = 1;
        if (m_service != 0) {
            char *rec = m_model->zeit();
            SClockTime time(m_service->m_time);
            static SClockTime lastTime;
            time.hours = propByte(rec + 0x1a8);
            time.minutes = propByte(rec + 0x1c0);
            time.seconds = propByte(rec + 0x1d8);
            time.format = propByte2(rec + 0x1f0);
            time.source = propValue(rec + 0x208);
            m_service->updateClockDateByUserIsChanged(0);
            if (time.hours != lastTime.hours || time.minutes != lastTime.minutes || time.format != lastTime.format ||
                time.source != lastTime.source || g_clockTimeForced != 0) {
                m_service->updateClockTime(time);
                lastTime = time;
                g_clockTimeForced = 0;
            }
            traceClockTime(s_09672e88, time);
            SSettingsCapabilities caps(m_service->m_settingsCapabilities);
            caps.clock = 2;
            m_service->updateSettingsCapabilites(caps);
        }
    }
}
