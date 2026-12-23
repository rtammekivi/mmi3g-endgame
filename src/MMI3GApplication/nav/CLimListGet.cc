/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: _ZN12CLimFunctionC2EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08f03f14 _ZN16CLimDescriptionsC1Ev=0x0938bff4 _ZN16CLimDescriptionsD1Ev=0x0938c01c memset=0x0804b7cc strcpy=0x08048cd0 sprintf=0x0804bf58 sscanf=0x0804b4d8 _ZN11CLimListGetC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08f033b4 _ZTV11CLimListGet=0x0991d3a8 __movstrSI12_i4=0x0804d180 _ZN14CLimPartWriterC1Ev=0x0938ad8c */
#pragma interface
#include "CLim.h"
#include "../isdb/CISLitColumns.h"

extern "C" void *memset(void *target, int value, unsigned size);
extern "C" char *strcpy(char *target, const char *source);
extern "C" int sprintf(char *text, const char *format, ...);
extern "C" int sscanf(const char *text, const char *format, ...);

extern const char s_noList[] __asm__("s_0991d3ec");
extern const char s_errorSent[] __asm__("s_0991d3f4");
extern const char s_entry[] __asm__("s_0991d434");
extern const char s_resultSent[] __asm__("s_0991d444");
extern const char s_init[] __asm__("s_0991d478");
extern const char s_lwtResult[] __asm__("s_0991d4a0");
extern const char s_number[] __asm__("s_0991d4cc");
extern const char s_optionFormat[] __asm__("s_0991d4d0");
extern const char s_sendError[] __asm__("s_0991d4dc");
extern const char s_status[] __asm__("s_0991d514");

struct STmcPosition {
    int m_x;
    int m_y;
    int m_8;
};

struct SLimListRequest {
    unsigned m_number;
    int m_type;
    int m_order;
    int m_12;
    int m_flags;
    int m_amount;
};

struct SLimPart;

struct SLimListMessage {
    int m_0[2];
    int m_error;
};

struct SLimListInfo {
    int m_0[2];
    int m_handle;
    int m_state;
    int m_direction;
};

struct SLimListStatus {
    int m_number;
    int m_handle;
    int m_direction;
    int m_state;
    char m_data[904];
};

struct SLimListStatusMessage {
    int m_0;
    int m_type;
    SLimListStatus m_status;
};

struct SLimDescription {
    int m_0;
    unsigned char m_flags;
    unsigned short m_kind;
    int m_8;
    char m_text[1];
};

class CLimPartWriter {
public:
    CLimPartWriter();
    int write(const SLimPart *part, char *target, unsigned *space) __asm__("FUN_0938b32c");

private:
    int m_0[159];
};

extern const STmcPosition tmcNoPosition __asm__("d_0943586c");

unsigned readMask(const char *text) __asm__("FUN_0938af90");
const char *getText(const SLimPart *part) __asm__("FUN_08f03332");
unsigned getFlags(const SLimPart *part) __asm__("FUN_08f03342");
const SLimPart *getNextPart(const SLimPart *part) __asm__("FUN_08f03354");
const SLimPart *getFirstPart(const SLimListMessage *message) __asm__("FUN_08f033a2");
int getAmount(const SLimListMessage *message) __asm__("FUN_08f03372");
int hasPrevious(const SLimListMessage *message) __asm__("FUN_08f03382");
int hasNext(const SLimListMessage *message) __asm__("FUN_08f03392");

class CLimListGet : public CLimFunction {
public:
    CLimListGet(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);
    unsigned short copyText(char *target, const char *source, unsigned short *space) __asm__("FUN_08f034a8");
    int start(const SLimListRequest *request, SLimJob *job) __asm__("FUN_08f034e4");
    int startNear(const SLimListRequest *request, SLimJob *job, const CISLitColumns *columns) __asm__("FUN_08f035e0");
    void sendErrorMessage(unsigned number) __asm__("FUN_08f0368c");
    void sendResult(int options) __asm__("FUN_08f03700");
    int initResult(unsigned number) __asm__("FUN_08f03800");
    int handleLwtResult(SLimJob *job) __asm__("FUN_08f0388c");
    int getOption(SLimJob *job, int key, char *target, int size) __asm__("FUN_08f03a3c");
    int handleRequest(const SLimListRequest *request, SLimJob *job) __asm__("FUN_08f03b60");
    void sendListGetStatus(const SLimJob *job, const SLimListInfo *info) __asm__("FUN_08f03e44");

private:
    CLimDescriptions m_builder;
    SLimList *m_result;
    CLimPartWriter m_partWriter;
    STmcPosition m_position;
    int m_listSize;
};

CLimListGet::CLimListGet(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher)
    : CLimFunction(results, writer, index, reader, searcher)
{
    m_position = tmcNoPosition;
    m_listSize = 912;
    m_result = 0;
}

