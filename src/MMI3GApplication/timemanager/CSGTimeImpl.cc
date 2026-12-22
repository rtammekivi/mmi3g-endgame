/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 __floatdidf=0x08048fa8 _ZTV11CSGTimeImpl=0x0955aaac _ZN11CSGTimeImplC1EP12CSGTimeClock=0x08553dac _ZN11CSGTimeImplD1Ev=0x08553cc4 _ZN11CSGTimeImplD0Ev=0x08553ba8 _ZThn244_N11CSGTimeImplD1Ev=0x08553cb4 _ZThn244_N11CSGTimeImplD0Ev=0x08553b98 _ZThn248_N11CSGTimeImplD1Ev=0x08553ca4 _ZThn248_N11CSGTimeImplD0Ev=0x08553b88 _ZThn268_N11CSGTimeImplD1Ev=0x08553c94 _ZThn268_N11CSGTimeImplD0Ev=0x08553b78 _ZN11CSGTimeStubC2Ev=0x08554088 _ZN11CSGTimeStubD2Ev=0x085540ac _ZN28CGeneralTimeSettingsListenerC2Ev=0x08552e0c _ZN28CGeneralTimeSettingsListenerD2Ev=0x08552e24 _ZN9CHBObjectC2Ev=0x08075388 _ZN9CHBObjectD2Ev=0x080753b4 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN20CGeneralTimeSettingsC1ERK9CHBStringP28CGeneralTimeSettingsListener=0x08555e7c _ZN20CGeneralTimeSettingsD1Ev=0x08555eb8 _ZN26CGeneralTimeSettingsClientC1ERK9CHBStringP20CGeneralTimeSettings=0x08523eb4 _ZN26CGeneralTimeSettingsClientD1Ev=0x08523fc4 _ZN11CSGTimeImpl39onDataSetGeneralTimeSettings_3_0ChangedEv=0x08552fe8 _ZThn244_N11CSGTimeImpl39onDataSetGeneralTimeSettings_3_0ChangedEv=0x08552fd8 */
#include "CSGTimeImpl.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceCheckLocalTime __asm__("d_09ce0080");
extern const CHBTraceInfo traceSetRTC __asm__("d_09ce008c");
extern const CHBTraceInfo traceDump __asm__("d_09ce0098");
extern const CHBTraceInfo traceConvertTime __asm__("d_09ce00a4");
extern const CHBTraceInfo traceSetUserOffset __asm__("d_09ce00b0");
extern const CHBTraceInfo traceSettingsChanged __asm__("d_09ce00c8");
extern const CHBTraceInfo traceSetTime __asm__("d_09ce00d4");
extern const char s_true[] __asm__("s_0955abbc");
extern const char s_false[] __asm__("s_0955abc4");
extern const char s_timeValid[] __asm__("s_0955abec");
extern const char s_timeNotSet[] __asm__("s_0955abfc");
extern const char s_setDaylightsaving[] __asm__("s_0955ac20");
extern const char s_setUserOffset[] __asm__("s_0955ac38");
extern const char s_dump[] __asm__("s_0955ac50");
extern const char s_utc[] __asm__("s_0955ac68");
extern const char s_local[] __asm__("s_0955ac6c");
extern const char s_convert[] __asm__("s_0955ac74");
extern const char s_userOffsetWas[] __asm__("s_0955ac88");
extern const char s_timeToConvert[] __asm__("s_0955aca0");
extern const char s_timeToReturn[] __asm__("s_0955acb0");
extern const char s_noCurrentTime[] __asm__("s_0955acd0");
extern const char s_now[] __asm__("s_0955ad20");
extern const char s_hourBell[] __asm__("s_0955ad28");
extern const char s_minuteBell[] __asm__("s_0955ad3c");
extern const char s_dateChanged[] __asm__("s_0955ad50");
extern const char s_noTimeSpec[] __asm__("s_0955ad64");
extern const char s_noSetRtc[] __asm__("s_0955ada4");
extern const char s_noAdjustRtc[] __asm__("s_0955add0");
extern const char s_newRtcTime[] __asm__("s_0955ae00");
extern const char s_requestSetUTC[] __asm__("s_0955ae10");
extern const char s_qualityNotSynchronised[] __asm__("s_0955ae20");
extern const char s_qualityGps[] __asm__("s_0955ae40");
extern const char s_qualityKombi[] __asm__("s_0955ae50");
extern const char s_qualityManual[] __asm__("s_0955ae64");
extern const char s_qualityPrio3[] __asm__("s_0955ae78");
extern const char s_qualityPrio4[] __asm__("s_0955ae8c");
extern const char s_qualityPrio5[] __asm__("s_0955aea0");
extern const char s_qualityPrio6[] __asm__("s_0955aeb4");
extern const char s_unknownQuality[] __asm__("s_0955aec8");
extern const char s_requestSetUserOffset[] __asm__("s_0955aee8");
extern const char s_noOffsetTime[] __asm__("s_0955af08");
extern const char s_oldLocalTime[] __asm__("s_0955af5c");
extern const char s_requestSetLocaltime[] __asm__("s_0955af6c");

