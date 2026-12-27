/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin-memset */
/* asmtree-syms: memset=0x0804b7cc strlen=0x0804cc08 strncpy=0x0804b1ac strcpy=0x08048cd0 __udivsi3_i4=0x0804a33c */
#pragma interface
#include "CTmcTextOutput.h"
#include "tmcLogic.h"
#include "tmcStoredMessage.h"
#include "tmcTrace.h"

class CTmcTextDecoder {
public:
    int extentLength(const STmcMessageData *message) __asm__("FUN_08268160");
    unsigned length(const STmcMessageData *message, unsigned event) __asm__("FUN_08268208");
    unsigned speed(const STmcMessageData *message, unsigned char *event) __asm__("FUN_08268270");
    unsigned delay(const STmcMessageData *message) __asm__("FUN_08268310");
    void readMetric(int *metric) __asm__("FUN_0826849c");
    const char *metricName(int metric) __asm__("FUN_08268470");
    void initLanguage() __asm__("FUN_082684d0");
    void send(int isMetric) __asm__("FUN_08268584");
    int updateMetric() __asm__("FUN_082685f4");
    int updateLanguage() __asm__("FUN_0826866c");
    int writeLocation(STmcTextOutput *output, int country, int table, STmcTextRequest *request, int *remaining, int location, int kind,
                      int number) __asm__("FUN_08268764");
    int writeText(STmcTextOutput *output, STmcTextRequest *request, int *remaining, unsigned short id, int kind) __asm__("FUN_082688ac");
    int writeString(STmcTextOutput *output, STmcTextRequest *request, int *remaining, const char *string, int kind) __asm__("FUN_08268948");
    int writeLocationType(STmcTextOutput *output, STmcTextRequest *request, int *remaining, char type, unsigned code, int kind)
        __asm__("FUN_08268a04");

    char *languageText() { return m_language; }

    int m_channel;
    char m_language[4];
    int m_metric;
};

struct STmcCommand {
    int m_0;
    int m_id;
    int m_action;
    int m_12[68];
};

struct STmcLocation {
    int m_0;
    short m_4;
    unsigned short m_negative;
    unsigned short m_positive;
    short m_10;
    int m_12[5];
    int m_positiveLength;
    int m_negativeLength;
};

extern const char textNoLanguage[] __asm__("s_0943007c");
extern const char textInitLanguage[] __asm__("s_0943009c");
extern const char textSendFailed[] __asm__("s_094300e0");
extern const char textMetric[] __asm__("s_09430104");
extern const char textLanguage[] __asm__("s_0943012c");
extern const char textUpdate[] __asm__("s_09430204");
extern const char textNew[] __asm__("s_09430208");
extern const char textDelete[] __asm__("s_0943020c");
extern const char textNoAction[] __asm__("d_09430210");
extern const char textLocationType[] __asm__("s_09430220");

