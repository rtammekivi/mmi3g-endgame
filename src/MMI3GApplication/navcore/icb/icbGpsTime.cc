/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: atomic_set_value=0x0804b36c */
#include "icbMessages.h"

enum { CHECK_INTERVAL = 1000, SET_INTERVAL = 360000, HUNDREDTHS = 100, MILLISECONDS = 10 };
enum { FIX_NONE, FIX_ONE, FIX_TWO, FIX_THREE, FIX_ESTIMATED, FIX_UNKNOWN = 15 };
enum { MAX_DRIFT = 299, MAX_STEP = 199, MAX_AGE = 200, BASE_YEAR = 1980, CENTURY_YEAR = 80, YEARS_BEFORE_2000 = 20 };

extern short s_gpsVersion __asm__("d_09a5bf10");
extern int s_isThreeSeen __asm__("d_09a5bf18");
extern int s_isTwoSeen __asm__("d_09a5bf1c");
extern int s_isOneSeen __asm__("d_09a5bf20");
extern int s_isClockValid __asm__("d_09a5bf24");
extern int s_nextCheck __asm__("d_09a5bf28");
extern int s_nextTimeCheck __asm__("d_09a5bf2c");
extern int s_referenceSeconds __asm__("d_09a5bf30");
extern int s_referenceHundredths __asm__("d_09d29608");
extern int s_lastSeconds __asm__("d_09d2960c");
extern int s_lastHundredths __asm__("d_09d29610");
extern const char s_readFailed[] __asm__("s_0989e284");
extern const char s_unknownFix[] __asm__("s_0989e2a8");
extern const char s_wrongFix[] __asm__("s_0989e2c8");
extern const char s_versionChanged[] __asm__("s_0989e340");
extern const char s_versionText[] __asm__("s_0989e3c4");
extern const char s_utcText[] __asm__("s_0989e3dc");
extern const char s_referenceStored[] __asm__("s_0989e414");
extern const char s_drift[] __asm__("s_0989e444");
extern const char s_wrongDrift[] __asm__("s_0989e490");
extern const char s_referenceMoved[] __asm__("s_0989e508");
extern const char s_step[] __asm__("s_0989e538");
extern const char s_wrongStep[] __asm__("s_0989e58c");
extern const char s_fixSet[] __asm__("s_0989e604");
extern const char s_threeSeen[] __asm__("s_0989e628");
extern const char s_twoSeen[] __asm__("s_0989e63c");
extern const char s_oneSeen[] __asm__("s_0989e650");
extern const char s_badFix[] __asm__("s_0989e664");
extern const char s_checking[] __asm__("s_0989e6d8");

int gpsSatellites() __asm__("FUN_08ef0ac8");
int readSeconds(int *milliseconds) __asm__("FUN_08e8b6bc");
void secondsToTime(SNavTime *time, int seconds) __asm__("FUN_08e84340");
int formatTime(char *text, const SNavTime *time) __asm__("FUN_08e84580");
int timeToSeconds(const SNavTime *time) __asm__("FUN_08e8436c");
void setSystemTime(int seconds, int milliseconds, int clock) __asm__("FUN_08e8b78c");
void clockValid() __asm__("FUN_08ecabc0");

