#ifndef TMCMOSTDECODER_H
#define TMCMOSTDECODER_H

#include "tmcJobs.h"
#include "tmcMessage.h"

enum {
    TMC_JOB_MESSAGE_LOCATION = 0x148a,
    TMC_JOB_MESSAGE_EVENT = 0x148c,
    TMC_JOB_POSITION = 0x148e,
    TMC_JOB_AFFECTED_LOCATIONS = 0x1490,
    TMC_JOB_ROUTE_INFORMATION = 0x1492,
    TMC_JOB_RECEPTION = 0x1495,
    TMC_JOB_MESSAGE_SOURCE = 0x1497
};

struct TmcTmcContext;

struct TmcEventRequest {
    int m_type;
    int m_request;
    int m_messageId;
    int m_reserved;
};

struct TmcEventJob : TmcJob {
    int m_remaining;
    int m_messageId;
    int m_reserved;
    unsigned m_code;
    unsigned m_length;
    char m_text[256];
};

struct TmcRouteInformationJob : TmcJob {
    int m_messageId;
    int m_reserved;
    int m_routeId;
    int m_delay;
    int m_velocity;
    int m_start;
    int m_end;
    int m_exit;
    int m_data[61];
};

struct TmcReceptionJob : TmcJob {
    int m_messageId;
    int m_reserved16[2];
    int m_received;
    int m_expires;
    int m_reserved28;
    int m_data[63];
};

struct TmcMessageSourceJob : TmcJob {
    int m_messageId;
    int m_reserved;
    int m_kind;
    char m_name[128];
    int m_data[34];
};

struct TmcReception {
    int m_received;
    int m_duration;
};

class CTmcEventDecoder {
public:
    CTmcEventDecoder();
    ~CTmcEventDecoder() {}
    const char *copyText(char *text, unsigned size, const char *source) __asm__("FUN_0825bcb4");
    int sendEvent(const TmcEventRequest *request, const TmcMessageEvent *event, int language, int *count, int *flags,
                  int transmit) __asm__("FUN_0825bce8");
    int sendEventParts(const TmcEventRequest *request, const TmcMessageEvent *event, int language, int *count,
                       int transmit) __asm__("FUN_0825bea8");
    bool getEvent(const TmcMessage *message, int type, int request, int messageId) __asm__("FUN_0825bf34");
    int estimateDelay(TmcTmcContext *context, int messageId) __asm__("FUN_0825c048");
    int sendRouteInformation(TmcTmcContext *context, int type, int request, int messageId) __asm__("FUN_0825c0e4");
    bool getRouteInformation(TmcTmcContext *context, int type, int request, int messageId) __asm__("FUN_0825c1f0");
    bool getReception(const TmcReception *reception, int type, int request, int messageId) __asm__("FUN_0825c254");
    bool getMessageSource(TmcTmcContext *context, int type, int request, int messageId) __asm__("FUN_0825c2f0");

private:
    TmcJobQueue *m_queue;
};

#endif
