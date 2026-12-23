/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: _ZN12CLimFunctionC2EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08f03f14 memset=0x0804b7cc strcpy=0x08048cd0 _ZN20CLimTryBestMatchPlusC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08eff4c4 _ZTV20CLimTryBestMatchPlus=0x0991c51c _ZN16CLimTryBestMatchC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08effba8 _ZTV16CLimTryBestMatch=0x0991c818 */
#pragma interface
#include "CLim.h"

extern "C" void *memset(void *target, int value, unsigned size);
extern "C" char *strcpy(char *target, const char *source);

extern const char s_request[] __asm__("s_0991c560");
extern const char s_sendError[] __asm__("s_0991c588");
extern const char s_noMatch[] __asm__("s_0991c5e8");
extern const char s_errorSent[] __asm__("s_0991c608");
extern const char s_matchSendError[] __asm__("s_0991c85c");
extern const char s_noBestMatch[] __asm__("s_0991c89c");
extern const char s_init[] __asm__("s_0991c8bc");

struct SLimMatchRequest {
    unsigned m_number;
    int m_type;
    int m_handle;
    int m_first;
    int m_amount;
    unsigned m_flags;
    int m_24;
    int m_28;
};

struct SLimMatchList {
    int m_handle;
    int m_first;
    int m_last;
    int m_amount;
    char m_options;
    char m_17[15];
};

struct SLimMatchResult {
    unsigned m_number;
    int m_type;
    SLimMatchList m_list;
};

class CLimTryBestMatchPlus : public CLimFunction {
public:
    CLimTryBestMatchPlus(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);
    int handleRequest(const SLimMatchRequest *request, SLimJob *job) __asm__("FUN_08eff540");
    int initResult(unsigned number, int size) __asm__("FUN_08eff634");
    void sendErrorMessage(unsigned number) __asm__("FUN_08eff6d0");

private:
    int m_listSize;
    SLimMatchList *m_result;
};

class CLimTryBestMatch : public CLimFunction {
public:
    CLimTryBestMatch(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);
    int handleRequest(const SLimMatchRequest *request, SLimJob *job) __asm__("FUN_08effc2c");
    void sendErrorMessage(unsigned number) __asm__("FUN_08effd04");
    char *initResult(unsigned number) __asm__("FUN_08effd60");
    int accepts(CLimFilter *filter) __asm__("FUN_08effdd4");

private:
    int m_listSize;
};

CLimTryBestMatchPlus::CLimTryBestMatchPlus(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher)
    : CLimFunction(results, writer, index, reader, searcher)
{
}

int CLimTryBestMatchPlus::initResult(unsigned number, int size)
{
    size += 35;
    SLimMatchResult *result = (SLimMatchResult *)reserveResult(size);
    if (result) {
        m_result = &result->m_list;
        m_result->m_last = 0;
        m_result->m_first = 0;
        m_result->m_handle = 0;
        m_result->m_options = 0;
        m_result->m_amount = 0;
        result->m_number = number;
        result->m_type = 5552;
        m_listSize = size;
    } else {
        m_result = 0;
    }
    return 1;
}

void CLimTryBestMatchPlus::sendErrorMessage(unsigned number)
{
    SLimError *error = reserveResult(m_size);
    if (error) {
        error->m_number = number;
        error->m_state = -1;
        error->m_type = 5552;
        error->m_result = -1;
        strcpy(error->m_text, s_noMatch);
        commitResult(m_size);
        navTrace(&limTrace, 0, s_errorSent, number);
    }
}

CLimTryBestMatch::CLimTryBestMatch(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher)
    : CLimFunction(results, writer, index, reader, searcher), m_listSize(1104)
{
}

int CLimTryBestMatch::handleRequest(const SLimMatchRequest *request, SLimJob *job)
{
    SLimLwtData *data = job->m_data;
    int result = -1;
    if (data && !job->m_filter.isList()) {
        job->m_request->m_type = 53;
        if (job->m_filter.has(0x5000)) {
            data->m_kind = 11;
            data->m_options.m_0 = 1;
            data->m_options.m_4 = 0;
            data->m_options.m_8 = 0;
            data->m_options.m_16 = 1;
            data->m_options.m_20 = 0;
            data->m_options.m_36 = 1;
            data->m_options.m_28 = 0;
            data->m_options.m_32 = 0;
            data->m_options.m_24 = 0;
        } else {
            data->m_kind = 10;
        }
        if (!sendRequest(job)) {
            navTrace(&limTrace, 0, s_matchSendError);
            result = -1;
        } else {
            result = 0;
        }
    }
    return result;
}

void CLimTryBestMatch::sendErrorMessage(unsigned number)
{
    SLimError *error = reserveResult(m_size);
    if (error) {
        error->m_number = number;
        error->m_state = -1;
        error->m_type = 55;
        error->m_result = -1;
        strcpy(error->m_text, s_noBestMatch);
        commitResult(m_size);
    }
}

char *CLimTryBestMatch::initResult(unsigned number)
{
    char *data = 0;
    SLimResult *result = (SLimResult *)reserveResult(m_listSize);
    if (result) {
        memset(result, 0, sizeof(SLimResult));
        data = result->m_8;
        result->m_number = number;
        result->m_type = 55;
    }
    navTrace(&limTrace, 3, s_init, number, result ? 'D' : 'F');
    return data;
}

int CLimTryBestMatch::accepts(CLimFilter *filter)
{
    int hasOther = 0;
    int isPlus = 0;
    int kind;
    filter->rewind();
    while (filter->next(&kind, 0, 0)) {
        switch (kind) {
        case 1:
        case 2:
        case 3:
        case 5:
        case 6:
        case 8:
        case 257:
            break;
        case 0x5000:
            isPlus = 1;
            break;
        default:
            hasOther = 1;
            break;
        }
    }
    int result = !hasOther;
    if (!isPlus)
        result = CLimFunction::accepts(filter);
    return result;
}
