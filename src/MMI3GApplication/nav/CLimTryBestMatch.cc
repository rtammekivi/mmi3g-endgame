/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: _ZN12CLimFunctionC2EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08f03f14 _ZN8CLimListC1Ev=0x08ea0e10 _ZN8CLimListD1Ev=0x08203350 _ZN12CLimIteratorD1Ev=0x0820ed16 _ZN12CRequestTextC1Ev=0x0821116c memcpy=0x08049910 memset=0x0804b7cc strcpy=0x08048cd0 strncpy=0x0804b1ac _ZN11CLimColumnsC1Ev=0x08ccdc4c _ZN20CLimTryBestMatchPlusC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08eff4c4 _ZTV20CLimTryBestMatchPlus=0x0991c51c _ZN16CLimTryBestMatchC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08effba8 _ZTV16CLimTryBestMatch=0x0991c818 */
#pragma interface
#include "CLim.h"
#include "../isdb/CISLitColumns.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);
extern "C" void *memset(void *target, int value, unsigned size);
extern "C" char *strcpy(char *target, const char *source);
extern "C" char *strncpy(char *target, const char *source, unsigned size);

extern const char s_request[] __asm__("s_0991c560");
extern const char s_sendError[] __asm__("s_0991c588");
extern const char s_noMatch[] __asm__("s_0991c5e8");
extern const char s_errorSent[] __asm__("s_0991c608");
extern const char s_matchSendError[] __asm__("s_0991c85c");
extern const char s_noBestMatch[] __asm__("s_0991c89c");
extern const char s_init[] __asm__("s_0991c8bc");

extern const char s_dump[] __asm__("s_0991c644");
extern const char s_dumpHandle[] __asm__("s_0991c65c");
extern const char s_dumpRange[] __asm__("s_0991c670");
extern const char s_dumpAmount[] __asm__("s_0991c690");
extern const char s_dumpList[] __asm__("s_0991c6b8");
extern const char s_dumpNext[] __asm__("s_0991c6e8");
extern const char s_dumpEntry[] __asm__("s_0991c710");
extern const char s_result[] __asm__("s_0991c728");
extern const char s_message[] __asm__("s_0991c750");
extern const char s_noMemory[] __asm__("s_0991c770");
extern const char s_invalidHandle[] __asm__("s_0991c7c8");

extern const char s_lwtResult[] __asm__("s_0991c8ec");
extern const char s_state[] __asm__("s_0991c914");
extern const char s_listResult[] __asm__("s_0991c928");
extern const char s_entry[] __asm__("s_0991c950");
extern const char s_badState[] __asm__("s_0991c95c");

class CLimColumns : public CISLitColumns {
public:
    CLimColumns();
};

class CLimText {
public:
    virtual const char *getText() const;
};

class CRequestText {
public:
    CRequestText();
    const char *getText() const __asm__("FUN_08e9d294");
    const CLimText *getContent() const __asm__("FUN_0820ed3a");

private:
    int m_0[66];
};

class CRequestItem {
public:
    int getKind(int *kind) const __asm__("FUN_08e9f1c4");
    int read(CRequestText *text) const __asm__("FUN_08e9fd60");
};

int readNumber(const char *data, int size, const char **end, unsigned *number) __asm__("FUN_08e9dd04");
int writeNumber(char *data, int size, char **end, unsigned number) __asm__("FUN_08e9d578");

struct SLimMatchMessage {
    SLwtMessage m_header;
    int m_error;
    int m_handle;
    unsigned m_first;
    unsigned m_last;
    int m_amount;
    unsigned char m_options;
    int m_32[2];
    char m_data[1024];
};

struct SLimStateMessage {
    SLwtMessage m_header;
    int m_error;
    char m_name[120];
    int m_states[34];
};

struct SLimListMessage {
    SLwtMessage m_header;
    unsigned m_state;
    int m_12[5];
    unsigned m_amount;
    int m_value;
    char m_data[1024];
};

struct SLimMatchRequest {
    unsigned m_number;
    int m_type;
    int m_handle;
    int m_first;
    int m_amount;
    unsigned m_isFirst : 1;
    unsigned m_isSecond : 1;
    unsigned m_isThird : 1;
    unsigned : 2;
    unsigned m_isPlain : 1;
    unsigned m_isExtended : 1;
    int m_24;
    int m_28;
};

struct SLimMatchList {
    int m_handle;
    int m_first;
    int m_last;
    int m_amount;
    unsigned char m_options;
    int m_size;
    char m_data[8];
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
    void sendResult() __asm__("FUN_08eff690");
    void sendErrorMessage(unsigned number) __asm__("FUN_08eff6d0");
    void dumpMessage() __asm__("FUN_08eff748");
    int handleLwtResult(SLimJob *job) __asm__("FUN_08eff93c");

private:
    int m_listSize;
    SLimMatchList *m_result;
};

