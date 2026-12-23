/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "icbMessages.h"

enum { MAX_DATE_BYTE = 12, FORMAT_12_HOURS = 1, FORMAT_24_HOURS, MINUTES_PER_HOUR = 60 };
enum { VALID_DATE_TIME = 0x3f, VALID_WEEK = 0xc0, VALID_ZONE = 0x300, VALID_SUMMER = 0xc00 };
enum { VALID_FORMAT_BIT = 12 };

struct SMessageRing {
    int m_unknown0;
    int m_unknown4;
    int m_unknown8;
    volatile int m_read;
    volatile int m_write;
};

struct SDebugMessage {
    int m_number;
    char m_text[128];
    int m_values[4];
};

extern const char s_noRing[] __asm__("s_0989dd80");
extern const char s_readFailed[] __asm__("s_0989dda8");
extern const char s_badLength[] __asm__("s_0989de24");
extern const char s_gotTime[] __asm__("s_0989dea0");
extern const char s_timeByte[] __asm__("s_0989dec4");
extern const char s_newLine[] __asm__("s_0989decc");
extern const char s_setClock[] __asm__("s_0989ded0");
extern const char s_badFormat[] __asm__("s_0989deec");
extern const char s_unknownType[] __asm__("s_0989df60");
extern const char s_returnError[] __asm__("s_0989df88");
extern const char s_noDebugRing[] __asm__("s_0989df98");
extern const char s_badDebugLength[] __asm__("s_0989dfc4");
extern const char s_debugMessage[] __asm__("s_0989e038");

SMessageRing *icbRing() __asm__("FUN_081fcb58");
SMessageRing *debugRing() __asm__("FUN_081fcab0");
int readRing(SMessageRing *ring, void *data, int size, int *received, int mode) __asm__("FUN_08ea1b64");
void icbPrint(STraceChannel *channel, const char *format, ...) __asm__("FUN_08e82f90");
void setWeek(int weekday, int week) __asm__("FUN_08e84a4c");
void setTimeZone(int minutes) __asm__("FUN_08e84a8c");
void setSummerTime(int minutes) __asm__("FUN_08e84ac0");
void setTimeFormat(int format) __asm__("FUN_08e84b40");
void timeSettingsChanged() __asm__("FUN_08e84f40");
void requestTime() __asm__("FUN_08ecabc0");
void acknowledgeStart() __asm__("FUN_08eca040");
void acknowledgeEnd() __asm__("FUN_08eca08c");

static inline void setIcbTime(const SIcbTime *time)
{
    int isChanged = 0;
    if (s_icbDebugLevel > 0) {
        icbPrint(&traceIcbDebug, s_gotTime, time->m_valid);
        for (unsigned i = 0; i <= MAX_DATE_BYTE; i++)
            icbPrint(&traceIcbDebug, s_timeByte, (&time->m_year)[i]);
        icbPrint(&traceIcbDebug, s_newLine);
    }
    if (time->m_valid & VALID_DATE_TIME)
        icbTrace(&traceIcbWarning, s_setClock);
    if (time->m_valid & VALID_WEEK) {
        int weekday = 0;
        int week = 0;
        if (time->m_valid >> 6 & 1)
            weekday = time->m_weekday;
        if (time->m_valid >> 7 & 1)
            week = time->m_week;
        setWeek(weekday, week);
        isChanged = 1;
    }
    if (time->m_valid & VALID_ZONE) {
        short minutes = 0;
        if (time->m_valid >> 8 & 1)
            minutes = time->m_zoneHours * MINUTES_PER_HOUR;
        if (time->m_valid >> 9 & 1)
            minutes += time->m_zoneMinutes;
        setTimeZone(minutes);
        isChanged = 1;
    }
    if (time->m_valid & VALID_SUMMER) {
        short minutes = 0;
        if (time->m_valid >> 10 & 1)
            minutes = time->m_summerHours * MINUTES_PER_HOUR;
        if (time->m_valid >> 11 & 1)
            minutes += time->m_summerMinutes;
        setSummerTime(minutes);
        isChanged = 1;
    }
    if (time->m_valid >> VALID_FORMAT_BIT & 1) {
        switch (time->m_format) {
        case FORMAT_12_HOURS:
            setTimeFormat(FORMAT_12_HOURS);
            isChanged = 1;
            break;
        case FORMAT_24_HOURS:
            setTimeFormat(FORMAT_24_HOURS);
            isChanged = 1;
            break;
        default:
            icbTrace(&traceIcbError, s_badFormat, -1, 577);
            break;
        }
    }
    if (isChanged)
        timeSettingsChanged();
    requestTime();
}

static inline short handleMessage(const SIcbRequest *request)
{
    switch (request->m_type) {
    case ICB_POWER_DOWN:
        requestPowerDown(readClock());
        return 1;
    case ICB_POWER_UP:
        cancelPowerDown(readClock());
        sendPowerStatus(0, 0, 0);
        return 1;
    case ICB_POWER_STATUS_REQUEST:
        sendPowerStatus(request->m_number, NO_CHANGE, NO_CHANGE);
        return 1;
    case ICB_ACKNOWLEDGE_START:
        acknowledgeStart();
        return 1;
    case ICB_ACKNOWLEDGE_END:
        acknowledgeEnd();
        return 1;
    case ICB_IDLE_REQUEST:
        sendIdleMode(request->m_number, 0);
        return 1;
    case ICB_SET_TIME:
        setIcbTime(&request->m_time);
        return 1;
    default:
        return 0;
    }
}

static inline short receiveIcbMessage()
{
    SIcbRequest request;
    int size;
    SMessageRing *ring = icbRing();
    if (!ring) {
        icbTrace(&traceIcbQueue, s_noRing);
        return 0;
    }
    int read = ring->m_read;
    if (read == ring->m_write)
        return 0;
    if (readRing(ring, &request, sizeof request, &size, 0)) {
        icbTrace(&traceIcbError, s_readFailed, -1, 199);
        return 0;
    }
    if (size != sizeof request) {
        icbTrace(&traceIcbError, s_badLength, -1, 205, size, sizeof request);
        return 0;
    }
    int isHandled = handleVoiceMessage(&request);
    if (isHandled)
        return 1;
    isHandled = handleMessage(&request);
    if (isHandled)
        return 1;
    SIcbMessage answer;
    icbTrace(&traceIcb, s_unknownType, request.m_type);
    initMessage(&answer, request.m_number, 0);
    answer.m_result = -1;
    sendMessage(&answer, s_returnError);
    return 1;
}

static inline void receiveDebugMessages()
{
    SDebugMessage message;
    int size;
    SMessageRing *ring = debugRing();
    if (!ring) {
        icbTrace(&traceIcbQueue, s_noDebugRing);
        return;
    }
    int read = ring->m_read;
    if (read == ring->m_write)
        return;
    while (1) {
        if (readRing(ring, &message, sizeof message, &size, 0))
            break;
        if (size != sizeof message) {
            icbTrace(&traceIcbError, s_badDebugLength, -1, 460, size, sizeof message);
            return;
        }
        icbTrace(&traceIcb, s_debugMessage, message.m_number, message.m_text, message.m_values[0], message.m_values[1],
                 message.m_values[2], message.m_values[3]);
    }
}

int receiveMessages()
{
    short result = 0;
    result = receiveIcbMessage();
    receiveDebugMessages();
    return result;
}
