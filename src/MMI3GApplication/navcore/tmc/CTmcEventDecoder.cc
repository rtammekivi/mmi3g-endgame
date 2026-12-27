/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memset=0x0804b7cc _ZN18CTmcDelayEstimatorC1Ev=0x08268150 */
#pragma interface
#include "tmcMostDecoder.h"

extern const char s_transmitEvent[] __asm__("s_0942d858");
extern const char s_truncated[] __asm__("s_0942d878");
extern const char s_event[] __asm__("s_0942d8ac");
extern const char s_arraySize[] __asm__("s_0942d8cc");
extern const char s_getEventError[] __asm__("s_0942d8f8");
extern const char s_noMessage[] __asm__("s_0942d920");
extern const char s_estimatedDelay[] __asm__("s_0942d964");
extern const char s_transmitRoute[] __asm__("s_0942d9a8");
extern const char s_getReceptionError[] __asm__("s_0942da28");
extern const char s_getSourceError[] __asm__("s_0942da5c");

class CTmcDelayEstimator {
public:
    CTmcDelayEstimator();
    virtual void reset();
    int estimate(const TmcMessage *message) __asm__("FUN_08268310");
};

struct TmcSourceRecord {
    int m_data[14];
    char m_name[32];
    int m_service;
};

struct TmcSystemConfig {
    int m_reserved[2];
    int m_state;
};

extern const TmcSystemConfig *const tmcSystemConfig __asm__("d_09874968");

int formatEvent(char *text, unsigned size, const char *prefix, const TmcMessageEvent *event, int language, int *flags)
    __asm__("FUN_08264928");
unsigned tmcBaseEvent(unsigned event) __asm__("FUN_08255c58");
unsigned textLength(const char *text) __asm__("FUN_0804cc08");
int currentLanguage() __asm__("FUN_08e84e38");
int copyMessage(TmcTmcContext *context, int handle, TmcMessage *message) __asm__("FUN_08255bb8");
int messageHandler() __asm__("FUN_08258c64");
void requestRecalculation(int handler, int handle) __asm__("FUN_0825b634");
int messageHandle(int messageId) __asm__("FUN_082683e8");
int routeInformation(TmcTmcContext *context, int handle, int *routeId, int *start, int *end, int *exit, int *delay,
                     int *velocity) __asm__("FUN_08262348");
const TmcSourceRecord *sourceOfMessage(TmcTmcContext *context, int messageId) __asm__("FUN_08268420");
int serviceAuthorised() __asm__("FUN_08256dd8");
int copyName(char *text, const char *source, unsigned size) __asm__("FUN_08edb6a0");

const char *CTmcEventDecoder::copyText(char *text, unsigned size, const char *source)
{
    while (size > 1 && *source) {
        size--;
        *text++ = *source++;
    }
    *text = 0;
    return source;
}

static inline int isMarker(int character)
{
    if (character == 1)
        return 1;
    if (character == 2)
        return 1;
    return 0;
}

int CTmcEventDecoder::sendEvent(const TmcEventRequest *request, const TmcMessageEvent *event, int language, int *count,
                                int *flags, int transmit)
{
    TmcEventJob job;
    char text[256];
    int length = formatEvent(text + 1, sizeof(text) - 1, 0, event, language, flags);
    if (!transmit) {
        if (length > 0)
            (*count)++;
        return 0;
    }
    if (length <= 0)
        return -1;
    if (*count <= 0)
        return -2;
    const char *source;
    unsigned code = event->m_code;
    if (tmcSystemConfig->m_state == 2 ? code - 70 > 6 : code <= 2047)
        code = tmcBaseEvent(code);
    (*count)--;
    memset(&job, 0, sizeof(job));
    job.m_request = request->m_request;
    job.m_messageId = request->m_messageId;
    job.m_reserved = request->m_reserved;
    job.m_remaining = *count;
    job.m_code = code;
    job.m_length = (event->m_length + 499) / 1000;
    if (isMarker(text[1])) {
        source = text + 1;
    } else {
        text[0] = 1;
        source = text;
    }
    source = copyText(job.m_text, sizeof(job.m_text), source);
    job.m_type = TMC_JOB_MESSAGE_EVENT;
    tmcTrace(&tmcTraceDebug, s_transmitEvent, job.m_type, jobName(job.m_type), job.m_code, job.m_length, job.m_text);
    int result = sendJob(m_queue, &job, 276, 1);
    if (result < 0)
        return result;
    if (source && *source)
        tmcTrace(&tmcTraceError, s_truncated, s_event, textLength(source), source);
    return 0;
}

