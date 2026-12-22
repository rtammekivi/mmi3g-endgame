/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memset=0x0804b7cc _ZN19CTmcLocationDecoderC1Ev=0x0825dd5c _ZN16CTmcEventDecoderC1Ev=0x0825bc9c */
#pragma interface
#include "CTmcLocationDecoder.h"
#include "tmcDataManager.h"
#include "tmcMessageDetail.h"

int tmcReadMessage(TmcTmcContext *context, int messageId, int data, TmcMessage *message) __asm__("FUN_08268388");

enum {
    TMC_JOB_DETAIL_RESULT = 0x1488,
    TMC_JOB_LOCATION_START = 0x1489,
    TMC_JOB_EVENT_START = 0x148b,
    TMC_JOB_POSITION_START = 0x148d,
    TMC_JOB_AFFECTED_LOCATIONS_START = 0x148f,
    TMC_JOB_ROUTE_INFORMATION_START = 0x1491,
    TMC_JOB_RECEPTION_START = 0x1494,
    TMC_JOB_SOURCE_START = 0x1496
};

enum {
    TMC_DETAIL_LOCATION = 1,
    TMC_DETAIL_EVENT = 2,
    TMC_DETAIL_AFFECTED_LOCATIONS = 4,
    TMC_DETAIL_POSITION = 8,
    TMC_DETAIL_ROUTE = 16,
    TMC_DETAIL_SOURCE = 32,
    TMC_DETAIL_RECEPTION = 64,
    TMC_DETAIL_MESSAGE = 128
};

typedef struct TmcDetailJob {
    int m_request;
    int m_type;
    int m_messageId;
    unsigned m_available;
    unsigned m_done;
    unsigned m_failed;
    int m_reserved24;
    int m_reserved28;
    int m_data[63];
} TmcDetailJob;

static inline bool hasPart(const unsigned parts, const unsigned part)
{
    return (parts & part) != 0;
}

static inline bool lacksPart(const unsigned parts, const unsigned part)
{
    return (parts & part) == 0;
}

static inline void setDone(TmcDetailJob *const job, const unsigned part)
{
    job->m_done |= part;
    job->m_failed &= ~part;
}

void tmcSendDetail(TmcMessageStorage *const storage, const int type, const int request, const TmcDetailRequest *const detail)
{
    CTmcLocationDecoder locationDecoder;
    CTmcEventDecoder eventDecoder;
    TmcDetailJob job;
    TmcMessage message;
    memset(&job, 0, sizeof(job));
    job.m_request = request;
    job.m_type = TMC_JOB_DETAIL_RESULT;
    job.m_failed = detail->m_wanted;
    if (tmcReadMessage(tmcContext(), detail->m_messageId, 0, &message) >= 0) {
        if (hasPart(detail->m_wanted, TMC_DETAIL_MESSAGE)) {
            job.m_failed &= ~TMC_DETAIL_MESSAGE;
            job.m_available |= TMC_DETAIL_MESSAGE;
        }
        if (hasPart(detail->m_wanted, TMC_DETAIL_LOCATION) && lacksPart(detail->m_sent, TMC_DETAIL_LOCATION)) {
            if (locationDecoder.getLocation(&message, TMC_JOB_LOCATION_START, request, detail->m_messageId))
                setDone(&job, TMC_DETAIL_LOCATION);
        }
        if (hasPart(detail->m_wanted, TMC_DETAIL_EVENT) && lacksPart(detail->m_sent, TMC_DETAIL_EVENT)) {
            if (eventDecoder.getEvent(&message, TMC_JOB_EVENT_START, request, detail->m_messageId))
                setDone(&job, TMC_DETAIL_EVENT);
        }
        if (hasPart(detail->m_wanted, TMC_DETAIL_AFFECTED_LOCATIONS) && lacksPart(detail->m_sent, TMC_DETAIL_AFFECTED_LOCATIONS)) {
            if (locationDecoder.getAffectedLocations(&message, TMC_JOB_AFFECTED_LOCATIONS_START, request, detail->m_messageId))
                setDone(&job, TMC_DETAIL_AFFECTED_LOCATIONS);
        }
        if (hasPart(detail->m_wanted, TMC_DETAIL_POSITION) && lacksPart(detail->m_sent, TMC_DETAIL_POSITION)) {
            if (locationDecoder.getPosition(&message, TMC_JOB_POSITION_START, request, detail->m_messageId))
                setDone(&job, TMC_DETAIL_POSITION);
        }
        if (hasPart(detail->m_wanted, TMC_DETAIL_ROUTE) && lacksPart(detail->m_sent, TMC_DETAIL_ROUTE)) {
            if (eventDecoder.getRouteInformation(tmcContext(), TMC_JOB_ROUTE_INFORMATION_START, request, detail->m_messageId))
                setDone(&job, TMC_DETAIL_ROUTE);
        }
        if (hasPart(detail->m_wanted, TMC_DETAIL_SOURCE) && lacksPart(detail->m_sent, TMC_DETAIL_SOURCE)) {
            if (eventDecoder.getMessageSource(tmcContext(), TMC_JOB_SOURCE_START, request, detail->m_messageId))
                setDone(&job, TMC_DETAIL_SOURCE);
        }
        if (hasPart(detail->m_wanted, TMC_DETAIL_RECEPTION) && lacksPart(detail->m_sent, TMC_DETAIL_RECEPTION)) {
            if (eventDecoder.getReception((const TmcReception *)&message, TMC_JOB_RECEPTION_START, request, detail->m_messageId))
                setDone(&job, TMC_DETAIL_RECEPTION);
        }
    } else {
        job.m_failed |= TMC_DETAIL_MESSAGE;
    }
    job.m_messageId = detail->m_messageId;
    job.m_reserved28 = 0;
    sendJob(storage->m_queue, &job, 24, 1);
}
