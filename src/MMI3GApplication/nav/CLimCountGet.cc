/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: _ZN12CLimFunctionC2EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08f03f14 strcpy=0x08048cd0 _ZN12CLimSpellGetC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08f02ae0 _ZTV12CLimSpellGet=0x0991d0a4 _ZN12CLimCountGetC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08f02f38 _ZTV12CLimCountGet=0x0991d264 */
#pragma interface
#include "CLim.h"

extern "C" char *strcpy(char *target, const char *source);

extern const char s_noChars[] __asm__("s_0991d204");
extern const char s_spellErrorSent[] __asm__("s_0991d224");
extern const char s_sendError[] __asm__("s_0991d2a8");
extern const char s_result[] __asm__("s_0991d2e4");
extern const char s_noResult[] __asm__("s_0991d31c");
extern const char s_noCount[] __asm__("s_0991d350");
extern const char s_countErrorSent[] __asm__("s_0991d368");

struct SLimCountRequest {
    unsigned m_number;
    int m_type;
    unsigned m_limit;
};

struct SLimCountResult {
    unsigned m_number;
    int m_type;
    unsigned m_amount;
    int m_hasMore;
};

struct SLimCountMessage {
    SLwtMessage m_header;
    int m_error;
    int m_12[2];
    unsigned m_amount;
};

class CLimSpellGet : public CLimFunction {
public:
    CLimSpellGet(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);
    int start(const SLimMostRequest *request, SLimJob *job) __asm__("FUN_08f02de0");
    int startNear(const SLimMostRequest *request, SLimJob *job) __asm__("FUN_08f02e64");
    void sendErrorMessage(unsigned number) __asm__("FUN_08f02ec4");

private:
    int m_listSize;
};

class CLimCountGet : public CLimFunction {
public:
    CLimCountGet(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);
    int handleRequest(const SLimCountRequest *request, SLimJob *job) __asm__("FUN_08f02fc0");
    int sendResult(unsigned number) __asm__("FUN_08f03070");
    int handleLwtResult(SLimJob *job) __asm__("FUN_08f03100");
    int start(const SLimCountRequest *request, SLimJob *job) __asm__("FUN_08f0314c");
    int startNear(const SLimCountRequest *request, SLimJob *job) __asm__("FUN_08f03214");
    void sendErrorMessage(unsigned number) __asm__("FUN_08f03280");

private:
    unsigned m_amount;
    int m_hasMore;
    int m_resultSize;
};

CLimSpellGet::CLimSpellGet(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher)
    : CLimFunction(results, writer, index, reader, searcher), m_listSize(652)
{
}

int CLimSpellGet::start(const SLimMostRequest *request, SLimJob *job)
{
    int result = -1;
    SLimSearch search;
    if (readFilter(job, &search) && (!search.m_isExact || !search.m_5252[0])) {
        search.m_16 = 1;
        search.m_20 = 38;
        int isStarted;
        if (search.m_isExact && search.m_5252[1] != 4)
            isStarted = m_searcher->startGetTypeList(&search);
        else
            isStarted = m_searcher->startSearch(&search);
        result = isStarted ? 0 : -1;
    }
    return result;
}

int CLimSpellGet::startNear(const SLimMostRequest *request, SLimJob *job)
{
    int result = -1;
    SLimSearch search;
    if (!job->m_isNear && readNearFilter(job, &search)) {
        search.m_16 = 1;
        search.m_20 = 38;
        if (m_searcher->startPoiGeoIndexSearch(&search))
            result = 0;
    }
    return result;
}

void CLimSpellGet::sendErrorMessage(unsigned number)
{
    SLimError *error = reserveResult(m_size);
    if (error) {
        error->m_number = number;
        error->m_state = -1;
        error->m_type = 41;
        error->m_result = -1;
        strcpy(error->m_text, s_noChars);
        commitResult(m_size);
        navTrace(&limTrace, 0, s_spellErrorSent, number);
    }
}

CLimCountGet::CLimCountGet(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher)
    : CLimFunction(results, writer, index, reader, searcher)
{
    m_resultSize = sizeof(SLimCountResult);
    m_amount = 0;
    m_hasMore = 0;
}

int CLimCountGet::handleRequest(const SLimCountRequest *request, SLimJob *job)
{
    int result = 0;
    SLimLwtData *data = job->m_data;
    job->m_values[0] = request->m_limit;
    job->m_request->m_type = 34;
    data->m_kind = job->m_filter.getState() == 1 && job->m_isExact ? 28 : 7;
    if (job->m_hasName)
        sortNames(job, job->m_isExact == 0, 1);
    fillLwtData(job, data);
    if (!sendRequest(job)) {
        navTrace(&limTrace, 0, s_sendError);
        result = -1;
    }
    return result;
}

int CLimCountGet::sendResult(unsigned number)
{
    SLimCountResult *result = (SLimCountResult *)reserveResult(m_resultSize);
    if (result) {
        navTrace(&limTrace, 3, s_result, number, m_amount, m_hasMore ? 'j' : 'n');
        result->m_number = number;
        result->m_type = 36;
        result->m_hasMore = m_hasMore;
        result->m_amount = m_amount;
        commitResult(m_resultSize);
    } else {
        navTrace(&limTrace, 0, s_noResult);
    }
    return result != 0;
}

int CLimCountGet::handleLwtResult(SLimJob *job)
{
    m_amount = ((const SLimCountMessage *)job->m_message)->m_amount;
    if (m_amount > (unsigned)job->m_values[0]) {
        m_amount = job->m_values[0];
        m_hasMore = 1;
    } else {
        m_hasMore = 0;
    }
    return sendResult(job->m_filter.getNumber());
}

int CLimCountGet::start(const SLimCountRequest *request, SLimJob *job)
{
    int result = -1;
    SLimSearch search;
    job->m_values[0] = request->m_limit;
    if (readFilter(job, &search)) {
        search.m_16 = 2;
        search.m_20 = 34;
        job->m_values[0] = request->m_limit;
        if (search.m_isExact && search.m_5252[0]) {
            m_hasMore = 0;
            if ((unsigned)search.m_5252[1] <= 3)
                m_amount = 1;
            else
                m_amount = 0;
            sendResult(request->m_number);
            result = 0;
        } else {
            int isStarted;
            if (search.m_isExact && search.m_5252[1] != 4)
                isStarted = m_searcher->startGetTypeList(&search);
            else
                isStarted = m_searcher->startSearch(&search);
            result = isStarted ? 0 : -1;
        }
    }
    return result;
}

int CLimCountGet::startNear(const SLimCountRequest *request, SLimJob *job)
{
    int result = -1;
    SLimSearch search;
    if (readNearFilter(job, &search)) {
        search.m_16 = 2;
        search.m_20 = 34;
        job->m_values[0] = request->m_limit;
        if (m_searcher->startPoiGeoIndexSearch(&search))
            result = 0;
    }
    return result;
}

void CLimCountGet::sendErrorMessage(unsigned number)
{
    SLimError *error = reserveResult(m_size);
    if (error) {
        error->m_number = number;
        error->m_state = -1;
        error->m_type = 36;
        error->m_result = -1;
        strcpy(error->m_text, s_noCount);
        commitResult(m_size);
        navTrace(&limTrace, 0, s_countErrorSent, number);
    }
}