int CTmcEventDecoder::sendEventParts(const TmcEventRequest *request, const TmcMessageEvent *event, int language, int *count,
                                     int transmit)
{
    int flags;
    int result = sendEvent(request, event, language, count, &flags, transmit);
    if (result >= 0 && (flags & 1)) {
        TmcMessageEvent extra;
        extra.m_length = 0;
        extra.m_quantifier = event->m_quantifier;
        extra.m_code = 0x801;
        result = sendEvent(request, &extra, language, count, 0, transmit);
    }
    return result;
}

bool CTmcEventDecoder::getEvent(const TmcMessage *message, int type, int request, int messageId)
{
    TmcEventRequest eventRequest;
    eventRequest.m_type = type;
    eventRequest.m_request = request;
    eventRequest.m_messageId = messageId;
    eventRequest.m_reserved = 0;
    int language = currentLanguage();
    int count = 0;
    for (unsigned i = 0; i <= message->m_lastEvent; i++)
        sendEventParts(&eventRequest, &message->m_events[i], language, &count, 0);
    int result = count > 0 ? 0 : -5;
    unsigned i = 0;
    if (!result) {
        for (; count > 0 && i <= message->m_lastEvent; i++)
            sendEventParts(&eventRequest, &message->m_events[i], language, &count, 1);
        if (count > 0) {
            tmcTrace(&tmcTraceEvent, s_arraySize, count);
            result = -11;
        } else if (count < 0) {
            result = -10;
        }
    }
    if (result)
        sendError(m_queue, request, type, -1, s_getEventError, messageId, result);
    return result == 0;
}

int CTmcEventDecoder::estimateDelay(TmcTmcContext *context, int messageId)
{
    CTmcDelayEstimator estimator;
    TmcMessage message;
    if (copyMessage(context, messageId, &message) < 0) {
        tmcTrace(&tmcTraceRoute, s_noMessage, messageId);
        return -50;
    }
    int delay = estimator.estimate(&message);
    if (delay <= 0)
        return 0;
    requestRecalculation(messageHandler(), messageId);
    tmcTrace(&tmcTraceInfo, s_estimatedDelay, messageId);
    return delay;
}

int CTmcEventDecoder::sendRouteInformation(TmcTmcContext *context, int type, int request, int messageId)
{
    int handle = messageHandle(messageId);
    if (!handle)
        return -2;
    TmcRouteInformationJob job;
    memset(&job, 0, sizeof(job));
    int result = routeInformation(context, handle, &job.m_routeId, &job.m_start, &job.m_end, &job.m_exit, &job.m_delay,
                                  &job.m_velocity);
    if (!result) {
        job.m_request = request;
        job.m_type = TMC_JOB_ROUTE_INFORMATION;
        job.m_messageId = messageId;
        job.m_reserved = 0;
        if (!job.m_exit)
            job.m_exit = -1;
        if (!job.m_delay)
            job.m_delay = estimateDelay(context, handle);
        tmcTrace(&tmcTraceRoute, s_transmitRoute, job.m_type, jobName(job.m_type), job.m_messageId, job.m_routeId, job.m_delay,
                 job.m_velocity, job.m_start, job.m_end, job.m_exit);
        result = sendJob(m_queue, &job, 32, 1);
    }
    if (result < 0)
        return result;
    return 0;
}

bool CTmcEventDecoder::getReception(const TmcReception *reception, int type, int request, int messageId)
{
    TmcReceptionJob job;
    job.m_type = TMC_JOB_RECEPTION;
    job.m_request = request;
    job.m_messageId = messageId;
    job.m_reserved16[0] = 0;
    job.m_reserved28 = 0;
    job.m_reserved16[1] = 0;
    job.m_received = reception->m_received;
    job.m_expires = 0;
    if (reception->m_duration > 0)
        job.m_expires = reception->m_received + reception->m_duration;
    int result = sendJob(m_queue, &job, 24, 1);
    if (result >= 0)
        result = 0;
    if (result)
        sendError(m_queue, request, type, -1, s_getReceptionError, messageId, result);
    return result == 0;
}

bool CTmcEventDecoder::getMessageSource(TmcTmcContext *context, int type, int request, int messageId)
{
    int result = -2;
    const TmcSourceRecord *source = sourceOfMessage(context, messageId);
    if (source) {
        TmcMessageSourceJob job;
        job.m_request = request;
        job.m_type = TMC_JOB_MESSAGE_SOURCE;
        job.m_messageId = messageId;
        job.m_reserved = 0;
        job.m_kind = 0;
        switch (source->m_service) {
        case 2:
            if (serviceAuthorised())
                job.m_kind = 2;
            else
                job.m_kind = 1;
            break;
        case 32:
            job.m_kind = 5;
            break;
        case 64:
            job.m_kind = 6;
            break;
        }
        copyName(job.m_name, source->m_name, sizeof(job.m_name));
        result = sendJob(m_queue, &job, 140, 1);
        if (result >= 0)
            result = 0;
    }
    if (result)
        sendError(m_queue, request, type, -1, s_getSourceError, messageId, result);
    return result == 0;
}
