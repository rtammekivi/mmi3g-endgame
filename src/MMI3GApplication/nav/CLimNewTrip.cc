/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: _ZN12CLimFunctionC2EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08f03f14 strcpy=0x08048cd0 memcpy=0x08049910 sprintf=0x0804bf58 _ZN8CLimListC1Ev=0x08ea0e10 _ZN8CLimListD1Ev=0x08203350 _ZN12CLimIteratorD1Ev=0x0820ed16 _ZN12CRequestTextC1Ev=0x0821116c _ZN13CLimKillRouteC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08f00228 _ZTV13CLimKillRoute=0x0991c990 _ZN11CLimNewTripC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08f00450 _ZTV11CLimNewTrip=0x0991ca24 */
#pragma interface
#include "CLim.h"
#include "../isdb/CISLitColumns.h"

extern "C" char *strcpy(char *target, const char *source);
extern "C" void *memcpy(void *target, const void *source, unsigned size);
extern "C" int sprintf(char *text, const char *format, ...);

extern const char s_sendError[] __asm__("s_0991c9d4");
extern const char s_tripSendError[] __asm__("s_0991ca68");
extern const char s_invalidLocation[] __asm__("s_0991caa0");
extern const char s_result[] __asm__("s_0991cacc");
extern const char s_noResult[] __asm__("s_0991cafc");
extern const char s_position[] __asm__("s_0991cb34");
extern const char s_sent[] __asm__("s_0991cb40");
extern const char s_noTrip[] __asm__("s_0991cb6c");
extern const char s_errorSent[] __asm__("s_0991cb88");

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

struct SLimKillRequest {
    unsigned m_number;
    int m_type;
    int m_route;
    int m_isAll;
};

struct SLimLwtKillRequest {
    SLimLwtRequest m_header;
    int m_route;
    int m_isAll;
};

struct SLimTripRequest {
    unsigned m_number;
    int m_type;
    int m_handle;
    int m_amount;
    int m_points[32];
    int m_144;
    int m_148;
    int m_size;
    char m_data[1024];
};

class CRequestText {
public:
    CRequestText();
    const char *getText() const __asm__("FUN_08e9d294");

private:
    int m_0[66];
};

class CRequestItem {
public:
    int getKind(int *kind) const __asm__("FUN_08e9f1c4");
    int read(CRequestText *text) const __asm__("FUN_08e9fd60");
};

struct SLimEntryRequest {
    unsigned m_number;
    int m_type;
    SLimEntry m_entries[8];
    char m_rest[520];
};

class CLimKillRoute : public CLimFunction {
public:
    CLimKillRoute(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);
    int handleRequest(const SLimKillRequest *request, SLimJob *job) __asm__("FUN_08f002b4");
    int handleLwtResult(SLimJob *job) __asm__("FUN_08f00314");
    int createRequest(SLimJob *job) __asm__("FUN_08f003d4");

private:
    SLimLwtKillRequest *m_request;
};

class CLimNewTrip : public CLimFunction {
public:
    CLimNewTrip(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);
    int start(const SLimMostRequest *request, SLimJob *job) __asm__("FUN_08f00988");
    int startNear(const SLimMostRequest *request, SLimJob *job, const CISLitColumns *columns) __asm__("FUN_08f00a18");
    void sendErrorMessage(unsigned number) __asm__("FUN_08f00ab4");
    int accepts(const CLimFilter *filter) __asm__("FUN_08f00b2c");
    int handleRequest(const SLimTripRequest *request, SLimJob *job) __asm__("FUN_08f0056c");
    int handleLwtResult(SLimJob *job) __asm__("FUN_08f007c4");
    void setPoints(SLimEntry *entries, const SLimTripRequest *request) __asm__("FUN_08f004cc");
    void setJobPoints(SLimEntry *entries, const SLimJob *job) __asm__("FUN_08f00764");
    int readNote(const SLimTripRequest *request, SLimEntry *entry) __asm__("FUN_08f00ba4");
};

