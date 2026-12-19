/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10SClockDateC1ERKS_=0x09154a14 _ZN10SClockDateD1Ev=0x09154a28 _ZN21SSettingsCapabilitiesC1ERKS_=0x09155030 _ZN21SSettingsCapabilitiesD1Ev=0x09155044 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceDatum __asm__("d_09cfe47c");
extern const char s_09672e74[];

int propByte(const void *element) __asm__("FUN_0809d03c");

class SClockDate {
public:
    SClockDate(const SClockDate &other);
    ~SClockDate();

    unsigned char day;
    unsigned char month;
    unsigned char year;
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

void traceClockDate(const char *where, const SClockDate &date) __asm__("FUN_08865438");

class CCarKombiModel {
public:
    char *datum() __asm__("FUN_091f394e");
};

class CCarKombiService {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void updateClockDate(const SClockDate &date);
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
    virtual void updateSettingsCapabilites(const SSettingsCapabilities &caps);
    virtual void v24();
    virtual void v25();
    virtual void updateClockDateByUserIsChanged(int changed);

    char m_pad4[144];
    SClockDate m_date;
    char m_pad151[193];
    SSettingsCapabilities m_settingsCapabilities;
};

class CCarKombiCDEFHandler {
public:
    void processStatusDatum(int error) __asm__("FUN_0885f9c0");

    char m_pad0[16];
    CCarKombiService *m_service;
    char m_pad20[4];
    CCarKombiModel *m_model;
    char m_pad28[12];
    int m_datumReceived;
};

void CCarKombiCDEFHandler::processStatusDatum(int error)
{
    CHBTrace trace(&traceDatum);
    if (error == 0) {
        m_datumReceived = 1;
        if (m_service != 0) {
            char *rec = m_model->datum();
            SClockDate date(m_service->m_date);
            date.year = propByte(rec + 0x1d8);
            date.month = propByte(rec + 0x1c0);
            date.day = propByte(rec + 0x1a8);
            m_service->updateClockDateByUserIsChanged(0);
            m_service->updateClockDate(date);
            traceClockDate(s_09672e74, date);
            SSettingsCapabilities caps(m_service->m_settingsCapabilities);
            caps.date = 2;
            m_service->updateSettingsCapabilites(caps);
        }
    }
}