class CLimTryBestMatch : public CLimFunction {
public:
    CLimTryBestMatch(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);
    int handleRequest(const SLimMatchRequest *request, SLimJob *job) __asm__("FUN_08effc2c");
    void sendErrorMessage(unsigned number) __asm__("FUN_08effd04");
    void sendResult() __asm__("FUN_08effcec");
    int handleLwtResult(SLimJob *job) __asm__("FUN_08effea4");
    SLimEntries *initResult(unsigned number) __asm__("FUN_08effd60");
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

void CLimTryBestMatchPlus::dumpMessage()
{
    navTrace(&limTrace, 1, s_dump);
    navTrace(&limTrace, 1, s_dumpHandle, m_result->m_handle);
    navTrace(&limTrace, 1, s_dumpRange, m_result->m_first, m_result->m_last);
    navTrace(&limTrace, 1, s_dumpAmount, m_result->m_amount, m_result->m_options);
    unsigned amount = 0;
    const char *data = m_result->m_data;
    readNumber(data, 4, &data, &amount);
    navTrace(&limTrace, 1, s_dumpList, amount);
    CLimList list;
    int size = m_listSize - 28;
    for (unsigned i = 0; (i < amount && size > 0) != 0; i++) {
        list.read(data, size);
        data += list.getSize();
        size -= list.getSize();
        if (size) {
            navTrace(&limTrace, 1, s_dumpNext, i);
            for (CLimIterator item = list.begin(); item != list.end(); ++item) {
                CRequestText text;
                int kind;
                (*item)->getKind(&kind);
                (*item)->read(&text);
                navTrace(&limTrace, 1, s_dumpEntry, i, kind, text.getContent()->getText());
            }
        }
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

SLimEntries *CLimTryBestMatch::initResult(unsigned number)
{
    SLimEntries *data = 0;
    SLimResult *result = (SLimResult *)reserveResult(m_listSize);
    if (result) {
        memset(result, 0, sizeof(SLimResult));
        data = (SLimEntries *)result->m_8;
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

int CLimTryBestMatch::handleLwtResult(SLimJob *job)
{
    CLimColumns columns;
    char text[120];
    int lastKind = 0;
    unsigned short amount = 0;
    switch (job->m_messageSize) {
    case 9: {
        navTrace(&limTrace, 3, s_lwtResult, job->m_filter.getNumber());
        const SLimStateMessage *message = (const SLimStateMessage *)job->m_message;
        SLimEntries *result = initResult(job->m_filter.getNumber());
        if (result) {
            SLimEntry *entry = result->m_entries;
            job->m_filter.rewind();
            int kind;
            while (job->m_filter.next(&kind, text, sizeof(text))) {
                int column = job->getColumn(&columns, text, kind, lastKind);
                if ((column < 34 && amount < 8) != 0) {
                    if (column == 1)
                        copyLitText(entry->m_text, message->m_name, sizeof(entry->m_text));
                    else
                        copyLitText(entry->m_text, text, sizeof(entry->m_text));
                    entry->m_kind = kind;
                    lastKind = kind;
                    int state = message->m_states[column];
                    entry->m_value = state == -1 ? 1 : state;
                    amount++;
                    navTrace(&limTrace, 3, s_state, entry->m_value, entry->m_kind, entry->m_text);
                    entry++;
                }
            }
            sendResult();
        }
        break;
    }
    case 10: {
        navTrace(&limTrace, 3, s_listResult, job->m_filter.getNumber());
        const SLimListMessage *message = (const SLimListMessage *)job->m_message;
        CLimList list;
        const char *data = message->m_data;
        unsigned number;
        readNumber(data, 1024, &data, &number);
        if (message->m_state <= 1) {
            list.read(data, 1020);
            SLimEntries *entries = initResult(job->m_filter.getNumber());
            if (entries) {
                CLimIterator item = list.begin();
                unsigned i = 0;
                for (; i < 8 && item != list.end(); ++item, i++) {
                    SLimEntry *entry = &entries->m_entries[i];
                    (*item)->getKind(&entry->m_kind);
                    CRequestText name;
                    (*item)->read(&name);
                    strncpy(entry->m_text, name.getText(), sizeof(entry->m_text) - 1);
                    if (i < message->m_amount)
                        entry->m_value = 0;
                    else
                        entry->m_value = message->m_value;
                    navTrace(&limTrace, 3, s_entry, entry->m_kind, entry->m_text);
                }
                if (i < 8)
                    entries->m_entries[i].m_kind = 0;
                sendResult();
            }
        } else {
            navTrace(&limTrace, 0, s_badState);
        }
        break;
    }
    }
    return 0;
}

static inline int isSet(int flag)
{
    if (flag)
        return 1;
    return 0;
}

int CLimTryBestMatchPlus::handleRequest(const SLimMatchRequest *request, SLimJob *job)
{
    SLimLwtData *data = job->m_data;
    navTrace(&limTrace, 1, s_request, job->m_filter.getNumber());
    job->m_request->m_type = 5551;
    data->m_kind = 11;
    data->m_options.m_8 = request->m_handle;
    data->m_options.m_16 = request->m_24;
    data->m_options.m_20 = request->m_28;
    data->m_options.m_12 = request->m_first;
    data->m_options.m_24 = isSet(request->m_isFirst);
    data->m_options.m_28 = isSet(request->m_isSecond);
    data->m_options.m_32 = isSet(request->m_isThird);
    data->m_options.m_36 = 0;
    data->m_options.m_0 = request->m_amount;
    data->m_options.m_4 = 0;
    data->m_options.m_4 = isSet(request->m_isExtended);
    data->m_options.m_4 = request->m_isPlain ? 0 : data->m_options.m_4;
    if (!sendRequest(job)) {
        navTrace(&limTrace, 0, s_sendError);
        return -1;
    }
    return 0;
}
