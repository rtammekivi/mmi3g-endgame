/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: strlen=0x0804cc08 */
#pragma interface
#include "CTmcLocationDecoder.h"

extern const char s_transmitLocation[] __asm__("s_0942dfc0");
extern const char s_truncated[] __asm__("s_0942dfe0");
extern const char s_location[] __asm__("s_0942e014");
extern const char s_affectedLocation[] __asm__("s_0942e104");

const char *CTmcLocationDecoder::copyText(char *text, unsigned size, const char *source)
{
    while (size > 1 && *source) {
        size--;
        *text++ = *source++;
    }
    *text = 0;
    return source;
}

int CTmcLocationDecoder::sendLocation(TmcLocationJob *job, int *remaining, int *count, const char *text, int part)
{
    if (remaining) {
        job->m_remaining = --*remaining;
        if (job->m_remaining < 0)
            job->m_remaining = -1;
    } else {
        job->m_remaining = -1;
    }
    job->m_part = part;
    const char *rest = copyText(job->m_text, sizeof(job->m_text), text);
    job->m_type = TMC_JOB_MESSAGE_LOCATION;
    tmcTrace(&tmcTraceDebug, s_transmitLocation, TMC_JOB_MESSAGE_LOCATION, jobName(TMC_JOB_MESSAGE_LOCATION), job->m_index,
             job->m_part, job->m_text);
    int result = sendJob(m_queue, job, 276, 1);
    if (result < 0)
        return result - 200;
    if (count)
        ++*count;
    if (job->m_remaining < 0) {
        if (count)
            *count = 0;
        return -10;
    }
    if (*rest)
        tmcTrace(&tmcTraceError, s_truncated, s_location, strlen(rest), rest);
    return 0;
}

int CTmcLocationDecoder::addAffectedLocation(TmcAffectedLocations *affected, int location, unsigned flags)
{
    int converted = 0;
    if (flags & 2)
        converted |= 1;
    if (flags & 4)
        converted |= 2;
    if (flags & 8)
        converted |= 4;
    if (flags & 16)
        converted |= 8;
    if (flags & 32)
        converted |= 16;
    if (flags & 1)
        converted |= 32;
    if (flags & 128)
        converted |= 64;
    if (flags & 64)
        converted |= 128;
    int result = -1;
    if (converted && affected->m_count < 32) {
        TmcAffectedLocation &entry = affected->m_entries[affected->m_count];
        entry.m_location = location;
        entry.m_flags = converted;
        tmcTrace(&tmcTraceDebug, s_affectedLocation, affected->m_messageId, affected->m_count++ + 1, location, converted);
        return 0;
    }
    return result;
}
