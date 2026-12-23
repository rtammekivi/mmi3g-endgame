/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: _ZN12CLimFunctionC2EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08f03f14 strcpy=0x08048cd0 sscanf=0x0804b4d8 _ZN15CLimSDSFreeListC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08efedd4 _ZTV15CLimSDSFreeList=0x0991c328 _ZN18CLimSDSPrepareListC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08efefb8 _ZTV18CLimSDSPrepareList=0x0991c3fc */
#pragma interface
#include "CLim.h"

extern "C" char *strcpy(char *target, const char *source);
extern "C" int sscanf(const char *text, const char *format, ...);

extern const char s_freePath[] __asm__("s_0991c36c");
extern const char s_freeSendError[] __asm__("s_0991c3a0");
extern const char s_number[] __asm__("s_0991c440");
extern const char s_sendError[] __asm__("s_0991c444");
extern const char s_empty[] __asm__("s_0991c484");
extern const char s_result[] __asm__("s_0991c488");
extern const char s_error[] __asm__("s_0991c4c4");
extern const char s_noList[] __asm__("s_0991c500");

struct SLimHandleResult {
    unsigned m_number;
    int m_type;
    int m_handle;
};

struct SLimHandleMessage {
    SLwtMessage m_header;
    int m_error;
    int m_handle;
};

struct SLimTextResult {
    unsigned m_number;
    int m_type;
    char m_text[256];
};

struct SLimTextMessage {
    SLwtMessage m_header;
    int m_error;
    char m_text[256];
};

class CLimSDSFreeList : public CLimFunction {
public:
    CLimSDSFreeList(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);
    int handleRequest(const SLimMostRequest *request, SLimJob *job) __asm__("FUN_08efee58");
    int handleLwtResult(SLimJob *job) __asm__("FUN_08efeee8");
};

class CLimSDSPrepareList : public CLimFunction {
public:
    CLimSDSPrepareList(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);
    int handleRequest(const SLimMostRequest *request, SLimJob *job) __asm__("FUN_08eff034");
    int handleLwtResult(SLimJob *job) __asm__("FUN_08eff1d8");
    int startList(const SLimMostRequest *request, SLimJob *job) __asm__("FUN_08eff2b0");
    int startNearList(const SLimMostRequest *request, SLimJob *job, const CISLitColumns *columns) __asm__("FUN_08eff380");
    void sendErrorMessage(unsigned number) __asm__("FUN_08eff414");
};

CLimSDSFreeList::CLimSDSFreeList(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher)
    : CLimFunction(results, writer, index, reader, searcher)
{
    m_24 &= ~2;
}

int CLimSDSFreeList::handleRequest(const SLimMostRequest *request, SLimJob *job)
{
    int result = 0;
    SLimLwtData *data = job->m_data;
    char *path = data->m_options.m_text;
    job->m_request->m_type = 4903;
    copyLitText(path, request->m_8, 256);
    navTrace(&limTrace, 3, s_freePath, path);
    data->m_kind = 14;
    if (!sendRequest(job)) {
        navTrace(&limTrace, 0, s_freeSendError);
        result = -1;
    }
    return result;
}

int CLimSDSFreeList::handleLwtResult(SLimJob *job)
{
    SLimHandleResult *result = (SLimHandleResult *)reserveResult(8);
    if (result) {
        result->m_number = job->m_filter.getNumber();
        result->m_type = 4904;
        result->m_handle = ((const SLimHandleMessage *)job->m_message)->m_handle;
        commitResult(8);
    }
    return result != 0;
}

CLimSDSPrepareList::CLimSDSPrepareList(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher)
    : CLimFunction(results, writer, index, reader, searcher)
{
}

