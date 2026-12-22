/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBDateC1Ev=0x08c7cc34 _ZN7CHBDateC1Ethh=0x08c7c680 _ZN7CHBTimeC1Ehhhj=0x08c7c69a _ZN14CHBDateAndTimeC1Ey=0x08c7c59c __udivdi3_i4=0x0804c428 */
#include "CHBTrace.h"
#include "CHBDateAndTime.h"

extern const CHBTraceInfo dateTrace __asm__("d_09d0add0");
extern const char msgOverflow[] __asm__("s_098080d0");
extern const unsigned long long secondsToUnixEpoch __asm__("d_09a58fd8");
extern const unsigned long long microsecondsPerDay __asm__("d_09a58fe0");

void hbLog(int module, int level, const char *format, ...) __asm__("FUN_08082e60");

bool isLeapYear(unsigned short year) __asm__("FUN_08c7c840");
const unsigned short *daysBeforeMonth(unsigned short year) __asm__("FUN_08c7c894");
unsigned daysOfDate(const CHBDate &date) __asm__("FUN_08c7c8bc");
void dateOfDays(unsigned days, CHBDate &date) __asm__("FUN_08c7ca4c");
void splitTime(unsigned long long microseconds, CHBTime &time, int zone) __asm__("FUN_08c7c6b8");

int CHBDateAndTime::compare(const CHBDateAndTime &other) const
{
    if (m_microseconds == other.m_microseconds)
        return 0;
    return m_microseconds < other.m_microseconds ? -1 : 1;
}

unsigned long long CHBTime::toMicroseconds(int zone) const
{
    unsigned long long seconds = (unsigned long long)(unsigned)(m_hours + zone) * 3600 + (unsigned long long)m_minutes * 60 + m_seconds;
    return seconds * 1000000 + m_microseconds;
}

CHBDateAndTime::CHBDateAndTime(unsigned long long unixMicroseconds)
{
    CHBTrace trace(&dateTrace);
    m_microseconds = unixMicroseconds + secondsToUnixEpoch * 1000000;
    if (unixMicroseconds > m_microseconds) {
        trace.info(msgOverflow);
        hbLog(0, 2, msgOverflow);
    }
}

unsigned long long CHBDateAndTime::toUnixMicroseconds() const
{
    if (m_microseconds == 0)
        return 0;
    return m_microseconds - secondsToUnixEpoch * 1000000;
}

CHBDate::CHBDate(unsigned short year, unsigned char month, unsigned char day)
    : m_year(year), m_month(month), m_day(day)
{
}

inline unsigned long long remainder(const unsigned long long &value, const unsigned long long &divisor)
{
    return value - value / divisor * divisor;
}

void CHBDateAndTime::getTime(CHBTime &time, int zone) const
{
    splitTime(remainder(m_microseconds, microsecondsPerDay), time, zone);
}

bool isLeapYear(unsigned short year)
{
    return year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
}

unsigned daysOfDate(const CHBDate &date)
{
    unsigned short years = date.m_year - 1969;
    unsigned days = years / 400 * 146097;
    years %= 400;
    days += years / 100 * 36524;
    years %= 100;
    days += years / 4 * 1461;
    years %= 4;
    days += years * 365;
    days += daysBeforeMonth(date.m_year)[date.m_month - 1];
    days += date.m_day - 1;
    return days;
}

void CHBDateAndTime::set(unsigned short year, unsigned char month, unsigned char day, unsigned char hours, unsigned char minutes, unsigned char seconds, unsigned microseconds)
{
    CHBDate date(year, month, day);
    CHBTime time(hours, minutes, seconds, microseconds);
    set(date, time, 0);
}

void dateOfDays(unsigned days, CHBDate &date)
{
    unsigned count = days / 146097;
    unsigned year = 1969 + count * 400;
    days -= count * 146097;
    count = days / 36524;
    year += count * 100;
    days -= count * 36524;
    count = days / 1461;
    year += count * 4;
    days -= count * 1461;
    unsigned years = days / 365;
    if (years == 4)
        years = 3;
    year += years;
    date.m_year = year;
    days -= years * 365;
    const unsigned short *before = daysBeforeMonth(date.m_year);
    date.m_month = 1;
    while (days >= before[date.m_month])
        ++date.m_month;
    date.m_day = days - before[date.m_month - 1] + 1;
}

void CHBDateAndTime::getDate(CHBDate &date) const
{
    dateOfDays(m_microseconds / microsecondsPerDay, date);
}

bool CHBDate::isValid() const
{
    unsigned short years = m_year - 1969;
    if (years <= 1031) {
        unsigned month = m_month;
        if (month == 0)
            return false;
        if (month > 12)
            return false;
        int day = m_day;
        if (day != 0) {
            const unsigned short *before = daysBeforeMonth(m_year);
            return day <= before[month] - before[month - 1];
        }
    }
    return false;
}

CHBDate::CHBDate()
    : m_year(1969), m_month(1), m_day(1)
{
}