int tmcCopyText(int id, char *text, int size, int language) __asm__("FUN_082640e8");
int tmcFindLocation(int country, int table, unsigned short location, STmcLocation *result) __asm__("FUN_08277910");
extern "C" void *memset(void *destination, int value, unsigned size);
extern "C" unsigned strlen(const char *text);
extern "C" char *strcpy(char *destination, const char *source);
extern "C" char *strncpy(char *destination, const char *source, unsigned size);
int navPrint(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");
int navMetricSystem() __asm__("FUN_08e84e38");
int tmcLanguage(char *language, int size) __asm__("FUN_08264134");
int equalsLanguage(const char *first, const char *second) __asm__("FUN_08e859ca");
unsigned tmcKindSpeed(int kind) __asm__("FUN_0824b5e4");
int tmcSendCommand(int channel, STmcCommand *command, int size, int priority) __asm__("FUN_0825f024");
const char *tmcActionName(int action) __asm__("FUN_08268724");

static inline unsigned travelTime(unsigned length, unsigned speed)
{
    return length * 36 / (speed * 10);
}

unsigned CTmcTextDecoder::length(const STmcMessageData *message, unsigned event)
{
    unsigned length = 0;
    if (message->m_events[event].m_length) {
        length = message->m_events[event].m_length;
    } else {
        for (unsigned char i = 0; i < message->m_lastEvent; i++) {
            if (message->m_events[event].m_length > length)
                length = message->m_events[event].m_length;
        }
    }
    if (!length)
        length = extentLength(message);
    return length;
}

unsigned CTmcTextDecoder::speed(const STmcMessageData *message, unsigned char *event)
{
    unsigned speed = 0;
    int isFound = 0;
    unsigned char i = 0;
    do {
        if (message->m_events[i].m_quantifier) {
            *event = i;
            isFound = 1;
            speed = message->m_events[i].m_quantifier;
        } else {
            int kind = tmcEventInfo(message->m_events[i].m_code)->m_kind;
            if (kind == 5) {
                *event = i;
                speed = 0;
                isFound = 1;
            } else {
                unsigned kindSpeed = tmcKindSpeed(kind);
                if (isBoth(kindSpeed != 0, kindSpeed > speed))
                    speed = kindSpeed;
            }
        }
        i++;
    } while (!isFound && i <= message->m_lastEvent);
    return speed;
}

unsigned CTmcTextDecoder::delay(const STmcMessageData *message)
{
    unsigned delay = 0;
    unsigned char event = 0;
    unsigned speedLimit = speed(message, &event);
    if (speedLimit > 0 && speedLimit < 100) {
        unsigned distance = length(message, event);
        unsigned free = travelTime(distance, 100);
        delay = travelTime(distance, speedLimit) - free;
    }
    return delay;
}

void CTmcTextDecoder::readMetric(int *metric)
{
    switch (navMetricSystem()) {
    case 1:
        *metric = 1;
        break;
    case 2:
    case 3:
        *metric = 2;
        break;
    }
}

void CTmcTextDecoder::initLanguage()
{
    if (tmcLanguage(m_language, sizeof(m_language))) {
        memset(m_language, 0, sizeof(m_language));
        navTrace(&tmcInfo, textNoLanguage);
    } else {
        navTrace(&tmcInfo, textInitLanguage, m_language);
    }
}

void CTmcTextDecoder::send(int isMetric)
{
    STmcCommand command;
    memset(&command, 0, sizeof(command));
    command.m_0 = 0;
    command.m_id = 5253;
    command.m_action = isMetric ? 8 : 4;
    if (tmcSendCommand(m_channel, &command, 4, 1))
        navTrace(&tmcProblem, textSendFailed, command.m_action);
}

int CTmcTextDecoder::updateMetric()
{
    int isChanged = 0;
    int current;
    readMetric(&current);
    int metric = current;
    if (metric != m_metric) {
        navTrace(&tmcInfo, textMetric, metricName(m_metric), metricName(metric));
        m_metric = current;
        isChanged = 1;
        send(1);
    }
    return isChanged;
}

int CTmcTextDecoder::updateLanguage()
{
    int isChanged = 0;
    char language[4];
    if (tmcLanguage(language, sizeof(language)) == 0 && !equalsLanguage(languageText(), language)) {
        navTrace(&tmcInfo, textLanguage, languageText(), language);
        strcpy(languageText(), language);
        send(0);
        isChanged = 1;
    }
    return isChanged;
}

const char *tmcActionName(int action)
{
    switch (action) {
    case 1:
        return textNew;
    case 2:
        return textUpdate;
    case 4:
        return textDelete;
    default:
        return textNoAction;
    }
}

int CTmcTextDecoder::writeString(STmcTextOutput *output, STmcTextRequest *request, int *remaining, const char *string, int kind)
{
    char text[256];
    if (!output->m_sink)
        return -1;
    text[0] = 0;
    unsigned size = strlen(string) + 1;
    if (size > sizeof(text) - 1)
        size = sizeof(text) - 1;
    strncpy(text, string, size);
    return output->m_sink->write(request, remaining, output->m_size, text, kind);
}

int CTmcTextDecoder::writeLocationType(STmcTextOutput *output, STmcTextRequest *request, int *remaining, char type, unsigned code, int kind)
{
    char text[20];
    navPrint(text, sizeof(text), textLocationType, type, code >> 7, code & 127);
    return writeString(output, request, remaining, text, kind);
}

static inline unsigned short nextLocation(const STmcMessageData *message, const STmcLocation &location)
{
    if (!message->m_negative)
        return location.m_positive;
    return location.m_negative;
}

int CTmcTextDecoder::extentLength(const STmcMessageData *message)
{
    int length = 0;
    int result;
    signed char step;
    STmcLocation location;
    location.m_positive = location.m_negative = message->m_location;
    result = 0;
    for (step = -1; (step < (int)message->m_extent) & !result; step++) {
        result = tmcFindLocation(message->m_country, message->m_table, nextLocation(message, location), &location);
        if (!result) {
            if (!message->m_negative)
                length += location.m_positiveLength;
            else
                length += location.m_negativeLength;
        }
    }
    return length;
}

static inline int isMark(char value)
{
    if (value == 1)
        return 1;
    if (value == 2)
        return 1;
    return 0;
}

int CTmcTextDecoder::writeText(STmcTextOutput *output, STmcTextRequest *request, int *remaining, unsigned short id, int kind)
{
    char text[256];
    if (!output->m_sink)
        return -1;
    char *result;
    int length = tmcCopyText(id, text + 1, sizeof(text) - 1, 0);
    if (length < 0) {
        request->m_status = -1;
        result = text;
        text[0] = 0;
    } else if (length == 0) {
        result = text;
        text[0] = 0;
    } else {
        if (isMark(text[1])) {
            result = text + 1;
        } else {
            text[0] = 1;
            result = text;
        }
    }
    return output->m_sink->write(request, remaining, output->m_size, result, kind);
}
