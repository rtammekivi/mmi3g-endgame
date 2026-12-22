#ifndef CSGTIMEIMPL_H
#define CSGTIMEIMPL_H

#pragma interface

#include "CHBString.h"
#include "CHBStub.h"

typedef unsigned STime;

struct STimeSpec {
    STime tv_sec;
    int tv_nsec;
};

struct STimeFields {
    int tm_sec;
    int tm_min;
    int tm_hour;
    int tm_mday;
    int tm_mon;
    int tm_year;
    int tm_wday;
    int tm_yday;
    int tm_isdst;
    int tm_gmtoff;
    const char *tm_zone;
};

class CTickRate {
public:
    CTickRate(double rate) : m_value((int)(rate * 65536.0)) {}
    CTickRate(const CTickRate &other) : m_value(other.m_value) {}
    bool operator>(const CTickRate &other) const { return m_value > other.m_value; }

private:
    int m_value;
};

class CSGTimeClockHBTime {
public:
    int getTime(STime *time) __asm__("FUN_089c6304");
    int getTimeSpec(STimeSpec *time) __asm__("FUN_089c6388");
    int setTime(const STimeSpec *time) __asm__("FUN_089c622c");
    int adjust(unsigned long long nanoseconds, unsigned long long period) __asm__("FUN_089c5f1c");
};

class CSGTimeClock {
public:
    CSGTimeClockHBTime *time() __asm__("FUN_089c5d44");
    unsigned maxForward() __asm__("FUN_089c5d58");
    unsigned maxBackward() __asm__("FUN_089c5d6a");
    CTickRate maxForwardRate() __asm__("FUN_089c5d7c");
    CTickRate maxBackwardRate() __asm__("FUN_089c5da0");
    unsigned adjustPeriod() __asm__("FUN_089c5dc4");
};

struct STimeAttributes {
    STime m_localtime;
    short m_timezone;
    CHBString m_timezoneName;
    int m_timezoneOffset;
    int m_daylightsaving;
    STime m_utc;
    int m_quality;
    short m_userOffset;
    STimeFields m_localtimeTM;
    int m_valid;
    int m_hourBell;
    int m_minuteBell;
};

class CSGTimeMessage : public CHBStubMessage {
public:
    STimeAttributes &attributes() { return m_attributes; }

private:
    STimeAttributes m_attributes;
};

class CSGTimeStub {
public:
    CSGTimeStub();
    virtual ~CSGTimeStub();
    virtual void onMessage(void *message);
    virtual int interfaceVersion();
    virtual void setLocaltime(const STime &time);
    virtual void setTimezone(const short &timezone);
    virtual void setTimezoneName(const CHBString &name);
    virtual void setTimezoneOffset(int offset);
    virtual void setDaylightsaving(int daylightsaving);
    virtual void setUTC(const STime &time);
    virtual void setTimeQuality(const int &quality);
    virtual void setUserOffset(short minutes);
    virtual void setLocaltimeTM(const STimeFields &time);
    virtual void setTimeValid(int valid);
    virtual void setHourBell(int bell);
    virtual void setMinuteBell(int bell);
    virtual void requestSetLocaltime(const STime &time, const int &quality);
    virtual void requestSetTimezone(const short &timezone);
    virtual void requestStatus();
    virtual void requestSetDaylightsaving(const int &daylightsaving);
    virtual void requestSetFormat(const int &format);
    virtual void requestSetUTC(const STime &time, const int &quality);
    virtual void requestSetUserOffset(const short &minutes);
    virtual void requestSetLocaltimeTM(const STimeFields &time, const int &quality);
    virtual void requestSetTimeFormat(const int &format);
    virtual void requestSetDateFormat(const int &format);
    virtual void requestSetTimeSource(const int &source);

protected:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    CSGTimeMessage *createMessage(const CHBStubClient &client) __asm__("FUN_085543dc");
    void sendAttribute(int client, CSGTimeMessage *message) __asm__("FUN_0806ed8c");
    void notify(unsigned id) __asm__("FUN_0855441c");
    const STime &localtime() const { return m_localtime; }
    const short &timezone() const { return m_timezone; }
    const CHBString &timezoneName() const { return m_timezoneName; }
    const int &timezoneOffset() const { return m_timezoneOffset; }
    const int &daylightsaving() const { return m_daylightsaving; }
    const STime &utc() const { return m_utc; }
    const int &quality() const { return m_quality; }
    const short &userOffset() const { return m_userOffset; }
    const STimeFields &localtimeTM() const { return m_localtimeTM; }
    const int &valid() const { return m_valid; }
    const int &hourBell() const { return m_hourBell; }
    const int &minuteBell() const { return m_minuteBell; }