int CLimSDSPrepareList::handleLwtResult(SLimJob *job)
{
    int isHandled = 1;
    const SLimTextMessage *message = (const SLimTextMessage *)job->m_message;
    if (!message->m_error) {
        SLimTextResult *result = (SLimTextResult *)reserveResult(sizeof(SLimTextResult));
        if (result) {
            result->m_number = job->m_filter.getNumber();
            result->m_type = 4902;
            copyLitText(result->m_text, message->m_text, 256);
            navTrace(&limTrace, 3, s_result, job->m_filter.getNumber(), message->m_text ? message->m_text : s_empty);
            commitResult(sizeof(SLimTextResult));
        } else {
            isHandled = 0;
        }
    } else {
        cancel(job->m_filter.getNumber());
    }
    return isHandled;
}

int CLimSDSPrepareList::startList(const SLimMostRequest *request, SLimJob *job)
{
    int result = -1;
    SLimSearch search;
    if (readFilter(job, &search) && search.m_isExact) {
        search.m_16 = 6;
        search.m_20 = 4900;
        copyLitText(search.m_text[1], request->m_8, 256);
        if (search.m_5252[0]) {
            if (m_searcher->startPhoneSearch(&search))
                result = 0;
        } else {
            copyLitText(job->m_text, request->m_8, 256);
            int isStarted;
            if (search.m_5252[1] != 4)
                isStarted = m_searcher->startGetTypeList(&search);
            else
                isStarted = m_searcher->startSearch(&search);
            result = isStarted ? 0 : -1;
        }
    }
    return result;
}

int CLimSDSPrepareList::startNearList(const SLimMostRequest *request, SLimJob *job, const CISLitColumns *columns)
{
    int result = -1;
    SLimSearch search;
    if (readNearFilter(job, &search, columns)) {
        search.m_16 = 6;
        search.m_20 = 4900;
        copyLitText(search.m_text[0], (const char *)&job->m_data->m_options.m_8, 256);
        copyLitText(search.m_text[1], request->m_8, 256);
        if (m_searcher->startPoiGeoIndexSearch(&search))
            result = 0;
    }
    return result;
}

void CLimSDSPrepareList::sendErrorMessage(unsigned number)
{
    SLimError *error = reserveResult(m_size);
    navTrace(&limTrace, 0, s_error, number);
    if (error) {
        error->m_number = number;
        error->m_state = -1;
        error->m_type = 4902;
        error->m_result = -1;
        strcpy(error->m_text, s_noList);
        commitResult(m_size);
    }
}

int CLimSDSPrepareList::handleRequest(const SLimMostRequest *request, SLimJob *job)
{
    int result = 0;
    SLimLwtData *data = job->m_data;
    job->m_request->m_type = 4900;
    copyLitText(data->m_path, request->m_8, sizeof(data->m_path));
    data->m_kind = 12;
    if (job->m_filter.getState() == 1) {
        if (job->m_hasName) {
            int isExact;
            if (job->m_isExact)
                isExact = 0;
            else
                isExact = 1;
            sortNames(job, isExact, 1);
        }
        data->m_kind = 13;
        if (job->m_isNear) {
            data->m_flags |= 4;
        } else if (job->m_isExact) {
            data->m_flags |= 2;
            switch (job->m_order) {
            case 2:
                data->m_flags |= 8;
                break;
            case 1:
                data->m_flags |= 0x108;
                break;
            case 3:
                data->m_flags |= 0x18;
                break;
            }
        } else if (job->m_isSorted) {
            data->m_flags |= 0x208;
        }
    }
    data->m_number = 0;
    if (job->m_filter.has(123)) {
        char text[8];
        job->m_filter.getText(123, text, sizeof(text));
        sscanf(text, s_number, &data->m_number);
    }
    if (job->m_filter.has(518)) {
        data->m_nameFlags |= 1;
        if (job->m_filter.has(519))
            data->m_nameFlags |= 2;
    }
    fillLwtData(job, data);
    if (!sendRequest(job)) {
        navTrace(&limTrace, 0, s_sendError);
        result = -1;
    }
    return result;
}
