/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
enum {
    SecondsPerMinute = 60,
    SecondsPerDay = 86400,
    February = 2,
    TextSize = 32
};

typedef struct {
    signed char m_hundredths;
    signed char m_second;
    signed char m_minute;
    signed char m_hour;
    signed char m_day;
    signed char m_month;
    signed char m_year;
    signed char m_weekday;
    signed char m_zoneHours;
    signed char m_zoneMinutes;
    signed char m_summerMinutes;
    short m_extraMinutes;
} SAcbsTime;

extern const short g_monthStarts[] __asm__("d_09874fe4");
extern const short g_leapMonthStarts[] __asm__("d_09874ffe");
extern const char *const g_weekdays[] __asm__("d_09a5b6bc");
extern const char g_noWeekday[] __asm__("s_09875034");
extern const char g_timeFormat[] __asm__("s_09875038");
extern const char g_timeNotSet[] __asm__("s_0987506c");

int formatText(char *text, unsigned size, const char *format, ...) __asm__("FUN_08e85840");
int getSystemTime(int *milliseconds) __asm__("FUN_08e8b6bc");
void getTimeZone(short *hours, short *minutes) __asm__("FUN_08e84ccc");
void getSummerTime(short *minutes) __asm__("FUN_08e84d1c");
void getExtraTime(short *minutes) __asm__("FUN_08e84d64");
int isTimeSet(const SAcbsTime *time) __asm__("FUN_08e84320");
void setTimeFromSeconds(SAcbsTime *time, int seconds) __asm__("FUN_08e84340");

void splitSeconds(SAcbsTime *time, int seconds) __asm__("FUN_08e8401c");
int getUniversalTime(SAcbsTime *time) __asm__("FUN_08e841d4");
int getLocalTime(SAcbsTime *time) __asm__("FUN_08e84250");
int getSeconds(const SAcbsTime *time) __asm__("FUN_08e8436c");
void updateTimeZone(SAcbsTime *time) __asm__("FUN_08e84420");
char *formatTime(char *text, const SAcbsTime *time) __asm__("FUN_08e84580");

static inline int isYearAbove(int year, int limit) { return year > limit; }

int getUniversalTime(SAcbsTime *time)
{
    int milliseconds;
    int seconds;
    if (!time)
        return -1;
    seconds = getSystemTime(&milliseconds);
    if (seconds == -1) {
        time->m_day = 0;
        return -1;
    }
    time->m_zoneMinutes = 0;
    time->m_zoneHours = 0;
    time->m_summerMinutes = 0;
    time->m_extraMinutes = 0;
    splitSeconds(time, seconds);
    time->m_hundredths = milliseconds / 10;
    return 0;
}

int getLocalTime(SAcbsTime *time)
{
    short zoneHours;
    short zoneMinutes;
    short summerMinutes;
    short extraMinutes;
    int milliseconds;
    int seconds;
    if (!time)
        return -1;
    seconds = getSystemTime(&milliseconds);
    if (seconds == -1) {
        time->m_day = 0;
        return -1;
    }
    getTimeZone(&zoneHours, &zoneMinutes);
    getSummerTime(&summerMinutes);
    getExtraTime(&extraMinutes);
    time->m_zoneHours = zoneHours;
    time->m_zoneMinutes = zoneMinutes;
    time->m_summerMinutes = summerMinutes;
    time->m_extraMinutes = (signed char)extraMinutes;
    seconds += (zoneHours * 60 + zoneMinutes + summerMinutes + extraMinutes) * SecondsPerMinute;
    splitSeconds(time, seconds);
    time->m_hundredths = milliseconds / 10;
    return 0;
}

int getSeconds(const SAcbsTime *time)
{
    int result = -1;
    if (isTimeSet(time)) {
        int year = time->m_year;
        int month = time->m_month;
        int day = time->m_day;
        int hour = time->m_hour;
        int minute = time->m_minute;
        int second = time->m_second;
        int fullYear = year + 80;
        int value;
        if (fullYear <= 69 || isYearAbove(fullYear, 138)) {
            value = -1;
        } else {
            int days = g_monthStarts[month - 1] + day;
            days += (fullYear & 3) == 0 && month > February;
            year += 10;
            days += year * 365 + ((year + 69) >> 2);
            value = ((days * 24 + hour) * 60 + minute) * 60 + second - 17 * SecondsPerDay;
            if (value < -1)
                value = -1;
        }
        result = value;
    }
    return result;
}

void updateTimeZone(SAcbsTime *time)
{
    short zoneHours;
    short zoneMinutes;
    short summerMinutes;
    short extraMinutes;
    int hours;
    int minutes;
    int days;
    if (!isTimeSet(time))
        return;
    getTimeZone(&zoneHours, &zoneMinutes);
    getSummerTime(&summerMinutes);
    getExtraTime(&extraMinutes);
    hours = zoneHours - time->m_zoneHours;
    minutes = zoneMinutes - time->m_zoneMinutes + (summerMinutes - time->m_summerMinutes)
              + (extraMinutes - time->m_extraMinutes);
    time->m_zoneHours = zoneHours;
    time->m_zoneMinutes = zoneMinutes;
    time->m_summerMinutes = summerMinutes;
    time->m_extraMinutes = extraMinutes;
    days = 0;
    if (minutes) {
        int minute = time->m_minute + minutes;
        while (minute < 0) {
            minute += 60;
            hours--;
        }
        while (minute > 59) {
            minute -= 60;
            hours++;
        }
        time->m_minute = minute;
    }
    if (hours) {
        int hour = time->m_hour + hours;
        while (hour < 0) {
            hour += 24;
            days--;
        }
        while (hour > 23) {
            hour -= 24;
            days++;
        }
        time->m_hour = hour;
        if (days) {
            int lastDay = 30;
            int day = time->m_day + days;
            if (time->m_month == February)
                lastDay = 28;
            if (day > 0 && day <= lastDay) {
                time->m_day = day;
                day = time->m_weekday + days;
                if (day < 0)
                    day += 7;
                else if (day > 6)
                    day -= 7;
                time->m_weekday = day;
            } else {
                setTimeFromSeconds(time, getSeconds(time) + days * SecondsPerDay);
            }
        }
    }
}

char *formatTime(char *text, const SAcbsTime *time)
{
    if (isTimeSet(time)) {
        const char *weekday = g_noWeekday;
        int offset;
        int offsetHours;
        char sign;
        if ((unsigned char)time->m_weekday <= 6)
            weekday = g_weekdays[time->m_weekday];
        offset = time->m_zoneHours * 60 + time->m_zoneMinutes + time->m_summerMinutes + time->m_extraMinutes;
        sign = '+';
        if (offset < 0) {
            offset = -offset;
            sign = '-';
        }
        offsetHours = offset / 60;
        offset %= 60;
        formatText(text, TextSize, g_timeFormat, time->m_day, time->m_month, time->m_year + 1980, time->m_hour,
                   time->m_minute, time->m_second, time->m_hundredths, sign, offsetHours, offset, weekday);
    } else {
        formatText(text, TextSize, g_timeNotSet);
    }
    return text;
}
