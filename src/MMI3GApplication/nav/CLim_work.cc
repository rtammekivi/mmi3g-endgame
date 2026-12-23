/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: strcpy=0x08048cd0 */
#include "CLim.h"

extern "C" char *strcpy(char *target, const char *source);

struct SLimHeader {
    unsigned m_number;
    int m_type;
};

extern const int isRecording __asm__("d_09a5c128");
extern const char s_resultPanic[] __asm__("s_0991b070");
extern const char s_received[] __asm__("s_0991b0b0");
extern const char s_unknownJob[] __asm__("s_0991b0fc");
extern const char s_noJobData[] __asm__("s_0991b154");
extern const char s_noMessage[] __asm__("s_0991b18c");
extern const char s_cancelText[] __asm__("s_0991b320");
extern const char s_canceled[] __asm__("s_0991b34c");
extern const char s_notCanceled[] __asm__("s_0991b380");
extern const char s_noJob[] __asm__("s_0991b3c0");
extern const char s_readError[] __asm__("s_0991b3f8");
extern const char s_noRequest[] __asm__("s_0991ba8c");
extern const char s_losing[] __asm__("s_0991bacc");

void fixResult(SLimResult *result) __asm__("FUN_08efbb20");
int isMostType(int type) __asm__("FUN_08efba60");
unsigned convertDescription(SLimMostRequest *most, const SLimRequest *request) __asm__("FUN_08efbc18");

CLimFunction *CLim::getFunction(unsigned type)
{
    CLimFunction *result = 0;
    switch (type) {
    case 31:
    case 32:
    case 33:
        result = m_functions[2];
        break;
    case 34:
    case 35:
    case 36:
        result = m_functions[1];
        break;
    case 38:
    case 39:
    case 40:
        result = m_functions[3];
        break;
    case 42:
    case 43:
    case 44:
        result = m_functions[13];
        break;
    case 45:
    case 46:
    case 47:
        result = m_functions[4];
        break;
    case 48:
    case 49:
    case 50:
        result = m_functions[0];
        break;
    case 53:
    case 54:
    case 55:
        result = m_functions[11];
        break;
    case 128:
    case 129:
    case 130:
        result = m_functions[5];
        break;
    case 131:
    case 132:
        if (isRecording)
            result = m_functions[6];
        break;
    case 4900:
    case 4901:
    case 4902:
        result = m_functions[8];
        break;
    case 4903:
    case 4904:
        result = m_functions[9];
        break;
    case 4905:
    case 4906:
    case 4907:
        result = m_functions[7];
        break;
    case 4908:
    case 4909:
        result = m_functions[10];
        break;
    case 5550:
    case 5551:
    case 5552:
        result = m_functions[12];
        break;
    }
    return result;
}

int CLim::handleResult(SLimResult *result)
{
    if (result) {
        if (result->m_type == -1)
            fixResult(result);
        result->m_number &= 0xffffff;
        if (navQueue_write(m_resultQueue, result, getSize(result), 0, 0))
            navTrace(&limTrace, 0, s_resultPanic, result->m_type, result->m_number);
    }
    return 0;
}

int CLim::handleLwtMessage()
{
    int result = 0;
    if (navQueue_count(&m_resultRing)) {
        unsigned size;
        SLwtMessage *message = (SLwtMessage *)navQueue_peek(&m_resultRing, &size);
        if (message) {
            navTrace(&limTrace, 1, s_received, message, message->m_job, message->m_type);
            SLimJob *job = m_jobs.find(message->m_job);
            if (job) {
                job->m_messageSize = message->m_size;
                job->m_message = message;
                CLimFunction *function = getFunction(message->m_type);
                if (function)
                    function->handleMessage(job);
                else
                    navTrace(&limTrace, 0, s_unknownJob, job->m_filter.getNumber());
            } else {
                navTrace(&limTrace, 0, s_noJobData, message->m_job);
            }
        } else {
            navTrace(&limTrace, 0, s_noMessage);
        }
        navQueue_release(&m_resultRing);
        result = 1;
    }
    return result;
}

void CLim::cancelRequest(unsigned number, int type)
{
    SLimError *cancel = (SLimError *)navQueue_reserve(m_resultQueue, sizeof(SLimError));
    if (cancel) {
        cancel->m_number = number;
        cancel->m_state = -1;
        cancel->m_result = -1;
        cancel->m_type = type;
        strcpy(cancel->m_text, s_cancelText);
        navQueue_commit(m_resultQueue, sizeof(SLimError));
        navTrace(&limTrace, 1, s_canceled, number, type);
    } else {
        navTrace(&limTrace, 1, s_notCanceled, number, type);
    }
}

void CLim::emptyLwtRequestQueue(int isCanceling)
{
    while (navQueue_count(m_reader)) {
        unsigned size;
        SLwtRequest *request = (SLwtRequest *)navQueue_peek(m_reader, &size);
        if (request) {
            if (isCanceling) {
                SLimJob *job = m_jobs.find(request->m_job);
                if (job)
                    cancelRequest(job->m_filter.getNumber(), job->m_filter.getType());
                else
                    navTrace(&limTrace, 0, s_noJob, request->m_job);
            }
        } else {
            navTrace(&limTrace, 0, s_readError);
        }
        navQueue_release(m_reader);
    }
}

void CLim::emptyRequestQueue(int isCanceling)
{
    if (m_hasRequest) {
        m_hasRequest = 0;
        cancelRequest(m_mostRequest.m_number, m_mostRequest.m_type);
    }
    while (navQueue_count(m_requestQueue)) {
        if (isCanceling) {
            SLimHeader header;
            unsigned size;
            if (!navQueue_copy(m_requestQueue, &header, sizeof(header), &size))
                cancelRequest(header.m_number, header.m_type);
        }
        navQueue_release(m_requestQueue);
    }
}

int CLim::getRequest()
{
    int result = m_hasRequest;
    if (!m_isStarting) {
        if (!result && navQueue_count(m_requestQueue)) {
            SLimHeader header;
            unsigned size;
            if (!navQueue_copy(m_requestQueue, &header, sizeof(header), &size)) {
                int isRead;
                if (isMostType(header.m_type)) {
                    isRead = !navQueue_read(m_requestQueue, &m_mostRequest, sizeof(m_mostRequest), &size, 0, 0);
                    convertFromMost(&m_mostRequest);
                    m_isMost = 1;
                } else {
                    isRead = !navQueue_read(m_requestQueue, &m_request, sizeof(m_request), &size, 0, 0);
                    convertRequest(&m_request);
                    m_isMost = 0;
                }
                if (isRead) {
                    result = 1;
                    goto done;
                }
            }
            navTrace(&limTrace, 0, s_noRequest);
            result = 0;
        done:;
        }
    }
    return result;
}

void CLim::convertToMostStart()
{
    if (convertDescription(&m_mostRequest, &m_request) > 8) {
        CLimFunction *function = 0;
        SLimResult *result = 0;
        if (m_mostRequest.m_type == 129) {
            function = m_functions[5];
            result = (SLimResult *)m_request.m_8;
        }
        int isMissing = !function || !result;
        if (isMissing || !function->convert(&m_mostRequest, result))
            navTrace(&limTrace, 0, s_losing, m_mostRequest.m_type, m_mostRequest.m_number);
    }
}

static inline int isAccepted(CLimFunction *function, const CLimFilter *filter)
{
    return function && function->accepts(filter);
}
