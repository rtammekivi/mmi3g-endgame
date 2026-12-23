/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: _ZN12CLimFunctionC2EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08f03f14 _ZN16CLimDescriptionsC1Ev=0x0938bff4 _ZN16CLimDescriptionsD1Ev=0x0938c01c strcpy=0x08048cd0 _ZN20CLimSDSTranslateListC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08efe2d0 _ZTV20CLimSDSTranslateList=0x0991c038 _ZN18CLimSDSGetListInfoC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08efe784 _ZTV18CLimSDSGetListInfo=0x0991c18c _ZN32CLimLocationDescriptionTransformC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08efc014 _ZTV32CLimLocationDescriptionTransform=0x0991bbec */
#pragma interface
#include "CLim.h"

extern "C" char *strcpy(char *target, const char *source);

struct SLimSdsList {
    int m_amount;
    int m_4;
    char m_data[896];
};

struct SLimSdsResult {
    unsigned m_number;
    int m_type;
    SLimSdsList m_list;
};

struct SLimSdsMessage {
    SLwtMessage m_header;
    int m_8;
    unsigned short m_amount;
    char m_text[2];
};

struct SLimSdsRequest {
    SLimLwtRequest m_header;
    char m_names[3][256];
    unsigned short m_amount;
    char m_texts[1026];
};

struct SLimTransformRequest {
    SLimLwtRequest m_header;
    int m_16[68];
};

extern const char s_sendError[] __asm__("s_0991c07c");
extern const char s_translateInit[] __asm__("s_0991c0dc");
extern const char s_translateResult[] __asm__("s_0991c110");
extern const char s_translateError[] __asm__("s_0991c144");
extern const char s_infoError[] __asm__("s_0991c214");
extern const char s_noInfo[] __asm__("s_0991c250");
extern const char s_infoInit[] __asm__("s_0991c26c");
extern const char s_entry[] __asm__("s_0991c29c");
extern const char s_infoResult[] __asm__("s_0991c2ac");
extern const char s_infoNoResult[] __asm__("s_0991c2e0");
extern const char s_noTransform[] __asm__("s_0991bcdc");
extern const char s_transformError[] __asm__("s_0991bd0c");

int copyLitText(char *target, const char *source, int size) __asm__("FUN_08cd01ec");
void initTransform(SLimTransformRequest *request) __asm__("FUN_08efbf94");

class CLimSDSTranslateList : public CLimFunction {
public:
    CLimSDSTranslateList(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);
    int send(const SLimMostRequest *request, SLimJob *job) __asm__("FUN_08efe398");
    void sendResult() __asm__("FUN_08efe4e8");
    int initResult(unsigned number) __asm__("FUN_08efe588");
    int handleLwtResult(SLimJob *job) __asm__("FUN_08efe618");
    int createRequest(SLimJob *job) __asm__("FUN_08efe730");

private:
    SLimSdsRequest *m_request;
    CLimDescriptions m_builder;
    SLimSdsList *m_result;
    int m_listSize;
};

class CLimSDSGetListInfo : public CLimFunction {
public:
    CLimSDSGetListInfo(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);
    int startList(const SLimMostRequest *request, const CLimFilter *filter) __asm__("FUN_08efe9b4");
    int startNearList(const SLimMostRequest *request, const CLimFilter *filter) __asm__("FUN_08efea84");
    int readFilter(const CLimFilter *filter, SLimSearch *search) __asm__("FUN_08f04848");
    int readNearFilter(const CLimFilter *filter, SLimSearch *search) __asm__("FUN_08f04a70");
    void sendErrorMessage(unsigned number) __asm__("FUN_08efeb14");
    int initResult(unsigned number) __asm__("FUN_08efeb94");
    void sendResult() __asm__("FUN_08efec20");
    int handleLwtResult(SLimJob *job) __asm__("FUN_08efecbc");

private:
    CLimDescriptions m_builder;
    SLimSdsList *m_result;
    int m_listSize;
};

class CLimLocationDescriptionTransform : public CLimFunction {
public:
    CLimLocationDescriptionTransform(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);
    void sendErrorMessage(unsigned number) __asm__("FUN_08efc2c0");
    int createRequest(SLimJob *job) __asm__("FUN_08efc354");

private:
    SLimTransformRequest *m_request;
    int m_36;
    int m_40;
};