STimeFields *timeFields(const STime *time) __asm__("FUN_0804b7b0");
int currentThread() __asm__("FUN_0807543c");
const char *const &threadName(const int &thread) __asm__("FUN_08074a88");

enum {
    QUALITY_GPS = 0,
    QUALITY_MANUAL = 1,
    QUALITY_KOMBI = 2,
    QUALITY_PRIO_3 = 3,
    QUALITY_PRIO_4 = 4,
    QUALITY_PRIO_5 = 5,
    QUALITY_PRIO_6 = 6,
    QUALITY_NOT_SYNCHRONISED = 255
};

static inline const char *ownName()
{
    int thread = currentThread();
    return threadName(thread);
}

CSGTimeImpl::CSGTimeImpl(CSGTimeClock *clock)
    : m_name(ownName()), m_settings(m_name, this), m_settingsClient(m_name, &m_settings),
      m_timeSet(0), m_rtcSet(0), m_timer(0), m_clock(clock)
{
    init();
}

CSGTimeImpl::~CSGTimeImpl()
{
    stopTimer();
    delete m_timer;
    m_timer = 0;
}

void CSGTimeImpl::onDataSetGeneralTimeSettings_3_0Changed()
{
    CHBTrace trace(&traceSettingsChanged);
    short userOffset = m_settings.data().m_userOffset;
    int daylightsaving = m_settings.data().m_daylightsaving;
    if (m_timeSet) {
        trace.info(s_timeValid);
        requestSetDaylightsaving(daylightsaving);
        requestSetUserOffset(userOffset);
    } else {
        trace.info(s_timeNotSet);
        if (trace.isEnabled(64))
            trace.debug(s_setDaylightsaving, daylightsaving ? s_true : s_false);
        if (trace.isEnabled(64))
            trace.debug(s_setUserOffset, userOffset);
        setDaylightsaving(daylightsaving);
        setUserOffset(userOffset);
    }
}

void CSGTimeImpl::tdump(const char *text, STime time)
{
    CHBTrace trace(&traceDump);
    STimeFields *fields = timeFields(&time);
    if (trace.isEnabled(64))
        trace.debug(s_dump, text, fields->tm_year + 1900, fields->tm_mon + 1, fields->tm_mday, fields->tm_hour,
                    fields->tm_min, fields->tm_sec);
}

STime CSGTimeImpl::convertTime(STime time, int toUtc)
{
    CHBTrace trace(&traceConvertTime);
    if (trace.isEnabled(64))
        trace.debug(s_convert, toUtc ? s_local : s_utc, toUtc ? s_utc : s_local);
    int userOffset = m_userOffset;
    if (trace.isEnabled(64))
        trace.debug(s_userOffsetWas, userOffset);
    int seconds = userOffset * 60;
    tdump(s_timeToConvert, time);
    if (toUtc)
        time -= seconds;
    else
        time += seconds;
    tdump(s_timeToReturn, time);
    return time;
}

void CSGTimeImpl::checkLocalTime()
{
    CHBTrace trace(&traceCheckLocalTime);
    if (m_timeSet) {
        STime now = 0;
        if (m_clock->time()->getTime(&now))
            trace.error(s_noCurrentTime);
        tdump(s_now, now);
        STimeFields *fields = timeFields(&now);
        STime utc = utcOf(now);
        int ready = m_timer && fields;
        if (ready) {
            if (m_time.tm_hour != fields->tm_hour) {
                trace.info(s_hourBell);
                m_time.tm_hour = fields->tm_hour;
                setHourBell(1);
            }
            if (m_time.tm_min != fields->tm_min) {
                trace.info(s_minuteBell);
                m_time.tm_min = fields->tm_min;
                setMinuteBell(1);
            }
            if (m_time.tm_mday != fields->tm_mday || m_time.tm_mon != fields->tm_mon
                || m_time.tm_year != fields->tm_year) {
                trace.info(s_dateChanged);
                m_time.tm_mday = fields->tm_mday;
                m_time.tm_mon = fields->tm_mon;
                m_time.tm_year = fields->tm_year;
            }
            setLocaltime(now);
            setUTC(utc);
            setLocaltimeTM(m_time);
            stopTimer();
            startTimer((60 - fields->tm_sec) * 1000);
        }
    }
}