int checkGpsTime()
{
    SGpsData data;
    SNavTime time;
    char text[32];
    int milliseconds;
    int seconds;
    int hundredths;
    int difference;
    int result;
    int now = readClock();
    int isDue = now - s_nextCheck >= 0;
    if (s_isClockValid) {
        if (!isDue)
            return 0;
    }
    s_nextCheck = now + CHECK_INTERVAL;
    result = readGpsData(&data);
    if (result < 0) {
        if (isDue)
            icbTrace(&traceIcb, s_readFailed, -1);
        return 0;
    }
    int fix = (unsigned char)(data.m_fix & 15);
    if (fix == FIX_UNKNOWN) {
        icbTrace(&traceIcb, s_unknownFix, fix);
        fix = 0;
    } else if (fix > FIX_ESTIMATED) {
        icbTrace(&traceIcbError, s_wrongFix, -1, 608, fix);
        fix = 0;
    }
    if ((short)data.m_version != -1 && s_gpsVersion != (short)data.m_version) {
        if (s_gpsVersion != -1)
            icbTrace(&traceIcbError, s_versionChanged, -1, 630, s_gpsVersion, data.m_version);
        s_gpsVersion = data.m_version;
        icbTrace(&traceIcb, s_versionText, data.m_version);
    }
    seconds = readSeconds(&milliseconds);
    if (seconds != -1) {
        hundredths = readClock();
        int satellites = gpsSatellites();
        secondsToTime(&time, seconds);
        time.m_hundredth = milliseconds / MILLISECONDS;
        formatTime(text, &time);
        icbTrace(&traceIcb, s_utcText, text, seconds, milliseconds, hundredths, data.m_fix & 15, satellites & 127,
                 (short)(satellites >> 7) & 127, data.m_almanac);
        if (s_isClockValid == 0) {
            clockValid();
            s_isClockValid = 1;
        }
        if (s_referenceSeconds == -1) {
            s_referenceHundredths = hundredths;
            s_referenceSeconds = seconds;
            icbTrace(&traceIcb, s_referenceStored, seconds, hundredths);
        } else {
            difference = hundredths - ((seconds - s_referenceSeconds) * HUNDREDTHS + s_referenceHundredths);
            if (s_icbDebugLevel > 0)
                icbTrace(&traceIcbDebug, s_drift, difference, s_referenceSeconds, s_referenceHundredths, seconds,
                         hundredths);
            if (difference < -MAX_DRIFT || difference > MAX_DRIFT) {
                icbTrace(&traceIcbError, s_wrongDrift, -1, 719, difference);
                s_referenceSeconds = seconds;
                s_referenceHundredths = hundredths;
                icbTrace(&traceIcb, s_referenceMoved, seconds, hundredths);
                if (difference < 0)
                    difference = -difference;
            }
            difference = hundredths - ((seconds - s_lastSeconds) * HUNDREDTHS + s_lastHundredths);
            if (s_clockDebugLevel > 0)
                icbTrace(&traceIcbDebug, s_step, difference, s_lastSeconds, s_lastHundredths, seconds, hundredths);
            if (difference < -MAX_STEP || difference > MAX_STEP)
                icbTrace(&traceIcbError, s_wrongStep, -1, 742, difference);
        }
        s_lastHundredths = hundredths;
        s_lastSeconds = seconds;
    }
    if (!s_isThreeSeen) {
        int seen = fix;
        if (seen == FIX_ESTIMATED)
            seen = FIX_ONE;
        if (seen < FIX_TWO && s_isTwoSeen) {
            icbTrace(&traceIcb, s_fixSet, seen);
            seen = FIX_TWO;
        }
        switch (seen) {
        case FIX_NONE:
            break;
        case FIX_THREE:
            icbTrace(&traceIcb, s_threeSeen);
            s_isThreeSeen = 1;
        case FIX_TWO:
            if (!s_isTwoSeen) {
                icbTrace(&traceIcb, s_twoSeen);
                s_isTwoSeen = 1;
            }
        case FIX_ONE:
            if (!s_isOneSeen) {
                icbTrace(&traceIcb, s_oneSeen);
                s_isOneSeen = 1;
            }
            break;
        default:
            icbTrace(&traceIcbError, s_badFix, -1, 801, seen);
            break;
        }
    }
    if (fix > 0 && now - s_nextTimeCheck > 0) {
        time.m_hundredth = data.m_hundredth;
        time.m_second = data.m_second;
        time.m_minute = data.m_minute;
        time.m_hour = data.m_hour;
        time.m_day = data.m_day;
        time.m_month = data.m_month;
        if (data.m_year < CENTURY_YEAR)
            time.m_year = data.m_year + YEARS_BEFORE_2000;
        else
            time.m_year = data.m_year - CENTURY_YEAR;
        time.m_weekday = -1;
        time.m_week = 0;
        time.m_unknown9 = 0;
        icbTrace(&traceIcb, s_checking, time.m_hour, time.m_minute, time.m_second, time.m_hundredth, time.m_day,
                 time.m_month, time.m_year + BASE_YEAR);
        if (!s_isClockValid)
            s_nextTimeCheck = now + CHECK_INTERVAL;
        else
            s_nextTimeCheck = now + SET_INTERVAL;
        if (!s_isClockValid && time.m_hundredth >= 0 && time.m_hundredth <= 99 && time.m_second >= 0 &&
            time.m_second <= 59 && time.m_minute >= 0 && time.m_minute <= 59 && time.m_hour >= 0 && time.m_hour <= 23 &&
            time.m_day > 0 && time.m_day <= 31 && time.m_month > 0 && time.m_month <= 12 && time.m_year >= 0 &&
            !isSet(atomic_set_value(&navFlags, 0) & FLAG_POWER_DOWN)) {
            result = (short)(now - data.m_time);
            if ((short)result >= -MAX_AGE && (short)result <= MAX_AGE) {
                difference = now - result;
                seconds = timeToSeconds(&time);
                if (seconds != -1)
                    setSystemTime(seconds, time.m_hundredth * MILLISECONDS, difference);
            }
        }
    }
    return 0;
}
