/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memset=0x0804b7cc */
#pragma interface
#include "CTmcLocationDecoder.h"
#include "tmcLocations.h"


extern const char s_transmitCount[] __asm__("s_0942e120");
extern const char s_getAffectedLocations[] __asm__("s_0942e13c");

static inline void fillJob(TmcAffectedLocationsJob *job, int request, long messageId)
{
    memset(job, 0, sizeof(*job));
    job->m_request = request;
    job->m_type = TMC_JOB_AFFECTED_LOCATIONS;
    job->m_affected.m_messageId = messageId;
    job->m_affected.m_reserved = 0;
}

static inline int sendAffected(TmcJobQueue *const &queue, TmcAffectedLocationsJob *job)
{
    int type = job->m_type;
    tmcTrace(&tmcTraceDebug, s_transmitCount, type, jobName(type), job->m_affected.m_count);
    return sendJob(queue, job, 140, 1);
}

bool CTmcLocationDecoder::getAffectedLocations(const TmcMessage *message, int type, int request, long messageId)
{
    unsigned short locations[64];
    unsigned short flags[64];
    TmcAffectedLocationsJob job;
    int result = tmcAffectedLocations(message, 5, locations, flags, 64, 0);
    if (result < 0)
        goto failed;
    if (result == 0) {
        result = -11;
        goto failed;
    }
    fillJob(&job, request, messageId);
    for (int i = result - 1; i >= 0; i--) {
        result = addAffectedLocation(&job.m_affected, locations[i], flags[i]);
        if (result < 0)
            goto failed;
    }
    result = sendAffected(m_queue, &job);
    if (result >= 0) {
        result = 0;
        goto done;
    }
    result -= 200;
    if (result >= 0)
        goto done;
failed:
    sendError(m_queue, request, type, -1, s_getAffectedLocations, messageId, result);
done:
    return result == 0;
}
