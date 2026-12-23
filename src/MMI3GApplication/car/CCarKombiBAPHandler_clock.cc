/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c atexit=0x0804bfac _ZN10SClockDateC1ERKS_=0x09154a14 _ZN10SClockDateD1Ev=0x09154a28 _ZN10SClockTimeC1ERKS_=0x09154ad4 _ZN10SClockTimeD1Ev=0x09154ae8 _ZN10SClockTimeaSERKS_=0x09154a98 _ZN11SClockModusC1ERKS_=0x09154b9c _ZN11SClockModusD1Ev=0x09154bb0 _ZN21SSettingsCapabilitiesC1ERKS_=0x09155030 _ZN21SSettingsCapabilitiesD1Ev=0x09155044 */
#include "CHBTrace.h"

extern "C" int atexit(void (*function)());

extern const CHBTraceInfo traceClock __asm__("d_09cfe5d0");
extern const char sClockRecord[] __asm__("s_09673f98");
extern const char sClock[] __asm__("s_09673fc8");
extern int g_clockTimeForced __asm__("d_09a3bb2c");

struct SBits;

int propByte(const void *element) __asm__("FUN_0809d03c");
const SBits *clockBits(const void *element) __asm__("FUN_0809baa4");

class SClockDate {
public:
    SClockDate(const SClockDate &other);
    ~SClockDate();

    unsigned char day;
    unsigned char month;
    unsigned char year;
};

class SClockTime {
public:
    SClockTime(const SClockTime &other);
    ~SClockTime();
    SClockTime &operator=(const SClockTime &other);

    unsigned char hours;
    unsigned char minutes;
    unsigned char seconds;
    unsigned char format;
    int source;
};

class SClockModus {
public:
    SClockModus(const SClockModus &other);
    ~SClockModus();

    int clockSource;
    int quarzAvailable;
    int quarzOk;
    int radioClockAvailable;
    int radioReceiveOk;
    int gpsClockAvailable;
    int gpsClockReceiveOk;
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

extern unsigned char lastTimeGuard __asm__("d_09cfe6d8");
extern SClockTime lastTime __asm__("d_09cfe6e0");
void constructLastTime(SClockTime *time) __asm__("FUN_09154a74");
void destroyLastTime() __asm__("FUN_08862fa0");

void traceClockDate(const char *where, const SClockDate &date) __asm__("FUN_08865438");
void traceClockTime(const char *where, const SClockTime &time) __asm__("FUN_088654a8");
void traceClockModus(const char *where, const SClockModus &modus) __asm__("FUN_08865548");
void traceSettingsCapabilities(const char *where, const SSettingsCapabilities &caps) __asm__("FUN_08865a24");

class CCarKombiService {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void updateClockDate(const SClockDate &date);
    virtual void updateClockTime(const SClockTime &time);
    virtual void updateClockModus(const SClockModus &modus);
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
    SClockTime m_time;
    SClockModus m_clockModus;
    char m_padbc[156];
    SSettingsCapabilities m_settingsCapabilities;
    char m_pad188[68];
    int m_clockDateByUser;
};

class CCarKombiModel;

char *clockRecord(CCarKombiModel *model) __asm__("FUN_091e45e2");

class CCarKombiBAPHandler {
public:
    void processStatusClock(int pos, int error) __asm__("FUN_08863d60");
    int handleBit(unsigned char *which, unsigned char e) __asm__("FUN_08862f6c");
    int dispatchBit(unsigned char *which, unsigned int idx, const SBits *bits, int e) __asm__("FUN_088632e8");
    int dispatchClock(char *rec, unsigned int idx);

