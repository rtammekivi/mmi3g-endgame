/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: _ZN12CLimFunctionC2EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08f03f14 _ZN16CLimDescriptionsC1Ev=0x0938bff4 _ZN16CLimDescriptionsD1Ev=0x0938c01c strcpy=0x08048cd0 sscanf=0x0804b4d8 _ZN12CLimIteratorD1Ev=0x0820ed16 _ZN12CRequestTextC1Ev=0x0821116c _ZN14CRequestNumberC1Ev=0x08e9f870 _ZN16CRequestPositionC1Ev=0x0820ec38 _ZN20CLimSDSTranslateListC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08efe2d0 _ZTV20CLimSDSTranslateList=0x0991c038 _ZN18CLimSDSGetListInfoC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08efe784 _ZTV18CLimSDSGetListInfo=0x0991c18c _ZN32CLimLocationDescriptionTransformC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08efc014 _ZTV32CLimLocationDescriptionTransform=0x0991bbec */
#pragma interface
#include "CLim.h"
#include "../isdb/CISLitColumns.h"

extern "C" char *strcpy(char *target, const char *source);
extern "C" int sscanf(const char *text, const char *format, ...);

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
    int m_language;
    int m_region;
    int m_x;
    int m_y;
    int m_32[4];
    char m_name[120];
    char m_street[120];
};

struct SLimSdsInfoRequest {
    unsigned m_number;
    int m_type;
    char m_path[256];
    char m_name[256];
};

struct SLimTransformMessage {
    SLwtMessage m_header;
    int m_error;
    CISLitColumns m_columns;
};

struct SLimTransformResult {
    unsigned m_number;
    int m_type;
    SLimEntry m_entries[8];
    int m_1096;
    int m_1100;
};

struct STmcPosition {
    int m_x;
    int m_y;
    int m_8;
};

class CLimText {
public:
    virtual const char *getText() const;
};

class CRequestText {
public:
    CRequestText();
    const CLimText *getContent() const __asm__("FUN_0820ed3a");

private:
    int m_0[66];
};

class CRequestNumber {
public:
    CRequestNumber();
    const int *getNumber() const __asm__("FUN_08e9eab8");

private:
    int m_number;
};

class CRequestPosition {
public:
    CRequestPosition();
    const SLimPosition *getPoint() const __asm__("FUN_0820e334");

private:
    SLimPosition m_point;
};