unsigned short CLimListGet::copyText(char *target, const char *source, unsigned short *space)
{
    unsigned short length = 0;
    while (*space && *source) {
        *target++ = *source++;
        (*space)--;
        length++;
    }
    return length;
}

int CLimListGet::start(const SLimListRequest *request, SLimJob *job)
{
    int result = -1;
    SLimSearch search;
    if (readFilter(job, &search)) {
        search.m_16 = 0;
        search.m_20 = 31;
        search.m_384[0] = request->m_amount;
        search.m_384[1] = request->m_order;
        search.m_384[2] = request->m_flags;
        if (search.m_isExact && search.m_5252[0]) {
            search.m_384[3] = 0;
            job->m_values[3] = 0;
            if (m_searcher->startPhoneSearch(&search))
                result = 0;
        } else {
            job->m_values[0] = request->m_amount;
            job->m_values[1] = request->m_order;
            if (search.m_isExact && search.m_5252[1] != 4) {
                job->m_values[2] = 1;
                job->m_values[3] = 0;
                job->m_isExact = 1;
                search.m_384[3] = 4096;
                result = m_searcher->startGetTypeList(&search) ? 0 : -1;
            } else {
                job->m_values[2] = request->m_flags;
                job->m_values[3] = 1;
                result = m_searcher->startSearch(&search) ? 0 : -1;
            }
        }
    }
    return result;
}

int CLimListGet::startNear(const SLimListRequest *request, SLimJob *job, const CISLitColumns *columns)
{
    int result = -1;
    SLimSearch search;
    if (readNearFilter(job, &search, columns)) {
        job->m_values[0] = request->m_amount;
        job->m_values[1] = request->m_order;
        job->m_values[2] = request->m_flags;
        job->m_values[3] = 1;
        search.m_16 = 0;
        search.m_20 = 31;
        search.m_384[0] = request->m_amount;
        search.m_384[1] = request->m_order;
        search.m_384[2] = request->m_flags;
        if (job->m_isNear)
            search.m_384[3] = 0;
        else if (search.m_isNear == 2)
            search.m_384[3] = 4096;
        result = m_searcher->startPoiGeoIndexSearch(&search) ? 0 : -1;
    }
    return result;
}

void CLimListGet::sendErrorMessage(unsigned number)
{
    SLimError *error = reserveResult(m_size);
    if (error) {
        error->m_number = number;
        error->m_state = -1;
        error->m_type = 33;
        error->m_result = -1;
        strcpy(error->m_text, s_noList);
        commitResult(m_size);
        navTrace(&limTrace, 0, s_errorSent, number);
    }
}

void CLimListGet::sendResult(int options)
{
    if (m_result) {
        m_result->m_amount = m_builder.getAmount();
        m_result->m_4 = options;
        commitResult(m_listSize);
        CLimDescriptions reader;
        reader.set(m_result);
        const SLimDescription *entry;
        while ((entry = (const SLimDescription *)reader.nextEntry()) != 0)
            navTrace(&limTrace, 3, s_entry, entry->m_flags, entry->m_kind, entry->m_text);
        navTrace(&limTrace, 3, s_resultSent, m_result->m_amount, options);
        m_result = 0;
    }
}

int CLimListGet::initResult(unsigned number)
{
    SLimListResult *result = (SLimListResult *)reserveResult(sizeof(SLimListResult));
    if (result) {
        m_result = &result->m_list;
        m_result->m_4 = 0;
        m_result->m_amount = 0;
        m_builder.init(m_result->m_data, sizeof(m_result->m_data));
        result->m_number = number;
        result->m_type = 33;
    } else {
        m_result = 0;
    }
    navTrace(&limTrace, 3, s_init, number, result ? 'D' : 'F');
    return result != 0;
}

static inline int isTrue(int value)
{
    return value;
}

int CLimListGet::handleLwtResult(SLimJob *job)
{
    const SLimListMessage *message = (const SLimListMessage *)job->m_message;
    if (!message->m_error) {
        if (initResult(job->m_filter.getNumber())) {
            navTrace(&limTrace, 3, s_lwtResult, job->m_filter.getNumber());
            int isBackward = (unsigned)job->m_values[1] >> 6 & 1;
            unsigned short space;
            char *target;
            for (const SLimPart *part = getFirstPart(message); part && (target = m_builder.reserve(&space)) != 0; part = getNextPart(part)) {
                unsigned short length = copyText(target, getText(part), &space);
                if (!space)
                    break;
                unsigned left = space;
                int flags = job->m_values[3] && getFlags(part) & 1 ? 128 : 0;
                int written = m_partWriter.write(part, target + length, &left);
                if (written < 0)
                    break;
                if (!m_builder.commit(length + written, 0, flags))
                    break;
            }
            unsigned amount = m_builder.getAmount();
            int isPartial = amount < (unsigned short)getAmount(message);
            int options;
            if (hasPrevious(message) || (!isTrue(isBackward) && isTrue(isPartial)))
                options = 32;
            else
                options = 0;
            if (hasNext(message) || (isTrue(isBackward) && isTrue(isPartial)))
                options |= 64;
            sendResult(options);
        }
    } else {
        cancel(job->m_filter.getNumber());
    }
    return 1;
}