int CSGTimeImpl::isAdjustable(STime from, STime to)
{
    int adjustable = 0;
    if (from != to) {
        long long difference = (long long)to - (long long)from;
        long long limit = 0;
        if (difference < 0) {
            limit -= m_clock->maxBackward();
            if (difference >= limit)
                adjustable = 1;
        } else {
            if (difference <= m_clock->maxForward())
                adjustable = 1;
        }
        if (adjustable) {
            unsigned period = m_clock->adjustPeriod();
            if (period) {
                double rate = (double)difference / period;
                if (!(rate > 0.0)) {
                    if (CTickRate(-rate) > m_clock->maxBackwardRate())
                        adjustable = 0;
                } else {
                    if (CTickRate(rate) > m_clock->maxForwardRate())
                        adjustable = 0;
                }
            } else {
                adjustable = 0;
            }
        }
    }
    return adjustable;
}

void CSGTimeImpl::setRTC(STime time)
{
    CHBTrace trace(&traceSetRTC);
    STimeSpec now;
    if (m_clock->time()->getTimeSpec(&now))
        trace.error(s_noTimeSpec);
    STimeSpec target;
    target.tv_sec = time;
    target.tv_nsec = now.tv_nsec;
    if (!m_rtcSet) {
        if (m_clock->time()->setTime(&target)) {
            trace.error(s_noSetRtc);
        } else {
            setTimeValid(1);
            m_timeSet = 1;
            m_rtcSet = 1;
        }
    } else if (!isAdjustable(now.tv_sec, time)) {
        if (m_clock->time()->setTime(&target)) {
            trace.error(s_noSetRtc);
        } else {
            setTimeValid(1);
            m_timeSet = 1;
        }
    } else {
        unsigned long long difference = target.tv_sec - now.tv_sec;
        difference *= 1000000000;
        unsigned long long period = m_clock->adjustPeriod();
        if (m_clock->time()->adjust(difference, period)) {
            trace.error(s_noAdjustRtc);
        } else {
            setTimeValid(1);
            m_timeSet = 1;
        }
    }
    tdump(s_newRtcTime, time);
    checkLocalTime();
}

void CSGTimeImpl::requestSetUTC(const STime &time, const int &quality)
{
    CHBTrace trace(&traceSetTime);
    tdump(s_requestSetUTC, time);
    bool known = true;
    switch (quality) {
    case QUALITY_NOT_SYNCHRONISED:
        trace.info(s_qualityNotSynchronised);
        break;
    case QUALITY_GPS:
        trace.info(s_qualityGps);
        break;
    case QUALITY_KOMBI:
        trace.info(s_qualityKombi);
        break;
    case QUALITY_MANUAL:
        trace.info(s_qualityManual);
        break;
    case QUALITY_PRIO_3:
        trace.info(s_qualityPrio3);
        break;
    case QUALITY_PRIO_4:
        trace.info(s_qualityPrio4);
        break;
    case QUALITY_PRIO_5:
        trace.info(s_qualityPrio5);
        break;
    case QUALITY_PRIO_6:
        trace.info(s_qualityPrio6);
        break;
    default:
        trace.info(s_unknownQuality);
        known = false;
        break;
    }
    if (known) {
        setTimeQuality(quality);
        setRTC(localtimeOf(time));
    }
}

void CSGTimeImpl::requestSetUserOffset(const short &minutes)
{
    CHBTrace trace(&traceSetUserOffset);
    if (trace.isEnabled(64))
        trace.debug(s_requestSetUserOffset, minutes);
    int seconds = minutes * 60;
    STime now;
    if (m_clock->time()->getTime(&now))
        trace.error(s_noOffsetTime);
    tdump(s_oldLocalTime, now);
    STime localtime = utcOf(now) + seconds;
    if (trace.isEnabled(64))
        trace.debug(s_setUserOffset, minutes);
    m_settings.data().setUserOffset(minutes);
    setUserOffset(minutes);
    setRTC(localtime);
}

void CSGTimeImpl::requestSetLocaltime(const STime &time, const int &quality)
{
    CHBTrace trace(&traceSetTime);
    tdump(s_requestSetLocaltime, time);
    STime localtime = time;
    bool known = true;
    switch (quality) {
    case QUALITY_NOT_SYNCHRONISED:
        trace.info(s_qualityNotSynchronised);
        break;
    case QUALITY_GPS:
        trace.info(s_qualityGps);
        localtime = localtimeOf(time);
        break;
    case QUALITY_KOMBI:
        trace.info(s_qualityKombi);
        break;
    case QUALITY_MANUAL:
        trace.info(s_qualityManual);
        break;
    case QUALITY_PRIO_3:
        trace.info(s_qualityPrio3);
        break;
    case QUALITY_PRIO_4:
        trace.info(s_qualityPrio4);
        break;
    case QUALITY_PRIO_5:
        trace.info(s_qualityPrio5);
        break;
    case QUALITY_PRIO_6:
        trace.info(s_qualityPrio6);
        break;
    default:
        trace.info(s_unknownQuality);
        known = false;
        break;
    }
    if (known) {
        setTimeQuality(quality);
        setRTC(localtime);
    }
}
