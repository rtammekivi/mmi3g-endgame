/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "icbMessages.h"

enum { TEXT_SIZE = 32, TIME_TEXT_SIZE = 32, FORMAT_VALID = 0x1000, TIME_VALID = 0xfff, MINUTES = 60 };

struct SIcbQueue {
    int put(const void *message, unsigned size, int flags) __asm__("FUN_08ea1938");
};

extern short s_gpsOff __asm__("d_09a5bf00");
extern short s_navOff __asm__("d_09a5bf02");
extern int s_idleMode __asm__("d_09a5bf04");
extern const char s_noResult[] __asm__("s_0989dc1c");
extern const char s_sending[] __asm__("s_0989dc38");
extern const char s_noQueue[] __asm__("s_0989dc74");
extern const char s_sendError[] __asm__("s_0989dc9c");
extern const char s_powerDown[] __asm__("s_0989dd4c");
extern const char s_updateIdle[] __asm__("s_0989dd64");
extern const char s_badFormat[] __asm__("s_0989e05c");
extern const char s_badTime[] __asm__("s_0989e070");

SIcbQueue *navTaskQueue() __asm__("FUN_081fcb3c");
int isNavIdle() __asm__("FUN_08eca0c8");
int timeFormat() __asm__("FUN_08e84e04");
int readTime(SNavTime *time) __asm__("FUN_08e84250");
int isTimeValid(const SNavTime *time) __asm__("FUN_08e84320");
int formatTime(char *text, const SNavTime *time) __asm__("FUN_08e84580");

void sendMessage(const SIcbMessage *message, const char *text)
{
    if (!message) {
        icbTrace(&traceIcbParameter, s_noResult);
        return;
    }
    if (text)
        icbTrace(&traceIcb, s_sending, text, message->m_number, message->m_type, readClock());
    SIcbQueue *queue = navTaskQueue();
    if (!queue) {
        icbTrace(&traceIcbQueue, s_noQueue);
        return;
    }
    int error = queue->put(message, sizeof *message, 0);
    if (error)
        icbTrace(&traceIcbError, s_sendError, -1, 167, message->m_number, message->m_type, error);
}

void sendPowerStatus(int number, int gpsOff, int navOff)
{
    char text[TEXT_SIZE];
    SIcbMessage message;
    int status;
    lockNav();
    if (gpsOff >= 0)
        s_gpsOff = gpsOff;
    if (navOff >= 0)
        s_navOff = navOff;
    if (s_gpsOff && s_navOff)
        status = 3;
    else if (!s_gpsOff && s_navOff)
        status = 2;
    else if (s_gpsOff && !s_navOff)
        status = 1;
    else
        status = 0;
    unlockNav();
    initMessage(&message, number, ICB_POWER_STATUS);
    message.m_value = status;
    formatText(text, TEXT_SIZE, s_powerDown, status);
    sendMessage(&message, text);
}

void sendIdleMode(int number, int isOnlyChange)
{
    char text[TEXT_SIZE];
    SIcbMessage message;
    int isIdle;
    if (isNavIdle())
        isIdle = 1;
    else
        isIdle = 0;
    lockNav();
    if (s_idleMode != isIdle)
        s_idleMode = isIdle;
    else if (isOnlyChange)
        isIdle = NO_CHANGE;
    unlockNav();
    if (isIdle >= 0) {
        initMessage(&message, number, ICB_IDLE);
        message.m_value = isIdle;
        formatText(text, TEXT_SIZE, s_updateIdle, isIdle);
        sendMessage(&message, text);
    }
}

void sendTime()
{
    SIcbMessage message;
    SNavTime time;
    char text[TIME_TEXT_SIZE];
    unsigned valid = 0;
    initMessage(&message, 0, ICB_TIME);
    switch (timeFormat()) {
    case 1:
        valid = FORMAT_VALID;
        message.m_time.m_format = 1;
        break;
    case 2:
        valid = FORMAT_VALID;
        message.m_time.m_format = 2;
        break;
    default:
        icbTrace(&traceIcbWarning, s_badFormat);
        break;
    }
    readTime(&time);
    if (!isTimeValid(&time)) {
        message.m_time.m_valid = valid;
        sendMessage(&message, s_badTime);
        return;
    }
    valid |= TIME_VALID;
    message.m_time.m_valid = valid;
    message.m_time.m_year = time.m_year;
    message.m_time.m_month = time.m_month;
    message.m_time.m_day = time.m_day;
    message.m_time.m_hour = time.m_hour;
    message.m_time.m_minute = time.m_minute;
    message.m_time.m_second = time.m_second;
    message.m_time.m_weekday = time.m_week;
    message.m_time.m_week = time.m_unknown9;
    message.m_time.m_zoneHours = time.m_zone / MINUTES;
    message.m_time.m_zoneMinutes = time.m_zone % MINUTES;
    message.m_time.m_summerHours = time.m_summer / MINUTES;
    message.m_time.m_summerMinutes = time.m_summer % MINUTES;
    formatTime(text, &time);
    sendMessage(&message, text);
}