    char m_4[12];
    CHBStubClientList m_clients;
    char m_52[56];
    STime m_localtime;
    short m_timezone;
    CHBString m_timezoneName;
    int m_timezoneOffset;
    int m_daylightsaving;
    STime m_utc;
    int m_quality;
    short m_userOffset;
    STimeFields m_localtimeTM;
    int m_valid;
    int m_hourBell;
    int m_minuteBell;
    int m_state[12];
};

class CGeneralTimeSettingsListener {
public:
    CGeneralTimeSettingsListener();
    virtual ~CGeneralTimeSettingsListener();
    virtual void onDataSetGeneralTimeSettings_3_0Changed();
    virtual void onConnected();
    virtual void onDisconnected();
    virtual void onVersion();
    virtual void onDataInvalid();
    virtual void onError();
    virtual void onRestored();
};

class CHBObject {
public:
    CHBObject();
    virtual ~CHBObject();

private:
    int m_4[4];
};

class CHBTimerEvent;

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void onTimer(CHBTimerEvent *event);

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    static void *operator new(unsigned size) throw() __asm__("FUN_0807e738");
    ~CHBTimer();

private:
    int m_0[4];
};

struct SGeneralTimeSettings {
    void setUserOffset(short minutes) __asm__("FUN_08555d8a");

    int m_0[10];
    int m_daylightsaving;
    short m_userOffset;
};

class CGeneralTimeSettings {
public:
    CGeneralTimeSettings(const CHBString &name, CGeneralTimeSettingsListener *listener);
    ~CGeneralTimeSettings();
    SGeneralTimeSettings &data() __asm__("FUN_08552ec4");

private:
    int m_0[19];
};

class CGeneralTimeSettingsClient {
public:
    CGeneralTimeSettingsClient(const CHBString &name, CGeneralTimeSettings *settings);
    ~CGeneralTimeSettingsClient();

private:
    int m_0[29];
};

class CSGTimeImpl : public CSGTimeStub,
                    public CGeneralTimeSettingsListener,
                    public CHBObject,
                    public CHBTimerListener {
public:
    CSGTimeImpl(CSGTimeClock *clock);
    virtual ~CSGTimeImpl();
    virtual void requestSetLocaltime(const STime &time, const int &quality) __asm__("FUN_08553a38");
    virtual void requestSetUTC(const STime &time, const int &quality) __asm__("FUN_085537f4");
    virtual void requestSetUserOffset(const short &minutes) __asm__("FUN_0855392c");
    virtual void onDataSetGeneralTimeSettings_3_0Changed();
    virtual void onTimer(CHBTimerEvent *event);

private:
    void init()
    {
        setUserOffset(0);
        setTimeQuality(255);
        m_timer = new CHBTimer(this);
    }
    void startTimer(int milliseconds) __asm__("FUN_085530f0");
    void stopTimer() __asm__("FUN_08553118");
    void tdump(const char *text, STime time) __asm__("FUN_08553140");
    STime convertTime(STime time, int toUtc) __asm__("FUN_085531cc");
    STime localtimeOf(STime utc) __asm__("FUN_0855329c");
    STime utcOf(STime localtime) __asm__("FUN_085532b4");
    void checkLocalTime() __asm__("FUN_08553328");
    int isAdjustable(STime from, STime to) __asm__("FUN_0855351c");
    void setRTC(STime time) __asm__("FUN_08553654");

    CHBString m_name;
    CGeneralTimeSettings m_settings;
    CGeneralTimeSettingsClient m_settingsClient;
    int m_timeSet;
    int m_rtcSet;
    STimeFields m_time;
    CHBTimer *m_timer;
    CSGTimeClock *m_clock;
};

#endif