    char m_pad0[16];
    CCarKombiService *m_service;
    char m_pad20[4];
    CCarKombiModel *m_model;
    char m_pad28[4];
    int m_clockReceived;
    char m_pad36[48];
    int m_clock;
};

inline int CCarKombiBAPHandler::dispatchClock(char *rec, unsigned int idx)
{
    const SBits *bits = clockBits(rec + 0x1ac);
    unsigned char e = propByte(rec + 0x1f0);
    return dispatchBit((unsigned char *)&m_clock, idx, bits, e);
}

static inline int isEitherPos(int pos, int a, int b)
{
    return pos == a || pos == b;
}

void CCarKombiBAPHandler::processStatusClock(int pos, int error)
{
    CHBTrace trace(&traceClock);
    if (error == 0) {
        char *rec = clockRecord(m_model);
        trace.info(sClockRecord, pos);
        m_clockReceived = 1;
        if (m_service) {
            if ((unsigned int)(pos + 1) <= 3) {
                SSettingsCapabilities caps(m_service->m_settingsCapabilities);
                int radio = dispatchClock(rec, 22);
                int gps = dispatchClock(rec, 28);
                handleBit((unsigned char *)&m_clock, propByte(rec + 0x1f0));
                caps.date = dispatchClock(rec, 24);
                caps.clock = dispatchClock(rec, 25);
                unsigned char sources = 0;
                if (propByte(rec + 0x208) & 1)
                    sources++;
                if ((unsigned int)propByte(rec + 0x208) >> 1 & 1)
                    sources++;
                if ((unsigned int)propByte(rec + 0x208) >> 2 & 1)
                    sources++;
                if (sources > 1) {
                    if ((radio == 2) & (gps == 2))
                        caps.clockSource = 2;
                    else {
                        int both = (radio != 0) & (gps != 0);
                        if (both)
                            caps.clockSource = 1;
                        else
                            caps.clockSource = 0;
                    }
                } else {
                    caps.clockSource = 0;
                }
                m_service->updateSettingsCapabilites(caps);
                if (m_clock > 0 && m_service->m_clockDateByUser != 0)
                    m_service->updateClockDateByUserIsChanged(0);
                traceSettingsCapabilities(sClock, caps);
            }
            if (isEitherPos(pos, -1, 3) || isEitherPos(pos, 4, 5)) {
                SClockDate date(m_service->m_date);
                m_service->updateClockDateByUserIsChanged(0);
                date.day = propByte(rec + 0x220);
                date.month = propByte(rec + 0x238);
                date.year = propByte(rec + 0x250);
                m_service->updateClockDate(date);
                traceClockDate(sClock, date);
            }
            if (isEitherPos(pos, -1, 6) || isEitherPos(pos, 7, 8) || isEitherPos(pos, 9, 10)) {
                SClockTime time(m_service->m_time);
                m_service->updateClockDateByUserIsChanged(0);
                if (!lastTimeGuard) {
                    constructLastTime(&lastTime);
                    lastTimeGuard = 1;
                    atexit(destroyLastTime);
                }
                time.hours = propByte(rec + 0x268);
                time.minutes = propByte(rec + 0x280);
                time.seconds = propByte(rec + 0x298);
                time.format = propByte(rec + 0x2b0);
                time.source = (unsigned char)propByte(rec + 0x268) != 0;
                if (time.hours != lastTime.hours || time.minutes != lastTime.minutes || time.format != lastTime.format ||
                    time.source != lastTime.source || g_clockTimeForced != 0) {
                    m_service->updateClockTime(time);
                    lastTime = time;
                    g_clockTimeForced = 0;
                }
                traceClockTime(sClock, time);
            }
            if (isEitherPos(pos, -1, 2) || isEitherPos(pos, 11, 12)) {
                SClockModus modus(m_service->m_clockModus);
                if ((propByte(rec + 0x2e0) & 1) > 0)
                    modus.clockSource = 1;
                else if ((propByte(rec + 0x2e0) & 2) > 0)
                    modus.clockSource = 2;
                else if ((propByte(rec + 0x2e0) & 4) > 0)
                    modus.clockSource = 3;
                else
                    modus.clockSource = 0;
                modus.quarzAvailable = !(propByte(rec + 0x208) & 1) ? 0 : 1;
                modus.quarzOk = !(propByte(rec + 0x2f8) & 1) ? 0 : 1;
                modus.radioClockAvailable = !((unsigned int)propByte(rec + 0x208) >> 1 & 1) ? 0 : 1;
                modus.radioReceiveOk = !((unsigned int)propByte(rec + 0x2f8) >> 1 & 1) ? 0 : 1;
                modus.gpsClockAvailable = !((unsigned int)propByte(rec + 0x208) >> 2 & 1) ? 0 : 1;
                modus.gpsClockReceiveOk = !((unsigned int)propByte(rec + 0x2f8) >> 2 & 1) ? 0 : 1;
                m_service->updateClockModus(modus);
                traceClockModus(sClock, modus);
            }
        }
    }
}
