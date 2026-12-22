/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 strcpy=0x08048cd0 */
#include "tmcJobs.h"

extern const char s_storingFailed[] __asm__("s_0942e9dc");
extern const char s_sent[] __asm__("s_0942e9fc");
extern const char s_unknown[] __asm__("s_0942e9d8");
extern const char s_error[] __asm__("s_0942ea58");
extern const char s_transmit[] __asm__("s_0942ea88");

int portWrite(int port, const TmcJob *job, unsigned size) __asm__("FUN_081fc020");
int openSendPort() __asm__("FUN_081fc170");
TmcPort *openReceivePort() __asm__("FUN_081fc15c");
int portValid(int port) __asm__("FUN_081fb76e");
int receiveCallback(int result, int code) __asm__("FUN_0825f320");
bool openJobQueue(TmcJobQueue *queue) __asm__("FUN_0825f0ac");

int sendJob(TmcJobQueue *queue, const void *data, unsigned size, int verbose)
{
    const TmcJob *job = (const TmcJob *)data;
    if (!job)
        return -4;
    unsigned length = queue->m_overhead + size <= sizeof(TmcValueJob) ? queue->m_overhead + size : size;
    int result = portWrite(queue->m_send, job, length);
    if (result < 0)
        tmcTrace(&tmcTraceInfo, s_storingFailed, jobName(job->m_type));
    else if (verbose)
        tmcTrace(&tmcTraceDebug, s_sent, jobName(job->m_type));
    return result;
}

bool openJobQueue(TmcJobQueue *queue)
{
    TmcValueJob job;
    queue->m_send = openSendPort();
    queue->m_receive = openReceivePort();
    if (!queue->m_send || !portValid(queue->m_send))
        return false;
    if (!queue->m_receive || !portValid((int)queue->m_receive))
        return false;
    if (queue->m_receive)
        queue->m_receive->m_send = receiveCallback;
    memset(&job, 0, sizeof(job));
    job.m_request = 0;
    job.m_type = 0x1482;
    return sendJob(queue, &job, 0, 1) == 0;
}

void sendError(TmcJobQueue *queue, int request, int type, int error, const char *format, ...)
{
    TmcErrorJob job;
    memset(&job, 0, sizeof(job));
    job.m_request = request;
    job.m_type = TMC_JOB_ERROR;
    job.m_failedType = type;
    job.m_error = error;
    if (!format) {
        strcpy(job.m_text, s_unknown);
    } else {
        __builtin_va_list arguments;
        __builtin_stdarg_start(arguments, format);
        tmcFormatArguments(job.m_text, sizeof(job.m_text), format, arguments);
        __builtin_va_end(arguments);
    }
    tmcTrace(&tmcTraceError, s_error, error, request, type, jobName(type), job.m_text);
    if (queue->m_send) {
        tmcTrace(&tmcTraceInfo, s_transmit, job.m_type, jobName(job.m_type));
        sendJob(queue, &job, 264, 1);
    }
}