CLimLocationDescriptionTransform::CLimLocationDescriptionTransform(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader,
    CLimPoiSearcher *searcher)
    : CLimFunction(results, writer, index, reader, searcher), m_request(0), m_36(0), m_40(1104)
{
    m_24 = 0;
}

void CLimLocationDescriptionTransform::sendErrorMessage(unsigned number)
{
    SLimError *error = reserveResult(m_size);
    if (error) {
        error->m_number = number;
        error->m_state = -1;
        error->m_type = 44;
        error->m_result = -1;
        strcpy(error->m_text, s_noTransform);
        commitResult(m_size);
        navTrace(&limTrace, 0, s_transformError, number);
    }
}

int CLimLocationDescriptionTransform::createRequest(SLimJob *job)
{
    SLimTransformRequest *request = (SLimTransformRequest *)navQueue_reserve(m_writer, sizeof(SLimTransformRequest));
    m_request = request;
    if (request) {
        job->m_request = &request->m_header;
        job->m_requestSize = sizeof(SLimTransformRequest);
        request->m_header.m_kind = 5;
        if (m_request)
            initTransform(m_request);
        job->m_request->m_type = 42;
    }
    return job->m_request != 0;
}

CLimSDSTranslateList::CLimSDSTranslateList(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher)
    : CLimFunction(results, writer, index, reader, searcher)
{
    m_listSize = 912;
    m_24 = 1;
    m_result = 0;
    m_request = 0;
}

int CLimSDSTranslateList::send(const SLimMostRequest *request, SLimJob *job)
{
    int result = 0;
    short space = 1024;
    unsigned short amount = 0;
    job->m_request->m_type = 4908;
    CLimDescriptions descriptions;
    if (m_request) {
        char *target = m_request->m_texts;
        descriptions.set(request->m_8);
        const char *text = descriptions.next();
        while (text) {
            if (!space)
                break;
            while (space && *text) {
                *target = *text;
                space--;
                text++;
                target++;
            }
            if (!space)
                break;
            amount++;
            *target = 0;
            space--;
            target++;
            text = descriptions.next();
        }
        m_request->m_amount = amount;
        copyLitText(m_request->m_names[0], (const char *)request + 912, 256);
        copyLitText(m_request->m_names[1], (const char *)request + 1040, 256);
        copyLitText(m_request->m_names[2], (const char *)request + 1168, 256);
        job->m_requestSize = target - (char *)job->m_request;
        if (!sendRequest(job)) {
            navTrace(&limTrace, 0, s_sendError);
            result = -1;
        }
    } else {
        result = -1;
    }
    return result;
}

int CLimSDSTranslateList::initResult(unsigned number)
{
    SLimSdsResult *result = (SLimSdsResult *)reserveResult(m_listSize);
    if (result) {
        m_result = &result->m_list;
        m_result->m_4 = 0;
        m_result->m_amount = 0;
        m_builder.init(m_result->m_data, sizeof(m_result->m_data));
        result->m_number = number;
        result->m_type = 4909;
    } else {
        m_result = 0;
    }
    navTrace(&limTrace, 3, s_translateInit, number, result ? 'D' : 'F');
    return result != 0;
}

int CLimSDSTranslateList::handleLwtResult(SLimJob *job)
{
    int isHandled = 0;
    navTrace(&limTrace, 3, s_translateResult, job->m_id.getNumber());
    if (initResult(job->m_id.getNumber())) {
        SLimSdsMessage *message = (SLimSdsMessage *)job->m_message;
        const char *text = message->m_text;
        const unsigned short *amount = &message->m_amount;
        for (unsigned short i = 0; i < *amount; i++) {
            unsigned short space;
            unsigned short length = 0;
            char *target = m_builder.reserve(&space);
            if (!space)
                break;
            while (space && *text) {
                *target = *text;
                text++;
                space--;
                target++;
                length++;
            }
            if (!space)
                break;
            if (!m_builder.commit(length, 0, 0))
                break;
            text++;
        }
        sendResult();
        isHandled = 1;
    } else {
        navTrace(&limTrace, 0, s_translateError);
        cancel(job->m_id.getNumber());
    }
    return isHandled;
}

