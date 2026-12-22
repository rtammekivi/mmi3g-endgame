/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN7CHBDateC1Ev=0x08c7cc34 _ZN12CHBTimeOfDayC1Ev=0x08c7c45a */
#include "CHBString.h"
#include "CHBTrace.h"

extern const char uptimeText[] __asm__("s_095e58c0");
extern const char wakeupText[] __asm__("s_095e58e4");
extern const char newline[] __asm__("s_095e5928");
extern const char durationText[] __asm__("s_095e592c");

CHBString operator+(const CHBString &left, const CHBString &right) __asm__("FUN_0806a180");

class CHBDate {
public:
    CHBDate();

    unsigned short m_year;
    unsigned char m_month;
    unsigned char m_day;
};

struct CHBTimeFields {
    unsigned char m_hour;
    unsigned char m_minute;
    unsigned char m_second;
};

class CHBTimeOfDay {
public:
    CHBTimeOfDay();

    CHBTimeFields m_time;
    int m_4;
};

class CHBClock {
public:
    void date(CHBDate &date) const __asm__("FUN_08c7cb54");
    void time(CHBTimeOfDay &time, int offset) const __asm__("FUN_08c7c7c4");

private:
    int m_0;
};

class CUptimeInfo {
public:
    CHBString toString() const __asm__("FUN_0876d1a4");

private:
    void uptime(CHBTimeOfDay &time) const __asm__("FUN_0876d158");

    unsigned m_0;
    unsigned m_4;
    CHBClock m_8;
};

CHBString CUptimeInfo::toString() const
{
    CHBString raw;
    CHBString wakeup;
    CHBString duration;
    CHBDate date;
    CHBTimeOfDay time;
    m_8.date(date);
    m_8.time(time, 0);
    CHBTimeOfDay up;
    uptime(up);
    raw.format(uptimeText, m_0, m_4);
    wakeup.format(wakeupText, date.m_day, date.m_month, date.m_year, time.m_time.m_hour, time.m_time.m_minute, time.m_time.m_second);
    duration.format(durationText, up.m_time.m_hour, up.m_time.m_minute, up.m_time.m_second);
    return raw + newline + wakeup + newline + duration + newline;
}