CLimKillRoute::CLimKillRoute(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher)
    : CLimFunction(results, writer, index, reader, searcher)
{
    m_24 = 1;
    m_request = 0;
}

int CLimKillRoute::handleRequest(const SLimKillRequest *request, SLimJob *job)
{
    int result = -1;
    job->m_request->m_type = 131;
    if (m_request) {
        m_request->m_isAll = request->m_isAll;
        m_request->m_route = request->m_route;
        if (sendRequest(job) == 1)
            result = 0;
        else
            navTrace(&limTrace, 0, s_sendError);
    }
    return result;
}

int CLimKillRoute::handleLwtResult(SLimJob *job)
{
    SLimHandleResult *result = (SLimHandleResult *)reserveResult(8);
    if (result) {
        result->m_number = job->m_filter.getNumber();
        result->m_type = 132;
        result->m_handle = ((const SLimHandleMessage *)job->m_message)->m_handle;
        commitResult(8);
    }
    return result != 0;
}

int CLimKillRoute::createRequest(SLimJob *job)
{
    SLimLwtKillRequest *request = (SLimLwtKillRequest *)navQueue_reserve(m_writer, sizeof(SLimLwtKillRequest));
    m_request = request;
    if (request) {
        job->m_request = &request->m_header;
        job->m_requestSize = sizeof(SLimLwtKillRequest);
        request->m_header.m_kind = 6;
        m_request->m_isAll = 0;
        m_request->m_route = 0;
    }
    return job->m_request != 0;
}

CLimNewTrip::CLimNewTrip(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher)
    : CLimFunction(results, writer, index, reader, searcher)
{
}

int CLimNewTrip::handleRequest(const SLimTripRequest *request, SLimJob *job)
{
    int result = 0;
    SLimLwtData *data = job->m_data;
    if (data->m_state != 36 || job->m_filter.has(124) || job->m_filter.has(121)) {
        job->m_request->m_type = 128;
        if (job->m_hasName)
            sortNames(job, 1, 0);
        if (isMostRouting()) {
            data->m_kind = 29;
            data->m_options.m_trip = request->m_handle;
            data->m_options.m_pointAmount = request->m_amount;
            memcpy(data->m_options.m_points, request->m_points, request->m_amount * sizeof(int));
            data->m_options.m_first = request->m_144;
            data->m_options.m_last = request->m_148;
            if (!job->m_filter.getText(121, data->m_options.m_name, 33))
                data->m_options.m_name[0] = 0;
        } else {
            if (job->m_filter.has(124)) {
                SLimEntryRequest message;
                message.m_number = (job->m_filter.getNumber() & 0xffffff) + 0x3000000;
                message.m_type = 128;
                setPoints(message.m_entries, request);
                releaseRequest();
                readEntries(&job->m_filter, message.m_entries);
                job->m_state = 4;
                sendLimRequest((const SLimRequest *)&message);
                return 0;
            }
            if (job->m_filter.has(4096) || job->m_data->m_state == 21 || job->m_data->m_state == 23)
                data->m_kind = 6;
            else
                data->m_kind = 5;
            setPositions(job, request);
        }
        if (!sendRequest(job)) {
            navTrace(&limTrace, 0, s_tripSendError);
            result = -1;
        }
    } else {
        releaseRequest();
        navTrace(&limTrace, 0, s_invalidLocation);
        result = -1;
    }
    return result;
}