int CLimSDSTranslateList::createRequest(SLimJob *job)
{
    SLimSdsRequest *request = (SLimSdsRequest *)navQueue_reserve(m_writer, sizeof(SLimSdsRequest));
    m_request = request;
    if (request) {
        job->m_request = &request->m_header;
        job->m_requestSize = sizeof(SLimSdsRequest);
        request->m_header.m_kind = 3;
        m_request->m_amount = 0;
    }
    return job->m_request != 0;
}

CLimSDSGetListInfo::CLimSDSGetListInfo(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher)
    : CLimFunction(results, writer, index, reader, searcher)
{
    m_listSize = 912;
    m_result = 0;
}

int CLimSDSGetListInfo::startList(const SLimMostRequest *request, const CLimFilter *filter)
{
    int result = -1;
    SLimSearch search;
    if (readFilter(filter, &search) && search.m_isExact) {
        search.m_16 = 5;
        search.m_20 = 4905;
        copyLitText(search.m_text[0], request->m_8, 256);
        copyLitText(search.m_text[1], request->m_8 + 256, 256);
        if (search.m_5252[0]) {
            if (m_searcher->startPhoneSearch(&search))
                result = 0;
        } else {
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

int CLimSDSGetListInfo::startNearList(const SLimMostRequest *request, const CLimFilter *filter)
{
    int result = -1;
    SLimSearch search;
    if (readNearFilter(filter, &search)) {
        search.m_16 = 5;
        search.m_20 = 4905;
        copyLitText(search.m_text[0], request->m_8, 256);
        copyLitText(search.m_text[1], request->m_8 + 256, 256);
        if (m_searcher->startPoiGeoIndexSearch(&search))
            result = 0;
    }
    return result;
}

void CLimSDSGetListInfo::sendErrorMessage(unsigned number)
{
    SLimError *error = reserveResult(m_size);
    navTrace(&limTrace, 0, s_infoError, number);
    if (error) {
        error->m_number = number;
        error->m_state = -1;
        error->m_type = 4907;
        error->m_result = -1;
        strcpy(error->m_text, s_noInfo);
        commitResult(m_size);
    }
}

int CLimSDSGetListInfo::initResult(unsigned number)
{
    SLimSdsResult *result = (SLimSdsResult *)reserveResult(m_listSize);
    if (result) {
        m_result = &result->m_list;
        m_result->m_4 = 0;
        m_result->m_amount = 0;
        m_builder.init(m_result->m_data, sizeof(m_result->m_data));
        result->m_number = number;
        result->m_type = 4907;
    } else {
        m_result = 0;
    }
    navTrace(&limTrace, 3, s_infoInit, number, result ? 'D' : 'F');
    return result != 0;
}

void CLimSDSGetListInfo::sendResult()
{
    SLimSdsList *list = m_result;
    if (list) {
        list->m_amount = m_builder.getAmount();
        CLimDescriptions descriptions;
        descriptions.set(m_result);
        const char *entry;
        while ((entry = descriptions.nextEntry()))
            navTrace(&limTrace, 3, s_entry, *(const unsigned char *)(entry + 4), *(const unsigned short *)(entry + 6), entry + 12);
        commitResult(m_listSize);
        m_result = 0;
    }
}

int CLimSDSGetListInfo::handleLwtResult(SLimJob *job)
{
    int isHandled = 0;
    navTrace(&limTrace, 3, s_infoResult, job->m_id.getNumber());
    if (initResult(job->m_id.getNumber())) {
        SLimSdsMessage *message = (SLimSdsMessage *)job->m_message;
        const char *text = message->m_text;
        const unsigned short *amount = &message->m_amount;
        for (unsigned short i = 0; i < *amount; i++) {
            unsigned short space;
            unsigned short length = 0;
            char *target = m_builder.reserve(&space);
            if (!space)
                break;
            while (space && *text) {
                *target = *text;
                text++;
                space--;
                target++;
                length++;
            }
            if (!space)
                break;
            if (!m_builder.commit(length, 0, 0))
                break;
            text++;
        }
        sendResult();
        isHandled = 1;
    } else {
        navTrace(&limTrace, 0, s_infoNoResult);
        cancel(job->m_id.getNumber());
    }
    return isHandled;
}