class CRequestItem {
public:
    int getKind(int *kind) const __asm__("FUN_08e9f1c4");
    int read(CRequestText *text) const __asm__("FUN_08e9fd60");
    int read(CRequestNumber *number) const __asm__("FUN_08e9ff34");
    int read(CRequestPosition *position) const __asm__("FUN_08ea0100");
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

extern const char s_transformRequestError[] __asm__("s_0991bda8");
extern const char s_transformSendError[] __asm__("s_0991bd64");
extern const char s_region[] __asm__("s_0991bd60");
extern const char s_position[] __asm__("s_0991bc78");
extern const char s_area[] __asm__("s_0991bc80");
extern const char s_transformResult[] __asm__("s_0991bc30");
extern const char s_transformEntry[] __asm__("s_0991bc6c");
extern const char s_transformNoResult[] __asm__("s_0991bc90");
extern const char s_infoSendError[] __asm__("s_0991c1d4");
extern const char s_filterValue[] __asm__("s_0991c1d0");

int guidanceLanguage() __asm__("FUN_08edb268");
int printText(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");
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
    SLimList *m_result;
    int m_listSize;
};

class CLimSDSGetListInfo : public CLimFunction {
public:
    CLimSDSGetListInfo(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);
    int handleRequest(const SLimSdsInfoRequest *request, SLimJob *job) __asm__("FUN_08efe83c");
    int startList(const SLimMostRequest *request, const SLimJob *job) __asm__("FUN_08efe9b4");
    int startNearList(const SLimMostRequest *request, const SLimJob *job, const CISLitColumns *columns) __asm__("FUN_08efea84");
    void sendErrorMessage(unsigned number) __asm__("FUN_08efeb14");
    int initResult(unsigned number) __asm__("FUN_08efeb94");
    void sendResult() __asm__("FUN_08efec20");
    int handleLwtResult(SLimJob *job) __asm__("FUN_08efecbc");

private:
    CLimDescriptions m_builder;
    SLimList *m_result;
    int m_listSize;
};

class CLimLocationDescriptionTransform : public CLimFunction {
public:
    CLimLocationDescriptionTransform(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);
    int handleLwtResult(SLimJob *job) __asm__("FUN_08efc0ac");
    void sendErrorMessage(unsigned number) __asm__("FUN_08efc2c0");
    int handleRequest(const SLimMostRequest *request, SLimJob *job) __asm__("FUN_08efc404");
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
    SLimListResult *result = (SLimListResult *)reserveResult(m_listSize);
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
    navTrace(&limTrace, 3, s_translateResult, job->m_filter.getNumber());
    if (initResult(job->m_filter.getNumber())) {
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
        cancel(job->m_filter.getNumber());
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

int CLimSDSGetListInfo::startList(const SLimMostRequest *request, const SLimJob *job)
{
    int result = -1;
    SLimSearch search;
    if (readFilter(job, &search) && search.m_isExact) {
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

int CLimSDSGetListInfo::startNearList(const SLimMostRequest *request, const SLimJob *job, const CISLitColumns *columns)
{
    int result = -1;
    SLimSearch search;
    if (readNearFilter(job, &search, columns)) {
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
    SLimListResult *result = (SLimListResult *)reserveResult(m_listSize);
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
    SLimList *list = m_result;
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
    navTrace(&limTrace, 3, s_infoResult, job->m_filter.getNumber());
    if (initResult(job->m_filter.getNumber())) {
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
        cancel(job->m_filter.getNumber());
    }
    return isHandled;
}

int CLimSDSGetListInfo::handleRequest(const SLimSdsInfoRequest *request, SLimJob *job)
{
    int result = 0;
    SLimLwtData *data = job->m_data;
    job->m_request->m_type = 4905;
    data->m_kind = 15;
    copyLitText(data->m_options.m_text, request->m_path, 256);
    copyLitText(data->m_path, request->m_name, sizeof(data->m_path));
    if (job->m_filter.getState() == 1) {
        if (job->m_hasName) {
            int isExact;
            if (job->m_isExact)
                isExact = 0;
            else
                isExact = 1;
            sortNames(job, isExact, 1);
        }
        data->m_kind = 16;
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
        }
    }
    data->m_number = 0;
    if (job->m_filter.has(123)) {
        char text[8];
        job->m_filter.getText(123, text, sizeof(text));
        sscanf(text, s_filterValue, &data->m_number);
    }
    fillLwtData(job, data);
    if (!sendRequest(job)) {
        navTrace(&limTrace, 0, s_infoSendError);
        result = -1;
    }
    return result;
}

int CLimLocationDescriptionTransform::handleLwtResult(SLimJob *job)
{
    if (((const SLimTransformMessage *)job->m_message)->m_columns.m_type == 34) {
        SLimTransformResult *result = (SLimTransformResult *)reserveResult(m_40);
        navTrace(&limTrace, 3, s_transformResult, job->m_filter.getNumber());
        if (result) {
            result->m_number = job->m_filter.getNumber();
            result->m_type = 44;
            SLimEntry *entry = result->m_entries;
            result->m_1096 = 0;
            result->m_1100 = 0;
            const CISLitColumns *columns = &((const SLimTransformMessage *)job->m_message)->m_columns;
            unsigned short amount = 0;
            for (unsigned short i = 0; (i < 34 && amount < 8) != 0; i++) {
                int column = i;
                const char *text = columns->m_columns[column].m_text;
                if (*text) {
                    entry->m_kind = getKind(i);
                    if (entry->m_kind) {
                        entry->m_value = 0;
                        copyLitText(entry->m_text, text, sizeof(entry->m_text));
                        navTrace(&limTrace, 3, s_transformEntry, entry->m_kind, entry->m_text);
                        amount++;
                        entry++;
                    }
                }
            }
            entry->m_kind = 124;
            entry->m_value = 0;
            printText(entry->m_text, sizeof(entry->m_text), s_position, columns->m_areas[2].m_position.m_x, columns->m_areas[2].m_position.m_y);
            navTrace(&limTrace, 3, s_transformEntry, entry->m_kind, entry->m_text);
            amount++;
            entry++;
            STmcPosition first, last;
            first.m_x = columns->m_areas[2].m_lower.m_x;
            first.m_y = columns->m_areas[2].m_lower.m_y;
            last.m_x = columns->m_areas[2].m_upper.m_x;
            last.m_y = columns->m_areas[2].m_upper.m_y;
            if ((first.m_x || first.m_y) && (last.m_x || last.m_y)) {
                entry->m_kind = 385;
                entry->m_value = 0;
                printText(entry->m_text, sizeof(entry->m_text), s_area, columns->m_areas[2].m_lower.m_x, columns->m_areas[2].m_lower.m_y,
                    columns->m_areas[2].m_upper.m_x, columns->m_areas[2].m_upper.m_y);
                navTrace(&limTrace, 3, s_transformEntry, entry->m_kind, entry->m_text);
                amount++;
                entry++;
            }
            if (amount < 8) {
                entry->m_kind = 0;
                entry->m_value = 0;
                entry->m_text[0] = 0;
            }
            commitResult(m_40);
        } else {
            navTrace(&limTrace, 0, s_transformNoResult, job->m_filter.getNumber());
        }
    } else {
        cancel(job->m_filter.getNumber());
    }
    return 1;
}

int CLimLocationDescriptionTransform::handleRequest(const SLimMostRequest *request, SLimJob *job)
{
    int result = 1;
    if (job->m_filter.has(124) || job->m_filter.has(121)) {
        if (createRequest(job)) {
            int kind;
            m_request->m_language = guidanceLanguage();
            if (job->m_filter.hasList()) {
                CLimIterator item = job->m_filter.getList().begin();
                CLimIterator end = job->m_filter.getList().end();
                while (item != end) {
                    (*item)->getKind(&kind);
                    switch (kind) {
                    case 121: {
                        CRequestText text;
                        if ((*item)->read(&text))
                            copyLitText(m_request->m_name, text.getContent()->getText(), sizeof(m_request->m_name));
                        break;
                    }
                    case 124: {
                        CRequestPosition position;
                        if ((*item)->read(&position)) {
                            m_request->m_x = position.getPoint()->m_x;
                            m_request->m_y = position.getPoint()->m_y;
                        }
                        break;
                    }
                    case 3: {
                        CRequestText text;
                        if ((*item)->read(&text))
                            copyLitText(m_request->m_street, text.getContent()->getText(), sizeof(m_request->m_street));
                        break;
                    }
                    case 123: {
                        CRequestNumber number;
                        if ((*item)->read(&number))
                            m_request->m_region = *number.getNumber();
                        break;
                    }
                    }
                    item++;
                }
            } else {
                char text[128];
                job->m_filter.rewind();
                while (job->m_filter.next(&kind, text, sizeof(text))) {
                    switch (kind) {
                    case 121:
                        copyLitText(m_request->m_name, text, sizeof(m_request->m_name));
                        break;
                    case 124:
                        sscanf(text, s_position, &m_request->m_x, &m_request->m_y);
                        break;
                    case 3:
                        copyLitText(m_request->m_street, text, sizeof(m_request->m_street));
                        break;
                    case 123:
                        sscanf(text, s_region, &m_request->m_region);
                        break;
                    }
                }
            }
            result = 0;
            if (!sendRequest(job)) {
                navTrace(&limTrace, 0, s_transformSendError);
                result = -1;
            }
        } else {
            navTrace(&limTrace, 0, s_transformRequestError);
            result = -1;
        }
    }
    return result;
}