int CLimNewTrip::handleLwtResult(SLimJob *job)
{
    int isSent = 0;
    if (isMostRouting()) {
        const SLimHandleMessage *message = (const SLimHandleMessage *)job->m_message;
        if (message->m_handle >= 0) {
            navTrace(&limTrace, 1, s_result, job->m_filter.getNumber(), message->m_handle);
            SLimHandleResult *result = (SLimHandleResult *)reserveResult(8);
            if (result) {
                result->m_number = job->m_filter.getNumber();
                result->m_type = 130;
                result->m_handle = message->m_handle;
                commitResult(8);
                return 1;
            }
            navTrace(&limTrace, 0, s_noResult);
        }
    } else {
        SLimEntryRequest request;
        request.m_number = (job->m_filter.getNumber() & 0xffffff) + 0x3000000;
        request.m_type = 128;
        setJobPoints(request.m_entries, job);
        if (job->m_message->m_size == 5) {
            const SLimPoiMessage *message = (const SLimPoiMessage *)job->m_message;
            if (message->m_isValid) {
                SLimEntry *entry = request.m_entries;
                entry->m_kind = 124;
                sprintf(entry->m_text, s_position, message->m_position.m_x, message->m_position.m_y);
                entry->m_value = 0;
                entry++;
                entry->m_kind = message->m_category + 1281;
                copyLitText(entry->m_text, message->m_name, sizeof(entry->m_text));
                entry->m_value = 0;
                entry++;
                entry->m_kind = 0;
                entry->m_value = 0;
                entry->m_text[0] = 0;
                isSent = 1;
            }
        } else {
            const CISLitColumns *columns = (const CISLitColumns *)&((const SLimHandleMessage *)job->m_message)->m_handle;
            int isCenter = job->m_kind == 2 || job->m_kind == 3 || job->m_kind == 5;
            if (columns->m_type != 36) {
                writeEntries(columns, request.m_entries, 0, 1, isCenter);
                isSent = 1;
            }
        }
        if (isSent) {
            navTrace(&limTrace, 1, s_sent);
            job->m_state = 4;
            sendLimRequest((const SLimRequest *)&request);
            return 1;
        }
    }
    cancel(job->m_filter.getNumber());
    return 1;
}

int CLimNewTrip::start(const SLimMostRequest *request, SLimJob *job)
{
    int result = -1;
    SLimSearch search;
    if (readFilter(job, &search) && search.m_names[0][0] && (!search.m_isExact || !search.m_5252[0])) {
        search.m_16 = 3;
        search.m_20 = 128;
        setPositions(job, request);
        if (m_searcher->getPoiDetails(&search))
            result = 0;
    }
    return result;
}

int CLimNewTrip::startNear(const SLimMostRequest *request, SLimJob *job, const CISLitColumns *columns)
{
    int result = -1;
    SLimSearch search;
    if (!job->m_isNear && readNearFilter(job, &search, columns) && ((!search.m_isNear && search.m_names[0][0]) || search.m_916[1][0])) {
        search.m_16 = 3;
        search.m_20 = 128;
        setPositions(job, request);
        result = m_searcher->getPoiDetails(&search) ? 0 : -1;
    }
    return result;
}

void CLimNewTrip::sendErrorMessage(unsigned number)
{
    SLimError *error = reserveResult(m_size);
    if (error) {
        error->m_number = number;
        error->m_state = -1;
        error->m_type = 130;
        error->m_result = -1;
        strcpy(error->m_text, s_noTrip);
        commitResult(m_size);
        navTrace(&limTrace, 1, s_errorSent, number);
    }
}

int CLimNewTrip::accepts(const CLimFilter *filter)
{
    int result;
    if ((isMostRouting() || !filter->has(121)) && !filter->has(272))
        result = CLimFunction::accepts(filter);
    else
        result = 0;
    return result;
}

int CLimNewTrip::readNote(const SLimTripRequest *request, SLimEntry *entry)
{
    int isFound = 0;
    CLimList list;
    if (list.read(request->m_data, request->m_size)) {
        for (CLimIterator item = list.begin(); !isFound && item != list.end(); ++item) {
            int kind;
            (*item)->getKind(&kind);
            if (kind == 121) {
                isFound = 1;
                CRequestText text;
                (*item)->read(&text);
                copyLitText(entry->m_text, text.getText(), sizeof(entry->m_text));
                entry->m_kind = kind;
            }
        }
    }
    return isFound;
}