void CLimListGet::sendListGetStatus(const SLimJob *job, const SLimListInfo *info)
{
    SLimListStatusMessage *message = (SLimListStatusMessage *)navQueue_reserve(m_results, sizeof(SLimListStatusMessage));
    if (message) {
        SLimListStatus *status = &message->m_status;
        message->m_0 = 0;
        message->m_type = 5553;
        status->m_number = job->m_filter.getNumber();
        status->m_handle = info->m_handle;
        status->m_state = info->m_state;
        status->m_direction = info->m_direction;
        memset(status->m_data, 0, sizeof(status->m_data));
        navQueue_commit(m_results, sizeof(SLimListStatusMessage));
        navTrace(&limTrace, 3, s_status, status->m_number, status->m_handle, status->m_direction, status->m_state);
    }
}

int CLimListGet::getOption(SLimJob *job, int key, char *target, int size)
{
    int result = -1;
    if ((target && size > 0) != 0) {
        char text[128];
        if (job->m_filter.getText(267, text, sizeof(text))) {
            const char *position = text;
            while (*position) {
                while (*position && (*position == ' ' || *position == '\t') != 0)
                    position++;
                int number;
                if (sscanf(position, s_number, &number) == 1 && key == number) {
                    while ((*position && *position != '=') != 0)
                        position++;
                    result = 0;
                    if (*position)
                        copyLitText(target, position + 1, size);
                    break;
                }
                while ((*position && *position != ' ') != 0 && *position != '\t')
                    position++;
            }
        }
    }
    return result;
}

int CLimListGet::handleRequest(const SLimListRequest *request, SLimJob *job)
{
    SLimLwtData *data = job->m_data;
    CISLitColumns *columns = data->getColumns();
    int result = 0;
    data->m_nameFlags = result;
    if (!request->m_amount || data->m_state == 36 || job->m_childState == 4) {
        releaseRequest();
        if (initResult(request->m_number))
            sendResult(0);
    } else {
        job->m_values[0] = request->m_amount;
        job->m_values[1] = request->m_order;
        job->m_values[2] = request->m_flags;
        job->m_values[3] = data->m_state > 1 && !job->m_isNear;
        job->m_request->m_type = 31;
        char text[128];
        if (job->m_filter.getText(267, text, sizeof(text)))
            data->m_nameFlags = readMask(text);
        if ((columns->m_type == 21 || columns->m_type == 23) != 0 || (job->m_filter.getState() == 1 && !job->m_isNear)) {
            if (job->m_isTyped)
                data->m_nameFlags &= 0x200;
            else
                data->m_nameFlags &= 0x6b8f;
        } else if (columns->m_type <= 1) {
            data->m_nameFlags &= 0x70;
        } else if (columns->m_type == 6) {
            data->m_nameFlags &= 0x407;
        } else {
            data->m_nameFlags &= 0x600;
            if (job->m_filter.isStart() && !job->m_filter.isForward()
                && ((job->m_kind == 24 || job->m_kind == 26) != 0 || job->m_kind == 27))
                data->m_nameFlags &= 0x200;
        }
        if (columns->m_type == 2 && getOption(job, 2, job->m_data->m_options.m_text, 120) >= 0) {
            sprintf(job->m_data->m_options.m_format, s_optionFormat, 9, 2);
            data->m_kind = 30;
        } else {
            data->m_kind = 2;
        }
        if (job->m_filter.getState() == 1) {
            if (job->m_isNear) {
                if (job->m_childState == 2)
                    data->m_flags |= 0x40;
                data->m_kind = 8;
            } else if (job->m_isExact) {
                data->m_kind = 26;
                data->m_flags = job->m_values[2] & 1 ? data->m_flags | 0x80 : data->m_flags;
            } else if (job->m_isSorted) {
                data->m_kind = 26;
            }
        }
        data->m_options.m_0 = job->m_values[0];
        data->m_options.m_4 = (unsigned)job->m_values[1] >> 6 & 1;
        if (job->m_hasName || job->m_isSorted)
            sortNames(job, !job->m_isExact && !job->m_isSorted, 1);
        fillLwtData(job, data);
        if (!sendRequest(job)) {
            navTrace(&limTrace, 0, s_sendError);
            result = -1;
        }
    }
    return result;
}
